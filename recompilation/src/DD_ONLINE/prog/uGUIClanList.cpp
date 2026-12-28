// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIClanList.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIClanList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanList::MyDTI uGUIClanList::DTI("uGUIClanList", &::uGUIBase::DTI, 5040ul, 0u, 0u);

inline uGUIClanList::cList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanList::cList::MyDTI uGUIClanList::cList::DTI("uGUIClanList::cList", &::cGUIPageList::DTI, 80ul, 0u, 0u);

MtObject* uGUIClanList::MyDTI::newInstance() const {
    return new (16u) uGUIClanList;
}

void* uGUIClanList::operator new(size_t sz, u32 align) {
    return uGUIClanList::getAllocator()->memAlloc(sz, align, uGUIClanList::DTI.getID());
}

uGUIClanList::uGUIClanList() : uGUIBase(1u, false), mpGUIRes(nullptr), mTabNum(0), mInitTabIndex(0), mMode(MODE_NUM), mpINST_msg_list(nullptr), mpOBJ_msg_nolist_m_nolist(nullptr) {
    mTabIds.fill(5);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIClanList"), 0u, false);
}

uGUIClanList::~uGUIClanList() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanList::addTab(s32 tabId) {
    if (mTabNum <= 4) {
        if (tabId > -1) {
            if (tabId <= 4) {
                mTabIds.elems[static_cast<unsigned int>((static_cast<unsigned int>(mTabNum) <= 4) ? mTabNum : 0)] = tabId;
                mTabNum = mTabNum + 1;
            }
        }
    }
}

void uGUIClanList::initTab(s32 tabId) {
    s32 v0_1 = mTabNum;
    unsigned int v2_2;
    if (v0_1 <= 0) {
        v2_2 = 0;
    } else {
        for (s32 i = 0;;) {
            if (mTabIds.elems[(static_cast<unsigned int>(i) <= 4) ? i : 0] != tabId) {
                if ((i + 1) < v0_1) {
                    i = i + 1;
                } else {
                    break;
                }
            } else {
                v2_2 = i;
                mInitTabIndex = static_cast<s32>(v2_2);
                return;
            }
        }
        v2_2 = 0;
    }
    mInitTabIndex = static_cast<s32>(v2_2);
}

bool uGUIClanList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLANLIST_GUI"), 129u, 1429861574l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_LIST_GMD", 0u);
}

void uGUIClanList::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(10u, false);
    mpINST_msg_list = static_cast<cGUIInstAnimation*>(getInstance(31u, false));
    setObjectMessageFromId(10u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    setObjectMessageFromId(10u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u), 0u, false);
    setObjectMessageFromId(29u, 26u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 8u), 0u, false);
    mpOBJ_msg_nolist_m_nolist = static_cast<cGUIObjMessage*>(getObjectFromId(287u, 2u));
    setupRefrenceUIs();
    setupControls();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanList::updateInit);
}

void uGUIClanList::setupRefrenceUIs() {
    mCloseButton.setup(this, getInstance(97, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIClanList::evCtrlCancel));
    mButtonGuide.setup(this, getInstance(9, false), 0.0f);
    mButtonGuide.setVisible(false);
    const f32 tab_width = getTabWidth(4, 11);
    mTab.setup(this, getInstance(124, false), mTabNum, tab_width, uGUIBase::cReferenceUITab::ALIGN_CENTER);
    mTab.setFocus(mInitTabIndex, true, true);
    const s32 cursor_spacing = getVariableInitParamS32FromId(3);
    const s32 cursor_w = getVariableInitParamS32FromId(7);
    const s32 cursor_h = getVariableInitParamS32FromId(8);
    const MtFloat2 cursor_size(cursor_w, cursor_h);
    mCursor.setup(this, getInstance(47, false), cursor_size, cursor_spacing);
    mNumPager.setup(this, getInstance(54, false), 0, 1, uGUIBase::cReferenceUITab::ALIGN_LEFT);
    mNumPager.addMouseWheelTouchListInstAnimation(32);
    cGUIInstNull* inst_null_list;
    getCastInstance(inst_null_list, 33);
    if (inst_null_list != nullptr) {
        const f32 inst_null_list_y = cGUIUtility::getPosY(inst_null_list);
        for (u32 i = 0; i < 11; ++i) {
            const f32 y = inst_null_list_y + i * cursor_spacing;
            mListItems[i].setup(this, inst_null_list, y);
        }
        setInstanceExecute(inst_null_list, false);
        setInstanceVisible(inst_null_list, false);
    }
    mList.setup(this, &mControlMgr, &mCursor, &mNumPager);
    mList.setFlag(cGUIPageList::FLAG_SMENU, true);
}

void uGUIClanList::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_TAB, CONTROL_TAB, CONTROL_CATEGORY_DEFAULT, mTabNum, mInitTabIndex);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIClanList::evCtrlTabMove, nGUIExt::TRG_LB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIClanList::evCtrlTabMove, nGUIExt::TRG_RB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIClanList::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIClanList::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIClanList::evCtrlTabMove, nGUIExt::MOUSE_DECIDE, 4);
    cControl *const control_tab = mControlMgr.getControl(CONTROL_TAB);
    if (control_tab) {
        mTab.setupMouseTouchList(control_tab, -1);
    }
    mList.setupControlList(CONTROL_LIST, CONTROL_CATEGORY_DEFAULT, 1);
    mList.setupControlPage(CONTROL_PAGE, CONTROL_CATEGORY_DEFAULT, 1);
}

void uGUIClanList::updateInit() {
    initMode();
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanList::updateWait);
}

void uGUIClanList::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanList::move() {
    this->uGUIBase::move();
}

void uGUIClanList::moveInput() {
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanList::updateWait))) {
        return;
    }
    updateMode(false);
    if (!isWindowActive()) {
        return;
    }
    if (!sMenu::getInstance()->mClanApplyManager.mBusyFlag) {
        mControlMgr.offAllFocus();
        mControlMgr.setCategoryFocus(0u, true);
        mControlMgr.moveInput();
        if (mNumPager.mpInstance != nullptr) {
            if ((mNumPager.mpInstance->mAttr & 1u) != 0) {
                mNumPager.execute();
            }
        }
        mCloseButton.execute();
    }
}

void uGUIClanList::updateWait() {
    // workaround
    extern const u32 TabParams[5][4] __asm__("_ZL9TabParams");
    if (!isWindowActive()) {
        return;
    }
    const bool is_visible_list = (mMode == MODE_LIST_DISP);
    mCursor.setVisible(is_visible_list);
    mNumPager.setVisible(is_visible_list);
    mList.setFlag(cGUIPageList::FLAG_VISIBLE, is_visible_list);
    mList.update();
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    mCursor.update();
    bool is_visible_no_list_text = false;
    if (mMode == MODE_LIST_NONE) {
        const s32 tab_index = mControlMgr.getCurrentPos(CONTROL_TAB);
        if (tab_index >= 0 && tab_index < mTabNum) {
            const s32 tab_id = mTabIds[tab_index];
            const u32 (&tab_param)[4] = TabParams[tab_id];
            setObjectMessage(mpOBJ_msg_nolist_m_nolist, getGMDMsg(tab_param[3], 0), 0, false);
            is_visible_no_list_text = true;
        }
    }
    cGUIUtility::setVisible(mpOBJ_msg_nolist_m_nolist, is_visible_no_list_text);
}

__attribute__((weak)) void uGUIClanList::updateMode(bool isTabChanged) {
    DDON_STUB("uGUIClanList::updateMode")
    /* stub */
}

void uGUIClanList::moveEvent() {
    const u32 input_event_id = getInputEvent();
    if (input_event_id == 0) {
        return;
    }
    if (mList.moveEvent(input_event_id)) {
        return;
    }
    switch (input_event_id) {
    case INPUTEVENT_TAB_MOVE:
        evTabMove();
        break;
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
        mList.evMovePage();
        break;
    }
}

s32 uGUIClanList::getSMenuCursorX() {
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanList::updateWait)) {
        return mControlMgr.getCurrentPos(2u);
    } else {
        return 0;
    }
}

s32 uGUIClanList::getSMenuCursorY() {
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanList::updateWait)) {
        return mControlMgr.getCurrentPos(1u);
    } else {
        return 0;
    }
}

s32 uGUIClanList::getSMenuTab() {
    s32 tab = uGUIBase::DISABLE_IDX;
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanList::updateWait)) {
        const s32 tab_index = mControlMgr.getCurrentPos(0u);
        if (tab_index > -1) {
            if (tab_index < mTabNum) {
                return mTabIds.elems[(static_cast<unsigned int>(tab_index) <= 4) ? static_cast<unsigned int>(tab_index) : 0u];
            }
        }
        return tab;
    } else {
        return tab;
    }
}

u32 uGUIClanList::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIClanList::cListItem::setup(uGUIClanList* owner, cGUIInstNull* inst_null_list, f32 y) {
    if (owner == nullptr) {
        return;
    }
    if (inst_null_list != nullptr) {
        cGUIInstance* t0 = owner->ManageDuplicate(static_cast<cGUIInstance*>(inst_null_list), inst_null_list->getParent());
        if (t0 != nullptr) {
            if (t0->mDuplicateId != 0xFFFFFFFFu) {
                cGUIInstance* t1 = t0->getDuplicateInstanceFromId(31u);
                if (t1 != nullptr) {
                    mpINST_Null_list = static_cast<cGUIInstNull*>(t0);
                    mpINST_msg_list = static_cast<cGUIInstAnimation*>(t1);
                    mpOBJ_msg_list_m_name = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t1, 2u));
                    mpOBJ_msg_list_m_clan = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t1, 29u));
                    mpOBJ_msg_list_m_day = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t1, 13u));
                    mpOBJ_msg_list_mouseover = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(t1, 14u));
                    static_cast<cGUIInstNull*>(t0)->setPositionY(y);
                }
                mOwner = owner;
            } else {
                cGUIInstance* t2 = t0->getInstanceFromId(31u);
                if (t2 != nullptr) {
                    mpINST_Null_list = static_cast<cGUIInstNull*>(t0);
                    mpINST_msg_list = static_cast<cGUIInstAnimation*>(t2);
                    mpOBJ_msg_list_m_name = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t2, 2u));
                    mpOBJ_msg_list_m_clan = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t2, 29u));
                    mpOBJ_msg_list_m_day = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t2, 13u));
                    mpOBJ_msg_list_mouseover = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(t2, 14u));
                    static_cast<cGUIInstNull*>(t0)->setPositionY(y);
                }
                mOwner = owner;
            }
        } else {
            mOwner = owner;
        }
    } else {
        mOwner = owner;
    }
}

u32 uGUIClanList::evCtrlTabMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIClanList::evCtrlDecide(cControl::Message* msg) {
    if (mMode == MODE_LIST_DISP) {
        setInputEvent(4u);
    }
    return 0;
}

void uGUIClanList::initMode() {
    // workaround
    extern const u32 TabParams[5][4] __asm__("_ZL9TabParams");
    for (s32 tab_index = 0; tab_index < mTabNum; tab_index++) {
        const s32 tab_id = mTabIds[tab_index];
        const u32 (&tab_param)[4] = TabParams[tab_id];
        mTab.setTabMessage(tab_index, getGMDMsg(tab_param[2], 0));
    }
    for (u32 i = 0; i < LIST_DISP_NUM; i++) {
        mListItems[i].init();
    }
    updateMode(true);
}

void uGUIClanList::cListItem::setCharacterName(const CDataCharacterName& characterName) {
    if (mOwner == nullptr) {
        return;
    }
    MtStringEx<64> char_name;
    cGUIUtility::makeCharName(char_name, characterName);
    mOwner->setObjectMessage(mpOBJ_msg_list_m_name, char_name, 0, false);
}

void uGUIClanList::cListItem::setClanInfo(MT_CTSTR clanName, u64 date) {
    setClanName(clanName);
    setDate(date);
}

s32 uGUIClanList::cListDelegateJoinReq::getItemNum() const {
    if (sMenu::getInstance()->mMenuClanJoinReqList.mpList != nullptr) {
        return static_cast<s32>(sMenu::getInstance()->mMenuClanJoinReqList.mpList->getSortListCount());
    } else {
        return 0;
    }
}

void uGUIClanList::cListDelegateJoinReq::setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex) {
    if (itemIndex >= 0 && itemIndex < getItemNum()) {
        const s32 index = sMenu::getInstance()->mMenuClanJoinReqList.getSortIndex(itemIndex);
        const ClanJoinRequestVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanJoinRequestListRef();
        const u32 list_size = list.length();
        if (index >= 0 && static_cast<u32>(index) < list_size) {
            const CClanJoinRequest* const data = list[index];
            if (data != nullptr) {
                const CCharacterName& char_name = data->m_CommunityCharacterBaseInfo.m_CharacterName;
                listItem.setCharacterInfo(char_name, data->m_llCreated);
            }
        }
    }
}

s32 uGUIClanList::cListDelegateInvite::getItemNum() const {
    if (sMenu::getInstance()->mMenuClanInviteList.mpList != nullptr) {
        return static_cast<s32>(sMenu::getInstance()->mMenuClanInviteList.mpList->getSortListCount());
    } else {
        return 0;
    }
}

void uGUIClanList::cListDelegateInvite::setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex) {
    if (itemIndex >= 0 && itemIndex < getItemNum()) {
        s32 index = sMenu::getInstance()->mMenuClanInviteList.getSortIndex(itemIndex);
        const ClanScoutEntryInviteInfoVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInviteListRef();
        const u32 list_size = list.length();
        if (index >= 0 && static_cast<u32>(index) < list_size) {
            const CClanScoutEntryInviteInfo* const data = list[index];
            if (data != nullptr) {
                const CCharacterName& char_name = data->m_BaseInfo.m_CharacterName;
                listItem.setCharacterInfo(char_name, data->m_llCreated);
            }
        }
    }
}

s32 uGUIClanList::cListDelegateApply::getItemNum() const {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyListPacket()->m_JoinReqList.mLength);
}

void uGUIClanList::cListDelegateApply::setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex) {
    nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyListPacket();
    if (itemIndex > -1) {
        if (itemIndex < static_cast<int>(t0->m_JoinReqList.mLength)) {
            if (t0->m_JoinReqList.mpArray[static_cast<unsigned int>(itemIndex)] != nullptr) {
                listItem.setClanInfo(static_cast<CDataClanJoinRequest*>(t0->m_JoinReqList.mpArray[static_cast<unsigned int>(itemIndex)])->m_wstrClanName.ptr(), static_cast<u64>(static_cast<CDataClanJoinRequest*>(t0->m_JoinReqList.mpArray[static_cast<unsigned int>(itemIndex)])->m_llCreated));
            }
        }
    }
}

s32 uGUIClanList::cListDelegateInvited::getItemNum() const {
    if (sMenu::getInstance()->mMenuClanInvitedList.mpList != nullptr) {
        return static_cast<s32>(sMenu::getInstance()->mMenuClanInvitedList.mpList->getSortListCount());
    } else {
        return 0;
    }
}

void uGUIClanList::cListDelegateInvited::setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex) {
    if (itemIndex < 0 || itemIndex >= getItemNum()) {
        return;
    }
    s32 index = sMenu::getInstance()->mMenuClanInvitedList.getSortIndex(itemIndex);
    const ClanScoutEntryInviteInfoVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInvitedListRef();
    const u32 list_size = list.length();
    if (index >= 0 && index < list_size) {
        const CClanScoutEntryInviteInfo* const data = list[index];
        if (data != nullptr) {
            listItem.setClanInfo(data->m_wstrClanName, data->m_llCreated);
        }
    }
}

s32 uGUIClanList::cListDelegateDirectInvited::getItemNum() const {
    if (sMenu::getInstance()->mMenuClanDirectInvitedList.mpList != nullptr) {
        return static_cast<s32>(sMenu::getInstance()->mMenuClanDirectInvitedList.mpList->getSortListCount());
    } else {
        return 0;
    }
}

void uGUIClanList::cListDelegateDirectInvited::setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex) {
    if (itemIndex < 0 || itemIndex >= getItemNum()) {
        return;
    }
    s32 index = sMenu::getInstance()->mMenuClanDirectInvitedList.getSortIndex(itemIndex);
    const ClanScoutEntryInviteInfoVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanDirectInvitedListRef();
    const u32 list_size = list.length();
    if (index >= 0 && index < list_size) {
        const CClanScoutEntryInviteInfo* const data = list[index];
        if (data != nullptr) {
            listItem.setClanInfo(data->m_wstrClanName, data->m_llCreated);
        }
    }
}

MtObject* uGUIClanList::cList::MyDTI::newInstance() const {
    return new (16u) uGUIClanList::cList;
}

s32 uGUIClanList::cList::getItemNum() const {
    if (mpListDelegate != nullptr) {
        return mpListDelegate->getItemNum();
    } else {
        return 0;
    }
}

s32 uGUIClanList::cList::getPageItemNum() const {
    return 11;
}

void uGUIClanList::cList::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIClanList* const owner = static_cast<uGUIClanList*>(mOwner);
    if (owner != nullptr) {
        cListItem& list_item = owner->mListItems[dispItemIndex];
        instance = list_item.mpINST_Null_list;
        object = list_item.mpOBJ_msg_list_mouseover;
    }
}

void uGUIClanList::cList::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIClanList* const owner = static_cast<uGUIClanList*>(mOwner);
    if (owner == nullptr) {
        return;
    }
    bool is_visible = false;
    cListItem& list_item = owner->mListItems[dispItemIndex];
    if (mpListDelegate != nullptr) {
        mpListDelegate->setListItem(list_item, itemIndex);
        is_visible = true;
    }
    cGUIUtility::setSequenceId(list_item.mpINST_msg_list, cGUIUtility::getSequenceId(owner->mpINST_msg_list), false);
    cGUIUtility::setVisible(list_item.mpINST_Null_list, is_visible);
    cGUIUtility::setExecute(list_item.mpINST_Null_list, is_visible);
}

void uGUIClanList::cList::callbackHideItem(s32 dispItemIndex) {
    uGUIClanList* const owner = static_cast<uGUIClanList*>(mOwner);
    if (owner == nullptr) {
        return;
    }
    cListItem& list_item = owner->mListItems[dispItemIndex];
    cGUIUtility::setVisible(list_item.mpINST_Null_list, false);
    cGUIUtility::setExecute(list_item.mpINST_Null_list, false);
}

const MtDTI& uGUIClanList::cList::getDTI() const {
    return uGUIClanList::cList::DTI;
}

const MtDTI& uGUIClanList::getDTI() const {
    return uGUIClanList::DTI;
}

