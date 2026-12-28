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

inline uGUIPopPlayerSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPlayerSearch::MyDTI uGUIPopPlayerSearch::DTI("uGUIPopPlayerSearch", &::uGUIBase::DTI, 5280ul, 0u, 0u);

MtObject* uGUIPopPlayerSearch::MyDTI::newInstance() const {
    return new (16u) uGUIPopPlayerSearch;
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

void uGUIPopPlayerSearch::setupRefrenceUIs() {
    struct TextBoxParam {
        u32 mInstId;
        u32 mVarId;
        u32 mLenMax;
    };
    const TextBoxParam textbox_params[TEXTBOX_NUM] = {
        { 197u, 12u, 12u },
        { 198u, 13u, 8u },
    };
    const s32 textbox_height = getVariableInitParamS32FromId(14u);
    for (u32 i = 0; i < TEXTBOX_NUM; ++i) {
        const TextBoxParam& textbox_param = textbox_params[i];
        cGUIInstance* inst_textbox = nullptr;
        getCastInstance(inst_textbox, textbox_param.mInstId);
        if (inst_textbox != nullptr) {
            uGUIBase::cReferenceUITextBox& textbox = mTextBoxs[i];
            const s32 textbox_width = getVariableInitParamS32FromId(textbox_param.mVarId);
            MtFloat2 textbox_size(static_cast<f32>(textbox_width), static_cast<f32>(textbox_height));
            textbox.setup(this, inst_textbox, textbox_size, "", textbox_param.mLenMax, true);
        }
    }
    struct ButtonParam {
        u32 mInstId;
        u32 mMsgId;
    };
    const ButtonParam button_params[BUTTON_NUM] = {
        { 152u, 7u },
        { 196u, 4u },
    };
    for (u32 i = 0; i < BUTTON_NUM; ++i) {
        const ButtonParam& button_param = button_params[i];
        cGUIInstance* inst_button = nullptr;
        getCastInstance(inst_button, button_param.mInstId);
        if (inst_button != nullptr) {
            uGUIBase::cReferenceUIButton& button = mButtons[i];
            const MT_CTSTR button_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), button_param.mMsgId);
            button.setup(this, inst_button, button_text, -1.0f);
        }
    }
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

void uGUIPopPlayerSearch::updateInit() {
    mSettingDummy.initSearchFilter(1);
    cCharacterData::stSearchFilterSetting& setting = refSetting();
    mTextBoxs[TEXTBOX_ID_FIRST_NAME].setMessage(setting.mCharacterName.getFirstName());
    mTextBoxs[TEXTBOX_ID_LAST_NAME].setMessage(setting.mCharacterName.getLastName());
    cGUIUtility::setVisible(mpInstNullDesign, true);
    updateMain();
    setNextFunc(&uGUIPopPlayerSearch::updateMain);
}

void uGUIPopPlayerSearch::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopPlayerSearch::updateMain() {
    updateFocus();
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    for (u32 i = 0; i < TEXTBOX_NUM; i++) {
        uGUIBase::cReferenceUITextBox& textbox = mTextBoxs[i];
        if (textbox.isWakeupKeyboard() && !textbox.isFocus()) {
            textbox.closeKeyboard(true);
        }
        if (textbox.isEndKeyboard()) {
            cCharacterData::stSearchFilterSetting& setting = refSetting();
            const MT_CTSTR input_text = textbox.getMessage();
            if (i == TEXTBOX_ID_FIRST_NAME) {
                setting.mCharacterName.setFirstName(input_text);
            } else {
                setting.mCharacterName.setLastName(input_text);
            }
        }
    }
    const s32 menu_ids[2] = { cMenuSearchFilter::SEARCH_FILTER_OK, cMenuSearchFilter::SEARCH_FILTER_CANCEL };
    for (u32 i = 0; i < BUTTON_NUM; i++) {
        const s32 menu_id = menu_ids[i];
        const bool is_enable = sMenu::getInstance()->mSearchFilter.isEnableMenu(menu_id);
        mButtons[i].setEnable(is_enable);
    }
}

void uGUIPopPlayerSearch::updateFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    const ROW_ID row_id = static_cast<ROW_ID>(mControlMgr.getCurrentPos(CONTROL_ID_ROW));
    switch (row_id) {
    case ROW_ID_TEXTBOX: {
        const TEXTBOX_ID textbox_id = static_cast<TEXTBOX_ID>(mControlMgr.getCurrentPos(CONTROL_ID_TEXTBOX));
        mTextBoxs[textbox_id].setFocus(true);
        break;
    }
    case ROW_ID_BUTTON: {
        const s32 button_id = mControlMgr.getCurrentPos(CONTROL_ID_BUTTON);
        mButtons[button_id].setFocus(true);
        break;
    }
    default:
        break;
    }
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

void uGUIPopPlayerSearch::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    cMenuSearchFilter *const s_menu_search_filter = &sMenu::getInstance()->mSearchFilter;
    if (!s_menu_search_filter->isMove()) {
        return;
    }
    if (!s_menu_search_filter->isBusy()) {
        return;
    }
    bool is_textbox_busy = false;
    for (u32 i = 0; i < TEXTBOX_NUM; i++) {
        uGUIBase::cReferenceUITextBox &textbox = mTextBoxs[i];
        if (textbox.isWakeupKeyboard()) {
            textbox.execute();
            is_textbox_busy = true;
            break;
        }
    }
    if (!is_textbox_busy) {
        mControlMgr.moveInput();
    }
}

void uGUIPopPlayerSearch::moveEvent() {
    if (mInputEventId == INPUTEVENT_DECIDE) {
        evDecide();
    }
}

const MtDTI& uGUIPopPlayerSearch::getDTI() const {
    return uGUIPopPlayerSearch::DTI;
}

