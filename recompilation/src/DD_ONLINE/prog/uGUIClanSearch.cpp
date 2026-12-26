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
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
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

const MtDTI& uGUIClanSearch::getDTI() const {
    return uGUIClanSearch::DTI;
}

uGUIClanSearch::uGUIClanSearch() : mpINST_cursor(nullptr), mpOBJ_cursor_Null_pointer(nullptr), mDefultCursorY(0.0f), mCursorNextOffsetY(0.0f), mpOBJ_msg_txt_m_txt(nullptr) {
    setBasePointerPriority(9u, 1u);
}

uGUIClanSearch::~uGUIClanSearch() {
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

void uGUIClanSearch::initFlow() {
    setFlowAndInit(8u, false);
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

__attribute__((weak)) void uGUIClanSearch::updateControls() {
    DDON_STUB("uGUIClanSearch::updateControls")
    /* stub */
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
    // Approximate from the ELF
    const u32 event_id = getInputEvent();
    mPageListSearchClan.moveEvent(event_id);
    if ((mInputEventId & 0xFFFFFFFEu) != 52) {
        return;
    }
    (&mPageListSearchClan)->evMovePage();
}

u32 uGUIClanSearch::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIClanSearch::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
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

MtObject* uGUIClanSearch::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearch;
}

__attribute__((weak)) void uGUIClanSearch::DispClan::setup(s32 index, uGUIClanSearch* owner, cGUIInstNull* pINST_Null, cGUIInstance* pINST_duplicated) {
    DDON_STUB("uGUIClanSearch::DispClan::setup")
    /* stub */
}

const MtDTI& uGUIClanSearch::cGUIPageListSearchClan::getDTI() const {
    return uGUIClanSearch::cGUIPageListSearchClan::DTI;
}

s32 uGUIClanSearch::cGUIPageListSearchClan::getItemNum() const {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchListPacket()->m_ClanList.size());
}

s32 uGUIClanSearch::cGUIPageListSearchClan::getPageItemNum() const {
    return 4;
}

f32 uGUIClanSearch::cGUIPageListSearchClan::getCursorPosY(s32 dispItemIndex) const {
    uGUIClanSearch* const owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner != nullptr) {
        return owner->mDefultCursorY + (owner->mCursorNextOffsetY * static_cast<float>(dispItemIndex));
    } else {
        return 0.0f;
    }
}

void uGUIClanSearch::cGUIPageListSearchClan::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIClanSearch* owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner) {
        u32 t0 = static_cast<u32>(dispItemIndex) <= 3 ? static_cast<u32>(dispItemIndex) : 0u;
        instance = owner->mDispClans.elems[t0].mpINST_msg_clanlist;
        object = owner->mDispClans.elems[t0].mpOBJ_msg_clanlist_mouseover;
    }
}

__attribute__((weak)) void uGUIClanSearch::cGUIPageListSearchClan::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    DDON_STUB("uGUIClanSearch::cGUIPageListSearchClan::callbackShowItem")
    /* stub */
}

void uGUIClanSearch::cGUIPageListSearchClan::callbackHideItem(s32 dispItemIndex) {
    uGUIClanSearch* owner = static_cast<uGUIClanSearch*>(mOwner);
    if (owner) {
        DispClan& disp_clan = owner->mDispClans[dispItemIndex];
        disp_clan.mInst.setVisible(false);
    }
}

MtObject* uGUIClanSearch::cGUIPageListSearchClan::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearch::cGUIPageListSearchClan;
}

uGUIClanSearchFilter::~uGUIClanSearchFilter() {
}

const MtDTI& uGUIClanSearchBase::getDTI() const {
    return uGUIClanSearchBase::DTI;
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

void uGUIClanSearchBase::updateInit() {
    onUpdateInit();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanSearchBase::updateWait);
}

void uGUIClanSearchBase::updateWait() {
    onUpdateWait();
}

void uGUIClanSearchBase::onUpdateInit() {
}

void uGUIClanSearchBase::onUpdateWait() {
}

MtObject* uGUIClanSearchBase::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearchBase;
}

const MtDTI& uGUIClanSearchFilter::getDTI() const {
    return uGUIClanSearchFilter::DTI;
}

uGUIClanSearchFilter::uGUIClanSearchFilter() : mpINST_window_frame(nullptr), mpINST_Null_checklist00(nullptr), mClanParamDay(0u) {
    setBasePointerPriority(8u, 1u);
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

void uGUIClanSearchFilter::initFlow() {
    setFlowAndInit(3u, false);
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

__attribute__((weak)) void uGUIClanSearchFilter::setupRefrenceUIs() {
    DDON_STUB("uGUIClanSearchFilter::setupRefrenceUIs")
    /* stub */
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

u32 uGUIClanSearchFilter::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

__attribute__((weak)) void uGUIClanSearchFilter::evDecide() {
    DDON_STUB("uGUIClanSearchFilter::evDecide")
    /* stub */
}

void uGUIClanSearchFilter::evCheckListDecide() {
    // Approximate from the ELF
    sMenu* v0_10 = sMenu::getInstance();
    s32 t0 = mControlMgr.getCurrentPos(0u);
    if (t0 != 4) {
        if (t0 == 3) {
            if (mCheckList.getPage() == 1) {
                v0_10->mMenuClanList.mSearchSetting.mClanHour = 0;
                for (unsigned int i0_3 = 0;;) {
                    if (i0_3 >= mCheckList.mCheckBoxNum) {
                        break;
                    } else {
                        if (!mCheckList.isCheck(static_cast<s32>(i0_3))) {
                            i0_3 += 1u;
                        } else {
                            v0_10->mMenuClanList.mSearchSetting.mClanHour = static_cast<unsigned int>(static_cast<unsigned long>(v0_10->mMenuClanList.mSearchSetting.mClanHour) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i0_3 + 1u) & 31)));
                            break;
                        }
                    }
                }
                v0_10->mMenuClanList.mSearchSetting.mClanDay = mClanParamDay;
                mCheckList.setVisible(false);
                if (mpINST_window_frame != nullptr) {
                    mpINST_window_frame->setVisible(true);
                }
                mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
                return;
            } else {
                if (mCheckList.getPage() != 0) {
                    mCheckList.setVisible(false);
                    if (mpINST_window_frame != nullptr) {
                        mpINST_window_frame->setVisible(true);
                    }
                    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
                    return;
                } else {
                    mClanParamDay = 0;
                    unsigned int i2_3 = 0;
                    unsigned int v3_3;
                    for (;;) {
                        if (i2_3 >= mCheckList.mCheckBoxNum) {
                            mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, v0_10->mMenuClanList.mSearchSetting.mClanHour, 1u, true);
                            return;
                        } else {
                            if (!mCheckList.isCheck(static_cast<s32>(i2_3))) {
                                i2_3 += 1u;
                            } else {
                                v3_3 = i2_3 + 1u;
                                break;
                            }
                        }
                    }
                    mClanParamDay = static_cast<unsigned int>(static_cast<unsigned long>(mClanParamDay) | (1ul << static_cast<unsigned long>(v3_3 & 31u)));
                    mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, v0_10->mMenuClanList.mSearchSetting.mClanHour, 1u, true);
                    return;
                }
            }
        } else {
            if (t0 != 2) {
                mCheckList.setVisible(false);
                if (mpINST_window_frame != nullptr) {
                    mpINST_window_frame->setVisible(true);
                }
                mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
                return;
            } else {
                v0_10->mMenuClanList.mSearchSetting.mClanMotto = 0;
                if (mCheckList.mCheckBoxNum == 0) {
                    mCheckList.setVisible(false);
                    if (mpINST_window_frame != nullptr) {
                        mpINST_window_frame->setVisible(true);
                    }
                    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
                    return;
                } else {
                    for (unsigned int i4_3 = 0;;) {
                        if (mCheckList.isCheck(static_cast<s32>(i4_3))) {
                            v0_10->mMenuClanList.mSearchSetting.mClanMotto = static_cast<unsigned int>(static_cast<unsigned long>(v0_10->mMenuClanList.mSearchSetting.mClanMotto) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i4_3 + 1u) & 31)));
                        }
                        if ((i4_3 + 1u) < mCheckList.mCheckBoxNum) {
                            i4_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    mCheckList.setVisible(false);
                    if (mpINST_window_frame != nullptr) {
                        mpINST_window_frame->setVisible(true);
                    }
                    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
                    return;
                }
            }
        }
    } else {
        v0_10->mMenuClanList.mSearchSetting.mClanFeature = 0;
        if (mCheckList.mCheckBoxNum == 0) {
            mCheckList.setVisible(false);
            if (mpINST_window_frame != nullptr) {
                mpINST_window_frame->setVisible(true);
            }
            mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
            return;
        } else {
            for (unsigned int i7_3 = 0;;) {
                if (mCheckList.isCheck(static_cast<s32>(i7_3))) {
                    v0_10->mMenuClanList.mSearchSetting.mClanFeature = static_cast<unsigned int>(static_cast<unsigned long>(v0_10->mMenuClanList.mSearchSetting.mClanFeature) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i7_3 + 1u) & 31)));
                }
                if ((i7_3 + 1u) < mCheckList.mCheckBoxNum) {
                    i7_3 += 1u;
                } else {
                    break;
                }
            }
            mCheckList.setVisible(false);
            if (mpINST_window_frame != nullptr) {
                mpINST_window_frame->setVisible(true);
            }
            mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanMotto, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanDay, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanHour, sMenu::getInstance()->mMenuClanList.mSearchSetting.mClanFeature);
            return;
        }
    }
}

__attribute__((weak)) void uGUIClanSearchFilter::updateFocus() {
    DDON_STUB("uGUIClanSearchFilter::updateFocus")
    /* stub */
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

MtObject* uGUIClanSearchFilter::MyDTI::newInstance() const {
    return new (16u) uGUIClanSearchFilter;
}

inline uGUIClanSearchBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearchBase::MyDTI uGUIClanSearchBase::DTI("uGUIClanSearchBase", &::uGUIBase::DTI, 3472ul, 0u, 0u);

inline uGUIClanSearchFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearchFilter::MyDTI uGUIClanSearchFilter::DTI("uGUIClanSearchFilter", &::uGUIClanSearchBase::DTI, 6576ul, 0u, 0u);

inline uGUIClanSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearch::MyDTI uGUIClanSearch::DTI("uGUIClanSearch", &::uGUIClanSearchBase::DTI, 5792ul, 0u, 0u);

inline uGUIClanSearch::cGUIPageListSearchClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanSearch::cGUIPageListSearchClan::MyDTI uGUIClanSearch::cGUIPageListSearchClan::DTI("uGUIClanSearch::cGUIPageListSearchClan", &::cGUIPageList::DTI, 72ul, 0u, 0u);

