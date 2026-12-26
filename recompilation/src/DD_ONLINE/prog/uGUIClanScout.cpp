// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIClanScout.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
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
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIClanScout::getDTI() const {
    return uGUIClanScout::DTI;
}

uGUIClanScout::uGUIClanScout() : mCursorNextOffsetY(0.0f), mCommentBuffer(), mpOBJ_msg_no_list_m_txt(nullptr) {
    setBasePointerPriority(9, 1);
}

uGUIClanScout::~uGUIClanScout() {
}

s32 uGUIClanScout::getSMenuCursorX() {
    return mControlMgr.getCurrentPos(2u);
}

s32 uGUIClanScout::getSMenuCursorY() {
    return mControlMgr.getCurrentPos(1u);
}

void uGUIClanScout::initFlow() {
    setFlowAndInit(8u, false);
}

void uGUIClanScout::setupInstances() {
    if (mpInstNullDesign == nullptr) {
        return;
    }
    mpInstNullDesign->setVisible(false);
}

void uGUIClanScout::setupObjects() {
    setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u), 0u, false);
    setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, false);
    setObjectMessageFromId(108u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u), 0u, false);
    setObjectMessageFromId(108u, 12u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 8u), 0u, false);
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 28u);
    cGUIObject* t1 = getObjectFromId(155u, 2u);
    mpOBJ_msg_no_list_m_txt = static_cast<cGUIObjMessage*>(t1);
    setObjectMessage(t1, t0, 0u, false);
}

__attribute__((weak)) void uGUIClanScout::setupRefrenceUIs() {
    DDON_STUB("uGUIClanScout::setupRefrenceUIs")
    /* stub */
}

void uGUIClanScout::setupControls() {
    uGUIClanScoutBase::setupControls();
    mControlMgr.addControl(cGUIControlMgr::KIND_HLIST, 0, 0, 1, 0);
    mControlMgr.setEvent(0, &uGUIClanScout::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent(0, &uGUIClanScout::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    mPageListScoutEntry.setup(this, &mControlMgr, &mCursor, &mNumPager);
    mPageListScoutEntry.setupControlList(1, 1, 1);
    mPageListScoutEntry.setupControlPage(2, 1, 1);
    mPageListScoutEntry.setFlag(cGUIPageList::FLAG_SMENU, true);
}

void uGUIClanScout::updateControls() {
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(0u, true);
    sNetwork* t2 = sNetwork::getInstance();
    cNetGameServer* t3 = static_cast<sNetworkExt*>(t2)->getGameServer();
    nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES* t4 = t3->getClanScoutEntryListPacket();
    u32 t6 = t4->m_SearchResult.mLength;
    if (static_cast<int>(t6) > 0) {
        const s32 new_page_num = mPageListScoutEntry.getPageNum();
        u32 t8 = mControlMgr.mControl[2].mItemNum;
        if (t8 != static_cast<unsigned int>(new_page_num)) {
            const s32 page_pos = mControlMgr.getCurrentPos(2u);
            mControlMgr.resetItemNum(2u, static_cast<u32>(new_page_num), 0u);
            if (new_page_num > 0) {
                mControlMgr.setCurrentPos(2u, page_pos);
                const s32 disp_item_num = mPageListScoutEntry.getDispItemNum();
                u32 t13 = mControlMgr.mControl[1].mItemNum;
                if (t13 != static_cast<unsigned int>(disp_item_num)) {
                    const s32 cursor_pos = mControlMgr.getCurrentPos(1u);
                    mControlMgr.resetItemNum(1u, static_cast<u32>(disp_item_num), 0u);
                    if (disp_item_num > 0) {
                        mControlMgr.setCurrentPos(1u, cursor_pos);
                    }
                    mControlMgr.setCategoryFocus(1u, true);
                    mPageListScoutEntry.updateMouseTouchList();
                } else {
                    mControlMgr.setCategoryFocus(1u, true);
                    mPageListScoutEntry.updateMouseTouchList();
                }
            } else {
                const s32 disp_item_num = mPageListScoutEntry.getDispItemNum();
                u32 t13 = mControlMgr.mControl[1].mItemNum;
                if (t13 != static_cast<unsigned int>(disp_item_num)) {
                    const s32 cursor_pos = mControlMgr.getCurrentPos(1u);
                    mControlMgr.resetItemNum(1u, static_cast<u32>(disp_item_num), 0u);
                    if (disp_item_num > 0) {
                        mControlMgr.setCurrentPos(1u, cursor_pos);
                    }
                    mControlMgr.setCategoryFocus(1u, true);
                    mPageListScoutEntry.updateMouseTouchList();
                } else {
                    mControlMgr.setCategoryFocus(1u, true);
                    mPageListScoutEntry.updateMouseTouchList();
                }
            }
        } else {
            const s32 disp_item_num = mPageListScoutEntry.getDispItemNum();
            u32 t13 = mControlMgr.mControl[1].mItemNum;
            if (t13 != static_cast<unsigned int>(disp_item_num)) {
                const s32 cursor_pos = mControlMgr.getCurrentPos(1u);
                mControlMgr.resetItemNum(1u, static_cast<u32>(disp_item_num), 0u);
                if (disp_item_num > 0) {
                    mControlMgr.setCurrentPos(1u, cursor_pos);
                }
                mControlMgr.setCategoryFocus(1u, true);
                mPageListScoutEntry.updateMouseTouchList();
            } else {
                mControlMgr.setCategoryFocus(1u, true);
                mPageListScoutEntry.updateMouseTouchList();
            }
        }
    } else {
        mPageListScoutEntry.updateMouseTouchList();
    }
}

void uGUIClanScout::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanScout::updateWait))) {
        return;
    }
    if (sMenu::getInstance()->mMenuClanScoutEntryList.mMenuRno[0] != 3) {
        return;
    }
    updateControls();
    mControlMgr.moveInput();
    mNumPager.execute();
    mCloseButton.execute();
}

void uGUIClanScout::moveEvent() {
    // Approximate from the ELF
    const u32 event_id = getInputEvent();
    mPageListScoutEntry.moveEvent(event_id);
    if ((mInputEventId & 0xFFFFFFFEu) != 52) {
        return;
    }
    (&mPageListScoutEntry)->evMovePage();
}

u32 uGUIClanScout::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIClanScout::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIClanScout::onUpdateInit() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 4396) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 4396)) | 2;
}

void uGUIClanScout::onUpdateWait() {
    unsigned int v4_8;
    if (static_cast<unsigned int>(sMenu::getInstance()->mMenuClanScoutEntryList.mMenuRno[0] - 3) > 2) {
        v4_8 = sMenu::getInstance()->mMenuClanScoutEntryList.mMenuRno[0] - 3;
    } else {
        unsigned int v1_8;
        if (mRefrenceUIArray.mLength == 0) {
            v1_8 = sMenu::getInstance()->mMenuClanScoutEntryList.mMenuRno[0] - 3;
        } else {
            unsigned int i0_3 = 0;
            for (unsigned int v0_8 = sMenu::getInstance()->mMenuClanScoutEntryList.mMenuRno[0] - 3;;) {
                static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->setFocus(false);
                if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                    i0_3 += 1u;
                } else {
                    v1_8 = v0_8;
                    break;
                }
            }
        }
        nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanScoutEntryListPacket();
        if (mCursor.mpInstance != nullptr) {
            mCursor.mpInstance->setVisible(static_cast<int>(t0->m_SearchResult.mLength) > 0);
        }
        (&mPageListScoutEntry)->update();
        mCursor.uGUIBase::cReferenceUIVlCursor::update();
        if (mRefrenceUIArray.mLength != 0) {
            for (unsigned int i2_3 = 0;;) {
                static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i2_3)])->update();
                if ((i2_3 + 1u) < mRefrenceUIArray.mLength) {
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        }
        u32 t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanScoutEntryListPacket()->m_SearchResult.size();
        if (mpOBJ_msg_no_list_m_txt != nullptr) {
            mpOBJ_msg_no_list_m_txt->setVisible(static_cast<int>(t1) <= 0);
        }
        if (mNumPager.mpInstance != nullptr) {
            mNumPager.mpInstance->setVisible(static_cast<int>(t1) > 0);
        }
        v4_8 = v1_8;
    }
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(v4_8 <= 2u);
    }
}

void uGUIClanScout::onDecide() {
}

MtObject* uGUIClanScout::MyDTI::newInstance() const {
    return new (16u) uGUIClanScout;
}

__attribute__((weak)) void uGUIClanScout::ScoutEntry::setup(s32 index, uGUIClanScout* owner, cGUIInstNull* pINST_Null, cGUIInstance* pINST_duplicated) {
    DDON_STUB("uGUIClanScout::ScoutEntry::setup")
    /* stub */
}

const MtDTI& uGUIClanScout::cGUIPageListScoutEntry::getDTI() const {
    return uGUIClanScout::cGUIPageListScoutEntry::DTI;
}

s32 uGUIClanScout::cGUIPageListScoutEntry::getItemNum() const {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanScoutEntryListPacket()->m_SearchResult.size());
}

s32 uGUIClanScout::cGUIPageListScoutEntry::getPageItemNum() const {
    return 10;
}

void uGUIClanScout::cGUIPageListScoutEntry::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIClanScout* owner = static_cast<uGUIClanScout*>(mOwner);
    if (owner) {
        u32 t0 = static_cast<u32>(dispItemIndex) <= 9 ? static_cast<u32>(dispItemIndex) : 0u;
        instance = owner->mScoutEntrys.elems[t0].mpINST_msg_listtop;
        object = owner->mScoutEntrys.elems[t0].mpOBJ_msg_listtop_mouseover;
    }
}

__attribute__((weak)) void uGUIClanScout::cGUIPageListScoutEntry::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    DDON_STUB("uGUIClanScout::cGUIPageListScoutEntry::callbackShowItem")
    /* stub */
}

void uGUIClanScout::cGUIPageListScoutEntry::callbackHideItem(s32 dispItemIndex) {
    uGUIClanScout* owner = static_cast<uGUIClanScout*>(mOwner);
    if (owner) {
        ScoutEntry& disp_clan = owner->mScoutEntrys[dispItemIndex];
        disp_clan.mInst.setVisible(false);
    }
}

MtObject* uGUIClanScout::cGUIPageListScoutEntry::MyDTI::newInstance() const {
    return new (16u) uGUIClanScout::cGUIPageListScoutEntry;
}

uGUIClanScoutEntry::~uGUIClanScoutEntry() {
}

const MtDTI& uGUIClanScoutBase::getDTI() const {
    return uGUIClanScoutBase::DTI;
}

uGUIClanScoutBase::~uGUIClanScoutBase() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIClanScoutBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLAN_SCOUT_GUI"), 129u, 1434093049l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_SCOUT_GMD", 0u);
}

void uGUIClanScoutBase::setup() {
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
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanScoutBase::updateInit);
}

void uGUIClanScoutBase::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanScoutBase::move() {
    this->uGUIBase::move();
}

void uGUIClanScoutBase::initFlow() {
}

void uGUIClanScoutBase::setupInstances() {
}

void uGUIClanScoutBase::setupObjects() {
}

void uGUIClanScoutBase::setupRefrenceUIs() {
}

void uGUIClanScoutBase::setupControls() {
    mControlMgr.setup(static_cast<uGUIBase*>(this));
    mControlMgr.mIsChildPosTransfar = false;
}

void uGUIClanScoutBase::updateInit() {
    onUpdateInit();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanScoutBase::updateWait);
}

void uGUIClanScoutBase::updateWait() {
    onUpdateWait();
}

void uGUIClanScoutBase::onUpdateInit() {
}

void uGUIClanScoutBase::onUpdateWait() {
}

MtObject* uGUIClanScoutBase::MyDTI::newInstance() const {
    return new (16u) uGUIClanScoutBase;
}

const MtDTI& uGUIClanScoutEntry::getDTI() const {
    return uGUIClanScoutEntry::DTI;
}

uGUIClanScoutEntry::uGUIClanScoutEntry() : mpINST_window_frame(nullptr), mpINST_Null_checklist00(nullptr), mClanParamDay(0u) {
    setBasePointerPriority(8u, 1u);
}

s32 uGUIClanScoutEntry::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    switch (static_cast<unsigned int>(pos_v)) {
        case 0:
        {
            return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(2);
        }
        case 1:
        {
            return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(3);
        }
        case 2:
        {
            return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(5);
        }
        case 3:
        {
            return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(6);
        }
        case 4:
        {
            const s32 button_id = mControlMgr.getCurrentPos(1u);
            if (button_id == 1) {
                return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(9);
            } else {
                if (button_id == 0) {
                    return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(8);
                } else {
                    return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(10);
                }
            }
            break;
        }
        default:
        {
            return (sMenu::mpInstance)->mMenuClanScoutEntry.cMenuBase::getIndexFromMenuId(10);
        }
    }
}

void uGUIClanScoutEntry::initFlow() {
    setFlowAndInit(3u, false);
}

void uGUIClanScoutEntry::setupInstances() {
    mpINST_window_frame = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mpINST_Null_checklist00 = static_cast<cGUIInstNull*>(getInstance(26u, false));
}

void uGUIClanScoutEntry::setupObjects() {
    setObjectMessageFromId(4u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u), 0u, false);
    setObjectMessageFromId(4u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, false);
    setObjectMessageFromId(15u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), 0u, false);
    setObjectMessageFromId(17u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u), 0u, false);
    setObjectMessageFromId(18u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    setObjectMessageFromId(107u, 3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 8u), 0u, false);
}

__attribute__((weak)) void uGUIClanScoutEntry::setupRefrenceUIs() {
    DDON_STUB("uGUIClanScoutEntry::setupRefrenceUIs")
    /* stub */
}

void uGUIClanScoutEntry::setupControls() {
    uGUIClanScoutBase::setupControls();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_POS_V, CONTROL_CATEGORY_DEFAULT, POS_V_NUM, POS_V_MOTTO);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanScoutEntry::evCtrlMove, nGUIExt::TRG_UP, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanScoutEntry::evCtrlMove, nGUIExt::TRG_DOWN, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanScoutEntry::evCtrlDecide, nGUIExt::TRG_DECIDE, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanScoutEntry::evCtrlCancel, nGUIExt::TRG_CANCEL, this);
    mControlMgr.setEvent(CONTROL_POS_V, &uGUIClanScoutEntry::evCtrlDecide, nGUIExt::MOUSE_LCLICK, this, 4);
    cControl* const control_pos_v = mControlMgr.getControl(CONTROL_POS_V);
    if (control_pos_v != nullptr) {
        for (u32 i = 0; i < EDITBUTTON_NUM; i++) {
            mEditButtons[i].addMouseTouchListDefault(control_pos_v, POS_V_MOTTO + i, -1);
        }
        mTextBox.addMouseTouchList(control_pos_v, POS_V_COMMENT, -1, false);
    }
    mControlMgr.addChildControl(CONTROL_POS_V, POS_V_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_BUTTON, BUTTON_NUM, BUTTON_DECIDE);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIClanScoutEntry::evCtrlMove, nGUIExt::TRG_LEFT, this);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIClanScoutEntry::evCtrlMove, nGUIExt::TRG_RIGHT, this);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIClanScoutEntry::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    cControl* const control_button = mControlMgr.getControl(CONTROL_BUTTON);
    if (control_button != nullptr) {
        for (u32 i = 0; i < BUTTON_NUM; i++) {
            mButtons[i].addMouseTouchList(control_button, i, POS_V_BUTTON, false);
        }
    }
}

void uGUIClanScoutEntry::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanScoutEntry::updateWait))) {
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

void uGUIClanScoutEntry::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 55) {
        if (getInputEvent() == 4) {
            evDecide();
        }
    } else {
        if (getInputEvent() != 56) {
            if (getInputEvent() == 57) {
                if (mControlMgr.getCurrentPos(0u) == 1) {
                    if (mCheckList.mPage == 1) {
                        mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, mClanParamDay, 0u, false);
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

u32 uGUIClanScoutEntry::evCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIClanScoutEntry::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((static_cast<unsigned int>(mControlMgr.getCurrentPos(0u)) <= 3) ? 67u : 4u);
    return 0;
}

u32 uGUIClanScoutEntry::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIClanScoutEntry::evDecide() {
    const s32 pos_v = mControlMgr.getCurrentPos(CONTROL_POS_V);
    bool is_no_textbox_open = !mTextBox.isWakeupKeyboard();
    if (!is_no_textbox_open) {
        mTextBox.closeKeyboard(true);
    } else {
        switch (pos_v) {
            case POS_V_MOTTO:
            case POS_V_TIME:
            case POS_V_FEATURE: {
                const s32 checklist_index = pos_v;
                u32 checklist_page_flag = 0;
                switch (checklist_index) {
                    case EDITBUTTON_MOTTO:
                        checklist_page_flag = sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto;
                        break;
                    case EDITBUTTON_TIME:
                        checklist_page_flag = sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays;
                        break;
                    case EDITBUTTON_FEATURE:
                        checklist_page_flag = sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic;
                        break;
                }
                const uGUIBase::cReferenceUICheckListForClan::FORM form = static_cast<uGUIBase::cReferenceUICheckListForClan::FORM>(checklist_index + uGUIBase::cReferenceUICheckListForClan::FORM_MOTTO);
                mCheckList.setForm(form, checklist_page_flag, 0, false);
                mCheckList.setVisible(true);
                const MtFloat2& pos = mCheckListPositions[checklist_index];
                cGUIUtility::setPosX(mpINST_Null_checklist00, pos.x);
                cGUIUtility::setPosY(mpINST_Null_checklist00, pos.y);
                cGUIUtility::setVisible(mpINST_window_frame, false);
                break;
            }
            case POS_V_COMMENT:
                mTextBox.wakeupKeyboard();
                break;
        }
    }
    if (pos_v == POS_V_BUTTON) {
        const s32 button_id = mControlMgr.getCurrentPos(CONTROL_BUTTON);
        if (button_id == BUTTON_DECIDE) {
            onDecide();
        }
    }
}

void uGUIClanScoutEntry::evCheckListDecide() {
    // Approximate from the ELF
    sMenu* v0_10 = sMenu::getInstance();
    s32 t0 = mControlMgr.getCurrentPos(0u);
    if (t0 != 2) {
        if (t0 == 1) {
            if (mCheckList.getPage() == 1) {
                v0_10->mMenuClanScoutEntry.mEntryParam.m_unActiveTime = 0;
                for (unsigned int i0_3 = 0;;) {
                    if (i0_3 >= mCheckList.mCheckBoxNum) {
                        break;
                    } else {
                        if (!mCheckList.isCheck(static_cast<s32>(i0_3))) {
                            i0_3 += 1u;
                        } else {
                            v0_10->mMenuClanScoutEntry.mEntryParam.m_unActiveTime = static_cast<unsigned int>(static_cast<unsigned long>(v0_10->mMenuClanScoutEntry.mEntryParam.m_unActiveTime) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i0_3 + 1u) & 31)));
                            break;
                        }
                    }
                }
                v0_10->mMenuClanScoutEntry.mEntryParam.m_unActiveDays = mClanParamDay;
                mCheckList.setVisible(false);
                if (mpINST_window_frame != nullptr) {
                    mpINST_window_frame->setVisible(true);
                }
                mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
                return;
            } else {
                if (mCheckList.getPage() != 0) {
                    mCheckList.setVisible(false);
                    if (mpINST_window_frame != nullptr) {
                        mpINST_window_frame->setVisible(true);
                    }
                    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
                    return;
                } else {
                    mClanParamDay = 0;
                    unsigned int i2_3 = 0;
                    unsigned int v3_3;
                    for (;;) {
                        if (i2_3 >= mCheckList.mCheckBoxNum) {
                            mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, v0_10->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, 1u, false);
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
                    mCheckList.setForm(uGUIBase::cReferenceUICheckListForClan::FORM_TIME, v0_10->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, 1u, false);
                    return;
                }
            }
        } else {
            if (t0 != 0) {
                mCheckList.setVisible(false);
                if (mpINST_window_frame != nullptr) {
                    mpINST_window_frame->setVisible(true);
                }
                mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
                return;
            } else {
                v0_10->mMenuClanScoutEntry.mEntryParam.m_unMotto = 0;
                if (mCheckList.mCheckBoxNum == 0) {
                    mCheckList.setVisible(false);
                    if (mpINST_window_frame != nullptr) {
                        mpINST_window_frame->setVisible(true);
                    }
                    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
                    return;
                } else {
                    for (unsigned int i4_3 = 0;;) {
                        if (mCheckList.isCheck(static_cast<s32>(i4_3))) {
                            v0_10->mMenuClanScoutEntry.mEntryParam.m_unMotto = static_cast<unsigned int>(static_cast<unsigned long>(v0_10->mMenuClanScoutEntry.mEntryParam.m_unMotto) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i4_3 + 1u) & 31)));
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
                    mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
                    return;
                }
            }
        }
    } else {
        v0_10->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic = 0;
        if (mCheckList.mCheckBoxNum == 0) {
            mCheckList.setVisible(false);
            if (mpINST_window_frame != nullptr) {
                mpINST_window_frame->setVisible(true);
            }
            mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
            return;
        } else {
            for (unsigned int i7_3 = 0;;) {
                if (mCheckList.isCheck(static_cast<s32>(i7_3))) {
                    v0_10->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic = static_cast<unsigned int>(static_cast<unsigned long>(v0_10->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(i7_3 + 1u) & 31)));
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
            mClanPolicyMessages.applyPolicy(sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unMotto, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveDays, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unActiveTime, sMenu::getInstance()->mMenuClanScoutEntry.mEntryParam.m_unCharacteristic);
            return;
        }
    }
}

void uGUIClanScoutEntry::updateFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    const POS_V pos_v = static_cast<POS_V>(mControlMgr.getCurrentPos(0));
    switch (pos_v) {
    case POS_V_MOTTO:
    case POS_V_TIME:
    case POS_V_FEATURE: {
        const s32 editbutton_id = pos_v - POS_V_MOTTO;
        mEditButtons[editbutton_id].setFocus(true);
        break;
    }
    case POS_V_COMMENT:
        mTextBox.setFocus(true);
        break;
    case POS_V_BUTTON: {
        const s32 button_id = mControlMgr.getCurrentPos(1);
        mButtons[button_id].setFocus(true);
        break;
    }
    default:
        break;
    }
}

void uGUIClanScoutEntry::onUpdateInit() {
    updateKeyword();
}

void uGUIClanScoutEntry::onUpdateWait() {
    updateFocus();
    u32 i = 0;
    if (mRefrenceUIArray.mLength != 0) {
        do {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
            i += 1u;
        } while (i < mRefrenceUIArray.mLength);
    }
}

void uGUIClanScoutEntry::onDecide() {
    CClanScoutEntryParam& entry_param = sMenu::getInstance()->getMenuClanScoutEntry()->getScoutEntryParam();
    entry_param.m_wstrComment = mTextBox.getMessage();
}

MtObject* uGUIClanScoutEntry::MyDTI::newInstance() const {
    return new (16u) uGUIClanScoutEntry;
}

inline uGUIClanScoutBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanScoutBase::MyDTI uGUIClanScoutBase::DTI("uGUIClanScoutBase", &::uGUIBase::DTI, 3456ul, 0u, 0u);

inline uGUIClanScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanScoutEntry::MyDTI uGUIClanScoutEntry::DTI("uGUIClanScoutEntry", &::uGUIClanScoutBase::DTI, 6496ul, 0u, 0u);

inline uGUIClanScout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanScout::MyDTI uGUIClanScout::DTI("uGUIClanScout", &::uGUIClanScoutBase::DTI, 5888ul, 0u, 0u);

inline uGUIClanScout::cGUIPageListScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanScout::cGUIPageListScoutEntry::MyDTI uGUIClanScout::cGUIPageListScoutEntry::DTI("uGUIClanScout::cGUIPageListScoutEntry", &::cGUIPageList::DTI, 72ul, 0u, 0u);

inline uGUIClanScout::ScoutEntry::~ScoutEntry() {
    // unproven
}

