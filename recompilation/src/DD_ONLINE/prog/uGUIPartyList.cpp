// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIPartyList.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Party.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
extern const u32 elf_flow_ids_1bf89e0[17] __asm__("_ZZN13uGUIPartyList7setModeENS_4MODEEE8flow_ids") __attribute__((visibility("hidden")));

MtObject* uGUIPartyList::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList;
}

MtObject* uGUIPartyList::cTitle::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList::cTitle;
}

MtObject* uGUIPartyList::cGUIPageListCommon::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIPartyList::cGUIPageListPartyMember::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList::cGUIPageListPartyMember;
}

MtObject* uGUIPartyList::cGUIPageListMainPawn::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList::cGUIPageListMainPawn;
}

MtObject* uGUIPartyList::cGUIPageListSupportPawn::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList::cGUIPageListSupportPawn;
}

MtObject* uGUIPartyList::cGUIPageListPartySearch::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList::cGUIPageListPartySearch;
}

MtObject* uGUIPartyList::cGUIPageListPlayerSearch::MyDTI::newInstance() const {
    return new (16u) uGUIPartyList::cGUIPageListPlayerSearch;
}

bool uGUIPartyList::Show(uGUIBase* base) {
    if (base != nullptr) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(base) + 32265)) != 0) {
            base->mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPartyList::updateInit);
            return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

bool uGUIPartyList::IsShortCutWait(uGUIBase* base) {
    bool is_short_cut_wait = false;
    uGUIPartyList* const party_list = static_cast<uGUIPartyList*>(base);
    if (party_list != nullptr) {
        is_short_cut_wait = party_list->isShortCutWait();
    }
    return is_short_cut_wait;
}

void uGUIPartyList::SetSearchSettingParty(uGUIBase* base, cCharacterData::stSearchFilterSetting& settingParty) {
    if (base == nullptr) {
        return;
    }
    uGUIPartyList* const party_list = static_cast<uGUIPartyList*>(base);
    party_list->mSettingPartyPlayPurpose1 = settingParty.mPlayPurpose1;
    party_list->mSettingPartyPlayStyle = settingParty.mPlayStyle;
}

void uGUIPartyList::SetSearchSettingPlayer(uGUIBase* base, cCharacterData::stSearchFilterSetting& settingPlayer) {
    uGUIPartyList* const party_list = static_cast<uGUIPartyList*>(base);
    if (party_list == nullptr) {
        return;
    }
    party_list->mSettingPlayerName.clearName();
    snprintf(party_list->mSettingPlayerName.mFirstName, sizeof(party_list->mSettingPlayerName.mFirstName), "%s", settingPlayer.mCharacterName.mFirstName);
    snprintf(party_list->mSettingPlayerName.mLastName, sizeof(party_list->mSettingPlayerName.mLastName), "%s", settingPlayer.mCharacterName.mLastName);
}

uGUIPartyList::uGUIPartyList() : uGUIBase(1u, false) {
    mIsDispUpdate = false;
    mIsSetup = false;
    mpINST_msg_numpager = nullptr;
    mpINST_Null = nullptr;
    mpGUIRes = nullptr;
    mpSMenuObjs.elems[4] = nullptr;
    mpSMenuObjs.elems[3] = nullptr;
    mpSMenuObjs.elems[2] = nullptr;
    mpSMenuObjs.elems[1] = nullptr;
    mpSMenuObjs.elems[0] = nullptr;
    mpButtonYBtnCtrl = nullptr;
    mpButtonCtrl = nullptr;
    mpTabCtrl = nullptr;
    mShortCutWaitFrame = 3;
    mPawnTabNo = 1;
    mCurrentPos = 0;
    mTabNo = -1;
    mVisibleNum = -1;
    mDispMode = 0;
    mMode = static_cast<uGUIPartyList::MODE>(17);
    mModeOld = static_cast<uGUIPartyList::MODE>(17);
    mData.mpINST_window = nullptr;
    mData.mpINST_Null = nullptr;
    mData.mpINST_msg_list = nullptr;
    mData.mpINST_msg_list_matchinng = nullptr;
    mData.mpINST_mask = nullptr;
    mData.mpINST_Null_scroll = nullptr;
    mData.mpINST_cursor = nullptr;
    mData.mpINST_scr_bar = nullptr;
    mData.mpINST_msg_num = nullptr;
    mData.mpINST_msg_serch = nullptr;
    mData.mpINST_msg_select = nullptr;
    mData.mpINST_Null_all = nullptr;
    mData.mpINST_Null_tab = nullptr;
    mData.mpINST_Null_list = nullptr;
    mData.mpINST_fix_job = nullptr;
    mData.mpOBJ_msg_list_m_name = nullptr;
    mData.mpOBJ_msg_list_m_lv = nullptr;
    mData.mpOBJ_msg_list_m_loby = nullptr;
    mData.mpOBJ_msg_list_m_location = nullptr;
    mData.mpOBJ_msg_list_m_union = nullptr;
    mData.mpOBJ_msg_list_m_object = nullptr;
    mData.mpOBJ_msg_list_m_pawn_name = nullptr;
    mData.mpOBJ_msg_list_m_craft = nullptr;
    mData.mpOBJ_msg_list_m_point = nullptr;
    mData.mpOBJ_msg_list_m_limit_battle = nullptr;
    mData.mpOBJ_msg_list_m_limit_craft = nullptr;
    mData.mpOBJ_msg_num_m_num = nullptr;
    mData.mpOBJ_msg_num_m_sort = nullptr;
    mData.mpOBJ_msg_serch_m_serch = nullptr;
    mData.mpOBJ_msg_info_m_info = nullptr;
    mData.mpOBJ_msg_matching_m_time = nullptr;
    mData.mpOBJ_msg_list_fix_icon00 = nullptr;
    for (u32 i = 0; i < 1024; ++i) {
        mCommentBuffer[i] = 0;
    }
    mSettingPartyPlayPurpose1 = 0;
    mSettingPartyPlayStyle = 0;
    mSettingPlayerName.clearName();
    mBaseF |= 1104u;
    mEndType = 0u;
    mBasePointerPrio = 9u;
    mPointerPrioRange = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIPartyList"), 0u, false);
}

uGUIPartyList::~uGUIPartyList() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIPartyList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PARTYLIST_GUI"), 129u, 1450068697l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_PARTYLIST_RES_GMD", 0u);
}

__attribute__((weak)) void uGUIPartyList::setup() {
    DDON_STUB("uGUIPartyList::setup")
    /* stub */
}

__attribute__((weak)) uGUIPartyList::MODE uGUIPartyList::getModeFromTabId(s32 tabId) const {
    MODE mode = mMode;
    switch (tabId) {
    case cMenuPartyManager::PARTY_MANAGER_TAB_LIST: {
        if (IsInitPartyManagerTab(tabId)) {
            mode = MODE_PARTY_MEMBER_INIT;
            break;
        }
        const s32 rno = sMenu::getInstance()->mPartyMemberList.getMenuRno(0);
        if (rno == 0) {
            mode = MODE_PARTY_MEMBER_INIT;
            break;
        }
        mode = MODE_PARTY_MEMBER_LIST;
        const s32 invite_list_count = sMenu::getInstance()->mPartyMemberList.getInviteMemberNum();
        if (invite_list_count > 0) {
            mode = MODE_PARTY_REQUEST_SHORTCUT;
            if (!sMenu::getInstance()->mPartyManager.mIsShortCut) {
                if (!sMenu::getInstance()->mPartyMemberList.mIsShortCut) {
                    mode = MODE_PARTY_MEMBER_AND_REQUEST;
                }
            }
        }
        break;
    }
    case cMenuPartyManager::PARTY_MANAGER_TAB_MAIN_PAWN: {
        mode = MODE_MAIN_PAWN_WAIT;
        if (IsInitPartyManagerTab(tabId)) { break; }
        const s32 rno = sMenu::getInstance()->mMyPawnList.getMenuRno(0);
        if (static_cast<u32>(rno) < 3) { break; }
        const u32 pawn_num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef().length();
        const u32 menu_num = sMenu::getInstance()->mMyPawnList.getMenuNum();
        mode = pawn_num && menu_num ? MODE_MAIN_PAWN_LIST : MODE_MAIN_PAWN_NONE;
        break;
    }
    case cMenuPartyManager::PARTY_MANAGER_TAB_SUPPORT_PAWN: {
        mode = MODE_SUPPORT_PAWN_WAIT;
        if (IsInitPartyManagerTab(tabId)) { break; }
        const s32 rno = sMenu::getInstance()->mRentalPawnList.getMenuRno(0);
        if (static_cast<u32>(rno) < 3) { break; }
        const u32 pawn_num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentalPawnListRef().length();
        const u32 menu_num = sMenu::getInstance()->mRentalPawnList.getMenuNum();
        mode = pawn_num && menu_num ? MODE_SUPPORT_PAWN_LIST : MODE_SUPPORT_PAWN_NONE;
        break;
    }
    case cMenuPartyManager::PARTY_MANAGER_TAB_PARTY_SEARCH: {
        mode = MODE_PARTY_SEARCH_WAIT;
        if (IsInitPartyManagerTab(tabId)) { break; }
        const s32 rno = sMenu::getInstance()->mPartyList.getRno();
        switch (rno) {
        case cMenuPartyList::RNO_INIT:
        case cMenuPartyList::RNO_REQ:
        case cMenuPartyList::RNO_WAIT: break;
        case cMenuPartyList::RNO_SEARCH_FILTER:
            if (sMenu::getInstance()->mPartyList.mFirst) { break; }
        default: {
            const u32 party_num = GetPartyListLength();
            const u32 sort_list_count = GetPartyListSortCount();
            mode = party_num && sort_list_count ? MODE_PARTY_SEARCH_LIST : MODE_PARTY_SEARCH_NONE;
            break;
        }
        case cMenuPartyList::RNO_SIMPLE: mode = MODE_PARTY_SEARCH_SIMPLE; break;
        }
        break;
    }
    case cMenuPartyManager::PARTY_MANAGER_TAB_CHARACTER_SEARCH: {
        mode = MODE_PLAYER_SEARCH_WAIT;
        if (IsInitPartyManagerTab(tabId)) { break; }
        const s32 rno = sMenu::getInstance()->mCharacterList.getMenuRno(0);
        if (static_cast<u32>(rno) < 3) { break; }
        if (rno == 5 && sMenu::getInstance()->mCharacterList.mFirst) { break; }
        const u32 player_num = GetPlayerListLength();
        const u32 sort_list_count = GetPlayerListSortCount();
        mode = player_num && sort_list_count ? MODE_PLAYER_SEARCH_LIST : MODE_PLAYER_SEARCH_NONE;
        break;
    }
    }
    return mode;
}

u32 uGUIPartyList::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIPartyList::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIPartyList::evCtrlDispChange(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIPartyList::evCtrlTabMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIPartyList::evCtrlButtonMove(cControl::Message* msg) {
    return 0;
}

u32 uGUIPartyList::evCtrlButtonClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControls.setCurrentPos(4u, msg->click_vol);
            }
        }
    }
    setInputEvent(4u);
    return 0;
}

__attribute__((weak)) void uGUIPartyList::setupPlayerInfo(uGUIPartyList::cPlayerInfo& playerInfo, cGUIInstNull* instNull, u32 ID_INST_msg_list, u32 ID_INST_fix_job, u32 ID_INST_fix_icon_online, u32 ID_INST_comment, u32 ID_INST_favorite) {
    DDON_STUB("uGUIPartyList::setupPlayerInfo")
    /* stub */
}

__attribute__((weak)) void uGUIPartyList::moveInput() {
    DDON_STUB("uGUIPartyList::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIPartyList::updateWait() {
    DDON_STUB("uGUIPartyList::updateWait")
    /* stub */
}

__attribute__((weak)) u32 uGUIPartyList::updateControlItemNum(bool isUpdateMode) {
    DDON_STUB("uGUIPartyList::updateControlItemNum")
    return {};
}

void uGUIPartyList::moveEvent() {
    if (!isExistInputEvent()) {
        return;
    }
    const u32 event_id = mInputEventId;
    bool is_page_list_event = false;
    cGUIPageList* const page_lists[TAB_NUM] = {
        &mPageListPartyMember,
        &mPageListMainPawn,
        &mPageListSupportPawn,
        &mPageListPartySearch,
        &mPageListPlayerSearch,
    };
    const s32 tab_id = mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0;
    if (0 <= tab_id && tab_id < TAB_NUM) {
        cGUIPageList* const page_list = page_lists[tab_id];
        if (page_list != nullptr) {
            page_list->setFlag(cGUIPageList::FLAG_INPUT_EVENT, true);
            is_page_list_event = page_list->moveEvent(event_id);
        }
    }
    if (is_page_list_event) {
        return;
    }
    switch (event_id) {
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
        if (tab_id == TAB_PARTY_SEARCH) {
            mPageListPartySearch.evMovePage();
        } else if (tab_id == TAB_PLAYER_SEARCH) {
            mPageListPlayerSearch.evMovePage();
        }
        break;
    case INPUTEVENT_TAB_MOVE:
        evTabMove();
        break;
    case INPUTEVENT_DISP_CHANGE:
        evDispChange();
        break;
    }
}

void uGUIPartyList::evTabMove() {
    if (mpTabCtrl != nullptr) {
        const s32 tab_id = mpTabCtrl->getCurrentPos();
        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(tab_id), true, true);
        MODE t0 = getModeFromTabId(tab_id);
        MODE t1 = mMode;
        if (t1 != t0) {
            if (static_cast<int>(t0) > -1) {
                if (static_cast<unsigned int>(t0) <= 16) {
                    setFlowAndInit(elf_flow_ids_1bf89e0[t0], false);
                    mModeOld = mMode;
                    mMode = t0;
                }
            }
            setInputEvent(updateControlItemNum(true));
            initMode();
        }
        updateControlItemNum(t1 != t0);
    } else {
        mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
        MODE t0 = getModeFromTabId(0);
        MODE t1 = mMode;
        if (t1 != t0) {
            if (static_cast<int>(t0) > -1) {
                if (static_cast<unsigned int>(t0) <= 16) {
                    setFlowAndInit(elf_flow_ids_1bf89e0[t0], false);
                    mModeOld = mMode;
                    mMode = t0;
                }
            }
            setInputEvent(updateControlItemNum(true));
            initMode();
        }
        updateControlItemNum(t1 != t0);
    }
}

void uGUIPartyList::updatePtr() {
}

void uGUIPartyList::move() {
    this->uGUIBase::move();
}

void uGUIPartyList::updateInit() {
    mShortCutWaitFrame = 3;
    updateControlItemNum(false);
    initMode();
    if (mData.mpINST_Null_all != nullptr) {
        mData.mpINST_Null_all->setVisible(true);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPartyList::updateWait);
}

__attribute__((weak)) void uGUIPartyList::initMode() {
    DDON_STUB("uGUIPartyList::initMode")
    /* stub */
}

void uGUIPartyList::setTitleText(uGUIPartyList::MODE mode, u32 dispMode) {
    if (static_cast<unsigned int>(mode) <= 16) {
        if (((0x1300Eu >> (mode & 31)) & 1u) != 0) {
            if (dispMode == 1) {
                MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                if (mTitles.elems[2].mpUnit != nullptr) {
                    mTitles.elems[2].mpUnit->setObjectMessage(static_cast<cGUIObject*>(mTitles.elems[2].mpMsg), t0, 0u, false);
                }
                if (mTitles.elems[3].mpUnit != nullptr) {
                    mTitles.elems[3].mpUnit->setObjectMessage(static_cast<cGUIObject*>(mTitles.elems[3].mpMsg), "", 0u, false);
                }
            } else {
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 16u);
                if (mTitles.elems[2].mpUnit != nullptr) {
                    mTitles.elems[2].mpUnit->setObjectMessage(static_cast<cGUIObject*>(mTitles.elems[2].mpMsg), t1, 0u, false);
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u);
                    if (mTitles.elems[3].mpUnit != nullptr) {
                        mTitles.elems[3].mpUnit->setObjectMessage(static_cast<cGUIObject*>(mTitles.elems[3].mpMsg), t2, 0u, false);
                    }
                } else {
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u);
                    if (mTitles.elems[3].mpUnit != nullptr) {
                        mTitles.elems[3].mpUnit->setObjectMessage(static_cast<cGUIObject*>(mTitles.elems[3].mpMsg), t2, 0u, false);
                    }
                }
            }
        }
    }
}

void uGUIPartyList::cPlayerInfo::setPlayer(const cContextInstHm* context, s32 dispMode) {
    if (context == nullptr) {
        return;
    }
    bool t0 = cContextInterface::isPawn(context);
    if (cContextInterface::getHumanType(context) == 0) {
        u32 t1 = cContextInterface::getPlCharacterId(context);
        MT_CTSTR t2 = cContextInterface::getFirstName(context);
        MT_CTSTR t3 = cContextInterface::getLastName(context);
        MT_CTSTR t4 = cContextInterface::getClanNickName(context);
        const u32 job_id = cContextInterface::getJob(context);
        const u32 job_lv = cContextInterface::getLv(static_cast<const cContextInstance*>(context), static_cast<const cContextCharacter*>(nullptr));
        const u32 server_id = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCurrentServerNo();
        if (t0) {
            setPlayer(static_cast<uGUIPartyList*>(nullptr), t1, t2, t3, t4, static_cast<unsigned char>(job_id), job_lv, static_cast<MT_CTSTR>(nullptr), 0u, server_id, 0u, 0u, dispMode, static_cast<MT_CTSTR>(nullptr));
            if (mOnlineStatus.mpInstance != nullptr) {
                mOnlineStatus.mpInstance->setCurrentFrame(20.0f, true);
                if (mOnlineStatus.mpInstance != nullptr) {
                    mOnlineStatus.mpInstance->setVisible(true);
                }
            }
        } else {
            const u32 online_status = cContextInterface::getOnlineStatus(context);
            setPlayer(static_cast<uGUIPartyList*>(nullptr), t1, t2, t3, t4, static_cast<unsigned char>(job_id), job_lv, static_cast<MT_CTSTR>(nullptr), static_cast<unsigned char>(online_status), server_id, 0u, 0u, dispMode, static_cast<MT_CTSTR>(nullptr));
        }
    } else {
        MT_CTSTR t2 = cContextInterface::getFirstName(context);
        MT_CTSTR t3 = cContextInterface::getLastName(context);
        MT_CTSTR t4 = cContextInterface::getClanNickName(context);
        const u32 job_id = cContextInterface::getJob(context);
        const u32 job_lv = cContextInterface::getLv(static_cast<const cContextInstance*>(context), static_cast<const cContextCharacter*>(nullptr));
        const u32 server_id = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCurrentServerNo();
        if (t0) {
            setPlayer(static_cast<uGUIPartyList*>(nullptr), 0u, t2, t3, t4, static_cast<unsigned char>(job_id), job_lv, static_cast<MT_CTSTR>(nullptr), 0u, server_id, 0u, 0u, dispMode, static_cast<MT_CTSTR>(nullptr));
            if (mOnlineStatus.mpInstance != nullptr) {
                mOnlineStatus.mpInstance->setCurrentFrame(20.0f, true);
                if (mOnlineStatus.mpInstance != nullptr) {
                    mOnlineStatus.mpInstance->setVisible(true);
                }
            }
        } else {
            const u32 online_status = cContextInterface::getOnlineStatus(context);
            setPlayer(static_cast<uGUIPartyList*>(nullptr), 0u, t2, t3, t4, static_cast<unsigned char>(job_id), job_lv, static_cast<MT_CTSTR>(nullptr), static_cast<unsigned char>(online_status), server_id, 0u, 0u, dispMode, static_cast<MT_CTSTR>(nullptr));
        }
    }
}

void uGUIPartyList::cPlayerInfo::setPlayer(cPartyMemberInfo* partyMemberInfo, s32 dispMode, MT_CTSTR joiningText) {
    MtStringEx<128> tmp;
    setEmpty();
    const CCharacterName& name = partyMemberInfo->m_CharacterListElement.m_BaseInfo.m_CharacterName;
    cGUIUtility::makeCharName(tmp, name);
    if (joiningText != nullptr) {
        tmp += joiningText;
    }
    mMsgName = tmp;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPawn(partyMemberInfo)) {
        setPawnIcon();
    }
}

void uGUIPartyList::cPlayerInfo::setEmpty() {
    mMsgName = "";
    mMsgLv = "";
    mMsgLobby = "";
    mMsgUnion = "";
    mMsgLocation = "";
    mMsgObject = "";
    mMsgPawn = "";
    mMsgCraft = "";
    mMsgPoint = "";
    mMsgLimitBattle = "";
    mMsgLimitCraft = "";
    mMsgComment = "";
    mMsgParty = "";
    cGUIUtility::setVisible(mpINST_favorite, false);
    setJob(255);
    cGUIUtility::setVisible(mpOBJ_PartyIcon, false);
    cGUIUtility::setVisible(mpINST_comment, false);
    mOnlineStatus.setOnlineStatus(0);
}

__attribute__((weak)) void uGUIPartyList::cPlayerInfo::setPlayer(uGUIPartyList* owner, const CDataClientPartyListInfo& partyListInfo, s32 dispMode, MT_CTSTR invitingText) {
    DDON_STUB("uGUIPartyList::cPlayerInfo::setPlayer")
    /* stub */
}

__attribute__((weak)) void uGUIPartyList::cPlayerInfo::setPawn(const cPawnListParam& pawnListParam, uGUIBase* pGUI) {
    DDON_STUB("uGUIPartyList::cPlayerInfo::setPawn")
    /* stub */
}

void uGUIPartyList::updatePartySearchConditionMessage(bool isClear) {
    MtStringEx<128> tmp;
    if (!isClear) {
        const MT_CTSTR empty_text = getGMDMsg(41, 0);
        const u32 play_purpose_main = mSettingPartyPlayPurpose1;
        const MT_CTSTR play_purpose_main_str = play_purpose_main != 0 ? cGUIUtility::getPlayPurposeMainStr(this, play_purpose_main) : empty_text;
        const u32 play_style = mSettingPartyPlayStyle;
        const MT_CTSTR play_style_str = play_style != 0 ? cGUIUtility::getPlayStyleStr(this, play_style) : empty_text;
        tmp.format("%s / %s", play_purpose_main_str, play_style_str);
    }
    setObjectMessage(mData.mpOBJ_msg_serch_m_serch, tmp, 0, false);
    cGUIUtility::setExecute(mData.mpINST_msg_serch, !isClear);
}

s32 uGUIPartyList::getSMenuCursorX() {
    if (mMode == MODE_PLAYER_SEARCH_LIST) {
        return mControls.getCurrentPos(10u);
    } else {
        if (mMode == MODE_PARTY_SEARCH_LIST) {
            return mControls.getCurrentPos(6u);
        } else {
            return 0;
        }
    }
}

s32 uGUIPartyList::getSMenuCursorY() {
    static const s32 party_list_menu_ids[2] = {
        14,
        15,
    };
    switch (static_cast<unsigned int>(mMode - 1)) {
        case 0:
        {
            s32 t0 = mControls.getCurrentPos(0u);
            if (t0 == 1) {
                return (sMenu::getInstance()->mPartyMemberList.getReqMemberNum() + sMenu::getInstance()->mPartyMemberList.mPartyMemberNum) + sMenu::getInstance()->mPartyMemberList.mInviteMemberNum;
            } else {
                if (t0 == 0) {
                    return mControls.getCurrentPos(1u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 1:
        {
            s32 t0 = mControls.getCurrentPos(0u);
            if (t0 == 1) {
                return (sMenu::getInstance()->mPartyMemberList.getReqMemberNum() + sMenu::getInstance()->mPartyMemberList.mPartyMemberNum) + sMenu::getInstance()->mPartyMemberList.mInviteMemberNum;
            } else {
                if (t0 == 0) {
                    return mControls.getCurrentPos(1u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 2:
        {
            s32 t0 = mControls.getCurrentPos(0u);
            if (t0 == 1) {
                return (sMenu::getInstance()->mPartyMemberList.getReqMemberNum() + sMenu::getInstance()->mPartyMemberList.mPartyMemberNum) + sMenu::getInstance()->mPartyMemberList.mInviteMemberNum;
            } else {
                if (t0 == 0) {
                    return mControls.getCurrentPos(1u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 5:
        {
            return mControls.getCurrentPos(2u);
        }
        case 8:
        {
            return mControls.getCurrentPos(3u);
        }
        case 10:
        {
            s32 t1 = mControls.getCurrentPos(4u);
            if (t1 == 1) {
                const u32 button_id = mControls.getCurrentPos(7u);
                if (button_id <= 1u) {
                    const s32 party_list_menu_id = party_list_menu_ids[button_id];
                    return (sMenu::mpInstance)->mPartyList.cMenuBase::getConvertCursorIdx(party_list_menu_id);
                } else {
                    return 0;
                }
            } else {
                if (t1 == 0) {
                    return mControls.getCurrentPos(5u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 11:
        {
            s32 t1 = mControls.getCurrentPos(4u);
            if (t1 == 1) {
                const u32 button_id = mControls.getCurrentPos(7u);
                if (button_id <= 1u) {
                    const s32 party_list_menu_id = party_list_menu_ids[button_id];
                    return (sMenu::mpInstance)->mPartyList.cMenuBase::getConvertCursorIdx(party_list_menu_id);
                } else {
                    return 0;
                }
            } else {
                if (t1 == 0) {
                    return mControls.getCurrentPos(5u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 14:
        {
            s32 t2 = mControls.getCurrentPos(8u);
            if (t2 == 1) {
                return (sMenu::mpInstance)->mCharacterList.cMenuBase::getConvertCursorIdx(14);
            } else {
                if (t2 == 0) {
                    return mControls.getCurrentPos(9u);
                } else {
                    return 0;
                }
            }
            break;
        }
        case 15:
        {
            s32 t2 = mControls.getCurrentPos(8u);
            if (t2 == 1) {
                return (sMenu::mpInstance)->mCharacterList.cMenuBase::getConvertCursorIdx(14);
            } else {
                if (t2 == 0) {
                    return mControls.getCurrentPos(9u);
                } else {
                    return 0;
                }
            }
            break;
        }
        default:
        {
            return 0;
        }
    }
}

s32 uGUIPartyList::getSMenuTab() {
    s32 menu_tab = 0;
    static const s32 menu_tabs[] = { 0, 1, 2, 3, 4 };
    const s32 tab_pos = (mpTabCtrl != nullptr) ? mpTabCtrl->getCurrentPos() : 0;
    if (tab_pos >= 0 && tab_pos < sizeof(menu_tabs) / sizeof(menu_tabs[0])) {
        menu_tab = menu_tabs[tab_pos];
    }
    return menu_tab;
}

f32 uGUIPartyList::cGUIPageListPartyMember::getCursorPosY(s32 dispItemIndex) const {
    if (isInviteCursorPos(dispItemIndex)) {
        uGUIPartyList* const owner = static_cast<uGUIPartyList*>(mOwner);
        if (owner != nullptr) {
            const f32 y = cGUIUtility::getPosY(owner->mData.mpINST_msg_list_matchinng) - cGUIUtility::getPosY(owner->mData.mpINST_mask);
            return y;
        }
    }
    return cGUIPageList::getCursorPosY(dispItemIndex);
}

uGUIPartyList::cPlayerInfo::cPlayerInfo() {
    mpINST_msg_list = nullptr;
    mpINST_fix_job = nullptr;
    mpINST_favorite = nullptr;
    mpINST_comment = nullptr;
    mpOBJ_PartyIcon = nullptr;
    mpOBJ_msg_list_fix_icon00 = nullptr;
    mpOBJ_msg_list_mouseover = nullptr;
    mAttr = 0u;
}

__attribute__((weak)) void uGUIPartyList::cPlayerInfo::setPlayer(uGUIPartyList* owner, u32 characterId, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanName, u32 jobId, u32 jobLv, MT_CTSTR comment, u32 onlineStatus, u32 serverId, u32 lobbyId, u32 partyMemberNum, s32 dispMode, MT_CTSTR invitingText) {
    DDON_STUB("uGUIPartyList::cPlayerInfo::setPlayer")
    /* stub */
}

s32 uGUIPartyList::cGUIPageListCommon::getPageItemNum() const {
    return 14;
}

void uGUIPartyList::cGUIPageListCommon::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    uGUIPartyList* owner = static_cast<uGUIPartyList*>(mOwner);
    if (owner) {
        cPlayerInfo& player_info = owner->mPlayerInfos[dispItemIndex];
    instance = *reinterpret_cast<cGUIInstAnimation* const*>(reinterpret_cast<const u8*>(&player_info) + 0x728);
        object = *reinterpret_cast<cGUIObjPolygon* const*>(reinterpret_cast<const u8*>(&player_info) + 0x7a8);
    }
}

void uGUIPartyList::cGUIPageListCommon::callbackHideItem(s32 dispItemIndex) {
    if (!isFlag(FLAG_VISIBLE)) {
        return;
    }
    uGUIPartyList* const owner = static_cast<uGUIPartyList*>(mOwner);
    if (owner == nullptr) {
        return;
    }
    reinterpret_cast<uGUIBase::cDupliInstNull*>(&owner->mPlayerInfos[dispItemIndex])->setVisible(false);
}

s32 uGUIPartyList::cGUIPageListPartyMember::getItemNum() const {
    return (sMenu::getInstance()->mPartyMemberList.mReqMemberNum + sMenu::getInstance()->mPartyMemberList.mPartyMemberNum) + sMenu::getInstance()->mPartyMemberList.mInviteMemberNum;
}

void uGUIPartyList::cGUIPageListPartyMember::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    if (isInviteCursorPos(dispItemIndex)) {
        uGUIPartyList* const owner = static_cast<uGUIPartyList*>(mOwner);
        if (owner != nullptr) {
            instance = owner->mData.mpINST_msg_list_matchinng;
            object = owner->mMatchingPlayerInfo.mpOBJ_msg_list_mouseover;
            return;
        }
    }
    cGUIPageListCommon::getMouseCollision(instance, object, dispItemIndex);
}

void uGUIPartyList::cGUIPageListPartyMember::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    if (isInviteCursorPos(dispItemIndex)) {
        cGUIPageListCommon::callbackHideItem(dispItemIndex);
    } else {
        cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
    }
}

s32 uGUIPartyList::cGUIPageListMainPawn::getItemNum() const {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength);
}

void uGUIPartyList::cGUIPageListMainPawn::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIPartyList::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

s32 uGUIPartyList::cGUIPageListSupportPawn::getItemNum() const {
    return static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.mLength);
}

void uGUIPartyList::cGUIPageListSupportPawn::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIPartyList::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

s32 uGUIPartyList::cGUIPageListPartySearch::getItemNum() const {
    return uGUIPartyList::GetPartyListSortCount();
}

void uGUIPartyList::cGUIPageListPartySearch::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIPartyList::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

s32 uGUIPartyList::cGUIPageListPlayerSearch::getItemNum() const {
    return uGUIPartyList::GetPlayerListSortCount();
}

void uGUIPartyList::cGUIPageListPlayerSearch::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    uGUIPartyList::cGUIPageListCommon::callbackShowItem(dispItemIndex, itemIndex);
}

const MtDTI& uGUIPartyList::cGUIPageListPartyMember::getDTI() const {
    return uGUIPartyList::cGUIPageListPartyMember::DTI;
}

const MtDTI& uGUIPartyList::cGUIPageListMainPawn::getDTI() const {
    return uGUIPartyList::cGUIPageListMainPawn::DTI;
}

const MtDTI& uGUIPartyList::cGUIPageListSupportPawn::getDTI() const {
    return uGUIPartyList::cGUIPageListSupportPawn::DTI;
}

const MtDTI& uGUIPartyList::cGUIPageListPartySearch::getDTI() const {
    return uGUIPartyList::cGUIPageListPartySearch::DTI;
}

const MtDTI& uGUIPartyList::cGUIPageListPlayerSearch::getDTI() const {
    return uGUIPartyList::cGUIPageListPlayerSearch::DTI;
}

const MtDTI& uGUIPartyList::getDTI() const {
    return uGUIPartyList::DTI;
}

const MtDTI& uGUIPartyList::cTitle::getDTI() const {
    return uGUIPartyList::cTitle::DTI;
}

inline uGUIPartyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::MyDTI uGUIPartyList::DTI("uGUIPartyList", &::uGUIBase::DTI, 37024ul, 0u, 0u);

inline uGUIPartyList::cTitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cTitle::MyDTI uGUIPartyList::cTitle::DTI("uGUIPartyList::cTitle", &::uGUIBase::cSupportBase::DTI, 40ul, 0u, 0u);

inline uGUIPartyList::cGUIPageListCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cGUIPageListCommon::MyDTI uGUIPartyList::cGUIPageListCommon::DTI("uGUIPartyList::cGUIPageListCommon", &::cGUIPageList::DTI, 72ul, 0u, 1u);

inline uGUIPartyList::cGUIPageListPartyMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cGUIPageListPartyMember::MyDTI uGUIPartyList::cGUIPageListPartyMember::DTI("uGUIPartyList::cGUIPageListPartyMember", &::uGUIPartyList::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIPartyList::cGUIPageListMainPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cGUIPageListMainPawn::MyDTI uGUIPartyList::cGUIPageListMainPawn::DTI("uGUIPartyList::cGUIPageListMainPawn", &::uGUIPartyList::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIPartyList::cGUIPageListSupportPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cGUIPageListSupportPawn::MyDTI uGUIPartyList::cGUIPageListSupportPawn::DTI("uGUIPartyList::cGUIPageListSupportPawn", &::uGUIPartyList::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIPartyList::cGUIPageListPartySearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cGUIPageListPartySearch::MyDTI uGUIPartyList::cGUIPageListPartySearch::DTI("uGUIPartyList::cGUIPageListPartySearch", &::uGUIPartyList::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

inline uGUIPartyList::cGUIPageListPlayerSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPartyList::cGUIPageListPlayerSearch::MyDTI uGUIPartyList::cGUIPageListPlayerSearch::DTI("uGUIPartyList::cGUIPageListPlayerSearch", &::uGUIPartyList::cGUIPageListCommon::DTI, 72ul, 0u, 0u);

template uGUIBase::cExGUIMessageObj<16>& uGUIBase::cExGUIMessageObj<16>::operator=(int);

template uGUIBase::cExGUIMessageObj<16>& uGUIBase::cExGUIMessageObj<16>::operator=(unsigned int);

template uGUIBase::cExGUIMessageObj<1024>::~cExGUIMessageObj();

template uGUIBase::cExGUIMessageObj<16>::~cExGUIMessageObj();

