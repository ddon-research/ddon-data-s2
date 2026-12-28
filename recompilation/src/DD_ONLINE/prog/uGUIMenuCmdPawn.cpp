// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIMenuCmdPawn.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sAIPawnSys.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIMenuCmdPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuCmdPawn::MyDTI uGUIMenuCmdPawn::DTI("uGUIMenuCmdPawn", &::uGUIBase::DTI, 0x1FF0ul, 0u, 0u);

MtObject* uGUIMenuCmdPawn::MyDTI::newInstance() const {
    return new (16u) uGUIMenuCmdPawn;
}

void* uGUIMenuCmdPawn::operator new(size_t sz, u32 align) {
    return uGUIMenuCmdPawn::getAllocator()->memAlloc(sz, align, uGUIMenuCmdPawn::DTI.getID());
}

uGUIMenuCmdPawn::uGUIMenuCmdPawn() : uGUIBase(1u, false) {
    mpGUIRes = nullptr;
    mpGUIMsgGuide = nullptr;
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
    mMsgListMaskW = 0.0f;
    mFlowSubNext = FLOWSUB_CTGR;
    mFlowSubOld = FLOWSUB_CTGR;
    mpCtrl = nullptr;
    mpCtrlVLCtgr = nullptr;
    mRno0 = 0u;
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIMenuCmdPawn"), 0u, false);
    setOpenSE(33u);
}

uGUIMenuCmdPawn::~uGUIMenuCmdPawn() {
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

void uGUIMenuCmdPawn::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIMenuCmdPawn::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PAWNORDER_GUI"), 129u, 1418971024l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsgGuide == nullptr) && ((mpGUIMsgGuide = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENUCMDPAWN_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIMenuCmdPawn::setup() {
    DDON_STUB("uGUIMenuCmdPawn::setup")
    /* stub */
}

u32 uGUIMenuCmdPawn::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrDecide(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrSubMenu(cControl::Message* msg) {
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrMove(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrMouseDecide(cControl::Message* msg) {
    msg->changeSE = 4;
    setInputEvent(70u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrMouseSelect(cControl::Message* msg) {
    setInputEvent(72u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUIMenuCmdPawn::initScrollList() {
    mScrollList.clearInfo();
    cGUIInstance* pInstScrollBar = getInstance(0x1e, false);
    cGUIInstance* pInstNullScroll = getInstance(0x1d, false);
    cGUIObject* pObjWheelArea = getObjectFromId(0x1c, 3);
    mScrollList.mpOwner = this;
    mScrollList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIMenuCmdPawn::updateScrollListDisp);
    mScrollList.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIMenuCmdPawn::updateScrollListHide);
    mScrollList.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < MSGLISTVISIBLE_NUM; ++idx) {
        mScrollDispList[idx].mpInstBase = static_cast<cGUIInstNull*>(mpInstListMsg[idx]);
        mScrollDispList[idx].mpInstMouseCollision = mpInstListMsgAnm[idx];
        mScrollDispList[idx].mpObjMouseCollision = getObjectFromId(mpInstListMsgAnm[idx], 4);
        mScrollDispList[idx].setFocusInstance(static_cast<cGUIInstAnimation*>(mpInstListMsgAnm[idx]), 1000005, 1000006, 5, 7);
        mScrollList.addItem(&mScrollDispList[idx]);
    }
    mScrollList.setAutoDispPointer(true);
    const f32 fCsrLW = getVariableInitParamS32FromId(8);
    const f32 fCsrH = getVariableInitParamS32FromId(7);
    const f32 fDistCursorMsg = getVariableInitParamS32FromId(4);
    const MtFloat2 Rect(fCsrLW, fCsrH);
    mScrollList.setupCursor(getInstance(0x82, false), Rect, fDistCursorMsg);
}

void uGUIMenuCmdPawn::updateScrollList() {
    mScrollList.clearInfo();
    s32 top = 0;
    s32 distCursorMsg = getVariableInitParamS32FromId(4);
    for (u32 idx = 0; idx < static_cast<sGUIExt*>(sGUI::getInstance())->getPawnOrderCtgrMsgNum(mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0); ++idx) {
        uGUIBase::cScrollListInfoBase* plist = new (16u) uGUIBase::cScrollListInfoBase(top, top + distCursorMsg);
        top += distCursorMsg;
        mScrollList.addInfo(plist);
    }
    mScrollList.setupList(static_cast<cGUIInstNull*>(getInstance(28, false)), 2, 3, 4, 0, 0.0f, true);
    mScrollList.clearCursorFocus();
    mScrollList.setEnableKey(false);
    setScrollPos();
}

void uGUIMenuCmdPawn::updateDisp() {
    if (mpCtrlVLCtgr == nullptr) {
        return;
    }
    s32 sPosCtgr = mpCtrlVLCtgr->getCurrentPos();
    s32 sPosLCtgr = mpCtrlVLCtgr->getLocate();
    s32 sPosVTCtgr = mpCtrlVLCtgr->getVisibleTopPos();
    s32 sPosMsg = mScrollList.getCurrentPos();
    if (sPosCtgr < 0 || sPosCtgr >= mpCtrlVLCtgr->getItemNum()) {
        return;
    }
    u32 uPawnOrderNum = sAIPawnSys::getInstance()->getPawnOrderNum();
    mCsrCtgr.setVisible(false);
    if (static_cast<u32>(sPosLCtgr) < CATEGORYVISIBLE_NUM) {
        bool bVisible = false;
        if (this->cUnit::mRno0 == FLOWSUB_CTGR) {
            bVisible = true;
        }
        mCsrCtgr.setVisible(bVisible);
        mCsrCtgr.setCtrlPos(sPosLCtgr, false);
    }
    for (u32 i = 0; i < CATEGORYVISIBLE_NUM; ++i) {
        if (mpInstList[i] == nullptr) {
            continue;
        }
        if (mpInstListAnm[i] == nullptr || mpInstListAnm[i]->getDTI() != cGUIInstAnimation::DTI) {
            continue;
        }
        mpInstList[i]->setVisible(false);
        if (mpObjMsgList[i] == nullptr) {
            continue;
        }
        u32 uIdx = sPosVTCtgr + i;
        if (uIdx >= static_cast<u32>(mpCtrlVLCtgr->getItemNum())) {
            setObjectMessage(mpObjMsgList[i], "", 0, false);
            continue;
        }
        setObjectMessage(mpObjMsgList[i], static_cast<sGUIExt*>(sGUI::getInstance())->getMsgPawnOrderCtgrMessage(uIdx), 0, false);
        u32 uSeqId = 1;
        if (i == static_cast<u32>(sPosLCtgr)) {
            uSeqId = 4;
            if (this->cUnit::mRno0 == FLOWSUB_MSG) {
                uSeqId = 5;
            }
        }
        setSequenceId(static_cast<cGUIInstAnimation*>(mpInstListAnm[i]), uSeqId, false);
        mpInstList[i]->setVisible(true);
        setInstanceExecuteTree(mpInstList[i], true);
    }
    uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE tblBtnGuideInfo[1][FLOWSUB_NUM][BTNGUIDE_NUM] = {
        {
            {uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE},
            {uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_EXECUTE, uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_L2},
        },
    };
    mBtnGuide.clearGuide();
    if (this->cUnit::mRno0 == FLOWSUB_CTGR || this->cUnit::mRno0 == FLOWSUB_MSG) {
        for (u32 i = 0; i < BTNGUIDE_NUM; ++i) {
            if (sInputManager::getInstance()->getInputMode() == 1) {
                if (tblBtnGuideInfo[0][this->cUnit::mRno0][i] != uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_L2) {
                    mBtnGuide.addGuide(tblBtnGuideInfo[0][this->cUnit::mRno0][i]);
                }
            } else {
                mBtnGuide.addGuide(tblBtnGuideInfo[0][this->cUnit::mRno0][i]);
            }
        }
    }
    setObjectMessage(mpObjMsgInfoCtgr00, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgGuide, 3), 0, false);
    setObjectMessage(mpObjMsgInfoCtgr01, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgGuide, 4), 0, false);
}

void uGUIMenuCmdPawn::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuCmdPawn::updateWait);
}

void uGUIMenuCmdPawn::kill() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgGuide != nullptr) {
        mpGUIMsgGuide->release();
        mpGUIMsgGuide = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIMenuCmdPawn::moveInput() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
        return;
    }
    mCloseBtn.execute();
    if ((this->cUnit::mRno & 254u) <= 1u) {
        mScrollList.executeCtrl();
        if (mpCtrlVLCtgr != nullptr) {
            mpCtrlVLCtgr->execute();
        }
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
        }
    }
}

void uGUIMenuCmdPawn::moveEvent() {
    if (mScrollList.moveEvent()) {
        setScrollPos();
        switch (getInputEvent()) {
        case 14:
            switch (this->cUnit::mRno0) {
            case FLOWSUB_CTGR:
                evCtgrDecide();
            case FLOWSUB_MSG:
                evDecide();
                break;
            }
            break;
        case 13:
            if (this->cUnit::mRno0 == FLOWSUB_CTGR) {
                evCtgrDecide();
            }
            break;
        }
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_MSG_CANCEL:
        evCancel();
        break;
    case INPUTEVENT_END:
        evEnd();
        break;
    case INPUTEVENT_CTGR_MOVE:
        evCtgrMove();
        break;
    case INPUTEVENT_CTGR_CLICK:
        evCancel();
        evCtgrMove();
        break;
    case INPUTEVENT_CTGR_DECIDE:
        evCtgrDecide();
        break;
    case INPUTEVENT_MSG_DECIDE:
        evDecide();
        break;
    }
}

void uGUIMenuCmdPawn::evDecide() {
    s32 sPosCtgr = mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0;
    s32 sPosMsg = mScrollList.getCurrentPos();
    u32 uOrderId = static_cast<sGUIExt*>(sGUI::getInstance())->getPawnOrderOrderId(sPosCtgr, sPosMsg);
    if (uOrderId == 0xFFFFFFFFu) {
        return;
    }
    sAIPawnSys::getInstance()->reqPawnOrder(uOrderId);
    sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgPawnOrderMessage(sPosCtgr, sPosMsg), 20, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    updateDisp();
}

void uGUIMenuCmdPawn::updateWait() {
    if (mRno0 == FLOWSUB_MSG) {
        if (mFlowSubOld != FLOWSUB_MSG) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(sGUIExt::cSCM::MODE_SCC);
        }
    } else if (mFlowSubOld == FLOWSUB_MSG) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(sGUIExt::cSCM::MODE_NONE);
    }
    mFlowSubOld = mRno0;
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == sGUIExt::cSCM::RNO0_EXEC) {
        mIsSCCEditOld = true;
    } else {
        if (mIsSCCEditOld) {
            mScrollList.resetListItem();
            updateDisp();
            mIsSCCEditOld = false;
        }
        mCsrCtgr.update();
        mCloseBtn.update();
        mScrollList.update(getDeltaTime());
        if (mRno0 == FLOWSUB_MSG) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setSCMCurrentSCCEditData(
                6, mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0,
                mScrollList.getCurrentPos());
        }
    }
}

void uGUIMenuCmdPawn::updateExit() {
    end();
}

void uGUIMenuCmdPawn::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuCmdPawn::updateExit);
}

void uGUIMenuCmdPawn::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr || pListItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase != nullptr) {
        pDispItem->mpInstBase->setPositionY(pListItem->mTopPos + cGUIUtility::getPosY(static_cast<cGUIInstNull*>(mpInstListMsgParent)));
    }
    u32 dispIndex = mScrollList.getDispIndex(pDispItem);
    s32 sPosCtgr = mpCtrlVLCtgr != nullptr ? mpCtrlVLCtgr->getCurrentPos() : 0;
    MtString str;
    str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgPawnOrderMessage(sPosCtgr, Index);
    setObjectMessage(mpObjMsgListMsg00[dispIndex], str, 0, false);
    str.format("Macro%02d", Index);
    setObjectMessage(mpObjMsgListMsg01[dispIndex], str, 0, false);
    setObjectMessage(mpObjMsgListMsg02[dispIndex], "", 0, false);
    mIconComm[dispIndex].setCurrentFrame(uGUIBase::cReferenceUIIconComm::FIXF_PAWNORDER);
    mIconSCM[dispIndex].setVisible(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.isSCCDataEnable(6, sPosCtgr, Index));
}

void uGUIMenuCmdPawn::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

const MtDTI& uGUIMenuCmdPawn::getDTI() const {
    return uGUIMenuCmdPawn::DTI;
}

