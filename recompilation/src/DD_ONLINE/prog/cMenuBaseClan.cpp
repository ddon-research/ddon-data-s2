// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cMenuBaseClan.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cCharacterData.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sKeyboardInterface.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uGUIBase.h"
#include "uGUIClanEdit.h"
#include "uGUIClanList.h"
#include "uGUIClanScout.h"
#include "uGUIClanSearch.h"
#include "uGUIClanStatus.h"
#include "uGUIEmblemEdit.h"
#include "uGUIPopFilter.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cMenuClanApplyManager::MyDTI::newInstance() const {
    return new (16u) cMenuClanApplyManager;
}

void cMenuClanApplyManager::initClanApplyManager(s32 initTab, cMenuClanApplyManager::MODE mode) {
    initMenu();
    mMode = mode;
    mMenuCursor[CLAN_APPLY_MANAGER_CURSOR_TAB_SELECT] = initTab;
    mMenuRno[0] = 0;
    mMenuRno[1] = 0;
    mMenuRno[2] = 0;
    mMenuRno[3] = 0;
    mMenuRno[4] = 0;
    mMenuRno[5] = 0;
    u32 tab_num = 0;
    nDDOUtility::cArray<s32, 5> tab_list;
    tab_list.fill(-1);
    if (mode == MODE_LEADER) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_JOIN_REQUEST_OK, nullptr) || static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_JOIN_REQUEST_NG, nullptr)) {
            tab_list[tab_num] = 0;
            tab_num++;
        }
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_INVITE, nullptr)) {
            tab_list[tab_num] = 1;
            tab_num++;
        }
    } else if (mode == MODE_USER) {
        static const s32 tab_list_user[] = {2, 3, 4};
                for (u32 i = 0; i < 3; i++) {
            tab_list.elems[i] = tab_list_user[i];
        }
        tab_num = 3;
    } else {
        static const s32 tab_list_all[] = {0, 1, 2, 3, 4};
                for (u32 i = 0; i < 5; i++) {
            tab_list.elems[i] = tab_list_all[i];
        }
        tab_num = 5;
    }
    if (tab_num == 0) {
        mMenuRno[0] = RNO_NO_TAB;
        return;
    }
    uGUIClanList* const gui_clan_list = new (16u) uGUIClanList;
    if (gui_clan_list != nullptr) {
        for (u32 i = 0; i < tab_num; i++) {
            gui_clan_list->addTab(tab_list[i]);
        }
        gui_clan_list->initTab(initTab);
        mpGUIMenu = registerGUI(gui_clan_list, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    }
}

nMenu::MENU_RET cMenuClanApplyManager::moveClanApplyManager() {
    moveMenu();
    setBusy(true);
    s32& baseRno = mMenuRno[CLAN_APPLY_MANAGER_RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_TAB_SELECT;
    case RNO_TAB_SELECT: {
        cMenuBase* pCurrentMenu = nullptr;
        switch (mMenuCursor[CLAN_APPLY_MANAGER_CURSOR_TAB_SELECT]) {
        case CLAN_APPLY_MANAGER_TAB_JOIN_REQ_LIST: pCurrentMenu = sMenu::getInstance()->getMenuClanJoinReqList(); break;
        case CLAN_APPLY_MANAGER_TAB_INVITE_LIST: pCurrentMenu = sMenu::getInstance()->getMenuClanInviteList(); break;
        case CLAN_APPLY_MANAGER_TAB_APPLY_LIST: pCurrentMenu = sMenu::getInstance()->getMenuClanApplyList(); break;
        case CLAN_APPLY_MANAGER_TAB_INVITED_LIST: pCurrentMenu = sMenu::getInstance()->getMenuClanInvitedList(); break;
        case CLAN_APPLY_MANAGER_TAB_DIRECT_INVITED_LIST: pCurrentMenu = sMenu::getInstance()->getMenuClanDirectInvitedList(); break;
        }
        if (pCurrentMenu == nullptr || !pCurrentMenu->isBusy()) { updateCursorTab(mMenuCursor[CLAN_APPLY_MANAGER_CURSOR_TAB_SELECT], CLAN_APPLY_MANAGER_TAB_MAX); }
        s32& joinReqListRno = mMenuRno[CLAN_APPLY_MANAGER_RNO_JOIN_REQ_LIST];
        s32& inviteListRno = mMenuRno[CLAN_APPLY_MANAGER_RNO_INVITE_LIST];
        s32& applyListRno = mMenuRno[CLAN_APPLY_MANAGER_RNO_APPLY_LIST];
        s32& invitedListRno = mMenuRno[CLAN_APPLY_MANAGER_RNO_INVITED_LIST];
        s32& directInvitedListRno = mMenuRno[CLAN_APPLY_MANAGER_RNO_DIRECT_INVITED_LIST];
        s32& tabNo = mMenuCursor[CLAN_APPLY_MANAGER_CURSOR_TAB_SELECT];
        switch (joinReqListRno) {
        case TAB_MENU_RNO_INIT:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_JOIN_REQ_LIST) { joinReqListRno = TAB_MENU_RNO_MOVE; sMenu::getInstance()->getMenuClanJoinReqList()->initClanJoinReqList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId(), getGUI()); }
            break;
        case TAB_MENU_RNO_MOVE:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_JOIN_REQ_LIST) { nMenu::MENU_RET ret = sMenu::getInstance()->getMenuClanJoinReqList()->moveClanJoinReqList(); if (ret == nMenu::MENU_RET_SUCCESS || ret == nMenu::MENU_RET_CANCEL || ret == nMenu::MENU_RET_EXIT) { return nMenu::MENU_RET_EXIT; } }
            else { sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanJoinReqList()); }
            break;
        }
        switch (inviteListRno) {
        case TAB_MENU_RNO_INIT:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_INVITE_LIST) { inviteListRno = TAB_MENU_RNO_MOVE; sMenu::getInstance()->getMenuClanInviteList()->initClanInviteList(getGUI()); } break;
        case TAB_MENU_RNO_MOVE:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_INVITE_LIST) { nMenu::MENU_RET ret = sMenu::getInstance()->getMenuClanInviteList()->moveClanInviteList(); if (ret == nMenu::MENU_RET_SUCCESS || ret == nMenu::MENU_RET_CANCEL || ret == nMenu::MENU_RET_EXIT) { return nMenu::MENU_RET_EXIT; } }
            else { sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanInviteList()); } break;
        }
        switch (applyListRno) {
        case TAB_MENU_RNO_INIT:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_APPLY_LIST) { applyListRno = TAB_MENU_RNO_MOVE; sMenu::getInstance()->getMenuClanApplyList()->initClanApplyList(getGUI()); } break;
        case TAB_MENU_RNO_MOVE:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_APPLY_LIST) { nMenu::MENU_RET ret = sMenu::getInstance()->getMenuClanApplyList()->moveClanApplyList(); if (ret == nMenu::MENU_RET_SUCCESS || ret == nMenu::MENU_RET_CANCEL || ret == nMenu::MENU_RET_EXIT) { return nMenu::MENU_RET_EXIT; } }
            else { sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanApplyList()); } break;
        }
        switch (invitedListRno) {
        case TAB_MENU_RNO_INIT:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_INVITED_LIST) { invitedListRno = TAB_MENU_RNO_MOVE; sMenu::getInstance()->getMenuClanInvitedList()->initClanInvitedList(getGUI()); } break;
        case TAB_MENU_RNO_MOVE:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_INVITED_LIST) { nMenu::MENU_RET ret = sMenu::getInstance()->getMenuClanInvitedList()->moveClanInvitedList(); if (ret == nMenu::MENU_RET_SUCCESS || ret == nMenu::MENU_RET_CANCEL || ret == nMenu::MENU_RET_EXIT) { return nMenu::MENU_RET_EXIT; } }
            else { sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanInvitedList()); } break;
        }
        switch (directInvitedListRno) {
        case TAB_MENU_RNO_INIT:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_DIRECT_INVITED_LIST) { directInvitedListRno = TAB_MENU_RNO_MOVE; sMenu::getInstance()->getMenuClanDirectInvitedList()->initClanDirectInvitedList(getGUI()); } break;
        case TAB_MENU_RNO_MOVE:
            if (tabNo == CLAN_APPLY_MANAGER_TAB_DIRECT_INVITED_LIST) { nMenu::MENU_RET ret = sMenu::getInstance()->getMenuClanDirectInvitedList()->moveClanDirectInvitedList(); if (ret == nMenu::MENU_RET_SUCCESS || ret == nMenu::MENU_RET_CANCEL || ret == nMenu::MENU_RET_EXIT) { return nMenu::MENU_RET_EXIT; } }
            else { sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanDirectInvitedList()); } break;
        }
        setBusy(pCurrentMenu != nullptr && pCurrentMenu->isBusy());
        break;
    }
    case RNO_NO_TAB: return nMenu::MENU_RET_EXIT;
    }
    return nMenu::MENU_RET_CONTINUE;
}

nMenu::MENU_RET cMenuClanJoinReqList::moveClanJoinReqList() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanJoinReqList();
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[286] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[286] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 5;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 3;
                    createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanJoinRequestedListPacket()->m_JoinReqList.mLength);
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanJoinRequestedListPacket()->m_JoinReqList.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 4;
                        nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanJoinRequestedListPacket();
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(9, static_cast<CDataClanJoinRequest*>(t0->m_JoinReqList.mpArray[static_cast<unsigned int>(index)])->m_CommunityCharacterBaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mBusyFlag = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 4:
        {
            nMenu::MENU_RET t1 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t1 == nMenu::MENU_RET_EXIT) {
                createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanJoinRequestedListPacket()->m_JoinReqList.mLength);
                mMenuRno[0] = 3;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t1 == nMenu::MENU_RET_CANCEL) {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 5:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

nMenu::MENU_RET cMenuClanInviteList::moveClanInviteList() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInviteList();
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[301] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[301] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 5;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 3;
                    createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInviteListPacket()->m_InviteInfo.mLength);
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInviteListPacket()->m_InviteInfo.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 4;
                        nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInviteListPacket();
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(14, static_cast<CDataClanScoutEntryInviteInfo*>(t0->m_InviteInfo.mpArray[static_cast<unsigned int>(index)])->m_unID, 9, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mBusyFlag = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 4:
        {
            nMenu::MENU_RET t1 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t1 == nMenu::MENU_RET_EXIT) {
                mMenuRno[0] = 1;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t1 == nMenu::MENU_RET_CANCEL) {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 5:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

nMenu::MENU_RET cMenuClanApplyList::moveClanApplyList() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyList();
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[284] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[284] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 5;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyListPacket()->m_JoinReqList.mLength);
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyListPacket()->m_JoinReqList.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 4;
                        nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyListPacket();
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(8, static_cast<CDataClanJoinRequest*>(t0->m_JoinReqList.mpArray[static_cast<unsigned int>(index)])->m_CommunityCharacterBaseInfo.m_unCharacterID, 6, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mBusyFlag = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 4:
        {
            nMenu::MENU_RET t1 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t1 == nMenu::MENU_RET_EXIT) {
                mMenuRno[0] = 3;
                createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanApplyListPacket()->m_JoinReqList.mLength);
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t1 == nMenu::MENU_RET_CANCEL) {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 5:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

nMenu::MENU_RET cMenuClanInvitedList::moveClanInvitedList() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInvitedList();
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[303] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[303] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 5;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 3;
                    createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInvitedListPacket()->m_InviteInfo.mLength);
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInvitedListPacket()->m_InviteInfo.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 4;
                        nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInvitedListPacket();
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(13, static_cast<CDataClanScoutEntryInviteInfo*>(t0->m_InviteInfo.mpArray[static_cast<unsigned int>(index)])->m_unID, 8, static_cast<CDataClanScoutEntryInviteInfo*>(t0->m_InviteInfo.mpArray[static_cast<unsigned int>(index)])->m_wstrClanName.ptr(), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mBusyFlag = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 4:
        {
            nMenu::MENU_RET t1 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t1 == nMenu::MENU_RET_EXIT) {
                mMenuRno[0] = 3;
                createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInvitedListPacket()->m_InviteInfo.mLength);
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t1 == nMenu::MENU_RET_CANCEL) {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 5:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

nMenu::MENU_RET cMenuClanDirectInvitedList::moveClanDirectInvitedList() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanDirectInvitedList.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 2;
                        CDataClanScoutEntryInviteInfo* pList = static_cast<CDataClanScoutEntryInviteInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanDirectInvitedList.mpArray[static_cast<unsigned int>(index)]);
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(15, pList->m_unClanID, 8, pList->m_wstrClanName.MtString::ptr(), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mBusyFlag = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 1:
        {
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanDirectInvitedList.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 2;
                        CDataClanScoutEntryInviteInfo* pList = static_cast<CDataClanScoutEntryInviteInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanDirectInvitedList.mpArray[static_cast<unsigned int>(index)]);
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(15, pList->m_unClanID, 8, pList->m_wstrClanName.MtString::ptr(), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mBusyFlag = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 2:
        {
            nMenu::MENU_RET t0 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t0 == nMenu::MENU_RET_EXIT) {
                mMenuRno[0] = 1;
                createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanDirectInvitedList.mLength);
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t0 == nMenu::MENU_RET_CANCEL) {
                    mMenuRno[0] = 1;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 3:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuClanApplyManager::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanInfoManager::MyDTI::newInstance() const {
    return new (16u) cMenuClanInfoManager;
}

void cMenuClanInfoManager::initClanInfoManager(CClanParam& clanParam, s32 initTab, cMenuClanInfoManager::MODE mode, u32 prio) {
    initMenu();
    mMode = mode;
    mpClanParam = &clanParam;
    mMenuCursor[0] = initTab;
    mMenuRno[2] = 0;
    mMenuRno[3] = 0;
    mMenuRno[0] = 0;
    mMenuRno[1] = 0;
    uGUIBase* t0 = registerGUI(uGUIClanStatus::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    mpGUIMenu = t0;
    if (prio == 0xFFFFFFFFu) {
        return;
    }
    if (mpGUIMenu == nullptr) {
        return;
    }
    t0->mBasePointerPrio = prio;
}

nMenu::MENU_RET cMenuClanInfoManager::moveClanInfoManager() {
    moveMenu();
    setBusy(true);
    s32& baseRno = mMenuRno[CLAN_INFO_MANAGER_RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        if (isUseGUI()) {
            if (!uGUIClanStatusBase::Show(getGUI())) {
                break;
            }
        }
        baseRno = RNO_TAB_SELECT;
    case RNO_TAB_SELECT: {
        cMenuBase* pCurrentMenu = nullptr;
        switch (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT]) {
        case CLAN_INFO_MANAGER_TAB_INFO:
            pCurrentMenu = sMenu::getInstance()->getMenuClanInfoDisp();
            break;
        case CLAN_INFO_MANAGER_TAB_MEMBER:
            pCurrentMenu = sMenu::getInstance()->getMenuClanMemberList();
            break;
        case CLAN_INFO_MANAGER_TAB_HISTORY:
            pCurrentMenu = sMenu::getInstance()->getMenuClanHistory();
            break;
        }
        if (pCurrentMenu == nullptr || !pCurrentMenu->isBusy()) {
            updateCursorTab(mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT], CLAN_INFO_MANAGER_TAB_MAX);
        }
        s32& infoRno = mMenuRno[CLAN_INFO_MANAGER_RNO_INFO];
        s32& memberRno = mMenuRno[CLAN_INFO_MANAGER_RNO_MEMBER];
        s32& historyRno = mMenuRno[CLAN_INFO_MANAGER_RNO_HISTORY];
        switch (infoRno) {
        case TAB_MENU_RNO_INIT:
            if (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT] == CLAN_INFO_MANAGER_TAB_INFO) {
                infoRno = TAB_MENU_RNO_MOVE;
                sMenu::getInstance()->getMenuClanInfoDisp()->initClanInfoDisp(*mpClanParam, getGUI());
            }
            break;
        case TAB_MENU_RNO_MOVE:
            if (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT] == CLAN_INFO_MANAGER_TAB_INFO) {
                switch (sMenu::getInstance()->getMenuClanInfoDisp()->moveClanInfoDisp()) {
                case nMenu::MENU_RET_SUCCESS:
                case nMenu::MENU_RET_CANCEL:
                case nMenu::MENU_RET_EXIT:
                    return nMenu::MENU_RET_EXIT;
                }
            } else {
                sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanInfoDisp());
            }
            break;
        }
        switch (memberRno) {
        case TAB_MENU_RNO_INIT:
            if (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT] == CLAN_INFO_MANAGER_TAB_MEMBER) {
                memberRno = TAB_MENU_RNO_MOVE;
                const s32 clan_member_list_type = mMode == MODE_SEARCH ? cMenuClanMemberList::TYPE_SEARCH : cMenuClanMemberList::TYPE_NORMAL;
                sMenu::getInstance()->getMenuClanMemberList()->initClanMemberList(mpClanParam->m_ClanServerParam.m_unID, clan_member_list_type, nullptr, nullptr, nullptr);
            }
            break;
        case TAB_MENU_RNO_MOVE:
            if (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT] == CLAN_INFO_MANAGER_TAB_MEMBER) {
                switch (sMenu::getInstance()->getMenuClanMemberList()->moveClanMemberList()) {
                case nMenu::MENU_RET_SUCCESS:
                case nMenu::MENU_RET_CANCEL:
                case nMenu::MENU_RET_EXIT:
                    return nMenu::MENU_RET_EXIT;
                }
            } else {
                sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanMemberList());
            }
            break;
        }
        switch (historyRno) {
        case TAB_MENU_RNO_INIT:
            if (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT] == CLAN_INFO_MANAGER_TAB_HISTORY) {
                historyRno = TAB_MENU_RNO_MOVE;
                sMenu::getInstance()->getMenuClanHistory()->initClanHistory(getGUI());
            }
            break;
        case TAB_MENU_RNO_MOVE:
            if (mMenuCursor[CLAN_INFO_MANAGER_CURSOR_TAB_SELECT] == CLAN_INFO_MANAGER_TAB_HISTORY) {
                switch (sMenu::getInstance()->getMenuClanHistory()->moveClanHistory()) {
                case nMenu::MENU_RET_SUCCESS:
                case nMenu::MENU_RET_CANCEL:
                case nMenu::MENU_RET_EXIT:
                    return nMenu::MENU_RET_EXIT;
                }
            } else {
                sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuClanHistory());
            }
            break;
        }
        setBusy(pCurrentMenu != nullptr && pCurrentMenu->isBusy());
        break;
    }
    }
    return nMenu::MENU_RET_CONTINUE;
}

nMenu::MENU_RET cMenuClanInfoDisp::moveClanInfoDisp() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            if (mpClanParam == (&static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->mMyClanParam)) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanUpdate()) {
                    mMenuRno[0] = 2;
                    sMenu* t0 = sMenu::getInstance();
                    t0->mMenuGetMyClan.initMenu();
                    t0->mMenuGetMyClan.mMenuRno[0] = 0;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                mMenuRno[0] = 3;
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 1:
        {
            if (mpClanParam == (&static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->mMyClanParam)) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanUpdate()) {
                    mMenuRno[0] = 2;
                    sMenu* t0 = sMenu::getInstance();
                    t0->mMenuGetMyClan.initMenu();
                    t0->mMenuGetMyClan.mMenuRno[0] = 0;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                mMenuRno[0] = 3;
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 2:
        {
            sMenu* t1 = sMenu::getInstance();
            t1->mMenuGetMyClan.moveMenu();
            if (t1->mMenuGetMyClan.mMenuRno[0] != 2) {
                if (t1->mMenuGetMyClan.mMenuRno[0] == 1) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[288] != sNetworkExt::NET_STAT_SUCCESS) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[288] == sNetworkExt::NET_STAT_ERROR) {
                            t1->mMenuGetMyClan.mMenuRno[0] = 2;
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        mMenuRno[0] = 3;
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    if (t1->mMenuGetMyClan.mMenuRno[0] == 0) {
                        t1->mMenuGetMyClan.mMenuRno[0] = 1;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClan();
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            } else {
                if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 3:
        {
            if (!isCancel(5u)) {
                mBusyFlag = false;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuClanMemberList::initClanMemberList(u32 clanId, u32 type, nCharacterData::stCharacterName* pDstName, u32* pCharacterId, CommunityCharacterBaseInfoVec* pExcludeList) {
    initMenu();
    mMenuRno[CLAN_MEMBER_LIST_RNO_BASE] = MOVE_CLAN_MEMBER_LIST_RNO_INIT;
    mClanId = clanId;
    mType = type;
    mpDstName = pDstName;
    mpDstCharacterId = pCharacterId;
    mpExcludeList = pExcludeList;
    if (isMyClan()) {
        u32 listType = mType;
        mIsMyClan = true;
        if (listType == TYPE_GET_ONLY) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearMyClanMemberInfoList();
        }
        static_cast<sNetworkExt*>(sNetwork::getInstance())->updateCommunityMyInfo();
        mpMemberList = &static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanMemberListRef();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqUpdateCommunityCharacterStatus();
    } else {
        mIsMyClan = false;
        mpMemberList = nullptr;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanMemberInfoList();
    setupSupportList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanMemberMax(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanMemberMax(), 0);
    createList(getListLength());
    switch (type) {
    case TYPE_NORMAL:
    case TYPE_SEARCH:
        setRefGUI(sMenu::getInstance()->mClanInfoManager.getGUI(), true);
        break;
    case TYPE_RET_NAME:
        mpGUIMenu = registerGUI(uGUIClanMemberSelect::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        break;
    default:
        break;
    }
}

nMenu::MENU_RET cMenuClanMemberList::moveClanMemberList() {
    moveMenu();
    mBusyFlag = true;
    switch (mMenuRno[0]) {
        case 0:
        {
            if (mIsMyClan) {
                if (mType != 3) {
                    mMenuRno[0] = 4;
                    if (!isUseGUI()) {
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        mMenuRno[0] = 3;
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    mMenuRno[0] = 1;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                mMenuRno[0] = 1;
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanMemberList(mClanId);
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[289] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[289] != sNetworkExt::NET_STAT_ERROR) {
                    if (mType == 3) {
                        return nMenu::MENU_RET_SUCCESS;
                    } else {
                        nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES* t4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanMemberListPacket();
                        mpMemberList = &t4->m_MemberList;
                        createList(t4->m_MemberList.mLength);
                        if (!isUseGUI()) {
                            mMenuRno[0] = 4;
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            mMenuRno[0] = 3;
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    }
                } else {
                    mMenuRno[0] = 6;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            if (isUseGUI()) {
                if (mType > 1u) {
                    if (mType == 2) {
                        if (mpGUIMenu == nullptr) {
                            if (mpRefGUI == nullptr) {
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                if (!static_cast<uGUIClanStatusBase*>(mpRefGUI)->show()) {
                                    return nMenu::MENU_RET_CONTINUE;
                                } else {
                                    mMenuRno[0] = 4;
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            }
                        } else {
                            if (!static_cast<uGUIClanStatusBase*>(mpGUIMenu)->show()) {
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                mMenuRno[0] = 4;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        }
                    } else {
                        mMenuRno[0] = 4;
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    if (mpGUIMenu == nullptr) {
                        if (mpRefGUI == nullptr) {
                            mMenuRno[0] = 4;
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            static_cast<uGUIClanStatusBase*>(mpRefGUI)->updateMemberList();
                            mMenuRno[0] = 4;
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        static_cast<uGUIClanStatusBase*>(mpGUIMenu)->updateMemberList();
                        mMenuRno[0] = 4;
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            } else {
                mMenuRno[0] = 4;
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 4:
        {
            if (!mIsMyClan) {
                if (mpMemberList == nullptr) {
                    moveList(0u);
                    if (isCancel(5u)) {
                        return nMenu::MENU_RET_EXIT;
                    } else {
                        if (isDecideMenu(4u, 20u)) {
                            s32 index = getBaseListIndexNow();
                            if (index > -1) {
                                if (mType != 1) {
                                    MtObject* t2 = mpMemberList->mpArray[static_cast<unsigned int>(index)];
                                    if (mType == 2) {
                                        if (mpDstName == nullptr) {
                                            if (mpDstCharacterId == nullptr) {
                                                return nMenu::MENU_RET_SUCCESS;
                                            } else {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                return nMenu::MENU_RET_SUCCESS;
                                            }
                                        } else {
                                            CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                            snprintf(&mpDstName->mFirstName[0], 13ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr());
                                            snprintf(&mpDstName->mLastName[0], 9ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrLastName.ptr());
                                            if (mpDstCharacterId == nullptr) {
                                                return nMenu::MENU_RET_SUCCESS;
                                            } else {
                                                *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                return nMenu::MENU_RET_SUCCESS;
                                            }
                                        }
                                    } else {
                                        mMenuRno[0] = 5;
                                        if (!mIsMyClan) {
                                            CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                            (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(11, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                            sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                            return nMenu::MENU_RET_CONTINUE;
                                        } else {
                                            CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                            (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(10, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                            sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            mBusyFlag = false;
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    }
                } else {
                    moveList(mpMemberList->mLength);
                    if (isCancel(5u)) {
                        return nMenu::MENU_RET_EXIT;
                    } else {
                        if (isDecideMenu(4u, 20u)) {
                            s32 index = getBaseListIndexNow();
                            if (index > -1) {
                                if (mType != 1) {
                                    MtObject* t2 = mpMemberList->mpArray[static_cast<unsigned int>(index)];
                                    if (mType == 2) {
                                        if (mpDstName == nullptr) {
                                            if (mpDstCharacterId == nullptr) {
                                                return nMenu::MENU_RET_SUCCESS;
                                            } else {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                return nMenu::MENU_RET_SUCCESS;
                                            }
                                        } else {
                                            CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                            snprintf(&mpDstName->mFirstName[0], 13ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr());
                                            snprintf(&mpDstName->mLastName[0], 9ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrLastName.ptr());
                                            if (mpDstCharacterId == nullptr) {
                                                return nMenu::MENU_RET_SUCCESS;
                                            } else {
                                                *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                return nMenu::MENU_RET_SUCCESS;
                                            }
                                        }
                                    } else {
                                        mMenuRno[0] = 5;
                                        if (!mIsMyClan) {
                                            CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                            (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(11, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                            sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                            return nMenu::MENU_RET_CONTINUE;
                                        } else {
                                            CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                            (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(10, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                            sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            mBusyFlag = false;
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    }
                }
            } else {
                if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isClanMemberUpdate()) {
                    if (mpMemberList == nullptr) {
                        moveList(0u);
                        if (isCancel(5u)) {
                            return nMenu::MENU_RET_EXIT;
                        } else {
                            if (isDecideMenu(4u, 20u)) {
                                s32 index = getBaseListIndexNow();
                                if (index > -1) {
                                    if (mType != 1) {
                                        MtObject* t2 = mpMemberList->mpArray[static_cast<unsigned int>(index)];
                                        if (mType == 2) {
                                            if (mpDstName == nullptr) {
                                                if (mpDstCharacterId == nullptr) {
                                                    return nMenu::MENU_RET_SUCCESS;
                                                } else {
                                                    CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                    *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                    return nMenu::MENU_RET_SUCCESS;
                                                }
                                            } else {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                snprintf(&mpDstName->mFirstName[0], 13ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr());
                                                snprintf(&mpDstName->mLastName[0], 9ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrLastName.ptr());
                                                if (mpDstCharacterId == nullptr) {
                                                    return nMenu::MENU_RET_SUCCESS;
                                                } else {
                                                    *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                    return nMenu::MENU_RET_SUCCESS;
                                                }
                                            }
                                        } else {
                                            mMenuRno[0] = 5;
                                            if (!mIsMyClan) {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(11, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                                sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                                return nMenu::MENU_RET_CONTINUE;
                                            } else {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(10, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                                sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                mBusyFlag = false;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        }
                    } else {
                        moveList(mpMemberList->mLength);
                        if (isCancel(5u)) {
                            return nMenu::MENU_RET_EXIT;
                        } else {
                            if (isDecideMenu(4u, 20u)) {
                                s32 index = getBaseListIndexNow();
                                if (index > -1) {
                                    if (mType != 1) {
                                        MtObject* t2 = mpMemberList->mpArray[static_cast<unsigned int>(index)];
                                        if (mType == 2) {
                                            if (mpDstName == nullptr) {
                                                if (mpDstCharacterId == nullptr) {
                                                    return nMenu::MENU_RET_SUCCESS;
                                                } else {
                                                    CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                    *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                    return nMenu::MENU_RET_SUCCESS;
                                                }
                                            } else {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                snprintf(&mpDstName->mFirstName[0], 13ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr());
                                                snprintf(&mpDstName->mLastName[0], 9ul, "%s", static_cast<CDataClanMemberInfo*>(t2)->m_CharacterListElement.m_BaseInfo.m_CharacterName.m_wstrLastName.ptr());
                                                if (mpDstCharacterId == nullptr) {
                                                    return nMenu::MENU_RET_SUCCESS;
                                                } else {
                                                    *mpDstCharacterId = pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                                                    return nMenu::MENU_RET_SUCCESS;
                                                }
                                            }
                                        } else {
                                            mMenuRno[0] = 5;
                                            if (!mIsMyClan) {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(11, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                                sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                                return nMenu::MENU_RET_CONTINUE;
                                            } else {
                                                CDataClanMemberInfo* pMemberInfo = static_cast<CDataClanMemberInfo*>(t2);
                                                (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(10, pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                                sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                mBusyFlag = false;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        }
                    }
                } else {
                    if (mpMemberList == nullptr) {
                        createList(0u);
                    } else {
                        createList(mpMemberList->mLength);
                    }
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanMemberUpdate = false;
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 5:
        {
            nMenu::MENU_RET t0 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t0 == nMenu::MENU_RET_SUCCESS) {
                return nMenu::MENU_RET_EXIT;
            } else {
                if (t0 == nMenu::MENU_RET_EXIT) {
                    mMenuRno[0] = 4;
                    if (mpMemberList == nullptr) {
                        createList(0u);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        createList(mpMemberList->mLength);
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    if (t0 != nMenu::MENU_RET_CANCEL) {
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        mMenuRno[0] = 4;
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            }
            break;
        }
        case 6:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

nMenu::MENU_RET cMenuClanHistory::moveClanHistory() {
    moveMenu();
    setBusy(true);
    uGUIClanStatus* const clan_status = static_cast<uGUIClanStatus*>(getGUI());
    if (clan_status == nullptr) {
        return nMenu::MENU_RET_EXIT;
    }
    s32& baseRno = mMenuRno[CLAN_MEMBER_LIST_RNO_BASE];
    switch (baseRno) {
        case MOVE_CLAN_HISTORY_RNO_INIT:
            baseRno = MOVE_CLAN_HISTORY_RNO_REQ;
        case MOVE_CLAN_HISTORY_RNO_REQ:
            baseRno = MOVE_CLAN_HISTORY_RNO_WAIT;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanHistory();
            break;
        case MOVE_CLAN_HISTORY_RNO_WAIT:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CLAN_GET_HISTORY) == sNetworkExt::NET_STAT_REQ) {
                break;
            }
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CLAN_GET_HISTORY) == sNetworkExt::NET_STAT_ERROR) {
                baseRno = MOVE_CLAN_HISTORY_RNO_ERROR;
            } else {
                baseRno = MOVE_CLAN_HISTORY_RNO_LIST;
                const ClanHistoryElementVec& clan_history_list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanHistoryListRef();
                nMenuClanHistory::ListItems list_items(clan_history_list);
                clan_status->setHistoryListItems(list_items);
            }
            break;
        case MOVE_CLAN_HISTORY_RNO_LIST:
            if (isCancel(5)) {
                return nMenu::MENU_RET_EXIT;
            }
            setBusy(false);
            break;
        case MOVE_CLAN_HISTORY_RNO_ERROR:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanInfoManager::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuCreateClan::MyDTI::newInstance() const {
    return new (16u) cMenuCreateClan;
}

void cMenuCreateClan::initCreateClan() {
    initMenu();
    mMenuRno[0] = 0;
    nNet::resetClanParam(mClanParam);
}

nMenu::MENU_RET cMenuCreateClan::moveCreateClan() {
    moveMenu();
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            (sMenu::mpInstance)->mMenuSetClanName.cMenuSetClanName::initSetClanName(0, mClanParam.m_ClanUserParam.m_wstrName, mpGUIMenu);
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            nMenu::MENU_RET t0 = sMenu::getInstance()->mMenuSetClanName.moveSetClanName();
            if (t0 != nMenu::MENU_RET_CANCEL) {
                if (t0 == nMenu::MENU_RET_EXIT) {
                    mMenuRno[0] = 2;
                    (sMenu::mpInstance)->mMenuSetClanNickName.cMenuSetClanNickName::initSetClanNickName(0, mClanParam.m_ClanUserParam.m_wstrShortName, mpGUIMenu);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 2:
        {
            nMenu::MENU_RET t1 = sMenu::getInstance()->mMenuSetClanNickName.moveSetClanNickName();
            if (t1 == nMenu::MENU_RET_EXIT) {
                mMenuRno[0] = 3;
                sMenu::getInstance()->mMenuEditClan.initEditClan(0, mClanParam, static_cast<uGUIBase*>(nullptr));
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t1 == nMenu::MENU_RET_CANCEL) {
                    mMenuRno[0] = 1;
                    (sMenu::mpInstance)->mMenuSetClanName.cMenuSetClanName::initSetClanName(0, mClanParam.m_ClanUserParam.m_wstrName, mpGUIMenu);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 3:
        {
            nMenu::MENU_RET t2 = sMenu::getInstance()->mMenuEditClan.moveEditClan();
            switch (static_cast<unsigned int>(t2 - 1)) {
                case 0:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case 1:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case 2:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuSetClanName::initSetClanName(s32 setType, MtString& dstClanName, uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    mSetType = setType;
    snprintf(&mClanName[0], 13ul, "%s", dstClanName.ptr());
    mpDstClanName = &dstClanName;
    setupSupportMenu(3u, true, true);
    mpGUIMenu = registerGUI(uGUIClanEditInputName::DTI, (cMenuBase::DEFAULT_GUI_LINE) + 1u, cMenuBase::DEFAULT_GUI_GROUP);
    if (pRefGUI == nullptr) {
        return;
    }
    setGUIBasePointerPriority(pRefGUI->mBasePointerPrio - pRefGUI->mPointerPrioRange);
}

nMenu::MENU_RET cMenuSetClanName::moveSetClanName() {
    moveMenu();
    s32& baseRno = mMenuRno[SET_CLAN_NAME_RNO_BASE];
    switch (baseRno) {
        case MOVE_SET_CLAN_NAME_RNO_INIT:
            baseRno = MOVE_SET_CLAN_NAME_RNO_MENU;
        case MOVE_SET_CLAN_NAME_RNO_MENU:
            moveSupportMenu(-1);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    case SET_CLAN_NAME_NAME:
                        if (!sKeyboardInterface::getInstance()->isBusy()) {
                            baseRno = MOVE_SET_CLAN_NAME_RNO_NAME;
                            sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_ASCII, "", mClanName, 12);
                            sKeyboardInterface::getInstance()->requestOpenPad(0, nullptr);
                        }
                        break;
                    case SET_CLAN_NAME_DECIDE:
                        mpDstClanName->copy(mClanName);
                        return nMenu::MENU_RET_EXIT;
                    case SET_CLAN_NAME_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            } else if (isDecide()) {
                if (getMenuParts(-1).param == SET_CLAN_NAME_ERR_LENGTH) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 396), 1,
                        nullptr, nullptr, 0, 0, true);
                }
            }
            break;
        case MOVE_SET_CLAN_NAME_RNO_NAME:
            if (!sKeyboardInterface::getInstance()->isBusy()) {
                baseRno = MOVE_SET_CLAN_NAME_RNO_MENU;
                snprintf(mClanName, sizeof(mClanName), "%s", sKeyboardInterface::getInstance()->getResultText());
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuSetClanNickName::initSetClanNickName(s32 setType, MtString& dstClanNickName, uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    mSetType = setType;
    snprintf(&mClanNickName[0], 4ul, "%s", dstClanNickName.ptr());
    mpDstClanNickName = &dstClanNickName;
    setupSupportMenu(3u, true, true);
    mpGUIMenu = registerGUI(uGUIClanEditInputNickname::DTI, (cMenuBase::DEFAULT_GUI_LINE) + 1u, cMenuBase::DEFAULT_GUI_GROUP);
    if (pRefGUI == nullptr) {
        return;
    }
    setGUIBasePointerPriority(pRefGUI->mBasePointerPrio - pRefGUI->mPointerPrioRange);
}

nMenu::MENU_RET cMenuSetClanNickName::moveSetClanNickName() {
    moveMenu();
    s32& baseRno = mMenuRno[SET_CLAN_NICKNAME_RNO_BASE];
    switch (baseRno) {
        case MOVE_SET_CLAN_NICKNAME_RNO_INIT:
            baseRno = MOVE_SET_CLAN_NICKNAME_RNO_MENU;
        case MOVE_SET_CLAN_NICKNAME_RNO_MENU:
            moveSupportMenu(-1);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    case SET_CLAN_NICKNAME_NAME:
                        if (!sKeyboardInterface::getInstance()->isBusy()) {
                            baseRno = MOVE_SET_CLAN_NICKNAME_RNO_NAME;
                            sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_ASCII, "", mClanNickName, 3);
                            sKeyboardInterface::getInstance()->requestOpenPad(0, nullptr);
                        }
                        break;
                    case SET_CLAN_NICKNAME_DECIDE:
                        mpDstClanNickName->copy(mClanNickName);
                        return nMenu::MENU_RET_EXIT;
                    case SET_CLAN_NICKNAME_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            } else if (isDecide()) {
                if (getMenuParts(-1).param == SET_CLAN_NICKNAME_ERR_LENGTH) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
                        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 396), 1,
                        nullptr, nullptr, 0, 0, true);
                }
            }
            break;
        case MOVE_SET_CLAN_NICKNAME_RNO_NAME:
            if (!sKeyboardInterface::getInstance()->isBusy()) {
                baseRno = MOVE_SET_CLAN_NICKNAME_RNO_MENU;
                snprintf(mClanNickName, sizeof(mClanNickName), "%s", sKeyboardInterface::getInstance()->getResultText());
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

__attribute__((weak)) void cMenuEditClan::initEditClan(s32 editType, CClanParam& dstParam, uGUIBase* pRefGUI) {
    DDON_STUB("cMenuEditClan::initEditClan")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditClan::moveEditClan() {
    DDON_STUB("cMenuEditClan::moveEditClan")
    return {};
}

void cMenuCreateClan::exitMenu() {
    nNet::resetClanParam(mClanParam);
    this->cMenuBase::exitMenu();
}

MtObject* cMenuSetClanName::MyDTI::newInstance() const {
    return new (16u) cMenuSetClanName;
}

void cMenuSetClanName::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 1) {
        return;
    }
    if (strlen(&mClanName[0]) <= 1ul) {
        pParts->attr = 1;
        pParts->param = 1;
    }
}

MtObject* cMenuSetClanNickName::MyDTI::newInstance() const {
    return new (16u) cMenuSetClanNickName;
}

void cMenuSetClanNickName::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 1) {
        return;
    }
    if (strlen(&mClanNickName[0]) <= 1ul) {
        pParts->attr = 1;
        pParts->param = 1;
    }
}

MtObject* cMenuEditClanEmblem::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanEmblem;
}

nMenu::MENU_RET cMenuEditClanEmblem::moveEditClanEmblem() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] != 1) {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                moveSupportMenu(-1);
                if (!isCancel(5u)) {
                    if (isDecideMenu(4u, 20u)) {
                        s32 t0 = getMenuId(-1);
                        if (t0 == 5) {
                            if (mEmblem.mark == mpEmblem->mark) {
                                if (mEmblem.base == mpEmblem->base) {
                                    if ((mEmblem.baseMainColor == mpEmblem->baseMainColor) && (mEmblem.baseSubColor == mpEmblem->baseSubColor)) {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                }
                            }
                            resetDialogFlow(0u);
                            mMenuRno[0] = 2;
                        } else {
                            if (t0 == 4) {
                                *mpEmblem = mEmblem;
                                return nMenu::MENU_RET_EXIT;
                            }
                        }
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    if (mEmblem.mark == mpEmblem->mark) {
                        if (mEmblem.base == mpEmblem->base) {
                            if ((mEmblem.baseMainColor == mpEmblem->baseMainColor) && (mEmblem.baseSubColor == mpEmblem->baseSubColor)) {
                                return nMenu::MENU_RET_CANCEL;
                            }
                        }
                    }
                    resetDialogFlow(0u);
                    mMenuRno[0] = 2;
                }
            }
        } else {
            moveSupportMenu(-1);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 t0 = getMenuId(-1);
                    if (t0 == 5) {
                        if (mEmblem.mark == mpEmblem->mark) {
                            if (mEmblem.base == mpEmblem->base) {
                                if ((mEmblem.baseMainColor == mpEmblem->baseMainColor) && (mEmblem.baseSubColor == mpEmblem->baseSubColor)) {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                            }
                        }
                        resetDialogFlow(0u);
                        mMenuRno[0] = 2;
                    } else {
                        if (t0 == 4) {
                            *mpEmblem = mEmblem;
                            return nMenu::MENU_RET_EXIT;
                        }
                    }
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                if (mEmblem.mark == mpEmblem->mark) {
                    if (mEmblem.base == mpEmblem->base) {
                        if ((mEmblem.baseMainColor == mpEmblem->baseMainColor) && (mEmblem.baseSubColor == mpEmblem->baseSubColor)) {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    }
                }
                resetDialogFlow(0u);
                mMenuRno[0] = 2;
            }
        }
        return nMenu::MENU_RET_CONTINUE;
    } else {
        cMenuDialogFlow::RET t1 = moveDialogFlow();
        switch (t1) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t2 = getDialogFlow();
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 360u);
                MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t2->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t3, 1, t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice != 0) {
                    mMenuRno[0] = 1;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

void cMenuEditClanEmblem::exitMenu() {
    if (mpRefGUI != nullptr) {
        mpRefGUI->setStopAllContol(false);
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuEditClanMotto::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanMotto;
}

void cMenuEditClanMotto::initEditClanMotto(u32* pMotto, uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    cMenuSupportList* pList = setupSupportList(7u, 8u, 10u);
    if (pList != nullptr) {
        pList->addBelowMenu(8);
        pList->addBelowMenu(9);
        createList(7u);
    }
    mMotto = *pMotto;
    mpMotto = pMotto;
    setRefGUI(pRefGUI, true);
}

nMenu::MENU_RET cMenuEditClanMotto::moveEditClanMotto() {
    moveMenu();
    s32& baseRno = mMenuRno[EDIT_CLAN_MOTTO_RNO_BASE];
    switch (baseRno) {
        case MOVE_EDIT_CLAN_MOTTO_RNO_INIT:
            baseRno = MOVE_EDIT_CLAN_MOTTO_RNO_MENU;
        case MOVE_EDIT_CLAN_MOTTO_RNO_MENU:
            moveList(nNet::CLAN_MOTTO_MAX);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    default: {
                        u32 index = getClanMottoIndex(getListCursor());
                        if (index < nNet::CLAN_MOTTO_MAX) {
                            if (nNet::checkClanMotto(mMotto, index)) {
                                nNet::clearClanMotto(mMotto, index);
                            } else {
                                nNet::setClanMotto(mMotto, index);
                            }
                        }
                        break;
                    }
                    case EDIT_CLAN_MOTTO_DECIDE:
                        *mpMotto = mMotto;
                        return nMenu::MENU_RET_EXIT;
                    case EDIT_CLAN_MOTTO_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuEditClanDay::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanDay;
}

void cMenuEditClanDay::initEditClanDay(u32* pDay, uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    cMenuSupportList* pList = setupSupportList(5u, 4u, 6u);
    if (pList != nullptr) {
        pList->addBelowMenu(4);
        pList->addBelowMenu(5);
        createList(5u);
    }
    mDay = *pDay;
    mpDay = pDay;
    setRefGUI(pRefGUI, true);
}

nMenu::MENU_RET cMenuEditClanDay::moveEditClanDay() {
    moveMenu();
    s32& baseRno = mMenuRno[EDIT_CLAN_DAY_RNO_BASE];
    switch (baseRno) {
        case MOVE_EDIT_CLAN_DAY_RNO_INIT:
            baseRno = MOVE_EDIT_CLAN_DAY_RNO_MENU;
        case MOVE_EDIT_CLAN_DAY_RNO_MENU:
            moveList(nNet::CLAN_DAY_MAX);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    default: {
                        u32 index = getClanDayIndex(getListCursor());
                        if (index < nNet::CLAN_DAY_MAX) {
                            if (nNet::checkClanDay(mDay, index)) {
                                nNet::clearClanDay(mDay, index);
                            } else {
                                nNet::setClanDay(mDay, index);
                            }
                        }
                        break;
                    }
                    case EDIT_CLAN_DAY_DECIDE:
                        *mpDay = mDay;
                        return nMenu::MENU_RET_EXIT;
                    case EDIT_CLAN_DAY_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuEditClanHour::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanHour;
}

void cMenuEditClanHour::initEditClanHour(u32* pHour, uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    cMenuSupportList* pList = setupSupportList(5u, 4u, 6u);
    if (pList != nullptr) {
        pList->addBelowMenu(4);
        pList->addBelowMenu(5);
        createList(5u);
    }
    mHour = *pHour;
    mpHour = pHour;
    setRefGUI(pRefGUI, true);
}

nMenu::MENU_RET cMenuEditClanHour::moveEditClanHour() {
    moveMenu();
    s32& baseRno = mMenuRno[EDIT_CLAN_HOUR_RNO_BASE];
    switch (baseRno) {
        case MOVE_EDIT_CLAN_HOUR_RNO_INIT:
            baseRno = MOVE_EDIT_CLAN_HOUR_RNO_MENU;
        case MOVE_EDIT_CLAN_HOUR_RNO_MENU:
            moveList(nNet::CLAN_HOUR_MAX);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    default: {
                        u32 index = getClanHourIndex(getListCursor());
                        if (index < nNet::CLAN_HOUR_MAX) {
                            if (nNet::checkClanHour(mHour, index)) {
                                nNet::clearClanHour(mHour, index);
                            } else {
                                nNet::setClanHour(mHour, index);
                            }
                        }
                        break;
                    }
                    case EDIT_CLAN_HOUR_DECIDE:
                        *mpHour = mHour;
                        return nMenu::MENU_RET_EXIT;
                    case EDIT_CLAN_HOUR_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuEditClanFeature::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanFeature;
}

void cMenuEditClanFeature::initEditClanFeature(u32* pFeature, uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    cMenuSupportList* pList = setupSupportList(23u, 8u, 10u);
    if (pList != nullptr) {
        pList->addBelowMenu(8);
        pList->addBelowMenu(9);
        createList(23u);
    }
    mFeature = *pFeature;
    mpFeature = pFeature;
    setRefGUI(pRefGUI, true);
}

nMenu::MENU_RET cMenuEditClanFeature::moveEditClanFeature() {
    moveMenu();
    s32& baseRno = mMenuRno[EDIT_CLAN_FEATURE_RNO_BASE];
    switch (baseRno) {
        case MOVE_EDIT_CLAN_FEATURE_RNO_INIT:
            baseRno = MOVE_EDIT_CLAN_FEATURE_RNO_MENU;
        case MOVE_EDIT_CLAN_FEATURE_RNO_MENU:
            moveList(nNet::CLAN_FEATURE_MAX);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    default: {
                        u32 index = getClanFeatureIndex(getListCursor());
                        if (index < nNet::CLAN_FEATURE_MAX) {
                            if (nNet::checkClanFeature(mFeature, index)) {
                                nNet::clearClanFeature(mFeature, index);
                            } else {
                                nNet::setClanFeature(mFeature, index);
                            }
                        }
                        break;
                    }
                    case EDIT_CLAN_FEATURE_DECIDE:
                        *mpFeature = mFeature;
                        return nMenu::MENU_RET_EXIT;
                    case EDIT_CLAN_FEATURE_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuEditClanComment::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanComment;
}

nMenu::MENU_RET cMenuEditClanComment::moveEditClanComment() {
    moveMenu();
    s32& baseRno = mMenuRno[EDIT_CLAN_COMMENT_RNO_BASE];
    switch (baseRno) {
        case MOVE_EDIT_CLAN_COMMENT_RNO_INIT:
            if (isUseGUI()) {
                baseRno = MOVE_EDIT_CLAN_COMMENT_RNO_INPUT;
                sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", mClanComment, 72);
                sKeyboardInterface::getInstance()->requestOpenPad(0, nullptr);
            } else {
                baseRno = MOVE_EDIT_CLAN_COMMENT_RNO_MENU;
            }
            break;
        case MOVE_EDIT_CLAN_COMMENT_RNO_MENU:
            moveSupportMenu(-1);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    case EDIT_CLAN_COMMENT_INPUT:
                        if (!sKeyboardInterface::getInstance()->isBusy()) {
                            baseRno = MOVE_EDIT_CLAN_COMMENT_RNO_INPUT;
                            sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", mClanComment, 72);
                            sKeyboardInterface::getInstance()->requestOpenPad(0, nullptr);
                        }
                        break;
                    case EDIT_CLAN_COMMENT_DECIDE:
                        mpDstComment->copy(mClanComment);
                        return nMenu::MENU_RET_EXIT;
                    case EDIT_CLAN_COMMENT_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
        case MOVE_EDIT_CLAN_COMMENT_RNO_INPUT:
            if (!sKeyboardInterface::getInstance()->isBusy()) {
                baseRno = MOVE_EDIT_CLAN_COMMENT_RNO_MENU;
                snprintf(mClanComment, sizeof(mClanComment), "%s", sKeyboardInterface::getInstance()->getResultText());
            }
            if (isUseGUI() && baseRno != MOVE_EDIT_CLAN_COMMENT_RNO_INPUT) {
                if (mpDstComment != nullptr) {
                    mpDstComment->copy(mClanComment);
                }
                return nMenu::MENU_RET_EXIT;
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuEditClanMessage::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanMessage;
}

nMenu::MENU_RET cMenuEditClanMessage::moveEditClanMessage() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] != 1) {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                moveSupportMenu(-1);
                if (!isCancel(5u)) {
                    if (isDecideMenu(4u, 20u)) {
                        s32 t0 = getMenuId(-1);
                        if (t0 != 2) {
                            if (t0 == 1) {
                                snprintf(mpClanMessage, 217ul, "%s", &mClanMessage[0]);
                                return nMenu::MENU_RET_EXIT;
                            } else {
                                if (t0 == 0) {
                                    if (!sKeyboardInterface::getInstance()->isBusy()) {
                                        mMenuRno[0] = 2;
                                        sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", &mClanMessage[0], 72);
                                        sKeyboardInterface::getInstance()->requestOpenPad(0u, static_cast<cInputTextKeyboardHook*>(nullptr));
                                    }
                                }
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
        } else {
            moveSupportMenu(-1);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 t0 = getMenuId(-1);
                    if (t0 != 2) {
                        if (t0 == 1) {
                            snprintf(mpClanMessage, 217ul, "%s", &mClanMessage[0]);
                            return nMenu::MENU_RET_EXIT;
                        } else {
                            if (t0 == 0) {
                                if (!sKeyboardInterface::getInstance()->isBusy()) {
                                    mMenuRno[0] = 2;
                                    sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", &mClanMessage[0], 72);
                                    sKeyboardInterface::getInstance()->requestOpenPad(0u, static_cast<cInputTextKeyboardHook*>(nullptr));
                                }
                            }
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
        }
    } else {
        if (!sKeyboardInterface::getInstance()->isBusy()) {
            mMenuRno[0] = 1;
            snprintf(&mClanMessage[0], 217ul, "%s", &sKeyboardInterface::getInstance()->mOutputText_utf8[0]);
        }
        return nMenu::MENU_RET_CONTINUE;
    }
}

MtObject* cMenuEditClan::MyDTI::newInstance() const {
    return new (16u) cMenuEditClan;
}

bool cMenuEditClan::checkCancel() {
    bool is_open_dialog = false;
    if (mClanParamBackup.m_ClanUserParam.m_wstrName != mpClanParam->m_ClanUserParam.m_wstrName
        || mClanParamBackup.m_ClanUserParam.m_wstrShortName != mpClanParam->m_ClanUserParam.m_wstrShortName
        || mClanParamBackup.m_ClanUserParam.m_ucEmblemMarkType != mpClanParam->m_ClanUserParam.m_ucEmblemMarkType
        || mClanParamBackup.m_ClanUserParam.m_ucEmblemBaseType != mpClanParam->m_ClanUserParam.m_ucEmblemBaseType
        || mClanParamBackup.m_ClanUserParam.m_ucEmblemBaseMainColor != mpClanParam->m_ClanUserParam.m_ucEmblemBaseMainColor
        || mClanParamBackup.m_ClanUserParam.m_ucEmblemBaseSubColor != mpClanParam->m_ClanUserParam.m_ucEmblemBaseSubColor
        || mClanParamBackup.m_ClanUserParam.m_unMotto != mpClanParam->m_ClanUserParam.m_unMotto
        || mClanParamBackup.m_ClanUserParam.m_unActiveDays != mpClanParam->m_ClanUserParam.m_unActiveDays
        || mClanParamBackup.m_ClanUserParam.m_unActiveTime != mpClanParam->m_ClanUserParam.m_unActiveTime
        || mClanParamBackup.m_ClanUserParam.m_unCharacteristic != mpClanParam->m_ClanUserParam.m_unCharacteristic
        || mClanParamBackup.m_ClanUserParam.m_wstrComment != mpClanParam->m_ClanUserParam.m_wstrComment
        || mClanParamBackup.m_ClanUserParam.m_wstrBoardMessage != mpClanParam->m_ClanUserParam.m_wstrBoardMessage) {
        resetDialogFlow(0);
        is_open_dialog = true;
    }
    return is_open_dialog;
}

void cMenuEditClan::exitMenu() {
    nNet::resetClanParam(mClanParamBackup);
    this->cMenuBase::exitMenu();
}

void cMenuEditClan::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 10) {
        return;
    }
    if (mEditType != 0) {
        return;
    }
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        return;
    }
    pParts->attr = 1;
}

MtObject* cMenuClanInfoDisp::MyDTI::newInstance() const {
    return new (16u) cMenuClanInfoDisp;
}

void cMenuGetMyClan::initGetMyClan() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuGetMyClan::moveGetMyClan() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[288] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[288] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                }
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_EXIT;
            }
        } else {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClan();
            }
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

MtObject* cMenuClanList::MyDTI::newInstance() const {
    return new (16u) cMenuClanList;
}

void cMenuClanList::initClanList() {
    initMenu();
    mMenuRno[0] = 0;
    mSearchSetting.setDefaultData();
    mSearchSetting.initSearchFilter(4);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanSearchListPacket();
    cMenuSupportList* pList = setupSupportList(256u, 4u, 5u);
    if (pList != nullptr) {
        pList->addBelowMenu(4);
        createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchListPacket()->m_ClanList.mLength);
    }
    mIsSearchEnd = false;
    mpGUIMenu = registerGUI(uGUIClanSearch::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
}

nMenu::MENU_RET cMenuClanList::moveClanList() {
    moveMenu();
    s32& baseRno = mMenuRno[RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_SEARCH_FILTER;
        sMenu::getInstance()->getMenuSearchFilter()->initSearchFilter(cMenuSearchFilter::SEARCH_FILTER_TYPE_CLAN, mSearchSetting, nullptr, nullptr);
        setListCursor(getIndexFromMenuId(SEARCH_SETTING));
        break;
    case RNO_REQ:
        baseRno = RNO_WAIT;
        mSearchSetting.setSearchFilter(cMenuSearchFilter::SEARCH_FILTER_TYPE_CLAN);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanList();
        break;
    case RNO_WAIT:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_CLAN_LIST) == sNetworkExt::NET_STAT_REQ) {
            break;
        } else if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_CLAN_LIST) == sNetworkExt::NET_STAT_ERROR) {
            baseRno = RNO_LISTERROR;
        } else {
            baseRno = RNO_LIST;
            mIsSearchEnd = true;
            createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchResultListRef().length());
            MT_CHAR tmpMsg[10];
            snprintf(tmpMsg, sizeof(tmpMsg), "%d", getSortListCount());
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 64), 0, tmpMsg, nullptr, 0, 0, true);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 301);
        }
        break;
    case RNO_LIST:
        moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchResultListRef().length());
        if (isCancel(5)) {
            return nMenu::MENU_RET_EXIT;
        }
        if (isDecideMenu(4, 20)) {
            if (getMenuId(-1) == SEARCH_SETTING) {
                baseRno = RNO_SEARCH_FILTER;
                sMenu::getInstance()->getMenuSearchFilter()->initSearchFilter(cMenuSearchFilter::SEARCH_FILTER_TYPE_CLAN, mSearchSetting, nullptr, getGUI());
            } else {
                s32 index = getBaseListIndexNow();
                if (index >= 0) {
                    baseRno = RNO_SUB_MENU;
                    CClanSearchResult* pClanInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanSearchResultListRef()[index];
                    sMenu::getInstance()->getMenuSubMenu()->initSubMenu(cMenuSubMenu::SUB_MENU_TYPE_CLAN, pClanInfo->m_unClanID, cMenuSubMenu::SUB_MENU_MASTER_TYPE_CLAN, pClanInfo->m_wstrName.ptr(), nullptr, nullptr);
                    sMenu::getInstance()->getMenuSubMenu()->setBasePointerPrio(this);
                }
            }
        }
        break;
    case RNO_SEARCH_FILTER:
        switch (sMenu::getInstance()->getMenuSearchFilter()->moveSearchFilter()) {
        case nMenu::MENU_RET_EXIT:
            baseRno = RNO_REQ;
            break;
        case nMenu::MENU_RET_CANCEL:
            if (mIsSearchEnd) {
                baseRno = RNO_LIST;
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        break;
    case RNO_LISTERROR:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_EXIT;
        }
        break;
    case RNO_SUB_MENU:
        switch (sMenu::getInstance()->getMenuSubMenu()->moveSubMenu()) {
        case nMenu::MENU_RET_CANCEL:
        case nMenu::MENU_RET_EXIT:
            baseRno = RNO_LIST;
            break;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanSearchResultList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanApplyList::MyDTI::newInstance() const {
    return new (16u) cMenuClanApplyList;
}

MtObject* cMenuApplyClan::MyDTI::newInstance() const {
    return new (16u) cMenuApplyClan;
}

void cMenuApplyClan::initApplyClan(u32 clanId, MtString& clanName) {
    initMenu();
    mMenuRno[0] = 0;
    mClanId = clanId;
    mClanName = clanName;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuApplyClan::moveApplyClan() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0:
        baseRno = 1;
    case 1:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG:
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 76), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2),
                nullptr, nullptr, false);
            getDialogFlow()->setMsgAnalyzerWork(0, mClanName.ptr());
            break;
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice != 0) {
                return nMenu::MENU_RET_CANCEL;
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqJoinClan(mClanId);
            getDialogFlow()->setComWait(cNetGameServer::COM_REQ_JOIN_CLAN);
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 77), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            getDialogFlow()->setMsgAnalyzerWork(0, mClanName.ptr());
            uGUIBase* const clan_list_gui = sMenu::getInstance()->mMenuClanList.getGUI();
            if (clan_list_gui != nullptr) {
                uGUIClanSearchBase* const gui_clan_search_base = static_cast<uGUIClanSearchBase*>(clan_list_gui);
                rSoundRequest* const se_res = gui_clan_search_base->getSoundRes();
                if (se_res != nullptr) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(se_res, 2, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
                }
            }
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuApplyClan::exitMenu() {
    if (mClanName.value != nullptr) {
        if ("" != mClanName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mClanName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mClanName.value));
            }
            mClanName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuCancelApplyClan::MyDTI::newInstance() const {
    return new (16u) cMenuCancelApplyClan;
}

void cMenuCancelApplyClan::initCancelApplyClan(u32 reqId) {
    initMenu();
    mMenuRno[0] = 0;
    mReqId = reqId;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuCancelApplyClan::moveCancelApplyClan() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 78u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cancelJoinClan();
                        getDialogFlow()->setComWait(285);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 79u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 78u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cancelJoinClan();
                    getDialogFlow()->setComWait(285);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 79u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

void cMenuCancelApplyClan::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanJoinReqList::MyDTI::newInstance() const {
    return new (16u) cMenuClanJoinReqList;
}

MtObject* cMenuApproveClan::MyDTI::newInstance() const {
    return new (16u) cMenuApproveClan;
}

void cMenuApproveClan::initApproveClan(u32 type, u32 reqId, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mType = type;
    mReqId = reqId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuApproveClan::moveApproveClan() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case MOVE_APPROVE_CLAN_RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            s32 msgNo;
            if (mType == APPROVE_CLAN_TYPE_ALLOW) {
                msgNo = 80;
            } else {
                msgNo = 82;
            }
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), msgNo), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                if (mType == APPROVE_CLAN_TYPE_ALLOW) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->allowClan(mReqId);
                } else {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->denyClan(mReqId);
                }
                getDialogFlow()->setComWait(cNetGameServer::COM_ALLOW_CLAN);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            s32 msgNo;
            if (mType == APPROVE_CLAN_TYPE_ALLOW) {
                msgNo = 81;
            } else {
                msgNo = 83;
            }
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), msgNo), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuApproveClan::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuGetMyClan::MyDTI::newInstance() const {
    return new (16u) cMenuGetMyClan;
}

MtObject* cMenuGetClanDetail::MyDTI::newInstance() const {
    return new (16u) cMenuGetClanDetail;
}

void cMenuGetClanDetail::initGetClanDetail(u32 clanId, CClanParam& dstParam) {
    initMenu();
    mMenuRno[0] = 0;
    mClanId = clanId;
    if (clanId != 0) {
        if (clanId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId()) {
            mIsMyClan = true;
        } else {
            mIsMyClan = false;
        }
    } else {
        mIsMyClan = true;
    }
    mpClanParam = &dstParam;
}

nMenu::MENU_RET cMenuGetClanDetail::moveGetClanDetail() {
    moveMenu();
    s32& baseRno = mMenuRno[GET_CLAN_DETAIL_RNO_BASE];
    switch (baseRno) {
    case MOVE_GET_CLAN_DETAIL_RNO_INIT:
        baseRno = MOVE_GET_CLAN_DETAIL_RNO_REQ_WAIT;
        if (mIsMyClan) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClan();
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanInfo(mClanId);
        }
        break;
    case MOVE_GET_CLAN_DETAIL_RNO_REQ_WAIT: {
        s32 waitId = cNetGameServer::COM_GET_MY_CLAN;
        if (mIsMyClan == false) {
            waitId = cNetGameServer::COM_GET_CLAN_INFO;
        }
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(waitId)) {
        case sNetworkExt::NET_STAT_SUCCESS:
            if (mIsMyClan) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyClanParam(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClanParamRef(), *mpClanParam);
            } else {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyClanParam(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanParamRef(), *mpClanParam);
            }
            return nMenu::MENU_RET_EXIT;
        case sNetworkExt::NET_STAT_ERROR:
            return nMenu::MENU_RET_CANCEL;
        }
        break;
    }
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuGetClanBaseInfo::MyDTI::newInstance() const {
    return new (16u) cMenuGetClanBaseInfo;
}

void cMenuGetClanBaseInfo::initGetClanBaseInfo() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuGetClanBaseInfo::moveGetClanBaseInfo() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[308] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[308] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                }
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_EXIT;
            }
        } else {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseInfo();
            }
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

MtObject* cMenuClanMemberList::MyDTI::newInstance() const {
    return new (16u) cMenuClanMemberList;
}

bool cMenuClanMemberList::isMyClan() {
    if (mClanId != 0) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
            u32 t0 = mClanId;
            if (t0 != static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId()) {
                return false;
            } else {
                return true;
            }
        } else {
            return false;
        }
    } else {
        return true;
    }
}

void cMenuClanMemberList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (mpMemberList == nullptr || mType != 2 || mpExcludeList == nullptr) {
        return;
    }
    cMenuSupportList* pList = static_cast<cMenuSupportList*>(pMenu);
    s32 listIndex = pList->getBaseListIndexFromMenuId(menuId);
    if (listIndex < 0) {
        return;
    }
    CDataClanMemberInfo* pMemberInfo = (*mpMemberList)[listIndex];
    for (u32 i = 0; i < mpExcludeList->length(); i++) {
        CDataCommunityCharacterBaseInfo* pInfo = (*mpExcludeList)[i];
        if (pMemberInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID == pInfo->m_unCharacterID) {
            pParts->attr = 1;
            return;
        }
    }
}

void cMenuClanMemberList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanMemberInfoList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanHistory::MyDTI::newInstance() const {
    return new (16u) cMenuClanHistory;
}

void cMenuClanHistory::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanHistoryList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuQuitClan::MyDTI::newInstance() const {
    return new (16u) cMenuQuitClan;
}

void cMenuQuitClan::initQuitClan() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuQuitClan::moveQuitClan() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 84u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->quitClan();
                        getDialogFlow()->setComWait(290);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 85u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_ERROR:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 84u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->quitClan();
                    getDialogFlow()->setComWait(290);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 85u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_ERROR:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

MtObject* cMenuClanExpelMember::MyDTI::newInstance() const {
    return new (16u) cMenuClanExpelMember;
}

void cMenuClanExpelMember::initClanExpelMember(u32 memberId, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mMemberId = memberId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuClanExpelMember::moveClanExpelMember() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_DLG_FLOW;
    case RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 186), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->expelClanMember(mMemberId);
                getDialogFlow()->setComWait(cNetGameServer::COM_CLAN_EXPEL_MEMBER);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 187), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_ERROR:
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanExpelMember::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanChangeMaster::MyDTI::newInstance() const {
    return new (16u) cMenuClanChangeMaster;
}

void cMenuClanChangeMaster::initClanChangeMaster(u32 memberId, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mMemberId = memberId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuClanChangeMaster::moveClanChangeMaster() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_DLG_FLOW;
    case RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 188), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeClanMaster(mMemberId);
                getDialogFlow()->setComWait(cNetGameServer::COM_CLAN_CHANGE_MASTER);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 189), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_ERROR:
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanChangeMaster::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanSetMemberRank::MyDTI::newInstance() const {
    return new (16u) cMenuClanSetMemberRank;
}

void cMenuClanSetMemberRank::initClanSetMemberRank(u32 memberId, s32 rank, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mMemberId = memberId;
    mRank = rank;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuClanSetMemberRank::moveClanSetMemberRank() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_DLG_FLOW;
    case RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            switch (mRank) {
            case 2:
                getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 190), 1,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
                break;
            case 3:
                getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 191), 1,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
                break;
            default:
                return nMenu::MENU_RET_CANCEL;
            }
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                getDialogFlow()->setComWait(cNetGameServer::COM_CLAN_SET_MEMBER_RANK);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            switch (mRank) {
            case 2:
                getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 193), 0,
                    nullptr, nullptr, nullptr, nullptr, false);
                break;
            case 3:
                getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 192), 0,
                    nullptr, nullptr, nullptr, nullptr, false);
                break;
            default:
                return nMenu::MENU_RET_CANCEL;
            }
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_ERROR:
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanSetMemberRank::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanScoutEntry::MyDTI::newInstance() const {
    return new (16u) cMenuClanScoutEntry;
}

void cMenuClanScoutEntry::initClanScoutEntry() {
    static const s32 menuList[9] = {
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        8,
        9,
    };
    initMenu();
    mMenuRno[0] = 0;
    nNet::resetClanScoutEntryParam(mEntryParam);
    setupSupportMenu(10u, false, true);
    createMenuListTbl(menuList, 9u);
    mpGUIMenu = registerGUI(uGUIClanScoutEntry::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanScoutEntry::moveClanScoutEntry() {
    DDON_STUB("cMenuClanScoutEntry::moveClanScoutEntry")
    return {};
}

nMenu::MENU_RET cMenuEditClanEntryComment::moveEditClanEntryComment() {
    moveMenu();
    s32& baseRno = mMenuRno[EDIT_CLAN_ENTRY_COMMENT_RNO_BASE];
    switch (baseRno) {
        case MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_INIT:
            baseRno = MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_MENU;
        case MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_MENU:
            moveSupportMenu(-1);
            if (isCancel(5)) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                    case EDIT_CLAN_ENTRY_COMMENT_INPUT:
                        if (!sKeyboardInterface::getInstance()->isBusy()) {
                            baseRno = MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_INPUT;
                            sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "Clan Entry Comment", mClanEntryComment, 67);
                            sKeyboardInterface::getInstance()->requestOpenPad(0, nullptr);
                        }
                        break;
                    case EDIT_CLAN_ENTRY_COMMENT_DECIDE:
                        mpDstComment->copy(mClanEntryComment);
                        return nMenu::MENU_RET_EXIT;
                    case EDIT_CLAN_ENTRY_COMMENT_CANCEL:
                        return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
        case MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_INPUT:
            if (!sKeyboardInterface::getInstance()->isBusy()) {
                baseRno = MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_MENU;
                snprintf(mClanEntryComment, sizeof(mClanEntryComment), "%s", sKeyboardInterface::getInstance()->getResultText());
            }
            if (isUseGUI() && baseRno == MOVE_EDIT_CLAN_ENTRY_COMMENT_RNO_MENU && mpDstComment != nullptr) {
                mpDstComment->copy(mClanEntryComment);
                return nMenu::MENU_RET_EXIT;
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuEditClanEntryComment::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanEntryComment;
}

MtObject* cMenuCancelClanScoutEntry::MyDTI::newInstance() const {
    return new (16u) cMenuCancelClanScoutEntry;
}

void cMenuCancelClanScoutEntry::initCancelClanScoutEntry() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuCancelClanScoutEntry::moveCancelClanScoutEntry() {
    moveMenu();
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 267u);
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
            reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 0, t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    s32 choice = mpGUISystemMsg->getChoicePos(-1);
                    if (mpGUISystemMsg != nullptr) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        if (choice == 0) {
                            mMenuRno[0] = 2;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqClanScoutEntryCancel();
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    } else {
                        if (choice == 0) {
                            mMenuRno[0] = 2;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqClanScoutEntryCancel();
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[297] == sNetworkExt::NET_STAT_ERROR) {
                mMenuRno[0] = 3;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[297] == sNetworkExt::NET_STAT_SUCCESS) {
                    mMenuRno[0] = 4;
                    reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 268u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 3:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_CANCEL;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 4:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                    return nMenu::MENU_RET_EXIT;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuCancelClanScoutEntry::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanScoutEntryList::MyDTI::newInstance() const {
    return new (16u) cMenuClanScoutEntryList;
}

void cMenuClanScoutEntryList::initClanScoutEntryList() {
    initMenu();
    mMenuRno[0] = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanScoutEntryList();
    setupSupportList(256u, 10u, 0u);
    mpGUIMenu = registerGUI(uGUIClanScout::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
}

nMenu::MENU_RET cMenuClanScoutEntryList::moveClanScoutEntryList() {
    moveMenu();
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->searchClanScoutEntry();
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[298] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[298] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 5;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 3;
                    createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanScoutEntryListPacket()->m_SearchResult.mLength);
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanScoutEntryListPacket()->m_SearchResult.mLength);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    s32 index = getBaseListIndexNow();
                    if (index > -1) {
                        mMenuRno[0] = 4;
                        CDataClanScoutEntrySearchResult* pScoutEntry = static_cast<CDataClanScoutEntrySearchResult*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanScoutEntryListPacket()->m_SearchResult.mpArray[static_cast<unsigned int>(index)]);
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(12, pScoutEntry);
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        case 4:
        {
            if ((sMenu::getInstance()->mMenuSubMenu.moveSubMenu() & -2) == 2) {
                mMenuRno[0] = 3;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 5:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuClanScoutEntryList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanScoutEntryList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuGetMyScoutEntry::MyDTI::newInstance() const {
    return new (16u) cMenuGetMyScoutEntry;
}

void cMenuGetMyScoutEntry::initGetMyScoutEntry() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuGetMyScoutEntry::moveGetMyScoutEntry() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[299] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[299] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                }
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_EXIT;
            }
        } else {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClanScoutEntry();
            }
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

MtObject* cMenuInviteClan::MyDTI::newInstance() const {
    return new (16u) cMenuInviteClan;
}

void cMenuInviteClan::initInviteClan(u32 entryId, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mEntryId = entryId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuInviteClan::moveInviteClan() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_DLG_FLOW;
    case RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 87), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->inviteClan(mEntryId);
                getDialogFlow()->setComWait(cNetGameServer::COM_INVITE_CLAN);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 88), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_ERROR:
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuInviteClan::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuCancelInviteClan::MyDTI::newInstance() const {
    return new (16u) cMenuCancelInviteClan;
}

void cMenuCancelInviteClan::initCancelInviteClan(u32 inviteId) {
    initMenu();
    mMenuRno[0] = 0;
    mInviteId = inviteId;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuCancelInviteClan::moveCancelInviteClan() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 89u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cancelInviteClan(mInviteId);
                        getDialogFlow()->setComWait(302);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 90u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_ERROR:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 89u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cancelInviteClan(mInviteId);
                    getDialogFlow()->setComWait(302);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 90u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_ERROR:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

void cMenuCancelInviteClan::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanInvitedList::MyDTI::newInstance() const {
    return new (16u) cMenuClanInvitedList;
}

MtObject* cMenuApproveInvitedClan::MyDTI::newInstance() const {
    return new (16u) cMenuApproveInvitedClan;
}

void cMenuApproveInvitedClan::initApproveInvitedClan(u32 type, u32 inviteId, MtString& clanName) {
    initMenu();
    mMenuRno[0] = 0;
    mType = type;
    mInvitedId = inviteId;
    mClanName = clanName;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuApproveInvitedClan::moveApproveInvitedClan() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    if (mType != 0) {
                        cMenuDialogFlow* t1 = getDialogFlow();
                        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 93u);
                        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                        t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        cMenuDialogFlow* t1 = getDialogFlow();
                        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 91u);
                        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                        t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        if (mType != 0) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->denyInvitedClan(mInvitedId);
                            getDialogFlow()->setComWait(304);
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->allowInvitedClan(mInvitedId);
                            getDialogFlow()->setComWait(304);
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    if (mType == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsApplyClan = true;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsClanScoutEntry = false;
                        cMenuDialogFlow* t4 = getDialogFlow();
                        t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 77u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        cMenuDialogFlow* t4 = getDialogFlow();
                        t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 94u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_ERROR:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                if (mType != 0) {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 93u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 91u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    if (mType != 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->denyInvitedClan(mInvitedId);
                        getDialogFlow()->setComWait(304);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->allowInvitedClan(mInvitedId);
                        getDialogFlow()->setComWait(304);
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                if (mType == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsApplyClan = true;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsClanScoutEntry = false;
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 77u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 94u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_ERROR:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

void cMenuApproveInvitedClan::exitMenu() {
    if (mClanName.value != nullptr) {
        if ("" != mClanName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mClanName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mClanName.value));
            }
            mClanName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanInviteList::MyDTI::newInstance() const {
    return new (16u) cMenuClanInviteList;
}

void cMenuClanInviteList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanInviteList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanDirectInvitedList::MyDTI::newInstance() const {
    return new (16u) cMenuClanDirectInvitedList;
}

MtObject* cMenuClanDirectInvite::MyDTI::newInstance() const {
    return new (16u) cMenuClanDirectInvite;
}

void cMenuClanDirectInvite::initClanDirectInvite(u32 characterId, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mCharacterId = characterId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuClanDirectInvite::moveClanDirectInvite() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 467), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->inviteClanDirect(mCharacterId);
                getDialogFlow()->setComWait(cNetGameServer::COM_CLAN_INVITE_DIRECT);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 468), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanDirectInvite::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanApproveDirectInvite::MyDTI::newInstance() const {
    return new (16u) cMenuClanApproveDirectInvite;
}

void cMenuClanApproveDirectInvite::initClanApproveDirectInvite(u32 type, u32 clanId, MtString& clanName) {
    initMenu();
    mMenuRno[0] = 0;
    mType = type;
    mClanId = clanId;
    mClanName = clanName;
    if (mType != 0) {
        setupDialogFlow(2u);
    } else {
        setupDialogFlow(3u);
    }
}

nMenu::MENU_RET cMenuClanApproveDirectInvite::moveClanApproveDirectInvite() {
    moveMenu();
    if (mMenuRno[0] == 0) {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                if (mType != 0) {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 93u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 91u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    if (mType != 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->removeClanDirectInvitedInfo(mClanId);
                        getDialogFlow()->pushFlow();
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->allowInviteClanDirect(mClanId);
                        getDialogFlow()->setComWait(307);
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                if (mType != 0) {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 94u), 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 92u), 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mClanName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_EXIT:
            {
                return nMenu::MENU_RET_EXIT;
            }
            case cMenuDialogFlow::RET_DLG_NULL:
            {
                return nMenu::MENU_RET_CANCEL;
            }
            default:
            {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    } else {
        return nMenu::MENU_RET_CONTINUE;
    }
}

void cMenuClanApproveDirectInvite::exitMenu() {
    if (mClanName.value != nullptr) {
        if ("" != mClanName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mClanName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mClanName.value));
            }
            mClanName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuClanAuthority::MyDTI::newInstance() const {
    return new (16u) cMenuClanAuthority;
}

void cMenuClanAuthority::initClanAuthority(u32 memberId, MtString& charFirstName, MtString& charLastName, u32 rank, u32 permission, bool change) {
    initMenu();
    mMenuRno[CLAN_AUTHORITY_BASE] = RNO_DLG_FLOW;
    mMemberId = memberId;
    mRank = rank;
    mPermission = permission;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    mChange = change;
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader() && mRank == 1) {
        mChange = false;
    }
    mpGUIMenu = registerGUI(uGUIPopFilter::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    uGUIPopFilter* pGUI = static_cast<uGUIPopFilter*>(mpGUIMenu);
    if (pGUI != nullptr) {
        pGUI->setWindowTitle("クランの権限設定");
        pGUI->addCheckBox(4, (mPermission >> nClan::CLAN_PERMISSION_SCOUT_ENTRY_INVITE) & 1, 1, uGUIPopFilter::TITLE_U);
        pGUI->addCheckBox(5, (mPermission >> nClan::CLAN_PERMISSION_JOIN_REQUEST_OK) & 1, -1, uGUIPopFilter::TITLE_U);
        pGUI->addCheckBox(6, (mPermission >> nClan::CLAN_PERMISSION_INVITE) & 1, -1, uGUIPopFilter::TITLE_U);
        pGUI->addCheckBox(7, (mPermission >> nClan::CLAN_PERMISSION_SHOP_BUY) & 1, 2, uGUIPopFilter::TITLE_U);
        if (mRank != 1) {
            pGUI->addCheckBox(8, rank == 2, 3, uGUIPopFilter::TITLE_U);
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader()) {
                pGUI->setReferenceEnable(FILTER_SUBMASTER, false);
            }
        }
        if (!mChange) {
            pGUI->setReferenceEnable(FILTER_INVITE, false);
            pGUI->setReferenceEnable(FILTER_JOINT, false);
            pGUI->setReferenceEnable(FILTER_DIRECT_INVITE, false);
            pGUI->setReferenceEnable(FILTER_POINT, false);
            pGUI->setDecideEnable(false);
        }
    }
}

nMenu::MENU_RET cMenuClanAuthority::moveClanAuthority() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0: {
        if (mpGUIMenu != nullptr) {
            if (mpGUIMenu->getResult() != uGUIBase::RESULT_EXIT) {
                break;
            }
            uGUIPopFilter* pGUI = static_cast<uGUIPopFilter*>(mpGUIMenu);
            if (!pGUI->isDecide()) {
                return nMenu::MENU_RET_CANCEL;
            }
            s32 param = 0;
            for (u32 i = 0; i < 5; ++i) {
                s32 ret = pGUI->getParam(i);
                if (ret > 0) {
                    param |= ret << i;
                }
            }
            if (param & (1 << 0)) {
                mPermission |= 1 << nClan::CLAN_PERMISSION_SCOUT_ENTRY_INVITE;
            } else {
                mPermission &= ~(1 << nClan::CLAN_PERMISSION_SCOUT_ENTRY_INVITE);
            }
            if (param & (1 << 1)) {
                mPermission |= 1 << nClan::CLAN_PERMISSION_JOIN_REQUEST_OK;
            } else {
                mPermission &= ~(1 << nClan::CLAN_PERMISSION_JOIN_REQUEST_OK);
            }
            if (param & (1 << 2)) {
                mPermission |= 1 << nClan::CLAN_PERMISSION_INVITE;
            } else {
                mPermission &= ~(1 << nClan::CLAN_PERMISSION_INVITE);
            }
            if (param & (1 << 3)) {
                mPermission |= 1 << nClan::CLAN_PERMISSION_SHOP_BUY;
            } else {
                mPermission &= ~(1 << nClan::CLAN_PERMISSION_SHOP_BUY);
            }
            if (mRank != 1) {
                if (param & (1 << 4)) {
                    mRank = 2;
                    mPermission |= 1 << nClan::CLAN_PERMISSION_POSITION_SET;
                } else {
                    mRank = 3;
                    mPermission &= ~(1 << nClan::CLAN_PERMISSION_POSITION_SET);
                }
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setClanMemberRank(mMemberId, mRank, mPermission);
        }
        baseRno = 1;
        break;
    }
    case 1:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CLAN_SET_MEMBER_RANK)) {
        case sNetworkExt::NET_STAT_SUCCESS:
            return nMenu::MENU_RET_EXIT;
        case sNetworkExt::NET_STAT_ERROR:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuClanAuthority::exitMenu() {
    this->cMenuBase::exitMenu();
}

const MtDTI& cMenuClanApplyManager::getDTI() const {
    return cMenuClanApplyManager::DTI;
}

const MtDTI& cMenuClanInfoManager::getDTI() const {
    return cMenuClanInfoManager::DTI;
}

const MtDTI& cMenuCreateClan::getDTI() const {
    return cMenuCreateClan::DTI;
}

const MtDTI& cMenuSetClanName::getDTI() const {
    return cMenuSetClanName::DTI;
}

const MtDTI& cMenuSetClanNickName::getDTI() const {
    return cMenuSetClanNickName::DTI;
}

const MtDTI& cMenuEditClanEmblem::getDTI() const {
    return cMenuEditClanEmblem::DTI;
}

const MtDTI& cMenuEditClan::getDTI() const {
    return cMenuEditClan::DTI;
}

const MtDTI& cMenuClanList::getDTI() const {
    return cMenuClanList::DTI;
}

const MtDTI& cMenuApplyClan::getDTI() const {
    return cMenuApplyClan::DTI;
}

const MtDTI& cMenuCancelApplyClan::getDTI() const {
    return cMenuCancelApplyClan::DTI;
}

const MtDTI& cMenuApproveClan::getDTI() const {
    return cMenuApproveClan::DTI;
}

const MtDTI& cMenuClanMemberList::getDTI() const {
    return cMenuClanMemberList::DTI;
}

const MtDTI& cMenuClanHistory::getDTI() const {
    return cMenuClanHistory::DTI;
}

const MtDTI& cMenuClanExpelMember::getDTI() const {
    return cMenuClanExpelMember::DTI;
}

const MtDTI& cMenuClanChangeMaster::getDTI() const {
    return cMenuClanChangeMaster::DTI;
}

const MtDTI& cMenuClanSetMemberRank::getDTI() const {
    return cMenuClanSetMemberRank::DTI;
}

const MtDTI& cMenuCancelClanScoutEntry::getDTI() const {
    return cMenuCancelClanScoutEntry::DTI;
}

const MtDTI& cMenuClanScoutEntryList::getDTI() const {
    return cMenuClanScoutEntryList::DTI;
}

const MtDTI& cMenuInviteClan::getDTI() const {
    return cMenuInviteClan::DTI;
}

const MtDTI& cMenuCancelInviteClan::getDTI() const {
    return cMenuCancelInviteClan::DTI;
}

const MtDTI& cMenuApproveInvitedClan::getDTI() const {
    return cMenuApproveInvitedClan::DTI;
}

const MtDTI& cMenuClanInviteList::getDTI() const {
    return cMenuClanInviteList::DTI;
}

const MtDTI& cMenuClanDirectInvite::getDTI() const {
    return cMenuClanDirectInvite::DTI;
}

const MtDTI& cMenuClanApproveDirectInvite::getDTI() const {
    return cMenuClanApproveDirectInvite::DTI;
}

const MtDTI& cMenuClanAuthority::getDTI() const {
    return cMenuClanAuthority::DTI;
}

const MtDTI& cMenuClanDirectInvitedList::getDTI() const {
    return cMenuClanDirectInvitedList::DTI;
}

const MtDTI& cMenuClanInvitedList::getDTI() const {
    return cMenuClanInvitedList::DTI;
}

const MtDTI& cMenuGetMyScoutEntry::getDTI() const {
    return cMenuGetMyScoutEntry::DTI;
}

const MtDTI& cMenuEditClanEntryComment::getDTI() const {
    return cMenuEditClanEntryComment::DTI;
}

const MtDTI& cMenuClanScoutEntry::getDTI() const {
    return cMenuClanScoutEntry::DTI;
}

const MtDTI& cMenuQuitClan::getDTI() const {
    return cMenuQuitClan::DTI;
}

u32 nMenuClanHistory::ListItems::getItemNum() const {
    return mClanHistoryList.mLength;
}

u64 nMenuClanHistory::ListItems::getDate(u32 itemIndex) const {
    return this->getElement(itemIndex).m_llDate;
}

u8 nMenuClanHistory::ListItems::getHistoryType(u32 itemIndex) const {
    return this->getElement(itemIndex).m_ucType;
}

MT_CTSTR nMenuClanHistory::ListItems::getFirstName(u32 itemIndex) const {
    return this->getElement(itemIndex).m_CharacterName.m_wstrFirstName.ptr();
}

MT_CTSTR nMenuClanHistory::ListItems::getLastName(u32 itemIndex) const {
    return this->getElement(itemIndex).m_CharacterName.m_wstrLastName.ptr();
}

u32 nMenuClanHistory::ListItems::getParam1(u32 itemIndex) const {
    return this->getElement(itemIndex).m_unValue1;
}

u32 nMenuClanHistory::ListItems::getParam2(u32 itemIndex) const {
    return this->getElement(itemIndex).m_unValue2;
}

u32 nMenuClanHistory::ListItems::getParam3(u32 itemIndex) const {
    return this->getElement(itemIndex).m_unValue3;
}

MT_CTSTR nMenuClanHistory::ListItems::getFreeText(u32 itemIndex) const {
    return this->getElement(itemIndex).m_wstrFreeText.ptr();
}

nMenuClanHistory::ListItems::ListItems(const ClanHistoryElementVec& clanHistoryList) : mClanHistoryList(clanHistoryList), mDummyElement(0, 0, CCharacterName("", ""), 0, 0, 0, "") {
}

const MtDTI& cMenuGetClanBaseInfo::getDTI() const {
    return cMenuGetClanBaseInfo::DTI;
}

const MtDTI& cMenuGetClanDetail::getDTI() const {
    return cMenuGetClanDetail::DTI;
}

const MtDTI& cMenuGetMyClan::getDTI() const {
    return cMenuGetMyClan::DTI;
}

const MtDTI& cMenuClanJoinReqList::getDTI() const {
    return cMenuClanJoinReqList::DTI;
}

const MtDTI& cMenuClanApplyList::getDTI() const {
    return cMenuClanApplyList::DTI;
}

const MtDTI& cMenuClanInfoDisp::getDTI() const {
    return cMenuClanInfoDisp::DTI;
}

const MtDTI& cMenuEditClanMessage::getDTI() const {
    return cMenuEditClanMessage::DTI;
}

const MtDTI& cMenuEditClanComment::getDTI() const {
    return cMenuEditClanComment::DTI;
}

const MtDTI& cMenuEditClanFeature::getDTI() const {
    return cMenuEditClanFeature::DTI;
}

const MtDTI& cMenuEditClanHour::getDTI() const {
    return cMenuEditClanHour::DTI;
}

const MtDTI& cMenuEditClanDay::getDTI() const {
    return cMenuEditClanDay::DTI;
}

const MtDTI& cMenuEditClanMotto::getDTI() const {
    return cMenuEditClanMotto::DTI;
}

inline cMenuClanApplyManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanApplyManager::MyDTI cMenuClanApplyManager::DTI("cMenuClanApplyManager", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuClanInfoManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInfoManager::MyDTI cMenuClanInfoManager::DTI("cMenuClanInfoManager", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuCreateClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCreateClan::MyDTI cMenuCreateClan::DTI("cMenuCreateClan", &::cMenuBase::DTI, 440ul, 0u, 0u);

inline cMenuSetClanName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetClanName::MyDTI cMenuSetClanName::DTI("cMenuSetClanName", &::cMenuBase::DTI, 208ul, 0u, 0u);

inline cMenuSetClanNickName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetClanNickName::MyDTI cMenuSetClanNickName::DTI("cMenuSetClanNickName", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEditClanEmblem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanEmblem::MyDTI cMenuEditClanEmblem::DTI("cMenuEditClanEmblem", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEditClanMotto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanMotto::MyDTI cMenuEditClanMotto::DTI("cMenuEditClanMotto", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEditClanDay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanDay::MyDTI cMenuEditClanDay::DTI("cMenuEditClanDay", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEditClanHour::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanHour::MyDTI cMenuEditClanHour::DTI("cMenuEditClanHour", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEditClanFeature::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanFeature::MyDTI cMenuEditClanFeature::DTI("cMenuEditClanFeature", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEditClanComment::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanComment::MyDTI cMenuEditClanComment::DTI("cMenuEditClanComment", &::cMenuBase::DTI, 408ul, 0u, 0u);

inline cMenuEditClanMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanMessage::MyDTI cMenuEditClanMessage::DTI("cMenuEditClanMessage", &::cMenuBase::DTI, 408ul, 0u, 0u);

inline cMenuEditClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClan::MyDTI cMenuEditClan::DTI("cMenuEditClan", &::cMenuBase::DTI, 680ul, 0u, 0u);

inline cMenuClanInfoDisp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInfoDisp::MyDTI cMenuClanInfoDisp::DTI("cMenuClanInfoDisp", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuClanList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanList::MyDTI cMenuClanList::DTI("cMenuClanList", &::cMenuBase::DTI, 480ul, 0u, 0u);

inline cMenuClanApplyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanApplyList::MyDTI cMenuClanApplyList::DTI("cMenuClanApplyList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuApplyClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApplyClan::MyDTI cMenuApplyClan::DTI("cMenuApplyClan", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuCancelApplyClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelApplyClan::MyDTI cMenuCancelApplyClan::DTI("cMenuCancelApplyClan", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuClanJoinReqList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanJoinReqList::MyDTI cMenuClanJoinReqList::DTI("cMenuClanJoinReqList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuApproveClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApproveClan::MyDTI cMenuApproveClan::DTI("cMenuApproveClan", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuGetMyClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetMyClan::MyDTI cMenuGetMyClan::DTI("cMenuGetMyClan", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuGetClanDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetClanDetail::MyDTI cMenuGetClanDetail::DTI("cMenuGetClanDetail", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuGetClanBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetClanBaseInfo::MyDTI cMenuGetClanBaseInfo::DTI("cMenuGetClanBaseInfo", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuClanMemberList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanMemberList::MyDTI cMenuClanMemberList::DTI("cMenuClanMemberList", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuClanHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanHistory::MyDTI cMenuClanHistory::DTI("cMenuClanHistory", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuQuitClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuQuitClan::MyDTI cMenuQuitClan::DTI("cMenuQuitClan", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuClanExpelMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanExpelMember::MyDTI cMenuClanExpelMember::DTI("cMenuClanExpelMember", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuClanChangeMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanChangeMaster::MyDTI cMenuClanChangeMaster::DTI("cMenuClanChangeMaster", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuClanSetMemberRank::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanSetMemberRank::MyDTI cMenuClanSetMemberRank::DTI("cMenuClanSetMemberRank", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuClanScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanScoutEntry::MyDTI cMenuClanScoutEntry::DTI("cMenuClanScoutEntry", &::cMenuBase::DTI, 216ul, 0u, 0u);

inline cMenuEditClanEntryComment::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanEntryComment::MyDTI cMenuEditClanEntryComment::DTI("cMenuEditClanEntryComment", &::cMenuBase::DTI, 256ul, 0u, 0u);

inline cMenuCancelClanScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelClanScoutEntry::MyDTI cMenuCancelClanScoutEntry::DTI("cMenuCancelClanScoutEntry", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuClanScoutEntryList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanScoutEntryList::MyDTI cMenuClanScoutEntryList::DTI("cMenuClanScoutEntryList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuGetMyScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetMyScoutEntry::MyDTI cMenuGetMyScoutEntry::DTI("cMenuGetMyScoutEntry", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuInviteClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuInviteClan::MyDTI cMenuInviteClan::DTI("cMenuInviteClan", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuCancelInviteClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelInviteClan::MyDTI cMenuCancelInviteClan::DTI("cMenuCancelInviteClan", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuClanInvitedList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInvitedList::MyDTI cMenuClanInvitedList::DTI("cMenuClanInvitedList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuApproveInvitedClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApproveInvitedClan::MyDTI cMenuApproveInvitedClan::DTI("cMenuApproveInvitedClan", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuClanInviteList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInviteList::MyDTI cMenuClanInviteList::DTI("cMenuClanInviteList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuClanDirectInvitedList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanDirectInvitedList::MyDTI cMenuClanDirectInvitedList::DTI("cMenuClanDirectInvitedList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuClanDirectInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanDirectInvite::MyDTI cMenuClanDirectInvite::DTI("cMenuClanDirectInvite", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuClanApproveDirectInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanApproveDirectInvite::MyDTI cMenuClanApproveDirectInvite::DTI("cMenuClanApproveDirectInvite", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuClanAuthority::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanAuthority::MyDTI cMenuClanAuthority::DTI("cMenuClanAuthority", &::cMenuBase::DTI, 216ul, 0u, 0u);

