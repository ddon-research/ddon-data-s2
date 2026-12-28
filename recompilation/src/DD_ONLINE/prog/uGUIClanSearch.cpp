// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIClanSearch.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuBaseClan.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIClanSearchBase::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearchBase;
}

uGUIClanSearchBase::~uGUIClanSearchBase() {
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIClanSearchBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLAN_SEARCH_GUI"), 129u, 1475035308l))) == nullptr)) {
        return false;
    }
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_CLAN_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_SEARCH_GMD", 0u);
}

void uGUIClanSearchBase::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    initFlow();
    setupInstances();
    setupObjects();
    setupRefrenceUIs();
    setupControls();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanSearchBase::updateInit);
}

void uGUIClanSearchBase::updateInit() {
    onUpdateInit();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanSearchBase::updateWait);
}

void uGUIClanSearchBase::kill() {
    this->uGUIBase::kill();
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanSearchBase::move() {
    this->uGUIBase::move();
}

void uGUIClanSearchBase::initFlow() {
}

void uGUIClanSearchBase::setupInstances() {
}

void uGUIClanSearchBase::setupObjects() {
}

void uGUIClanSearchBase::setupRefrenceUIs() {
}

void uGUIClanSearchBase::setupControls() {
    mControlMgr.setup(static_cast<uGUIBase*>(this));
    mControlMgr.mIsChildPosTransfar = false;
}

void uGUIClanSearchBase::updateWait() {
    onUpdateWait();
}

void uGUIClanSearchBase::onUpdateInit() {
}

void uGUIClanSearchBase::onUpdateWait() {
}

MtObject* uGUIClanSearchFilter::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearchFilter;
}

uGUIClanSearchFilter::uGUIClanSearchFilter() : mpINST_window_frame(nullptr), mpINST_Null_checklist00(nullptr), mClanParamDay(0u) {
    setBasePointerPriority(8u, 1u);
}

uGUIClanSearchFilter::~uGUIClanSearchFilter() {
}

void uGUIClanSearchFilter::initFlow() {
    setFlowAndInit(3u, false);
}

s32 uGUIClanSearchFilter::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    switch (static_cast<unsigned int>(pos_v)) {
        case 0:
        {
            const s32 pos_top = mControlMgr.getCurrentPos(1u);
            return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId((pos_top == 0) ? 25 : 44);
        }
        case 1:
        {
            return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(24);
        }
        case 2:
        {
            return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(28);
        }
        case 3:
        {
            return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(29);
        }
        case 4:
        {
            return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(31);
        }
        case 5:
        {
            const s32 button_id = mControlMgr.getCurrentPos(2u);
            if (button_id == 1) {
                return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(43);
            } else {
                if (button_id == 0) {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(42);
                } else {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(44);
                }
            }
            break;
        }
        default:
        {
            return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getIndexFromMenuId(44);
        }
    }
}

void uGUIClanSearchFilter::setupInstances() {
    mpINST_window_frame = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mpINST_Null_checklist00 = static_cast<cGUIInstNull*>(getInstance(26u, false));
}

void uGUIClanSearchFilter::setupObjects() {
    setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 17u), 0u, false);
    setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u), 0u, false);
    setObjectMessageFromId(115u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u), 0u, false);
    setObjectMessageFromId(10u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 0u), 0u, false);
    setObjectMessageFromId(15u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u), 0u, false);
    setObjectMessageFromId(17u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    setObjectMessageFromId(18u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u), 0u, false);
}

void uGUIClanSearchFilter::setupRefrenceUIs() {
    MtStringEx<64> tmp;
    static const uGUIBase::cClanPolicyMessages::MsgObjParam motto_msg_obj_params[2] = {{15, 5}, {15, 17}};
    static const uGUIBase::cClanPolicyMessages::MsgObjParam day_msg_obj_params[1] = {{17, 5}};
    static const uGUIBase::cClanPolicyMessages::MsgObjParam hour_msg_obj_params[1] = {{17, 17}};
    static const uGUIBase::cClanPolicyMessages::MsgObjParam feature_msg_obj_params[4] = {{18, 5}, {18, 17}, {18, 29}, {18, 31}};
    mClanPolicyMessages.setup(this, motto_msg_obj_params, day_msg_obj_params, hour_msg_obj_params, feature_msg_obj_params);
    mCloseButton.setup(this, getInstance(8, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIClanSearchFilter::evCtrlCancel));
    const f32 textbox_w = static_cast<f32>(getVariableInitParamS32FromId(6));
    const f32 textbox_h = static_cast<f32>(getVariableInitParamS32FromId(13));
    mTextBox.setup(this, getInstance(12, false), MtFloat2(textbox_w, textbox_h), "", 12, true);
    cGUIInstNull* inst_null_pulldown00;
    getCastInstance(inst_null_pulldown00, 44);
    cGUIUtility::setVisible(inst_null_pulldown00, false);
    cGUIUtility::setExecute(inst_null_pulldown00, false);
    mCheckBox.setup(this, 114);
    const u32 inst_editbutton_ids[3] = {104, 106, 105};
    for (u32 i = 0; i < 3; ++i) {
        const u32 inst_editbutton_id = inst_editbutton_ids[i];
        mEditButtons[i].setup(this, inst_editbutton_id);
    }
    struct ButtonParam {
        u32 mInstId;
        u32 mMsgId;
    };
    const ButtonParam button_params[2] = {{37, 6}, {38, 7}};
    for (u32 i = 0; i < 2; ++i) {
        const ButtonParam& button_param = button_params[i];
        cGUIInstance* const instance = getInstance(button_param.mInstId, false);
        const MT_CTSTR text = getGMDMsg(button_param.mMsgId, 0);
        mButtons[i].setup(this, instance, text, -1.0f);
    }
    const u32 null_inst_ids[3] = {26, 32, 33};
    for (u32 i = 0; i < 3; ++i) {
        cGUIInstNull* null_inst;
        getCastInstance(null_inst, null_inst_ids[i]);
        if (null_inst != nullptr) {
            mCheckListPositions[i] = MtFloat2(null_inst->getPosition().x, null_inst->getPosition().y);
        }
    }
    mCheckList.setup(this, 40, 2, 26, 25, 42, 29, 30, 27, 28, 31, 118);
    mCheckList.setVisible(false);
}

u32 uGUIClanSearchFilter::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIClanSearchFilter::setupControls() {
    uGUIClanSearchBase::setupControls();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_POS_V, CONTROL_CATEGORY_DEFAULT, POS_V_NUM, POS_V_TOP);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanSearchFilter::evCtrlMove, nGUIExt::TRG_UP, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanSearchFilter::evCtrlMove, nGUIExt::TRG_DOWN, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanSearchFilter::evCtrlDecide, nGUIExt::TRG_DECIDE, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanSearchFilter::evCtrlCancel, nGUIExt::TRG_CANCEL, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanSearchFilter::evCtrlDecide, nGUIExt::MOUSE_LCLICK, this, 4);
    cControl* const control_pos_v = mControlMgr.getControl(CONTROL_POS_V);
    if (control_pos_v != nullptr) {
        mCheckBox.addMouseTouchListDefault(control_pos_v, POS_V_NICKNAME_CHECK, -1);
        for (u32 i = 0; i < EDITBUTTON_NUM; i++) {
            mEditButtons[i].addMouseTouchListDefault(control_pos_v, POS_V_MOTTO + i, -1);
        }
    }
    mControlMgr.addChildControl(CONTROL_POS_V, POS_V_TOP, 0, cGUIControlMgr::KIND_HLIST, CONTROL_POS_TOP, POS_TOP_NUM, POS_TOP_NAME);
    mControlMgr.setEvent(CONTROL_POS_TOP, &uGUIClanSearchFilter::evCtrlMove, nGUIExt::TRG_LEFT, this);
    mControlMgr.setEvent(CONTROL_POS_TOP, &uGUIClanSearchFilter::evCtrlMove, nGUIExt::TRG_RIGHT, this);
    mControlMgr.setEvent(CONTROL_POS_TOP, &uGUIClanSearchFilter::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    cControl* const control_pos_top = mControlMgr.getControl(CONTROL_POS_TOP);
    if (control_pos_top != nullptr) {
        mTextBox.addMouseTouchList(control_pos_top, POS_TOP_NAME, POS_V_TOP, false);
    }
    mControlMgr.addChildControl(CONTROL_POS_V, POS_V_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_BUTTON, BUTTON_NUM, BUTTON_DECIDE);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIClanSearchFilter::evCtrlMove, nGUIExt::TRG_LEFT, this);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIClanSearchFilter::evCtrlMove, nGUIExt::TRG_RIGHT, this);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIClanSearchFilter::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    cControl* const control_button = mControlMgr.getControl(CONTROL_BUTTON);
    if (control_button != nullptr) {
        for (u32 i = 0; i < BUTTON_NUM; i++) {
            mButtons[i].addMouseTouchList(control_button, i, POS_V_BUTTON, false);
        }
    }
}

u32 uGUIClanSearchFilter::evCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIClanSearchFilter::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((static_cast<unsigned int>(mControlMgr.getCurrentPos(0u)) <= 4) ? 67u : 4u);
    return 0;
}

void uGUIClanSearchFilter::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanSearchFilter::updateWait))) {
        return;
    }
    if (mCheckList.isVisible()) {
        mCheckList.execute();
    } else {
        if (mTextBox.isWakeupKeyboard()) {
            mTextBox.execute();
        } else {
            mControlMgr.offAllFocus();
            mControlMgr.setCategoryFocus(0u, true);
            mControlMgr.moveInput();
            mCloseButton.execute();
        }
    }
}

void uGUIClanSearchFilter::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 55) {
        if (getInputEvent() == 4) {
            evDecide();
        }
    } else {
        if (getInputEvent() != 56) {
            if (getInputEvent() == 57) {
                if (mControlMgr.getCurrentPos(0u) == 3) {
                    if (mCheckList.mPage == 1) {
                        mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, mClanParamDay, 0u, true);
                    } else {
                        mCheckList.setVisible(false);
                        if (mpINST_window_frame != nullptr) {
                            mpINST_window_frame->setVisible(true);
                        }
                    }
                } else {
                    mCheckList.setVisible(false);
                    if (mpINST_window_frame != nullptr) {
                        mpINST_window_frame->setVisible(true);
                    }
                }
            } else {
                if (getInputEvent() == 67) {
                    evDecide();
                }
            }
        } else {
            evCheckListDecide();
        }
    }
}

void uGUIClanSearchFilter::evDecide() {
    const s32 pos_v = mControlMgr.getCurrentPos(CONTROL_POS_V);
    bool is_no_textbox_open = !mTextBox.isWakeupKeyboard();
    if (!is_no_textbox_open) {
        mTextBox.closeKeyboard(true);
    } else {
        switch (pos_v) {
        case POS_V_TOP: {
            const s32 pos_top = mControlMgr.getCurrentPos(CONTROL_POS_TOP);
            if (pos_top == POS_TOP_NAME) {
                mTextBox.wakeupKeyboard(1);
            }
            return;
        }
        case POS_V_NICKNAME_CHECK:
            mCheckBox.reverseCheck();
            sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanNameType = mCheckBox.isCheck() ? cCharacterData::stSearchFilterSetting::CLAN_NAME_TYPE_SHORT : cCharacterData::stSearchFilterSetting::CLAN_NAME_TYPE_FULL;
            break;
        case POS_V_MOTTO:
        case POS_V_TIME:
        case POS_V_FEATURE: {
            const s32 checklist_index = pos_v - POS_V_MOTTO;
            u32 checklist_page_flag = 0;
            switch (pos_v) {
            case POS_V_MOTTO:
                checklist_page_flag = sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto;
                break;
            case POS_V_TIME:
                checklist_page_flag = sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay;
                break;
            case POS_V_FEATURE:
                checklist_page_flag = sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature;
                break;
            }
            const uGUIBase::cReferenceUICheckListForClan::FORM form = static_cast<uGUIBase::cReferenceUICheckListForClan::FORM>(pos_v - 1);
            mCheckList.setForm(form, checklist_page_flag, 0, true);
            mCheckList.setVisible(true);
            const MtFloat2& pos = mCheckListPositions[checklist_index];
            cGUIUtility::setPosX(mpINST_Null_checklist00, pos.x);
            cGUIUtility::setPosY(mpINST_Null_checklist00, pos.y);
            cGUIUtility::setVisible(mpINST_window_frame, false);
            break;
        }
        }
    }
    if (pos_v == POS_V_BUTTON) {
        const s32 button_id = mControlMgr.getCurrentPos(CONTROL_BUTTON);
        if (button_id == BUTTON_DECIDE) {
            onDecide();
        }
    }
}

void uGUIClanSearchFilter::evCheckListDecide() {
    bool is_close = true;
    cCharacterData::stSearchFilterSetting& search_setting = sMenu::getInstance()->mMenuClanList.mSearchSetting;
    const s32 pos_v = mControlMgr.getCurrentPos(CONTROL_POS_V);
    switch (pos_v) {
    case POS_V_MOTTO:
        search_setting.mClanMotto = 0;
        for (u32 i = 0; i < mCheckList.mCheckBoxNum; i++) {
            if (mCheckList.isCheck(i)) {
                nNet::setClanMotto(search_setting.mClanMotto, i + 1);
            }
        }
        break;
    case POS_V_TIME: {
        const u32 page = mCheckList.getPage();
        switch (page) {
        case CHECKLIST_PAGE_DAY:
            mClanParamDay = 0;
            for (u32 i = 0; i < mCheckList.mCheckBoxNum; i++) {
                if (mCheckList.isCheck(i)) {
                    nNet::setClanDay(mClanParamDay, i + 1);
                    break;
                }
            }
            mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, search_setting.mClanHour, CHECKLIST_PAGE_HOUR, true);
            is_close = false;
            break;
        case CHECKLIST_PAGE_HOUR:
            search_setting.mClanHour = 0;
            for (u32 i = 0; i < mCheckList.mCheckBoxNum; i++) {
                if (mCheckList.isCheck(i)) {
                    nNet::setClanHour(search_setting.mClanHour, i + 1);
                    break;
                }
            }
            search_setting.mClanDay = mClanParamDay;
            break;
        }
        break;
    }
    case POS_V_FEATURE:
        search_setting.mClanFeature = 0;
        for (u32 i = 0; i < mCheckList.mCheckBoxNum; i++) {
            if (mCheckList.isCheck(i)) {
                nNet::setClanFeature(search_setting.mClanFeature, i + 1);
            }
        }
        break;
    }
    if (is_close) {
        mCheckList.setVisible(false);
        cGUIUtility::setVisible(mpINST_window_frame, true);
        updateKeyword();
    }
}

void uGUIClanSearchFilter::updateFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    const POS_V pos_v = static_cast<POS_V>(mControlMgr.getCurrentPos(CONTROL_POS_V));
    switch (pos_v) {
    case POS_V_TOP: {
        const s32 pos_top = mControlMgr.getCurrentPos(CONTROL_POS_TOP);
        if (pos_top == POS_TOP_NAME) {
            mTextBox.setFocus(true);
        }
        break;
    }
    case POS_V_NICKNAME_CHECK:
        mCheckBox.setFocus(true);
        break;
    case POS_V_MOTTO:
    case POS_V_TIME:
    case POS_V_FEATURE: {
        const s32 editbutton_id = getEditButtonId(pos_v);
        mEditButtons[editbutton_id].setFocus(true);
        break;
    }
    case POS_V_BUTTON: {
        const s32 button_id = mControlMgr.getCurrentPos(CONTROL_BUTTON);
        mButtons[button_id].setFocus(true);
        break;
    }
    }
}

void uGUIClanSearchFilter::onUpdateInit() {
    sMenu* t0 = sMenu::getInstance();
    mTextBox.setMessage(&t0->mMenuClanList.mSearchSetting.mClanName[0]);
    if (!mCheckBox.mIsForbid) {
        mCheckBox.mCheck = t0->mMenuClanList.mSearchSetting.mClanNameType == 2;
        mCheckBox._update();
    }
    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
}

void uGUIClanSearchFilter::onUpdateWait() {
    updateFocus();
    u32 i = 0;
    if (mRefrenceUIArray.mLength != 0) {
        do {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
            i += 1u;
        } while (i < mRefrenceUIArray.mLength);
    }
}

void uGUIClanSearchFilter::onDecide() {
    snprintf(&(sMenu::mpInstance)->mMenuClanList.mSearchSetting.mClanName[0], 13ul, "%s", mTextBox.mMsg.ptr());
}

MtObject* uGUIClanSearch::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearch;
}

uGUIClanSearch::uGUIClanSearch() : mpINST_cursor(nullptr), mpOBJ_cursor_Null_pointer(nullptr), mDefultCursorY(0.0f), mCursorNextOffsetY(0.0f), mpOBJ_msg_txt_m_txt(nullptr) {
    setBasePointerPriority(9u, 1u);
}

uGUIClanSearch::~uGUIClanSearch() {
}

void uGUIClanSearch::initFlow() {
    setFlowAndInit(8u, false);
}

s32 uGUIClanSearch::getSMenuCursorX() {
    return mControlMgr.getCurrentPos(3u);
}

s32 uGUIClanSearch::getSMenuCursorY() {
    s32 y = sMenu::getInstance()->mMenuClanList.getIndexFromMenuId(4);
    const s32 pos_layout = mControlMgr.getCurrentPos(1u);
    if (pos_layout != 0) {
        return y;
    } else {
        return mControlMgr.getCurrentPos(2u);
    }
}

void uGUIClanSearch::setupInstances() {
    f32 j0;
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(false);
    }
    cGUIInstance* t0 = getInstance(108u, false);
    if ((mpINST_cursor = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
        j0 = static_cast<cGUIInstNull*>(t0)->mPosition.y;
    } else {
        j0 = 0.0f;
    }
    mDefultCursorY = j0;
    mCursorNextOffsetY = static_cast<float>(getVariableInitParamS32FromId(17u));
}

void uGUIClanSearch::setupObjects() {
    setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 17u), 0u, false);
    setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u), 0u, false);
    mpOBJ_cursor_Null_pointer = static_cast<cGUIObjNull*>(getObjectFromId(108u, 5u));
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u);
    cGUIObject* t1 = getObjectFromId(146u, 2u);
    mpOBJ_msg_txt_m_txt = static_cast<cGUIObjMessage*>(t1);
    setObjectMessage(t1, t0, 0u, false);
}

void uGUIClanSearch::setupRefrenceUIs() {
    mCloseButton.setup(static_cast<uGUIBase*>(this), getInstance(8u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIClanSearch::evCtrlCancel));
    cGUIInstance* t0 = getInstance(103u, false);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 8u);
    mButton.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), t0, t1, -1.0f);
    mNumPager.setup(static_cast<uGUIBase*>(this), getInstance(120u, false), 0, 1, static_cast<u8>(0));
    mNumPager.addMouseWheelTouchListInstScissorMask(147u);
    cGUIInstance* t2 = getInstance(109u, false);
    if (t2 == nullptr) {
        return;
    }
    mDispClans.elems[0].setup(0, this, static_cast<cGUIInstNull*>(t2), ManageDuplicate(t2, t2->getParent()));
    mDispClans.elems[1].setup(1, this, static_cast<cGUIInstNull*>(t2), ManageDuplicate(t2, t2->getParent()));
    mDispClans.elems[2].setup(2, this, static_cast<cGUIInstNull*>(t2), ManageDuplicate(t2, t2->getParent()));
    mDispClans.elems[3].setup(3, this, static_cast<cGUIInstNull*>(t2), ManageDuplicate(t2, t2->getParent()));
    t2->setVisible(false);
    t2->setExecute(false);
}

u32 uGUIClanSearch::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

__attribute__((weak)) void uGUIClanSearch::DispClan::setup(s32 index, uGUIClanSearch* owner, cGUIInstNull* pINST_Null, cGUIInstance* pINST_duplicated) {
    DDON_STUB("uGUIClanSearch::DispClan::setup")
    /* stub */
}

void uGUIClanSearch::setupControls() {
    uGUIClanSearchBase::setupControls();
    mControlMgr.addControl(cGUIControlMgr::KIND_HLIST, 0, 0, 1, 0);
    mControlMgr.setEvent(0, &uGUIClanSearch::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent(0, &uGUIClanSearch::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    mPageListSearchClan.setup(this, &mControlMgr, nullptr, &mNumPager);
    mPageListSearchClan.setupControlList(2, 0, 1, 0, 2, 1);
    mPageListSearchClan.setupControlPage(3, 0, 1);
    mPageListSearchClan.setFlag(cGUIPageList::FLAG_SMENU, true);
    mControlMgr.setEvent(1, &uGUIClanSearch::evCtrlDecide, nGUIExt::MOUSE_DECIDE, this, 4);
    cControl* const control_search_clan = mControlMgr.getControl(1);
    if (control_search_clan != nullptr) {
        mButton.addMouseTouchList(control_search_clan, 1, -1, true);
    }
}

u32 uGUIClanSearch::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

void uGUIClanSearch::updateControls() {
    const u32 search_control_ids[3] = { CONTROL_SEARCH_CLAN, CONTROL_SEARCH_CLAN_LIST, CONTROL_SEARCH_CLAN_PAGE };
    const s32 item_num = mPageListSearchClan.getItemNum();
    if (item_num > 0) {
        const s32 new_page_num = mPageListSearchClan.getPageNum();
        const s32 current_page_num = mControlMgr.getItemNum(CONTROL_SEARCH_CLAN_PAGE);
        if (current_page_num != new_page_num) {
            const s32 page_pos = mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN_PAGE);
            mControlMgr.resetItemNum(CONTROL_SEARCH_CLAN_PAGE, new_page_num, 0);
            if (new_page_num > 0) {
                const s32 clamp_page_pos = page_pos;
                mControlMgr.setCurrentPos(CONTROL_SEARCH_CLAN_PAGE, clamp_page_pos);
            }
            if (page_pos != mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN_PAGE)) {
                mPageListSearchClan.evMovePage();
            }
        }
        const s32 disp_item_num = mPageListSearchClan.getDispItemNum();
        const s32 current_item_num = mControlMgr.getItemNum(CONTROL_SEARCH_CLAN_LIST);
        if (disp_item_num != current_item_num) {
            const s32 cursor_pos = mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN_LIST);
            mControlMgr.resetItemNum(CONTROL_SEARCH_CLAN_LIST, disp_item_num, 0);
            if (disp_item_num > 0) {
                const s32 clamp_pos = cursor_pos;
                mControlMgr.setCurrentPos(CONTROL_SEARCH_CLAN_LIST, clamp_pos);
            }
            if (mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN) == 0 && cursor_pos != mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN_LIST)) {
                mPageListSearchClan.evMoveCursor();
            }
        }
        for (u32 i = 0; i < 3; ++i) {
            const u32 search_control_id = search_control_ids[i];
            if (mControlMgr.getControl(search_control_id)) {
                mControlMgr.getControl(search_control_id)->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
    } else {
        mControlMgr.setCurrentPos(CONTROL_SEARCH_CLAN, 1);
        for (u32 i = 0; i < 3; ++i) {
            const u32 search_control_id = search_control_ids[i];
            if (mControlMgr.getControl(search_control_id)) {
                mControlMgr.getControl(search_control_id)->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
    }
    mPageListSearchClan.updateMouseTouchList();
}

s32 uGUIClanSearch::cGUIPageListSearchClan::getItemNum() const {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchListPacket()->m_ClanList.size());
}

void uGUIClanSearch::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanSearch::updateWait))) {
        return;
    }
    if ((sMenu::getInstance()->mMenuClanList.mMenuRno[0] | 2) != 6) {
        return;
    }
    updateControls();
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(0u, true);
    mControlMgr.moveInput();
    mNumPager.execute();
    mCloseButton.execute();
}

void uGUIClanSearch::moveEvent() {
    const u32 event_id = getInputEvent();
    mPageListSearchClan.moveEvent(event_id);
    switch (event_id) {
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
        mPageListSearchClan.evMovePage();
        break;
    }
}

void uGUIClanSearch::updateFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    cGUIUtility::setVisible(mpINST_cursor, false);
    const s32 pos_layout = mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN);
    switch (pos_layout) {
        case CONTROL_LAYOUT_LIST: {
            const s32 item_num = mPageListSearchClan.getItemNum();
            if (item_num > 0) {
                const s32 cursor_pos = mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN_LIST);
                const f32 cursor_y = mPageListSearchClan.getCursorPosY(cursor_pos);
                cGUIUtility::setPosY(mpINST_cursor, cursor_y);
                cGUIUtility::setVisible(mpINST_cursor, true);
            }
            break;
        }
        case CONTROL_LAYOUT_BUTTON:
            mButton.setFocus(true);
            break;
    }
}

f32 uGUIClanSearch::cGUIPageListSearchClan::getCursorPosY(s32 dispItemIndex) const {
    uGUIClanSearch* const owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner != nullptr) {
        return owner->mDefultCursorY + (owner->mCursorNextOffsetY * static_cast<float>(dispItemIndex));
    } else {
        return 0.0f;
    }
}

void uGUIClanSearch::onUpdateInit() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5092) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5092)) | 2;
}

void uGUIClanSearch::onUpdateWait() {
    const bool is_visible = IsVisible();
    if (is_visible) {
        updateFocus();
        mPageListSearchClan.update();
        for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
            mRefrenceUIArray[i]->update();
        }
        const s32 pos_layout = mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN);
        if (pos_layout == CONTROL_LAYOUT_LIST) {
            MtVector2 pointer_pos = getObjectScreenPos(mpOBJ_cursor_Null_pointer, getPos());
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(this, pointer_pos, getBasePointerPriority(), getPrioGrp(), nullptr);
        }
        const bool is_visible_list = mPageListSearchClan.getItemNum() > 0;
        cGUIUtility::setVisible(mpOBJ_msg_txt_m_txt, !is_visible_list);
        mNumPager.setVisible(is_visible_list);
    }
    const f32 delta_time = getDeltaTime();
    for (u32 i = 0; i < 4; i++) {
        mDispClans[i].mClanEmblem.updateArcLoader(delta_time);
    }
    cGUIUtility::setVisible(mpInstNullDesign, is_visible);
}

void uGUIClanSearch::onDecide() {
}

MtObject* uGUIClanSearch::cGUIPageListSearchClan::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearch::cGUIPageListSearchClan;
}

s32 uGUIClanSearch::cGUIPageListSearchClan::getPageItemNum() const {
    return 4;
}

void uGUIClanSearch::cGUIPageListSearchClan::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIClanSearch* owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner) {
        u32 t0 = static_cast<u32>(dispItemIndex) <= 3 ? static_cast<u32>(dispItemIndex) : 0u;
        instance = owner->mDispClans.elems[t0].mpINST_msg_clanlist;
        object = owner->mDispClans.elems[t0].mpOBJ_msg_clanlist_mouseover;
    }
}

void uGUIClanSearch::cGUIPageListSearchClan::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIClanSearch* const owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner != nullptr) {
        DispClan& disp_clan = owner->mDispClans[dispItemIndex];
        disp_clan.mInst.setVisible(true);
        const s32 cursor_pos = owner->mControlMgr.getCurrentPos(CONTROL_SEARCH_CLAN_LIST);
        const u32 seq_id = cursor_pos == dispItemIndex ? 4 : 1;
        cGUIUtility::setSequenceId(disp_clan.mpINST_msg_clanlist, seq_id, true);
        if (itemIndex >= 0 && itemIndex < static_cast<s32>(sMenu::getInstance()->getMenuClanList()->getSortListCount())) {
            const ClanSearchResultVec& clan_search_results = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchResultListRef();
            const u32 clan_index = sMenu::getInstance()->getMenuClanList()->getSortIndex(itemIndex);
            if (clan_index < clan_search_results.length()) {
                MtStringEx<256> tmp;
                CClanSearchResult* const clan_search_result = clan_search_results[clan_index];
                if (clan_search_result != nullptr) {
                    const nNet::stClanEmblem clan_emblem = {clan_search_result->m_ucEmblemMarkType, clan_search_result->m_ucEmblemBaseType, clan_search_result->m_ucEmblemBaseMainColor, clan_search_result->m_ucEmblemBaseSubColor};
                    disp_clan.mClanEmblem.applyParam(clan_emblem);
                    tmp.format("%u", clan_search_result->m_usLv);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_clanlvnum, tmp.ptr(), 0, false);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_clanname, clan_search_result->m_wstrName.ptr(), 0, false);
                    MtStringEx<64> master_name;
                    cGUIUtility::makeCharName(master_name, clan_search_result->m_MasterCharacterName);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_master, master_name.ptr(), 0, false);
                    owner->setMsgAnalyzerWork(0, clan_search_result->m_usMemberNum);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_text00, owner->getGMDMsg(16, 0), 0, false);
                    MtString day_str;
                    cGUIUtility::makeDateString(clan_search_result->m_llCreated, day_str);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_text01, day_str, 0, false);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_keyword00, cGUIUtility::getClanMottoStr(mOwner, cGUIUtility::getOnBitIndex(clan_search_result->m_unMotto, 0)), 0, false);
                    owner->setObjectMessage(disp_clan.mpOBJ_msg_clanlist_m_keyword01, cGUIUtility::getClanMottoStr(mOwner, cGUIUtility::getOnBitIndex(clan_search_result->m_unMotto, 1)), 0, false);
                }
            }
        }
    }
}

void uGUIClanSearch::cGUIPageListSearchClan::callbackHideItem(s32 dispItemIndex) {
    uGUIClanSearch* owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner) {
        DispClan& disp_clan = owner->mDispClans[dispItemIndex];
        disp_clan.mInst.setVisible(false);
    }
}

const MtDTI& uGUIClanSearch::cGUIPageListSearchClan::getDTI() const {
    return uGUIClanSearch::cGUIPageListSearchClan::DTI;
}

const MtDTI& uGUIClanSearchBase::getDTI() const {
    return uGUIClanSearchBase::DTI;
}

const MtDTI& uGUIClanSearchFilter::getDTI() const {
    return uGUIClanSearchFilter::DTI;
}

const MtDTI& uGUIClanSearch::getDTI() const {
    return uGUIClanSearch::DTI;
}

inline uGUIClanSearchBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearchBase::MyDTI uGUIClanSearchBase::DTI("uGUIClanSearchBase", &::uGUIBase::DTI, 3472ul, 0u, 0u);

inline uGUIClanSearchFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearchFilter::MyDTI uGUIClanSearchFilter::DTI("uGUIClanSearchFilter", &::uGUIClanSearchBase::DTI, 6576ul, 0u, 0u);

inline uGUIClanSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearch::MyDTI uGUIClanSearch::DTI("uGUIClanSearch", &::uGUIClanSearchBase::DTI, 5792ul, 0u, 0u);

inline uGUIClanSearch::cGUIPageListSearchClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearch::cGUIPageListSearchClan::MyDTI uGUIClanSearch::cGUIPageListSearchClan::DTI("uGUIClanSearch::cGUIPageListSearchClan", &::cGUIPageList::DTI, 72ul, 0u, 0u);

