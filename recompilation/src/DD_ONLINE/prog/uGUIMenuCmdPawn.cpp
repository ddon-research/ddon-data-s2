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

const MtDTI& uGUIMenuCmdPawn::getDTI() const {
    return uGUIMenuCmdPawn::DTI;
}

void* uGUIMenuCmdPawn::operator new(size_t sz, u32 align) {
    return uGUIMenuCmdPawn::getAllocator()->memAlloc(sz, align, uGUIMenuCmdPawn::DTI.getID());
}

__attribute__((noinline)) uGUIMenuCmdPawn::~uGUIMenuCmdPawn() {
    DDON_STUB("uGUIMenuCmdPawn::~uGUIMenuCmdPawn")
    /* stub */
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

void uGUIMenuCmdPawn::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuCmdPawn::updateWait);
}

__attribute__((weak)) void uGUIMenuCmdPawn::updateWait() {
    DDON_STUB("uGUIMenuCmdPawn::updateWait")
    /* stub */
}

void uGUIMenuCmdPawn::updateExit() {
    end();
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

void uGUIMenuCmdPawn::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuCmdPawn::updateExit);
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

u32 uGUIMenuCmdPawn::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrMove(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrDecide(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMenuCmdPawn::evCtrlVLCtgrSubMenu(cControl::Message* msg) {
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

__attribute__((weak)) void uGUIMenuCmdPawn::updateDisp() {
    DDON_STUB("uGUIMenuCmdPawn::updateDisp")
    /* stub */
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

__attribute__((weak)) void uGUIMenuCmdPawn::updateScrollList() {
    DDON_STUB("uGUIMenuCmdPawn::updateScrollList")
    /* stub */
}

__attribute__((weak)) void uGUIMenuCmdPawn::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIMenuCmdPawn::updateScrollListDisp")
    /* stub */
}

void uGUIMenuCmdPawn::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

inline uGUIMenuCmdPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuCmdPawn::MyDTI uGUIMenuCmdPawn::DTI("uGUIMenuCmdPawn", &::uGUIBase::DTI, 0x1FF0ul, 0u, 0u);

MtObject* uGUIMenuCmdPawn::MyDTI::newInstance() const {
    return new (16u) uGUIMenuCmdPawn;
}

