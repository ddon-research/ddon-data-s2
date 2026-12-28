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

inline uGUIMenuComm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuComm::MyDTI uGUIMenuComm::DTI("uGUIMenuComm", &::uGUIBase::DTI, 16336ul, 0u, 0u);

MtObject* uGUIMenuComm::MyDTI::newInstance() const {
    return new (16u) uGUIMenuComm;
}

void* uGUIMenuComm::operator new(size_t sz, u32 align) {
    return uGUIMenuComm::getAllocator()->memAlloc(sz, align, uGUIMenuComm::DTI.getID());
}

uGUIMenuComm::uGUIMenuComm() : uGUIBase(1u, false) {
    mpGUIMsgGuide = nullptr;
    mpGUIRes = nullptr;
    mpTblMenuCommTmpMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getTblMenuCommTmpMessage();
    mpTblMenuCommEmotion = static_cast<sGUIExt*>(sGUI::getInstance())->getTblMenuCommEmotion();
    mpInstListParent = nullptr;
    memset(mpInstList, 0, sizeof(mpInstList));
    memset(mpInstListAnm, 0, sizeof(mpInstListAnm));
    mpInstListMsgParent = nullptr;
    memset(mpInstListMsg, 0, sizeof(mpInstListMsg));
    memset(mpInstListMsgAnm, 0, sizeof(mpInstListMsgAnm));
    mpInstNullCtgrEdit = nullptr;
    mpInstCtgrEditWndwFrm = nullptr;
    mpInstNullMsgEdit = nullptr;
    mpInstMsgEditWndwFrm = nullptr;
    mpInstNullPopCmd = nullptr;
    mpObjMsgInfoCtgr00 = nullptr;
    mpObjMsgInfoCtgr01 = nullptr;
    memset(mpObjMsgList, 0, sizeof(mpObjMsgList));
    memset(mpObjMsgListMsg00, 0, sizeof(mpObjMsgListMsg00));
    memset(mpObjMsgListMsg01, 0, sizeof(mpObjMsgListMsg01));
    memset(mpObjMsgListMsg02, 0, sizeof(mpObjMsgListMsg02));
    mpObjMsgMsgEditTitle01 = nullptr;
    mpObjMsgMsgEditTitle00 = nullptr;
    mpObjMsgMsgEditHeader = nullptr;
    mpObjMsgCtgrEditHeader = nullptr;
    mIsSCCEditOld = false;
    mIsChangeMessageSet = false;
    mFlowSubOld = FLOWSUB_CTGR;
    mMsgListMaskW = 0.0f;
    mVarFlow = FLOW_MYPHRASE;
    mFlowSubNext = FLOWSUB_CTGR;
    mpCtrlHLEdit = nullptr;
    mpCtrlVLEdit = nullptr;
    mpCtrlMsg = nullptr;
    mpCtrlVLCtgr = nullptr;
    mpCtrlHLTab = nullptr;
    memset(&mEditCtgr, 0, sizeof(mEditCtgr));
    memset(&mEditMsg, 0, sizeof(mEditMsg));
    mRno0 = 0u;
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(9u, 2u);
    setArcTag(rArchiveListArray::convTagId("uGUIMenuComm"), 0u, false);
    setOpenSE(37u);
}

uGUIMenuComm::~uGUIMenuComm() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_GAMEMENU)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(1);
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(0);
    }
    if (mpGUIRes) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgGuide) {
        mpGUIMsgGuide->release();
        mpGUIMsgGuide = nullptr;
    }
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

u32 uGUIMenuComm::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLEditCancel(cControl::Message* msg) {
    setInputEvent(76u);
    return 0;
}

u32 uGUIMenuComm::evCtrlHLTabMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIMenuComm::evCtrlVLCtgrDecide(cControl::Message* msg) {
    setInputEvent(68u);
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

u32 uGUIMenuComm::evCtrlVLCtgrMove(cControl::Message* msg) {
    setInputEvent(70u);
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

u32 uGUIMenuComm::evCtrlVLEditMove(cControl::Message* msg) {
    setInputEvent(78u);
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

void uGUIMenuComm::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuComm::updateWait);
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

void uGUIMenuComm::moveInput() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isSCMExec()) {
        return;
    }
    if (mVarFlow == FLOW_TMPPHRASE) {
        if (this->cUnit::mRno0 == FLOWSUB_CTGR || this->cUnit::mRno0 == FLOWSUB_MSG) {
            mCloseBtn.execute();
            mScrollList.executeCtrl();
            if (mpCtrlHLTab != nullptr) { mpCtrlHLTab->execute(); }
            if (mpCtrlVLCtgr != nullptr) { mpCtrlVLCtgr->execute(); }
            if (mpCtrlMsg != nullptr) { mpCtrlMsg->execute(); }
        }
    } else if (mVarFlow == FLOW_EMOTION) {
        if (this->cUnit::mRno0 == FLOWSUB_CTGR || this->cUnit::mRno0 == FLOWSUB_MSG) {
            mCloseBtn.execute();
            mScrollList.executeCtrl();
            if (mpCtrlHLTab != nullptr) { mpCtrlHLTab->execute(); }
            if (mpCtrlVLCtgr != nullptr) { mpCtrlVLCtgr->execute(); }
            if (mpCtrlMsg != nullptr) { mpCtrlMsg->execute(); }
        }
    } else {
        mTextBoxEditCtgr.execute();
        mTextBoxEditMsg.execute();
        switch (this->cUnit::mRno0) {
        case FLOWSUB_CTGR:
        case FLOWSUB_MSG:
            mCloseBtn.execute();
            mScrollList.executeCtrl();
            if (mpCtrlHLTab != nullptr) { mpCtrlHLTab->execute(); }
            if (mpCtrlVLCtgr != nullptr) { mpCtrlVLCtgr->execute(); }
            if (mpCtrlMsg != nullptr) { mpCtrlMsg->execute(); }
            break;
        case FLOWSUB_CTGR_EDIT:
            mCloseBtnCtgrWndw.execute();
            if (mpCtrlVLEdit != nullptr) { mpCtrlVLEdit->execute(); }
            if (mpCtrlVLEdit != nullptr && mpCtrlVLEdit->getCurrentPos() == 1) {
                if (mpCtrlHLEdit != nullptr) { mpCtrlHLEdit->execute(); }
            }
            break;
        case FLOWSUB_MSG_EDIT:
            mCloseBtnMsgWndw.execute();
            if (mpCtrlVLEdit != nullptr) { mpCtrlVLEdit->execute(); }
            if (mpCtrlVLEdit != nullptr && mpCtrlVLEdit->getCurrentPos() == 3) {
                if (mpCtrlHLEdit != nullptr) { mpCtrlHLEdit->execute(); }
            }
            break;
        case FLOWSUB_MSG_EDIT_PD00:
            mPullDownEmotCtgr.execute();
            break;
        case FLOWSUB_MSG_EDIT_PD01:
            mPullDownEmot.execute();
            break;
        }
    }
}

void uGUIMenuComm::moveEvent() {
    if (mScrollList.moveEvent()) {
        setScrollPos();
        if (getInputEvent() == 14) {
            if (mRno0 == FLOWSUB_CTGR) {
                evCtgrDecide();
                evMsgDecide();
            } else if (mRno0 == FLOWSUB_MSG) {
                evMsgDecide();
            }
        } else if (getInputEvent() == 13) {
            if (mRno0 == FLOWSUB_CTGR) {
                evCtgrDecide();
            }
        }
    } else if (!mPullDownEmotCtgr.moveEvent() && !mPullDownEmot.moveEvent()) {
        switch (getInputEvent()) {
        case INPUTEVENT_TAB_MOVE:
            evTabMove();
            break;
        case INPUTEVENT_END:
            evEnd();
            break;
        case INPUTEVENT_CTGR_DECIDE:
            evCtgrDecide();
            break;
        case INPUTEVENT_CTGR_SUBMENU:
            evCtgrSubMenu();
            break;
        case INPUTEVENT_CTGR_MOVE:
            evCtgrMove();
            break;
        case INPUTEVENT_CTGR_CLICK:
            evMsgCancel();
            evCtgrMove();
            break;
        case INPUTEVENT_MSG_CANCEL:
            evMsgCancel();
            break;
        case INPUTEVENT_MSG_DECIDE:
            evMsgDecide();
            break;
        case INPUTEVENT_MSG_SUBMENU:
            evMsgSubMenu();
            break;
        case INPUTEVENT_EDIT_CANCEL:
            evEditCancel();
            break;
        case INPUTEVENT_EDIT_DECIDE:
            evEditDecide();
            break;
        case INPUTEVENT_EDIT_MOVE:
            updateDisp();
            break;
        }
    }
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

void uGUIMenuComm::evMsgDecide() {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    s32 sPosCtgr = (mpCtrlVLCtgr != nullptr) ? mpCtrlVLCtgr->getCurrentPos() : 0;
    s32 sPosMsg = mScrollList.getCurrentPos();
    nCharacterData::stMessageSet& msgSet = pData->getMessageSet(sPosCtgr);
    MtString strSendMsg;
    u32 uEmotionNo = 0;
    bool bEmotToChat = false;
    switch (mVarFlow) {
    case FLOW_MYPHRASE:
    default:
        strSendMsg = msgSet.message[sPosMsg];
        uEmotionNo = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionId(msgSet.mEmotion[sPosMsg]);
        if (strSendMsg.length() != 0) {
            sChat::getInstance()->setChatArea(static_cast<sGUIExt*>(sGUI::getInstance())->getChatArea());
            sChat::getInstance()->sendMessage(strSendMsg);
        }
        break;
    case FLOW_TMPPHRASE:
        if (mpTblMenuCommTmpMessage != nullptr) {
            u32 uTmpMessageId = mpTblMenuCommTmpMessage->getMsgId(static_cast<u32>(sPosCtgr), static_cast<u32>(sPosMsg), pData->getSex() != 0);
            if (uTmpMessageId != rTblMenuComm::INVALID_ID) {
                sChat::getInstance()->setChatArea(static_cast<sGUIExt*>(sGUI::getInstance())->getChatArea());
                sChat::getInstance()->sendFixedMessage(uTmpMessageId);
            }
        }
        break;
    case FLOW_EMOTION:
        uEmotionNo = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdFromMenuIndex(static_cast<u32>(sPosCtgr), static_cast<u32>(sPosMsg));
        break;
    }
    reqEmotion(uEmotionNo, bEmotToChat);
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

void uGUIMenuComm::evMsgSubMenu() {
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
    memset(&mEditMsg, 0, sizeof(mEditMsg));
    snprintf(mEditMsg.mMsg, sizeof(mEditMsg.mMsg), "%s", msgSet.message[sPosMsg]);
    u32 uEmotIdx = msgSet.mEmotion[sPosMsg];
    mEditMsg.mPosCtgr = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrIdxFromEmotionId(uEmotIdx);
    mEditMsg.mPosMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionMsgIdxFromEmotionId(uEmotIdx);
    mEditMsg.mCheck = msgSet.mEmotToChat[sPosMsg];
    mPullDownEmotCtgr.setIdx(mEditMsg.mPosCtgr);
    mPullDownEmot.deleteMsgList();
    for (u32 i = 0; i < static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(mPullDownEmotCtgr.getIdx()); ++i) {
        mPullDownEmot.addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEmotionMessageFromIndex(mPullDownEmotCtgr.getIdx(), i), true);
    }
    u32 visibleSize = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionCtgrMsgNum(mPullDownEmotCtgr.getIdx());
    if (visibleSize > 6u) {
        visibleSize = 6u;
    }
    mPullDownEmot.setVisibleSize(visibleSize);
    mPullDownEmot.setIdx(mEditMsg.mPosMsg);
    mpCtrlVLEdit->clearMouseTouchList();
    mTextBoxEditMsg.addMouseTouchListDefault(mpCtrlVLEdit, 0, 0);
    mPullDownEmotCtgr.addMouseTouchList(mpCtrlVLEdit, 1, -1, false);
    mPullDownEmot.addMouseTouchList(mpCtrlVLEdit, 2, -1, false);
    mBtnEditMsg00.addMouseTouchList(mpCtrlVLEdit, 3, 0, false);
    mBtnEditMsg01.addMouseTouchList(mpCtrlVLEdit, 3, 1, false);
    mRno0 = 4;
    updateDisp();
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

void uGUIMenuComm::evEditDecide() {
    s32 sPosCtgr = (mpCtrlVLCtgr != nullptr) ? mpCtrlVLCtgr->getCurrentPos() : 0;
    s32 sPosMsg = mScrollList.getCurrentPos();
    if (sPosCtgr < 0 || sPosCtgr >= 6u) {
        return;
    }
    if (sPosMsg < 0 || sPosMsg >= MSG_CTGR_MAX) {
        return;
    }
    switch (mRno0) {
        case FLOWSUB_CTGR_EDIT: {
            s32 pos = (mpCtrlVLEdit != nullptr) ? mpCtrlVLEdit->getCurrentPos() : 0;
            if (pos == 0) {
                if (mTextBoxEditCtgr.wakeupKeyboard()) {
                    mRno0 = FLOWSUB_CTGR_EDIT_INPUT;
                }
            } else if (pos == 1) {
                evEditBtnDecide();
            }
            break;
        }
        case FLOWSUB_MSG_EDIT: {
            s32 pos = (mpCtrlVLEdit != nullptr) ? mpCtrlVLEdit->getCurrentPos() : 0;
            switch (pos) {
                case MSG_EDIT_MSG: {
                    if (mTextBoxEditMsg.wakeupKeyboard()) {
                        mRno0 = FLOWSUB_MSG_EDIT_INPUT;
                    }
                    break;
                }
                case MSG_EDIT_EMOTCTGR: {
                    mPullDownEmotCtgr.wakeup();
                    mRno0 = FLOWSUB_MSG_EDIT_PD00;
                    break;
                }
                case MSG_EDIT_EMOTMSG: {
                    mPullDownEmot.wakeup();
                    mRno0 = FLOWSUB_MSG_EDIT_PD01;
                    break;
                }
                case MSG_EDIT_FINISH: {
                    evEditBtnDecide();
                    break;
                }
                case MSG_EDIT_CHAT_DISP: {
                    mEditMsg.mCheck = !mEditMsg.mCheck;
                    break;
                }
                default:
                    break;
            }
            break;
        }
        default:
            break;
    }
    updateDisp();
}

void uGUIMenuComm::updateWait() {
    if (mRno0 == 1 && mFlowSubOld != 1) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(2);
    } else if (mRno0 != 1 && mFlowSubOld == 1) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(0);
    }
    mFlowSubOld = mRno0;
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isSCMExec()) {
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
        switch (mVarFlow) {
        default:
            updateWaitMyPhrase();
            break;
        case 1:
            updateWaitTmpPhrase();
            break;
        case 2:
            updateWaitEmotion();
            break;
        }
    }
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

void uGUIMenuComm::updateExit() {
    end();
}

void uGUIMenuComm::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuComm::updateExit);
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

void uGUIMenuComm::updateScrollList(u32 listNum) {
    mScrollList.clearInfo();
    s32 top = 0;
    s32 distCursorMsg = getVariableInitParamS32FromId(4);
    for (u32 idx = 0; idx < listNum; ++idx) {
        uGUIBase::cScrollListInfoBase* plist = new (16u) uGUIBase::cScrollListInfoBase(static_cast<f32>(top), static_cast<f32>(top + distCursorMsg));
        top += distCursorMsg;
        mScrollList.addInfo(plist);
    }
    mScrollList.setupList(static_cast<cGUIInstNull*>(getInstance(0x1c, false)), 2, 3, 4, 0, 0.0f, true);
    u32 defaultSeq = 1000001;
    u32 focusSeq = 1000002;
    switch (mVarFlow) {
    case FLOW_TMPPHRASE:
        defaultSeq = 1000003;
        focusSeq = 1000004;
        break;
    case FLOW_EMOTION:
        defaultSeq = 1000005;
        focusSeq = 1000006;
        break;
    default:
        defaultSeq = 1000001;
        focusSeq = 1000002;
        break;
    }
    for (u32 idx = 0; idx < MSGLISTVISIBLE_NUM; ++idx) {
        mScrollDispList[idx].setFocusInstance(static_cast<cGUIInstAnimation*>(mpInstListMsgAnm[idx]), defaultSeq, focusSeq, 5, 7);
    }
    mScrollList.clearCursorFocus();
    mScrollList.setEnableKey(false);
    setScrollPos();
}

void uGUIMenuComm::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr || pListItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase != nullptr) {
        pDispItem->mpInstBase->setPositionY(pListItem->mTopPos + cGUIUtility::getPosY(static_cast<cGUIInstNull*>(mpInstListMsgParent)));
    }
    
    u32 dispIndex = mScrollList.getDispIndex(pDispItem);
    s32 sPosCtgr = mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0;
    MtString str;
    cCharacterData* pData = sGame::getInstance()->getCharData();
    nCharacterData::stMessageSet& msgSet = pData->getMessageSet(sPosCtgr);
    
    switch (mVarFlow) {
    case FLOW_MYPHRASE:
    default: {
        str = msgSet.message[Index];
        if (str.length() == 0) {
            str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgGuide, 18u);
        }
        setObjectMessage(mpObjMsgListMsg00[dispIndex], str, 0, false);
        rGUIMessage* pMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEmotion();
        if (pMsg != nullptr) {
            const rGUIMessage::INDEX* pIndex = pMsg->getIndex(static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionMsgIdFromEmotionId(msgSet.mEmotion[Index]));
            if (pIndex != nullptr) {
                MT_CTSTR pStr = "";
                if (pMsg->getMessage(pIndex->index) != nullptr) {
                    pStr = pMsg->getMessage(pIndex->index);
                }
                setObjectMessage(mpObjMsgListMsg01[dispIndex], pStr, 0, false);
            }
        }
        setObjectMessage(mpObjMsgListMsg02[dispIndex], "", 0, false);
        mIconComm00[dispIndex].setCurrentFrame(cReferenceUIIconComm::FIXF_MYPHRASE);
        mIconComm01[dispIndex].setCurrentFrame(cReferenceUIIconComm::FIXF_EMOTION);
        mIconSCM[dispIndex].setVisible(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.isSCCDataEnable(cCharacterData::SCM::EXECTYPE_MYPHRASE, static_cast<u8>(sPosCtgr), Index));
        break;
    }
    case FLOW_TMPPHRASE: {
        setObjectMessage(mpObjMsgListMsg00[dispIndex], "", 0, false);
        setObjectMessage(mpObjMsgListMsg01[dispIndex], "", 0, false);
        str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgTmpMessage(sPosCtgr, Index, pData->getSex() != 0);
        setObjectMessage(mpObjMsgListMsg02[dispIndex], str, 0, false);
        mIconComm00[dispIndex].setCurrentFrame(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageVoiceId(sPosCtgr, Index) == rTblMenuComm::INVALID_ID ? cReferenceUIIconComm::FIXF_TMPPHRASE : cReferenceUIIconComm::FIXF_VOICE);
        mIconComm01[dispIndex].setCurrentFrame(cReferenceUIIconComm::FIXF_NDISP);
        mIconSCM[dispIndex].setVisible(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.isSCCDataEnable(cCharacterData::SCM::EXECTYPE_TMPPHRASE, static_cast<u8>(sPosCtgr), Index));
        break;
    }
    case FLOW_EMOTION: {
        str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEmotionMessageFromIndex(sPosCtgr, Index);
        setObjectMessage(mpObjMsgListMsg00[dispIndex], str, 0, false);
        str = "";
        setObjectMessage(mpObjMsgListMsg01[dispIndex], str, 0, false);
        setObjectMessage(mpObjMsgListMsg02[dispIndex], "", 0, false);
        mIconComm00[dispIndex].setCurrentFrame(cReferenceUIIconComm::FIXF_EMOTION);
        mIconComm01[dispIndex].setCurrentFrame(cReferenceUIIconComm::FIXF_NDISP);
        u32 uEmotionIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getEmotionIdx(sPosCtgr, Index);
        mIconSCM[dispIndex].setVisible(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.isSCCDataEnable(cCharacterData::SCM::EXECTYPE_EMOTION, static_cast<u8>(sPosCtgr), uEmotionIdx));
        break;
    }
    }
}

void uGUIMenuComm::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

const MtDTI& uGUIMenuComm::getDTI() const {
    return uGUIMenuComm::DTI;
}

