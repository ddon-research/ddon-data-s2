// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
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
#include "nMenu.h"
#include "nNet.h"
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
#include "uGUIClanScout.h"
#include "uGUIClanSearch.h"
#include "uGUIClanStatus.h"
#include "uGUIPopFilter.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cMenuApplyClan::getDTI() const {
    return cMenuApplyClan::DTI;
}

void cMenuApplyClan::initApplyClan(u32 clanId, MtString& clanName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mClanId = clanId;
    mClanName = clanName;
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuApplyClan::moveApplyClan() {
    DDON_STUB("cMenuApplyClan::moveApplyClan")
    return {};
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

inline cMenuApplyClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApplyClan::MyDTI cMenuApplyClan::DTI("cMenuApplyClan", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuApplyClan::MyDTI::newInstance() const {
    return new (16u) cMenuApplyClan;
}

const MtDTI& cMenuApproveClan::getDTI() const {
    return cMenuApproveClan::DTI;
}

void cMenuApproveClan::initApproveClan(u32 type, u32 reqId, MtString& charFirstName, MtString& charLastName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mType = type;
    mReqId = reqId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuApproveClan::moveApproveClan() {
    DDON_STUB("cMenuApproveClan::moveApproveClan")
    return {};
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

inline cMenuApproveClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApproveClan::MyDTI cMenuApproveClan::DTI("cMenuApproveClan", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuApproveClan::MyDTI::newInstance() const {
    return new (16u) cMenuApproveClan;
}

const MtDTI& cMenuApproveInvitedClan::getDTI() const {
    return cMenuApproveInvitedClan::DTI;
}

void cMenuApproveInvitedClan::initApproveInvitedClan(u32 type, u32 inviteId, MtString& clanName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mType = type;
    mInvitedId = inviteId;
    mClanName = clanName;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuApproveInvitedClan::moveApproveInvitedClan() {
    // Approximate from the ELF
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

inline cMenuApproveInvitedClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApproveInvitedClan::MyDTI cMenuApproveInvitedClan::DTI("cMenuApproveInvitedClan", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuApproveInvitedClan::MyDTI::newInstance() const {
    return new (16u) cMenuApproveInvitedClan;
}

const MtDTI& cMenuCancelApplyClan::getDTI() const {
    return cMenuCancelApplyClan::DTI;
}

void cMenuCancelApplyClan::initCancelApplyClan(u32 reqId) {
    initMenu();
    mMenuRno[0] = 0;
    mReqId = reqId;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuCancelApplyClan::moveCancelApplyClan() {
    // Approximate from the ELF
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

inline cMenuCancelApplyClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelApplyClan::MyDTI cMenuCancelApplyClan::DTI("cMenuCancelApplyClan", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuCancelApplyClan::MyDTI::newInstance() const {
    return new (16u) cMenuCancelApplyClan;
}

const MtDTI& cMenuCancelClanScoutEntry::getDTI() const {
    return cMenuCancelClanScoutEntry::DTI;
}

void cMenuCancelClanScoutEntry::initCancelClanScoutEntry() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuCancelClanScoutEntry::moveCancelClanScoutEntry() {
    // Approximate from the ELF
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

inline cMenuCancelClanScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelClanScoutEntry::MyDTI cMenuCancelClanScoutEntry::DTI("cMenuCancelClanScoutEntry", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuCancelClanScoutEntry::MyDTI::newInstance() const {
    return new (16u) cMenuCancelClanScoutEntry;
}

const MtDTI& cMenuCancelInviteClan::getDTI() const {
    return cMenuCancelInviteClan::DTI;
}

void cMenuCancelInviteClan::initCancelInviteClan(u32 inviteId) {
    initMenu();
    mMenuRno[0] = 0;
    mInviteId = inviteId;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuCancelInviteClan::moveCancelInviteClan() {
    // Approximate from the ELF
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

inline cMenuCancelInviteClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelInviteClan::MyDTI cMenuCancelInviteClan::DTI("cMenuCancelInviteClan", &::cMenuBase::DTI, 184ul, 0u, 0u);

MtObject* cMenuCancelInviteClan::MyDTI::newInstance() const {
    return new (16u) cMenuCancelInviteClan;
}

const MtDTI& cMenuClanApplyList::getDTI() const {
    return cMenuClanApplyList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanApplyList::moveClanApplyList() {
    DDON_STUB("cMenuClanApplyList::moveClanApplyList")
    return {};
}

inline cMenuClanApplyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanApplyList::MyDTI cMenuClanApplyList::DTI("cMenuClanApplyList", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuClanApplyList::MyDTI::newInstance() const {
    return new (16u) cMenuClanApplyList;
}

const MtDTI& cMenuClanApplyManager::getDTI() const {
    return cMenuClanApplyManager::DTI;
}

__attribute__((weak)) void cMenuClanApplyManager::initClanApplyManager(s32 initTab, cMenuClanApplyManager::MODE mode) {
    DDON_STUB("cMenuClanApplyManager::initClanApplyManager")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanApplyManager::moveClanApplyManager() {
    DDON_STUB("cMenuClanApplyManager::moveClanApplyManager")
    return {};
}

void cMenuClanApplyManager::exitMenu() {
    this->cMenuBase::exitMenu();
}

inline cMenuClanApplyManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanApplyManager::MyDTI cMenuClanApplyManager::DTI("cMenuClanApplyManager", &::cMenuBase::DTI, 184ul, 0u, 0u);

MtObject* cMenuClanApplyManager::MyDTI::newInstance() const {
    return new (16u) cMenuClanApplyManager;
}

const MtDTI& cMenuClanApproveDirectInvite::getDTI() const {
    return cMenuClanApproveDirectInvite::DTI;
}

void cMenuClanApproveDirectInvite::initClanApproveDirectInvite(u32 type, u32 clanId, MtString& clanName) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

inline cMenuClanApproveDirectInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanApproveDirectInvite::MyDTI cMenuClanApproveDirectInvite::DTI("cMenuClanApproveDirectInvite", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuClanApproveDirectInvite::MyDTI::newInstance() const {
    return new (16u) cMenuClanApproveDirectInvite;
}

const MtDTI& cMenuClanAuthority::getDTI() const {
    return cMenuClanAuthority::DTI;
}

__attribute__((weak)) void cMenuClanAuthority::initClanAuthority(u32 memberId, MtString& charFirstName, MtString& charLastName, u32 rank, u32 permission, bool change) {
    DDON_STUB("cMenuClanAuthority::initClanAuthority")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanAuthority::moveClanAuthority() {
    DDON_STUB("cMenuClanAuthority::moveClanAuthority")
    return {};
}

void cMenuClanAuthority::exitMenu() {
    this->cMenuBase::exitMenu();
}

inline cMenuClanAuthority::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanAuthority::MyDTI cMenuClanAuthority::DTI("cMenuClanAuthority", &::cMenuBase::DTI, 216ul, 0u, 0u);

MtObject* cMenuClanAuthority::MyDTI::newInstance() const {
    return new (16u) cMenuClanAuthority;
}

const MtDTI& cMenuClanChangeMaster::getDTI() const {
    return cMenuClanChangeMaster::DTI;
}

void cMenuClanChangeMaster::initClanChangeMaster(u32 memberId, MtString& charFirstName, MtString& charLastName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mMemberId = memberId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanChangeMaster::moveClanChangeMaster() {
    DDON_STUB("cMenuClanChangeMaster::moveClanChangeMaster")
    return {};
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

inline cMenuClanChangeMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanChangeMaster::MyDTI cMenuClanChangeMaster::DTI("cMenuClanChangeMaster", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuClanChangeMaster::MyDTI::newInstance() const {
    return new (16u) cMenuClanChangeMaster;
}

const MtDTI& cMenuClanDirectInvite::getDTI() const {
    return cMenuClanDirectInvite::DTI;
}

void cMenuClanDirectInvite::initClanDirectInvite(u32 characterId, MtString& charFirstName, MtString& charLastName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mCharacterId = characterId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanDirectInvite::moveClanDirectInvite() {
    DDON_STUB("cMenuClanDirectInvite::moveClanDirectInvite")
    return {};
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

inline cMenuClanDirectInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanDirectInvite::MyDTI cMenuClanDirectInvite::DTI("cMenuClanDirectInvite", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuClanDirectInvite::MyDTI::newInstance() const {
    return new (16u) cMenuClanDirectInvite;
}

const MtDTI& cMenuClanDirectInvitedList::getDTI() const {
    return cMenuClanDirectInvitedList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanDirectInvitedList::moveClanDirectInvitedList() {
    DDON_STUB("cMenuClanDirectInvitedList::moveClanDirectInvitedList")
    return {};
}

inline cMenuClanDirectInvitedList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanDirectInvitedList::MyDTI cMenuClanDirectInvitedList::DTI("cMenuClanDirectInvitedList", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuClanDirectInvitedList::MyDTI::newInstance() const {
    return new (16u) cMenuClanDirectInvitedList;
}

const MtDTI& cMenuClanExpelMember::getDTI() const {
    return cMenuClanExpelMember::DTI;
}

void cMenuClanExpelMember::initClanExpelMember(u32 memberId, MtString& charFirstName, MtString& charLastName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mMemberId = memberId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanExpelMember::moveClanExpelMember() {
    DDON_STUB("cMenuClanExpelMember::moveClanExpelMember")
    return {};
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

inline cMenuClanExpelMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanExpelMember::MyDTI cMenuClanExpelMember::DTI("cMenuClanExpelMember", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuClanExpelMember::MyDTI::newInstance() const {
    return new (16u) cMenuClanExpelMember;
}

const MtDTI& cMenuClanHistory::getDTI() const {
    return cMenuClanHistory::DTI;
}

void cMenuClanHistory::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanHistoryList();
    this->cMenuBase::exitMenu();
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanHistory::moveClanHistory() {
    DDON_STUB("cMenuClanHistory::moveClanHistory")
    return {};
}

inline cMenuClanHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanHistory::MyDTI cMenuClanHistory::DTI("cMenuClanHistory", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuClanHistory::MyDTI::newInstance() const {
    return new (16u) cMenuClanHistory;
}

const MtDTI& cMenuClanInfoDisp::getDTI() const {
    return cMenuClanInfoDisp::DTI;
}

nMenu::MENU_RET cMenuClanInfoDisp::moveClanInfoDisp() {
    // Approximate from the ELF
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

inline cMenuClanInfoDisp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInfoDisp::MyDTI cMenuClanInfoDisp::DTI("cMenuClanInfoDisp", &::cMenuBase::DTI, 184ul, 0u, 0u);

MtObject* cMenuClanInfoDisp::MyDTI::newInstance() const {
    return new (16u) cMenuClanInfoDisp;
}

const MtDTI& cMenuClanInfoManager::getDTI() const {
    return cMenuClanInfoManager::DTI;
}

void cMenuClanInfoManager::initClanInfoManager(CClanParam& clanParam, s32 initTab, cMenuClanInfoManager::MODE mode, u32 prio) {
    // Approximate from the ELF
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

__attribute__((weak)) nMenu::MENU_RET cMenuClanInfoManager::moveClanInfoManager() {
    DDON_STUB("cMenuClanInfoManager::moveClanInfoManager")
    return {};
}

void cMenuClanInfoManager::exitMenu() {
    this->cMenuBase::exitMenu();
}

inline cMenuClanInfoManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInfoManager::MyDTI cMenuClanInfoManager::DTI("cMenuClanInfoManager", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuClanInfoManager::MyDTI::newInstance() const {
    return new (16u) cMenuClanInfoManager;
}

const MtDTI& cMenuClanInviteList::getDTI() const {
    return cMenuClanInviteList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanInviteList::moveClanInviteList() {
    DDON_STUB("cMenuClanInviteList::moveClanInviteList")
    return {};
}

void cMenuClanInviteList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanInviteList();
    this->cMenuBase::exitMenu();
}

inline cMenuClanInviteList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInviteList::MyDTI cMenuClanInviteList::DTI("cMenuClanInviteList", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuClanInviteList::MyDTI::newInstance() const {
    return new (16u) cMenuClanInviteList;
}

const MtDTI& cMenuClanInvitedList::getDTI() const {
    return cMenuClanInvitedList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanInvitedList::moveClanInvitedList() {
    DDON_STUB("cMenuClanInvitedList::moveClanInvitedList")
    return {};
}

inline cMenuClanInvitedList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanInvitedList::MyDTI cMenuClanInvitedList::DTI("cMenuClanInvitedList", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuClanInvitedList::MyDTI::newInstance() const {
    return new (16u) cMenuClanInvitedList;
}

const MtDTI& cMenuClanJoinReqList::getDTI() const {
    return cMenuClanJoinReqList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanJoinReqList::moveClanJoinReqList() {
    DDON_STUB("cMenuClanJoinReqList::moveClanJoinReqList")
    return {};
}

inline cMenuClanJoinReqList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanJoinReqList::MyDTI cMenuClanJoinReqList::DTI("cMenuClanJoinReqList", &::cMenuBase::DTI, 184ul, 0u, 0u);

MtObject* cMenuClanJoinReqList::MyDTI::newInstance() const {
    return new (16u) cMenuClanJoinReqList;
}

const MtDTI& cMenuClanList::getDTI() const {
    return cMenuClanList::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuClanList::moveClanList() {
    DDON_STUB("cMenuClanList::moveClanList")
    return {};
}

void cMenuClanList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanSearchResultList();
    this->cMenuBase::exitMenu();
}

inline cMenuClanList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanList::MyDTI cMenuClanList::DTI("cMenuClanList", &::cMenuBase::DTI, 480ul, 0u, 0u);

MtObject* cMenuClanList::MyDTI::newInstance() const {
    return new (16u) cMenuClanList;
}

const MtDTI& cMenuClanMemberList::getDTI() const {
    return cMenuClanMemberList::DTI;
}

void cMenuClanMemberList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanMemberInfoList();
    this->cMenuBase::exitMenu();
}

__attribute__((weak)) void cMenuClanMemberList::initClanMemberList(u32 clanId, u32 type, nCharacterData::stCharacterName* pDstName, u32* pCharacterId, CommunityCharacterBaseInfoVec* pExcludeList) {
    DDON_STUB("cMenuClanMemberList::initClanMemberList")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanMemberList::moveClanMemberList() {
    DDON_STUB("cMenuClanMemberList::moveClanMemberList")
    return {};
}

bool cMenuClanMemberList::isMyClan() {
    // Approximate from the ELF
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

__attribute__((weak)) void cMenuClanMemberList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    DDON_STUB("cMenuClanMemberList::checkMenuPartsParam")
    /* stub */
}

inline cMenuClanMemberList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanMemberList::MyDTI cMenuClanMemberList::DTI("cMenuClanMemberList", &::cMenuBase::DTI, 224ul, 0u, 0u);

MtObject* cMenuClanMemberList::MyDTI::newInstance() const {
    return new (16u) cMenuClanMemberList;
}

const MtDTI& cMenuClanScoutEntry::getDTI() const {
    return cMenuClanScoutEntry::DTI;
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

inline cMenuClanScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanScoutEntry::MyDTI cMenuClanScoutEntry::DTI("cMenuClanScoutEntry", &::cMenuBase::DTI, 216ul, 0u, 0u);

MtObject* cMenuClanScoutEntry::MyDTI::newInstance() const {
    return new (16u) cMenuClanScoutEntry;
}

const MtDTI& cMenuClanScoutEntryList::getDTI() const {
    return cMenuClanScoutEntryList::DTI;
}

void cMenuClanScoutEntryList::initClanScoutEntryList() {
    initMenu();
    mMenuRno[0] = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanScoutEntryList();
    setupSupportList(256u, 10u, 0u);
    mpGUIMenu = registerGUI(uGUIClanScout::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanScoutEntryList::moveClanScoutEntryList() {
    DDON_STUB("cMenuClanScoutEntryList::moveClanScoutEntryList")
    return {};
}

void cMenuClanScoutEntryList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanScoutEntryList();
    this->cMenuBase::exitMenu();
}

inline cMenuClanScoutEntryList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanScoutEntryList::MyDTI cMenuClanScoutEntryList::DTI("cMenuClanScoutEntryList", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuClanScoutEntryList::MyDTI::newInstance() const {
    return new (16u) cMenuClanScoutEntryList;
}

const MtDTI& cMenuClanSetMemberRank::getDTI() const {
    return cMenuClanSetMemberRank::DTI;
}

void cMenuClanSetMemberRank::initClanSetMemberRank(u32 memberId, s32 rank, MtString& charFirstName, MtString& charLastName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mMemberId = memberId;
    mRank = rank;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuClanSetMemberRank::moveClanSetMemberRank() {
    DDON_STUB("cMenuClanSetMemberRank::moveClanSetMemberRank")
    return {};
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

inline cMenuClanSetMemberRank::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuClanSetMemberRank::MyDTI cMenuClanSetMemberRank::DTI("cMenuClanSetMemberRank", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuClanSetMemberRank::MyDTI::newInstance() const {
    return new (16u) cMenuClanSetMemberRank;
}

const MtDTI& cMenuCreateClan::getDTI() const {
    return cMenuCreateClan::DTI;
}

cMenuCreateClan::~cMenuCreateClan() {
    // Approximate from the ELF
}

void cMenuCreateClan::initCreateClan() {
    initMenu();
    mMenuRno[0] = 0;
    nNet::resetClanParam(mClanParam);
}

__attribute__((weak)) nMenu::MENU_RET cMenuCreateClan::moveCreateClan() {
    DDON_STUB("cMenuCreateClan::moveCreateClan")
    return {};
}

void cMenuCreateClan::exitMenu() {
    nNet::resetClanParam(mClanParam);
    this->cMenuBase::exitMenu();
}

inline cMenuCreateClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCreateClan::MyDTI cMenuCreateClan::DTI("cMenuCreateClan", &::cMenuBase::DTI, 440ul, 0u, 0u);

MtObject* cMenuCreateClan::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cMenuCreateClan;
}

const MtDTI& cMenuEditClan::getDTI() const {
    return cMenuEditClan::DTI;
}

cMenuEditClan::~cMenuEditClan() {
    // Approximate from the ELF
}

__attribute__((weak)) void cMenuEditClan::initEditClan(s32 editType, CClanParam& dstParam, uGUIBase* pRefGUI) {
    DDON_STUB("cMenuEditClan::initEditClan")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditClan::moveEditClan() {
    DDON_STUB("cMenuEditClan::moveEditClan")
    return {};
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

__attribute__((weak)) bool cMenuEditClan::checkCancel() {
    DDON_STUB("cMenuEditClan::checkCancel")
    return {};
}

inline cMenuEditClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClan::MyDTI cMenuEditClan::DTI("cMenuEditClan", &::cMenuBase::DTI, 680ul, 0u, 0u);

MtObject* cMenuEditClan::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cMenuEditClan;
}

const MtDTI& cMenuEditClanComment::getDTI() const {
    return cMenuEditClanComment::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanComment::moveEditClanComment() {
    DDON_STUB("cMenuEditClanComment::moveEditClanComment")
    return {};
}

inline cMenuEditClanComment::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanComment::MyDTI cMenuEditClanComment::DTI("cMenuEditClanComment", &::cMenuBase::DTI, 408ul, 0u, 0u);

MtObject* cMenuEditClanComment::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanComment;
}

const MtDTI& cMenuEditClanDay::getDTI() const {
    return cMenuEditClanDay::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanDay::moveEditClanDay() {
    DDON_STUB("cMenuEditClanDay::moveEditClanDay")
    return {};
}

inline cMenuEditClanDay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanDay::MyDTI cMenuEditClanDay::DTI("cMenuEditClanDay", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuEditClanDay::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanDay;
}

const MtDTI& cMenuEditClanEmblem::getDTI() const {
    return cMenuEditClanEmblem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanEmblem::moveEditClanEmblem() {
    DDON_STUB("cMenuEditClanEmblem::moveEditClanEmblem")
    return {};
}

void cMenuEditClanEmblem::exitMenu() {
    if (mpRefGUI != nullptr) {
        mpRefGUI->setStopAllContol(false);
    }
    this->cMenuBase::exitMenu();
}

inline cMenuEditClanEmblem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanEmblem::MyDTI cMenuEditClanEmblem::DTI("cMenuEditClanEmblem", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuEditClanEmblem::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanEmblem;
}

const MtDTI& cMenuEditClanEntryComment::getDTI() const {
    return cMenuEditClanEntryComment::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanEntryComment::moveEditClanEntryComment() {
    DDON_STUB("cMenuEditClanEntryComment::moveEditClanEntryComment")
    return {};
}

inline cMenuEditClanEntryComment::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanEntryComment::MyDTI cMenuEditClanEntryComment::DTI("cMenuEditClanEntryComment", &::cMenuBase::DTI, 256ul, 0u, 0u);

MtObject* cMenuEditClanEntryComment::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanEntryComment;
}

const MtDTI& cMenuEditClanFeature::getDTI() const {
    return cMenuEditClanFeature::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanFeature::moveEditClanFeature() {
    DDON_STUB("cMenuEditClanFeature::moveEditClanFeature")
    return {};
}

inline cMenuEditClanFeature::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanFeature::MyDTI cMenuEditClanFeature::DTI("cMenuEditClanFeature", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuEditClanFeature::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanFeature;
}

const MtDTI& cMenuEditClanHour::getDTI() const {
    return cMenuEditClanHour::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanHour::moveEditClanHour() {
    DDON_STUB("cMenuEditClanHour::moveEditClanHour")
    return {};
}

inline cMenuEditClanHour::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanHour::MyDTI cMenuEditClanHour::DTI("cMenuEditClanHour", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuEditClanHour::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanHour;
}

const MtDTI& cMenuEditClanMessage::getDTI() const {
    return cMenuEditClanMessage::DTI;
}

nMenu::MENU_RET cMenuEditClanMessage::moveEditClanMessage() {
    // Approximate from the ELF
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

inline cMenuEditClanMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanMessage::MyDTI cMenuEditClanMessage::DTI("cMenuEditClanMessage", &::cMenuBase::DTI, 408ul, 0u, 0u);

MtObject* cMenuEditClanMessage::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanMessage;
}

const MtDTI& cMenuEditClanMotto::getDTI() const {
    return cMenuEditClanMotto::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuEditClanMotto::moveEditClanMotto() {
    DDON_STUB("cMenuEditClanMotto::moveEditClanMotto")
    return {};
}

inline cMenuEditClanMotto::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditClanMotto::MyDTI cMenuEditClanMotto::DTI("cMenuEditClanMotto", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuEditClanMotto::MyDTI::newInstance() const {
    return new (16u) cMenuEditClanMotto;
}

const MtDTI& cMenuGetClanBaseInfo::getDTI() const {
    return cMenuGetClanBaseInfo::DTI;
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

inline cMenuGetClanBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetClanBaseInfo::MyDTI cMenuGetClanBaseInfo::DTI("cMenuGetClanBaseInfo", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuGetClanBaseInfo::MyDTI::newInstance() const {
    return new (16u) cMenuGetClanBaseInfo;
}

const MtDTI& cMenuGetClanDetail::getDTI() const {
    return cMenuGetClanDetail::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuGetClanDetail::moveGetClanDetail() {
    DDON_STUB("cMenuGetClanDetail::moveGetClanDetail")
    return {};
}

inline cMenuGetClanDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetClanDetail::MyDTI cMenuGetClanDetail::DTI("cMenuGetClanDetail", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuGetClanDetail::MyDTI::newInstance() const {
    return new (16u) cMenuGetClanDetail;
}

const MtDTI& cMenuGetMyClan::getDTI() const {
    return cMenuGetMyClan::DTI;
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

inline cMenuGetMyClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetMyClan::MyDTI cMenuGetMyClan::DTI("cMenuGetMyClan", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuGetMyClan::MyDTI::newInstance() const {
    return new (16u) cMenuGetMyClan;
}

const MtDTI& cMenuGetMyScoutEntry::getDTI() const {
    return cMenuGetMyScoutEntry::DTI;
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

inline cMenuGetMyScoutEntry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetMyScoutEntry::MyDTI cMenuGetMyScoutEntry::DTI("cMenuGetMyScoutEntry", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuGetMyScoutEntry::MyDTI::newInstance() const {
    return new (16u) cMenuGetMyScoutEntry;
}

const MtDTI& cMenuInviteClan::getDTI() const {
    return cMenuInviteClan::DTI;
}

void cMenuInviteClan::initInviteClan(u32 entryId, MtString& charFirstName, MtString& charLastName) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mEntryId = entryId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(7u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuInviteClan::moveInviteClan() {
    DDON_STUB("cMenuInviteClan::moveInviteClan")
    return {};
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

inline cMenuInviteClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuInviteClan::MyDTI cMenuInviteClan::DTI("cMenuInviteClan", &::cMenuBase::DTI, 200ul, 0u, 0u);

MtObject* cMenuInviteClan::MyDTI::newInstance() const {
    return new (16u) cMenuInviteClan;
}

const MtDTI& cMenuQuitClan::getDTI() const {
    return cMenuQuitClan::DTI;
}

void cMenuQuitClan::initQuitClan() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuQuitClan::moveQuitClan() {
    // Approximate from the ELF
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

inline cMenuQuitClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuQuitClan::MyDTI cMenuQuitClan::DTI("cMenuQuitClan", &::cMenuBase::DTI, 176ul, 0u, 0u);

MtObject* cMenuQuitClan::MyDTI::newInstance() const {
    return new (16u) cMenuQuitClan;
}

const MtDTI& cMenuSetClanName::getDTI() const {
    return cMenuSetClanName::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuSetClanName::moveSetClanName() {
    DDON_STUB("cMenuSetClanName::moveSetClanName")
    return {};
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

inline cMenuSetClanName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetClanName::MyDTI cMenuSetClanName::DTI("cMenuSetClanName", &::cMenuBase::DTI, 208ul, 0u, 0u);

MtObject* cMenuSetClanName::MyDTI::newInstance() const {
    return new (16u) cMenuSetClanName;
}

const MtDTI& cMenuSetClanNickName::getDTI() const {
    return cMenuSetClanNickName::DTI;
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

__attribute__((weak)) nMenu::MENU_RET cMenuSetClanNickName::moveSetClanNickName() {
    DDON_STUB("cMenuSetClanNickName::moveSetClanNickName")
    return {};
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

inline cMenuSetClanNickName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetClanNickName::MyDTI cMenuSetClanNickName::DTI("cMenuSetClanNickName", &::cMenuBase::DTI, 192ul, 0u, 0u);

MtObject* cMenuSetClanNickName::MyDTI::newInstance() const {
    return new (16u) cMenuSetClanNickName;
}

nMenuClanHistory::ListItems::~ListItems() {
}

u32 nMenuClanHistory::ListItems::getItemNum() const {
    return mClanHistoryList.mLength;
}

__attribute__((weak)) u64 nMenuClanHistory::ListItems::getDate(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getDate")
    return {};
}

__attribute__((weak)) u8 nMenuClanHistory::ListItems::getHistoryType(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getHistoryType")
    return {};
}

__attribute__((weak)) MT_CTSTR nMenuClanHistory::ListItems::getFirstName(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getFirstName")
    return {};
}

__attribute__((weak)) MT_CTSTR nMenuClanHistory::ListItems::getLastName(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getLastName")
    return {};
}

__attribute__((weak)) u32 nMenuClanHistory::ListItems::getParam1(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getParam1")
    return {};
}

__attribute__((weak)) u32 nMenuClanHistory::ListItems::getParam2(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getParam2")
    return {};
}

__attribute__((weak)) u32 nMenuClanHistory::ListItems::getParam3(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getParam3")
    return {};
}

__attribute__((weak)) MT_CTSTR nMenuClanHistory::ListItems::getFreeText(u32 itemIndex) const {
    DDON_STUB("nMenuClanHistory::ListItems::getFreeText")
    return {};
}

