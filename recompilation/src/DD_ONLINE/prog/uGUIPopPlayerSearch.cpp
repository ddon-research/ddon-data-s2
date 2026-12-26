// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uGUIPopPlayerSearch.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopPlayerSearch::getDTI() const {
    return uGUIPopPlayerSearch::DTI;
}

uGUIPopPlayerSearch::~uGUIPopPlayerSearch() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIPopPlayerSearch::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_SEARCH_GUI"), 129u, 1452069201l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_POP_PLAYER_SEARCH_GMD", 0u);
}

void uGUIPopPlayerSearch::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(9u, false);
    setObjectMessageFromId(6u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 0u), 0u, false);
    setupRefrenceUIs();
    setupControls();
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(false);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopPlayerSearch::updateInit);
}

void uGUIPopPlayerSearch::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUIPopPlayerSearch::updateInit() {
    DDON_STUB("uGUIPopPlayerSearch::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIPopPlayerSearch::updateMain() {
    DDON_STUB("uGUIPopPlayerSearch::updateMain")
    /* stub */
}

__attribute__((weak)) void uGUIPopPlayerSearch::setupRefrenceUIs() {
    DDON_STUB("uGUIPopPlayerSearch::setupRefrenceUIs")
    /* stub */
}

void uGUIPopPlayerSearch::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_ID_ROW, CONTROL_CATEGORY_DEFAULT, ROW_NUM, ROW_ID_TEXTBOX);
    mControlMgr.setEvent(CONTROL_ID_ROW, &uGUIPopPlayerSearch::evCtrlMove, nGUIExt::TRG_UP, nullptr);
    mControlMgr.setEvent(CONTROL_ID_ROW, &uGUIPopPlayerSearch::evCtrlMove, nGUIExt::TRG_DOWN, nullptr);
    mControlMgr.setEvent(CONTROL_ID_ROW, &uGUIPopPlayerSearch::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent(CONTROL_ID_ROW, &uGUIPopPlayerSearch::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    mControlMgr.setEvent(CONTROL_ID_ROW, &uGUIPopPlayerSearch::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    mControlMgr.addChildControl(CONTROL_ID_ROW, ROW_ID_TEXTBOX, 0, cGUIControlMgr::KIND_HLIST, CONTROL_ID_TEXTBOX, TEXTBOX_NUM, TEXTBOX_ID_FIRST_NAME);
    mControlMgr.setEvent(CONTROL_ID_TEXTBOX, &uGUIPopPlayerSearch::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_ID_TEXTBOX, &uGUIPopPlayerSearch::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_ID_TEXTBOX, &uGUIPopPlayerSearch::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    {
        cControl* const control = mControlMgr.getControl(CONTROL_ID_TEXTBOX);
        if (control != nullptr) {
            for (u32 textbox_id = 0; textbox_id < TEXTBOX_NUM; textbox_id++) {
                uGUIBase::cReferenceUITextBox& textbox = mTextBoxs[textbox_id];
                textbox.addMouseTouchList(control, textbox_id, ROW_ID_TEXTBOX, false);
            }
        }
    }
    mControlMgr.addChildControl(CONTROL_ID_ROW, ROW_ID_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_ID_BUTTON, BUTTON_NUM, BUTTON_ID_SEARCH);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIPopPlayerSearch::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIPopPlayerSearch::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_ID_BUTTON, &uGUIPopPlayerSearch::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    {
        cControl* const control = mControlMgr.getControl(CONTROL_ID_BUTTON);
        if (control != nullptr) {
            for (u32 button_id = 0; button_id < BUTTON_NUM; button_id++) {
                uGUIBase::cReferenceUIButton& button = mButtons[button_id];
                button.addMouseTouchList(control, button_id, ROW_ID_BUTTON, false);
            }
        }
    }
    mControlMgr.setCategoryFocus(CONTROL_CATEGORY_DEFAULT, true);
}

u32 uGUIPopPlayerSearch::evCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIPopPlayerSearch::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((mControlMgr.getCurrentPos(0u) == 1) ? 4u : 67u);
    return 0;
}

u32 uGUIPopPlayerSearch::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

s32 uGUIPopPlayerSearch::getSMenuCursorY() {
    sMenu* t0 = sMenu::getInstance();
    if (t0->mSearchFilter.isMove()) {
        const ROW_ID row_id = static_cast<const ROW_ID>(mControlMgr.getCurrentPos(0u));
        if (row_id == ROW_ID_BUTTON) {
            const BUTTON_ID button_id = static_cast<const BUTTON_ID>(mControlMgr.getCurrentPos(2u));
            return t0->mSearchFilter.getConvertCursorIdx(static_cast<s32>(static_cast<unsigned long>(button_id != BUTTON_ID_SEARCH) | 42));
        } else {
            return t0->mSearchFilter.getConvertCursorIdx(43);
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) void uGUIPopPlayerSearch::moveInput() {
    DDON_STUB("uGUIPopPlayerSearch::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIPopPlayerSearch::moveEvent() {
    DDON_STUB("uGUIPopPlayerSearch::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIPopPlayerSearch::updateFocus() {
    DDON_STUB("uGUIPopPlayerSearch::updateFocus")
    /* stub */
}

inline uGUIPopPlayerSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPlayerSearch::MyDTI uGUIPopPlayerSearch::DTI("uGUIPopPlayerSearch", &::uGUIBase::DTI, 5280ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopPlayerSearch::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopPlayerSearch::MyDTI::newInstance")
    return nullptr;
}

