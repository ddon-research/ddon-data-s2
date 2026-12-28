// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cGUIClanExecutor.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cMenuBaseClan.h"
#include "cNetGameServer.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIPopTopSel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGUIClanExecutor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIClanExecutor::MyDTI cGUIClanExecutor::DTI("cGUIClanExecutor", &::cUIObject::DTI, 40ul, 0u, 0u);

MtObject* cGUIClanExecutor::MyDTI::newInstance() const {
    return new (16u) cGUIClanExecutor;
}

void* cGUIClanExecutor::operator new(size_t sz, u32 align) {
    return cGUIClanExecutor::getAllocator()->memAlloc(sz, align, cGUIClanExecutor::DTI.getID());
}

cGUIClanExecutor::cGUIClanExecutor() {
    mArc = sArchiveManager::INVALID_TICKET;
    mProc = PR_NONE;
    mOldProc = PR_NONE;
    mpUnitTopSel = nullptr;
    mFlags = 0;
    mIsEnd = true;
    mIsInit = true;
    mIsScoutEntryCancel = false;
}

cGUIClanExecutor::~cGUIClanExecutor() {
    if ((sUnit::mpInstance) != nullptr) {
        if (mpUnitTopSel != nullptr) {
            mpUnitTopSel->kill();
            mpUnitTopSel = nullptr;
        }
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    if (sArchiveManager::getInstance() == nullptr) {
        return;
    }
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArc == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArc);
    mArc = t0;
}

void cGUIClanExecutor::createProperty(MtPropertyList& s) {
    this->cUIObject::createProperty(s);
}

void cGUIClanExecutor::start(u32 flags) {
    mFlags = flags;
    mOldProc = mProc;
    mProc = PR_INIT;
    mIsInit = true;
    if ((sUnit::mpInstance) != nullptr) {
        if (mpUnitTopSel != nullptr) {
            mpUnitTopSel->kill();
            mpUnitTopSel = nullptr;
        }
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    if (sArchiveManager::getInstance() == nullptr) {
        return;
    }
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArc == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArc);
    mArc = t0;
}

void cGUIClanExecutor::updateUnitPtr() {
    if (mpUnitTopSel == nullptr) {
        return;
    }
    if (mpUnitTopSel->cUnit::isEnable()) {
        return;
    }
    mpUnitTopSel = nullptr;
}

void cGUIClanExecutor::update() {
    switch (mProc) {
    case PR_INIT:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsClanEnable) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0xe3), 1, nullptr, nullptr, 0, 0, true);
            setProc(PR_EXIT);
            break;
        }
        mIsEnd = false;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanUpdate()) {
            sMenu::getInstance()->getMenuGetMyClan()->initGetMyClan();
            setProc(PR_WAIT);
        } else {
            setProc(PR_ARC);
        }
        break;
    case PR_WAIT: {
        nMenu::MENU_RET result = sMenu::getInstance()->getMenuGetMyClan()->moveGetMyClan();
        if (result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) {
            setProc(PR_ARC);
        }
        break;
    }
    case PR_ARC:
        if (isInit()) {
            if (mArc != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->returnTicket(mArc);
                mArc = sArchiveManager::INVALID_TICKET;
            }
            mArc = sArchiveManager::getInstance()->IssueTicket();
            sArchiveManager::getInstance()->addTagEx(mArc, rArchiveListArray::convTagId("uGUIPopTopSel"));
            sArchiveManager::getInstance()->attestationTicket(mArc);
        }
        if (sArchiveManager::getInstance()->isTicketLoadFinish(mArc)) {
            setProc(PR_UNION_GUI_WAKEUP);
        }
        break;
    case PR_UNION: {
        if (!mpUnitTopSel || mpUnitTopSel->getSelectResult() == uGUIPopTopSel::SELECT_CANCEL) {
            PR next_pr = PR_EXIT;
            if (mpUnitTopSel && mpUnitTopSel->isStartEnd()) {
                next_pr = PR_STARTEND;
            }
            setProc(next_pr);
        } else {
            const u32 mode = mpUnitTopSel->getMode();
            if (mode != uGUIPopTopSel::GetClanMode()) {
                setProc(PR_EXIT);
            } else if (mpUnitTopSel->getSelectResult() == uGUIPopTopSel::SELECT_DECIDE) {
                switch (mpUnitTopSel->getSelectClanMenuId()) {
                case uGUIPopTopSel::CLAN_MENU_ID_CREATE: sMenu::getInstance()->getMenuCreateClan()->initCreateClan(); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_MANAGE: {
                    const cMenuClanInfoManager::MODE manager_mode = mode == uGUIPopTopSel::MODE_CLAN_LEADER ? cMenuClanInfoManager::MODE_LEADER : cMenuClanInfoManager::MODE_MEMBER;
                    sMenu::getInstance()->getMenuClanInfoManager()->initClanInfoManager(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClanParamRef(), 0, manager_mode, -1);
                    setProc(PR_UNION_GUI); break;
                }
                case uGUIPopTopSel::CLAN_MENU_ID_FIND: sMenu::getInstance()->getMenuClanList()->initClanList(); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_SCOUT_ENTRY: sMenu::getInstance()->getMenuClanScoutEntry()->initClanScoutEntry(); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_SCOUT_ENTRY_CANCEL: sMenu::getInstance()->getMenuCancelClanScoutEntry()->initCancelClanScoutEntry(); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_SCOUT_ENTRY_LIST: sMenu::getInstance()->getMenuClanScoutEntryList()->initClanScoutEntryList(); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_DEMAND: sMenu::getInstance()->getMenuClanApplyManager()->initClanApplyManager(2, cMenuClanApplyManager::MODE_USER); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_INVITE: sMenu::getInstance()->getMenuClanApplyManager()->initClanApplyManager(3, cMenuClanApplyManager::MODE_USER); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_DIRECT_INVITE: sMenu::getInstance()->getMenuClanApplyManager()->initClanApplyManager(4, cMenuClanApplyManager::MODE_USER); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_DEMAND_LIST: sMenu::getInstance()->getMenuClanApplyManager()->initClanApplyManager(0, cMenuClanApplyManager::MODE_LEADER); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_INVITE_LIST: sMenu::getInstance()->getMenuClanApplyManager()->initClanApplyManager(1, cMenuClanApplyManager::MODE_LEADER); setProc(PR_UNION_GUI); break;
                case uGUIPopTopSel::CLAN_MENU_ID_LEAVE: sMenu::getInstance()->getMenuQuitClan()->initQuitClan(); setProc(PR_UNION_GUI); break;
                default: setProc(PR_EXIT); break;
                }
            }
        }
        break;
    }
    case PR_UNION_GUI: {
        nMenu::MENU_RET result = nMenu::MENU_RET_CONTINUE;
        switch (mpUnitTopSel->getSelectClanMenuId()) {
        case uGUIPopTopSel::CLAN_MENU_ID_CREATE: result = sMenu::getInstance()->getMenuCreateClan()->moveCreateClan(); if (result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_MANAGE: result = sMenu::getInstance()->getMenuClanInfoManager()->moveClanInfoManager(); if (result == nMenu::MENU_RET_SUCCESS || result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_FIND: result = sMenu::getInstance()->getMenuClanList()->moveClanList(); if (result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_SCOUT_ENTRY: result = sMenu::getInstance()->getMenuClanScoutEntry()->moveClanScoutEntry(); if (result == nMenu::MENU_RET_SUCCESS || result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_SCOUT_ENTRY_CANCEL: result = sMenu::getInstance()->getMenuCancelClanScoutEntry()->moveCancelClanScoutEntry(); if (result == nMenu::MENU_RET_SUCCESS || result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_SCOUT_ENTRY_LIST: result = sMenu::getInstance()->getMenuClanScoutEntryList()->moveClanScoutEntryList(); if (result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_DEMAND: case uGUIPopTopSel::CLAN_MENU_ID_INVITE: case uGUIPopTopSel::CLAN_MENU_ID_DIRECT_INVITE: case uGUIPopTopSel::CLAN_MENU_ID_DEMAND_LIST: case uGUIPopTopSel::CLAN_MENU_ID_INVITE_LIST: result = sMenu::getInstance()->getMenuClanApplyManager()->moveClanApplyManager(); if (result == nMenu::MENU_RET_SUCCESS || result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        case uGUIPopTopSel::CLAN_MENU_ID_LEAVE: result = sMenu::getInstance()->getMenuQuitClan()->moveQuitClan(); if (result == nMenu::MENU_RET_SUCCESS || result == nMenu::MENU_RET_CANCEL || result == nMenu::MENU_RET_EXIT) { setProc(PR_UNION_GUI_WAKEUP); } break;
        default: setProc(PR_EXIT); break;
        }
        break;
    }
    case PR_UNION_GUI_WAKEUP: {
        const u32 mode = uGUIPopTopSel::GetClanMode();
        if (isInit()) {
            if (!(mFlags & FLAG_GAME_MENU)) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::CLAN, sGUIExt::SHOPTITLE_TYPE::NODISP);
            }
            if (mpUnitTopSel) {
                if (mpUnitTopSel->getMode() == mode) {
                    mpUnitTopSel->begin();
                } else {
                    mpUnitTopSel->kill();
                    mpUnitTopSel = nullptr;
                }
            }
            if (!mpUnitTopSel) {
                mpUnitTopSel = new (16u) uGUIPopTopSel(false, 0);
                if (mpUnitTopSel) {
                    sUnit::getInstance()->addBottom(LINE_18, mpUnitTopSel, sUnitExt::GPT_UI_SUB);
                    mpUnitTopSel->setFromGameMenu(mFlags & FLAG_GAME_MENU);
                    mpUnitTopSel->setMode(mode);
                    mpUnitTopSel->begin();
                }
            }
        }
        setProc(PR_UNION);
        break;
    }
    case PR_EXIT:
    case PR_STARTEND:
        if (isInit()) { release(); }
        mIsEnd = true;
        break;
    default: break;
    }
}

const MtDTI& cGUIClanExecutor::getDTI() const {
    return cGUIClanExecutor::DTI;
}

