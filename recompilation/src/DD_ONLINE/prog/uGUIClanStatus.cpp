// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIClanStatus.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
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
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "uGUIBase.h"
#include "uGUIMenuAreaInfo.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIClanMemberSelect::getDTI() const {
    return uGUIClanMemberSelect::DTI;
}

s32 uGUIClanMemberSelect::getSMenuCursorX() {
    return 0;
}

s32 uGUIClanMemberSelect::getSMenuCursorY() {
    if (mScrollListMember.mpVCtrl != nullptr) {
        return mScrollListMember.mpVCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

u32 uGUIClanMemberSelect::getMemberListCursorPos() {
    return static_cast<u32>(mControlMgr.getCurrentPos(1u));
}

void uGUIClanMemberSelect::resetMemberListSize(u32 listSize, u32 cursorPos) {
    mControlMgr.resetItemNum(1u, mScrollListMember.length(), cursorPos);
}

void uGUIClanMemberSelect::initMembers() {
    mIsMyClan = sMenu::getInstance()->mMenuClanMemberList.isMyClan();
    if (mIsMyClan) {
        mIsMaster = static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader();
    } else {
        mIsMaster = false;
    }
}

void uGUIClanMemberSelect::setupInstances() {
    cGUIInstance* t0 = getInstance(46u, false);
    if ((mpINST_scr_bar = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
        t0->setVisible(false);
    }
    mpINST_Null_list00 = static_cast<cGUIInstNull*>(getInstance(33u, false));
    mpINST_msg_text = static_cast<cGUIInstAnimation*>(getInstance(245u, false));
}

void uGUIClanMemberSelect::setupObjects() {
    this->uGUIClanStatusBase::setupObjects();
    setObjectMessageFromId(10u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u), 0u, false);
    setObjectMessageFromId(10u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u), 0u, false);
}

void uGUIClanMemberSelect::setupRefrenceUIs() {
    mCloseButton.setup(static_cast<uGUIBase*>(this), getInstance(97u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIClanMemberSelect::evCtrlCancel));
    mButtonGuide.setup(static_cast<uGUIBase*>(this), getInstance(9u, false), 0.0f);
    setupScrollListMember();
    mButtonGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
}

__attribute__((weak)) void uGUIClanMemberSelect::setupControls() {
    DDON_STUB("uGUIClanMemberSelect::setupControls")
    /* stub */
}

void uGUIClanMemberSelect::moveInput() {
    // Approximate from the ELF
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanMemberSelect::updateWait))) {
        return;
    }
    if (sMenu::getInstance()->mMenuClanMemberList.mpList != nullptr) {
        if (sMenu::getInstance()->mMenuClanMemberList.mpList->getRemakeListFlag()) {
            if (mScrollListMember.mInfoArray.mLength != 0) {
                u32 t0 = getMemberListCursorPos();
                mScrollListMember.clearInfo();
                initScrollListMember();
                u32 t1 = mScrollListMember.length();
                if (t1 != 0) {
                    resetMemberListSize(t1, (t0 < t1) ? t0 : (t1 - 1u));
                    mScrollListMember.setListPos((t0 < t1) ? t0 : (t1 - 1u), true);
                } else {
                    resetMemberListSize(t1, 0u);
                    mScrollListMember.setListPos(0u, true);
                }
                mControlMgr.offAllFocus();
                mControlMgr.setCategoryFocus(0u, true);
                mControlMgr.moveInput();
                mCloseButton.execute();
            } else {
                mScrollListMember.clearInfo();
                initScrollListMember();
                u32 t1 = mScrollListMember.length();
                if (t1 != 0) {
                    resetMemberListSize(t1, (t1 <= 0u) ? (t1 - 1u) : 0u);
                    mScrollListMember.setListPos((t1 <= 0u) ? (t1 - 1u) : 0u, true);
                } else {
                    resetMemberListSize(t1, 0u);
                    mScrollListMember.setListPos(0u, true);
                }
                mControlMgr.offAllFocus();
                mControlMgr.setCategoryFocus(0u, true);
                mControlMgr.moveInput();
                mCloseButton.execute();
            }
        } else {
            mControlMgr.offAllFocus();
            mControlMgr.setCategoryFocus(0u, true);
            mControlMgr.moveInput();
            mCloseButton.execute();
        }
    } else {
        mControlMgr.offAllFocus();
        mControlMgr.setCategoryFocus(0u, true);
        mControlMgr.moveInput();
        mCloseButton.execute();
    }
}

void uGUIClanMemberSelect::moveEvent() {
    mScrollListMember.moveEvent();
    if (mInputEventId != 66) {
        return;
    }
    if (mMemberDispMode == MEMBER_DISP_MODE_LOGIN) {
        mMemberDispMode = MEMBER_DISP_MODE_COMMENT;
    } else {
        if (mMemberDispMode == MEMBER_DISP_MODE_DEFAULT) {
            mMemberDispMode = MEMBER_DISP_MODE_LOGIN;
        } else {
            mMemberDispMode = MEMBER_DISP_MODE_DEFAULT;
        }
    }
    setColumnNames(COLUMN_TYPE_MEMBER);
    mScrollListMember.resetListItem();
}

void uGUIClanMemberSelect::onUpdateInit() {
    setColumnNames(COLUMN_TYPE_MEMBER);
    initScrollListMember();
    mControlMgr.resetItemNum(1u, mScrollListMember.length(), 0u);
}

void uGUIClanMemberSelect::onUpdateWait() {
    updateDispMember();
    u32 i = 0;
    if (mRefrenceUIArray.mLength != 0) {
        do {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
            i += 1u;
        } while (i < mRefrenceUIArray.mLength);
    }
}

__attribute__((weak)) MtObject* uGUIClanMemberSelect::MyDTI::newInstance() const {
    DDON_STUB("uGUIClanMemberSelect::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIClanStatus::getDTI() const {
    return uGUIClanStatus::DTI;
}

__attribute__((weak)) void uGUIClanStatus::setHistoryListItems(const uGUIClanStatus::cHistoryListItems& historyListItems) {
    DDON_STUB("uGUIClanStatus::setHistoryListItems")
    /* stub */
}

uGUIClanStatus::~uGUIClanStatus() {
    if (mpGUIAreaInfo == nullptr) {
        return;
    }
    mpGUIAreaInfo->kill();
    mpGUIAreaInfo = nullptr;
}

void uGUIClanStatus::kill() {
    if (mpGUIAreaInfo != nullptr) {
        mpGUIAreaInfo->kill();
        mpGUIAreaInfo = nullptr;
    }
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanStatus::move() {
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateEdit)) {
        if (static_cast<unsigned int>(sMenu::getInstance()->mMenuEditClan.moveEditClan() - 1) <= 2) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateWait);
        }
    } else {
        if ((mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateAreaInfo)) == true) {
            if (mpGUIAreaInfo != nullptr) {
                if (mpGUIAreaInfo->mResult == RESULT_EXIT) {
                    mpGUIAreaInfo->kill();
                    mpGUIAreaInfo = nullptr;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateWait);
                }
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateWait);
            }
        }
    }
    this->uGUIBase::move();
}

void uGUIClanStatus::updatePtr() {
    if (mpGUIAreaInfo == nullptr) {
        return;
    }
    if (mpGUIAreaInfo->isEnable()) {
        return;
    }
    mpGUIAreaInfo = nullptr;
}

s32 uGUIClanStatus::getSMenuCursorX() {
    return 0;
}

s32 uGUIClanStatus::getSMenuCursorY() {
    if (mScrollListMember.mpVCtrl != nullptr) {
        return mScrollListMember.mpVCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

s32 uGUIClanStatus::getSMenuTab() {
    static const s32 tab_selects[3] = {
        0,
        1,
        2,
    };
    const s32 tab_id = mControlMgr.getCurrentPos(0u);
    if (static_cast<unsigned int>(tab_id) <= 2) {
        return tab_selects[tab_id];
    } else {
        return 0;
    }
}

u32 uGUIClanStatus::getMemberListCursorPos() {
    return static_cast<u32>(mControlMgr.getCurrentPos(4u));
}

void uGUIClanStatus::resetMemberListSize(u32 listSize, u32 cursorPos) {
    mControlMgr.resetItemNum(4u, mScrollListMember.length(), cursorPos);
}

void uGUIClanStatus::initMembers() {
    // Approximate from the ELF
    if (sMenu::getInstance()->mClanInfoManager.isMove()) {
        if (sMenu::getInstance()->mClanInfoManager.mpClanParam != nullptr) {
            mIsMyClan = (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) && (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == sMenu::getInstance()->mClanInfoManager.mpClanParam->m_ClanServerParam.m_unID);
            if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) && (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == sMenu::getInstance()->mClanInfoManager.mpClanParam->m_ClanServerParam.m_unID)) {
                mIsMaster = static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader();
            } else {
                mIsMaster = false;
            }
        } else {
            mIsMyClan = false;
            mIsMaster = false;
        }
    } else {
        mIsMyClan = true;
        mIsMaster = static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader();
    }
}

void uGUIClanStatus::setupInstances() {
    cGUIInstance* t0 = getInstance(46u, false);
    if ((mpINST_scr_bar = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
        t0->setVisible(false);
    }
    mpINST_Null_list00 = static_cast<cGUIInstNull*>(getInstance(33u, false));
    mpINST_msg_text = static_cast<cGUIInstAnimation*>(getInstance(245u, false));
    mStatus.mpINST_fix_leader = static_cast<cGUIInstAnimation*>(getInstance(34u, false));
}

void uGUIClanStatus::setupObjects() {
    this->uGUIClanStatusBase::setupObjects();
    setObjectMessageFromId(10u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u), 0u, false);
    setObjectMessageFromId(10u, 4u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u), 0u, false);
    setObjectMessageFromId(8u, 35u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21u), 0u, false);
    setObjectMessageFromId(8u, 39u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 119u), 0u, false);
    setObjectMessageFromId(8u, 38u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 19u), 0u, false);
    setObjectMessageFromId(16u, 14u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), 0u, false);
    setObjectMessageFromId(16u, 15u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 17u), 0u, false);
    setObjectMessageFromId(16u, 52u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 25u), 0u, false);
    setObjectMessageFromId(16u, 54u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 19u), 0u, false);
    setObjectMessageFromId(17u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 0u, false);
    setObjectMessageFromId(17u, 10u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), 0u, false);
    setObjectMessageFromId(17u, 16u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u), 0u, false);
    setObjectMessageFromId(121u, 2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u), 0u, false);
    mStatus.mpOBJ_msg_clanname_m_clanname = static_cast<cGUIObjMessage*>(getObjectFromId(8u, 10u));
    mStatus.mpOBJ_msg_clanname_m_abbreviate = static_cast<cGUIObjMessage*>(getObjectFromId(8u, 12u));
    mStatus.mpOBJ_msg_clanname_m_master = static_cast<cGUIObjMessage*>(getObjectFromId(8u, 14u));
    mStatus.mpOBJ_msg_clanname_m_clanlvnum = static_cast<cGUIObjMessage*>(getObjectFromId(8u, 36u));
    mStatus.mpOBJ_msg_clanname_m_clanpoint = static_cast<cGUIObjMessage*>(getObjectFromId(8u, 37u));
    mStatus.mpOBJ_msg_status00_m_member = static_cast<cGUIObjMessage*>(getObjectFromId(16u, 16u));
    mStatus.mpOBJ_msg_status00_m_date = static_cast<cGUIObjMessage*>(getObjectFromId(16u, 17u));
    mStatus.mpOBJ_msg_status00_m_cpnum = static_cast<cGUIObjMessage*>(getObjectFromId(16u, 53u));
    mStatus.mpOBJ_msg_status00_m_title = static_cast<cGUIObjMessage*>(getObjectFromId(16u, 18u));
    cGUIObject* t0 = getObjectFromId(121u, 3u);
    if ((mStatus.mpOBJ_msg_status02_m_text00 = static_cast<cGUIObjMessage*>(t0)) != nullptr) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
        cGUIObject* t1 = getObjectFromId(121u, 13u);
        if ((mStatus.mpOBJ_msg_status02_m_text01 = static_cast<cGUIObjMessage*>(t1)) != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296)) & 247;
        }
        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
        cGUIObject* t3 = getObjectFromId(121u, 11u);
        mStatus.mpOBJ_msg_status02_m_section01 = static_cast<cGUIObjMessage*>(t3);
        setObjectMessage(t3, t2, 0u, false);
        mpOBJ_msg_list_m_history = static_cast<cGUIObjMessage*>(getObjectFromId(311u, 17u));
    } else {
        cGUIObject* t1 = getObjectFromId(121u, 13u);
        if ((mStatus.mpOBJ_msg_status02_m_text01 = static_cast<cGUIObjMessage*>(t1)) != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 296)) & 247;
        }
        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
        cGUIObject* t3 = getObjectFromId(121u, 11u);
        mStatus.mpOBJ_msg_status02_m_section01 = static_cast<cGUIObjMessage*>(t3);
        setObjectMessage(t3, t2, 0u, false);
        mpOBJ_msg_list_m_history = static_cast<cGUIObjMessage*>(getObjectFromId(311u, 17u));
    }
}

__attribute__((weak)) void uGUIClanStatus::setupRefrenceUIs() {
    DDON_STUB("uGUIClanStatus::setupRefrenceUIs")
    /* stub */
}

__attribute__((weak)) void uGUIClanStatus::setupControls() {
    DDON_STUB("uGUIClanStatus::setupControls")
    /* stub */
}

void uGUIClanStatus::moveInput() {
    // Approximate from the ELF
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateWait))) {
        return;
    }
    sMenu* t0 = sMenu::getInstance();
    if (t0->mMenuClanMemberList.isMove()) {
        if (t0->mMenuClanMemberList.mpList != nullptr) {
            if (t0->mMenuClanMemberList.mpList->getRemakeListFlag()) {
                if (mScrollListMember.mInfoArray.mLength != 0) {
                    u32 t1 = getMemberListCursorPos();
                    mScrollListMember.clearInfo();
                    initScrollListMember();
                    u32 t2 = mScrollListMember.length();
                    if (t2 != 0) {
                        resetMemberListSize(t2, (t1 < t2) ? t1 : (t2 - 1u));
                        mScrollListMember.setListPos((t1 < t2) ? t1 : (t2 - 1u), true);
                    } else {
                        resetMemberListSize(t2, 0u);
                        mScrollListMember.setListPos(0u, true);
                    }
                    if (isWindowActive()) {
                        if (!sMenu::getInstance()->mClanInfoManager.mBusyFlag) {
                            mControlMgr.offAllFocus();
                            mControlMgr.setCategoryFocus(0u, true);
                            const s32 tab_id = mControlMgr.getCurrentPos(0u);
                            if (tab_id != 2) {
                                if (tab_id == 1) {
                                    mControlMgr.setCategoryFocus(2u, true);
                                } else {
                                    if (tab_id == 0) {
                                        mControlMgr.setCategoryFocus(1u, true);
                                    }
                                }
                            } else {
                                mControlMgr.setCategoryFocus(3u, true);
                            }
                            mControlMgr.moveInput();
                            mCloseButton.execute();
                        }
                    }
                } else {
                    mScrollListMember.clearInfo();
                    initScrollListMember();
                    u32 t2 = mScrollListMember.length();
                    if (t2 != 0) {
                        resetMemberListSize(t2, (t2 <= 0u) ? (t2 - 1u) : 0u);
                        mScrollListMember.setListPos((t2 <= 0u) ? (t2 - 1u) : 0u, true);
                    } else {
                        resetMemberListSize(t2, 0u);
                        mScrollListMember.setListPos(0u, true);
                    }
                    if (isWindowActive()) {
                        if (!sMenu::getInstance()->mClanInfoManager.mBusyFlag) {
                            mControlMgr.offAllFocus();
                            mControlMgr.setCategoryFocus(0u, true);
                            const s32 tab_id = mControlMgr.getCurrentPos(0u);
                            if (tab_id != 2) {
                                if (tab_id == 1) {
                                    mControlMgr.setCategoryFocus(2u, true);
                                } else {
                                    if (tab_id == 0) {
                                        mControlMgr.setCategoryFocus(1u, true);
                                    }
                                }
                            } else {
                                mControlMgr.setCategoryFocus(3u, true);
                            }
                            mControlMgr.moveInput();
                            mCloseButton.execute();
                        }
                    }
                }
            } else {
                if (isWindowActive()) {
                    if (!sMenu::getInstance()->mClanInfoManager.mBusyFlag) {
                        mControlMgr.offAllFocus();
                        mControlMgr.setCategoryFocus(0u, true);
                        const s32 tab_id = mControlMgr.getCurrentPos(0u);
                        if (tab_id != 2) {
                            if (tab_id == 1) {
                                mControlMgr.setCategoryFocus(2u, true);
                            } else {
                                if (tab_id == 0) {
                                    mControlMgr.setCategoryFocus(1u, true);
                                }
                            }
                        } else {
                            mControlMgr.setCategoryFocus(3u, true);
                        }
                        mControlMgr.moveInput();
                        mCloseButton.execute();
                    }
                }
            }
        } else {
            if (isWindowActive()) {
                if (!sMenu::getInstance()->mClanInfoManager.mBusyFlag) {
                    mControlMgr.offAllFocus();
                    mControlMgr.setCategoryFocus(0u, true);
                    const s32 tab_id = mControlMgr.getCurrentPos(0u);
                    if (tab_id != 2) {
                        if (tab_id == 1) {
                            mControlMgr.setCategoryFocus(2u, true);
                        } else {
                            if (tab_id == 0) {
                                mControlMgr.setCategoryFocus(1u, true);
                            }
                        }
                    } else {
                        mControlMgr.setCategoryFocus(3u, true);
                    }
                    mControlMgr.moveInput();
                    mCloseButton.execute();
                }
            }
        }
    } else {
        if (isWindowActive()) {
            if (!sMenu::getInstance()->mClanInfoManager.mBusyFlag) {
                mControlMgr.offAllFocus();
                mControlMgr.setCategoryFocus(0u, true);
                const s32 tab_id = mControlMgr.getCurrentPos(0u);
                if (tab_id != 2) {
                    if (tab_id == 1) {
                        mControlMgr.setCategoryFocus(2u, true);
                    } else {
                        if (tab_id == 0) {
                            mControlMgr.setCategoryFocus(1u, true);
                        }
                    }
                } else {
                    mControlMgr.setCategoryFocus(3u, true);
                }
                mControlMgr.moveInput();
                mCloseButton.execute();
            }
        }
    }
}

void uGUIClanStatus::moveEvent() {
    mScrollListMember.moveEvent();
    mHistoryList.mScrollList.moveEvent();
    switch (getInputEvent() - 66u) {
        case 0:
        {
            if (mMemberDispMode == MEMBER_DISP_MODE_LOGIN) {
                mMemberDispMode = MEMBER_DISP_MODE_COMMENT;
            } else {
                if (mMemberDispMode == MEMBER_DISP_MODE_DEFAULT) {
                    mMemberDispMode = MEMBER_DISP_MODE_LOGIN;
                } else {
                    mMemberDispMode = MEMBER_DISP_MODE_DEFAULT;
                }
            }
            setColumnNames(COLUMN_TYPE_MEMBER);
            mScrollListMember.resetListItem();
            break;
        }
        case 1:
        {
            s32 t0 = mControlMgr.getCurrentPos(0u);
            if (t0 == 2) {
                setFlowAndInit(8u, false);
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                setColumnNames(static_cast<COLUMN_TYPE>(t0));
            } else {
                if (t0 == 1) {
                    setFlowAndInit(5u, false);
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                    setColumnNames(static_cast<COLUMN_TYPE>(t0));
                } else {
                    setFlowAndInit(3u, false);
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                    setColumnNames(COLUMN_TYPE_NONE);
                }
            }
            break;
        }
        case 2:
        {
            if (sMenu::getInstance()->mMenuClanInfoDisp.getClanParam() != nullptr) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyClanParam(*sMenu::getInstance()->mMenuClanInfoDisp.getClanParam(), mEditClanParam);
                sMenu::getInstance()->mMenuEditClan.initEditClan(1, mEditClanParam, static_cast<uGUIBase*>(nullptr));
                (sMenu::mpInstance)->mMenuEditClan.cMenuBase::setGUIBasePointerPriority(mBasePointerPrio - mPointerPrioRange);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateEdit);
            }
            break;
        }
        case 3:
        {
            uGUIMenuAreaInfo* t1 = new (16u) uGUIMenuAreaInfo;
            if ((mpGUIAreaInfo = t1) != nullptr) {
                t1->mMode = 2;
                sUnit* t2 = sUnit::getInstance();
                t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIAreaInfo), getUnitGroup());
                mpGUIAreaInfo->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatus::updateAreaInfo);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

u32 uGUIClanStatus::evCtrlChangeTab(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIClanStatus::evCtrlEditStatus(cControl::Message* msg) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_STATUS_CHANGE, static_cast<const CClanMemberInfo*>(nullptr))) {
        setInputEvent(68u);
    }
    return 0;
}

u32 uGUIClanStatus::evCtrlAreaInfo(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

void uGUIClanStatus::onUpdateInit() {
    const s32 tab_select = sMenu::getInstance()->mClanInfoManager.mMenuCursor[0];
    if (tab_select != 2) {
        if (tab_select == 1) {
            mControlMgr.setCurrentPos(0u, tab_select);
            s32 t0 = mControlMgr.getCurrentPos(0u);
            if (t0 == 2) {
                setFlowAndInit(8u, false);
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                setColumnNames(static_cast<COLUMN_TYPE>(t0));
            } else {
                if (t0 == 1) {
                    setFlowAndInit(5u, false);
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                    setColumnNames(static_cast<COLUMN_TYPE>(t0));
                } else {
                    setFlowAndInit(3u, false);
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                    setColumnNames(COLUMN_TYPE_NONE);
                }
            }
        } else {
            mControlMgr.setCurrentPos(0u, 0);
            s32 t0 = mControlMgr.getCurrentPos(0u);
            if (t0 == 2) {
                setFlowAndInit(8u, false);
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                setColumnNames(static_cast<COLUMN_TYPE>(t0));
            } else {
                if (t0 == 1) {
                    setFlowAndInit(5u, false);
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                    setColumnNames(static_cast<COLUMN_TYPE>(t0));
                } else {
                    setFlowAndInit(3u, false);
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                    setColumnNames(COLUMN_TYPE_NONE);
                }
            }
        }
    } else {
        mControlMgr.setCurrentPos(0u, tab_select);
        s32 t0 = mControlMgr.getCurrentPos(0u);
        if (t0 == 2) {
            setFlowAndInit(8u, false);
            mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
            setColumnNames(static_cast<COLUMN_TYPE>(t0));
        } else {
            if (t0 == 1) {
                setFlowAndInit(5u, false);
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                setColumnNames(static_cast<COLUMN_TYPE>(t0));
            } else {
                setFlowAndInit(3u, false);
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
                setColumnNames(COLUMN_TYPE_NONE);
            }
        }
    }
}

void uGUIClanStatus::onUpdateWait() {
    const s32 tab_id = mControlMgr.getCurrentPos(0u);
    unsigned int i0_3;
    unsigned int v0_10;
    unsigned int v1_10;
    if (tab_id != 2) {
        if (tab_id == 1) {
            bool t1 = mIsMyClan;
            if (t1) {
                updateDispMember();
                cGUIInstAnimation* t3 = mpINST_scr_bar;
                if (t3 != nullptr) {
                    bool t4 = mIsVisibleScrollBar;
                    t3->setVisible(t4);
                }
                u32 t9 = mRefrenceUIArray.mLength;
                if (t9 == 0) {
                    v1_10 = 4;
                    f32 t13 = getDeltaTime();
                    mClanEmblem.updateArcLoader(t13);
                    mButtonGuide.setDispBit(v1_10);
                    return;
                }
                i0_3 = 0;
                v0_10 = 4;
            } else {
                updateDispMember();
                cGUIInstAnimation* t3 = mpINST_scr_bar;
                if (t3 != nullptr) {
                    bool t4 = mIsVisibleScrollBar;
                    t3->setVisible(t4);
                }
                u32 t9 = mRefrenceUIArray.mLength;
                if (t9 == 0) {
                    v1_10 = 0;
                    f32 t13 = getDeltaTime();
                    mClanEmblem.updateArcLoader(t13);
                    mButtonGuide.setDispBit(v1_10);
                    return;
                }
                i0_3 = 0;
                v0_10 = 0;
            }
        } else {
            if (tab_id == 0) {
                bool t5 = mIsMyClan;
                if (t5) {
                    sNetwork* t6 = sNetwork::getInstance();
                    bool t7 = static_cast<sNetworkExt*>(t6)->isClanPermission(nClan::CLAN_PERMISSION_STATUS_CHANGE, static_cast<const CClanMemberInfo*>(nullptr));
                    updateDispStatus();
                    u32 t9 = mRefrenceUIArray.mLength;
                    if (t9 == 0) {
                        v1_10 = (t7 * 2) + 1;
                        f32 t13 = getDeltaTime();
                        mClanEmblem.updateArcLoader(t13);
                        mButtonGuide.setDispBit(v1_10);
                        return;
                    }
                    i0_3 = 0;
                    v0_10 = (t7 * 2) + 1;
                } else {
                    updateDispStatus();
                    u32 t9 = mRefrenceUIArray.mLength;
                    if (t9 == 0) {
                        v1_10 = 0;
                        f32 t13 = getDeltaTime();
                        mClanEmblem.updateArcLoader(t13);
                        mButtonGuide.setDispBit(v1_10);
                        return;
                    }
                    i0_3 = 0;
                    v0_10 = 0;
                }
            } else {
                u32 t9 = mRefrenceUIArray.mLength;
                if (t9 == 0) {
                    v1_10 = 0;
                    f32 t13 = getDeltaTime();
                    mClanEmblem.updateArcLoader(t13);
                    mButtonGuide.setDispBit(v1_10);
                    return;
                }
                i0_3 = 0;
                v0_10 = 0;
            }
        }
    } else {
        updateDispHistory();
        u32 t9 = mRefrenceUIArray.mLength;
        if (t9 == 0) {
            v1_10 = 0;
            f32 t13 = getDeltaTime();
            mClanEmblem.updateArcLoader(t13);
            mButtonGuide.setDispBit(v1_10);
            return;
        }
        i0_3 = 0;
        v0_10 = 0;
    }
    for (;;) {
        MtObject* * t10 = mRefrenceUIArray.getBuffer();
        MtObject* t11 = t10[static_cast<int>(i0_3)];
        static_cast<cReferenceUIBase*>(t11)->update();
        u32 t12 = mRefrenceUIArray.mLength;
        if ((i0_3 + 1u) < t12) {
            i0_3 += 1u;
        } else {
            v1_10 = v0_10;
            break;
        }
    }
    f32 t13 = getDeltaTime();
    mClanEmblem.updateArcLoader(t13);
    mButtonGuide.setDispBit(v1_10);
}

void uGUIClanStatus::updateEdit() {
    if (mRefrenceUIArray.mLength == 0) {
        mClanEmblem.updateArcLoader(getDeltaTime());
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mClanEmblem.updateArcLoader(getDeltaTime());
}

void uGUIClanStatus::updateAreaInfo() {
    if (mRefrenceUIArray.mLength == 0) {
        mClanEmblem.updateArcLoader(getDeltaTime());
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mClanEmblem.updateArcLoader(getDeltaTime());
}

void uGUIClanStatus::updateDispStatus() {
    const CClanParam* const clan_param = sMenu::getInstance()->getMenuClanInfoDisp()->getClanParam();
    if (clan_param != nullptr) {
        MtStringEx<64> char_name;
        MtStringEx<16> str_num;
        const CClanUserParam& clan_user_param = clan_param->m_ClanUserParam;
        const CClanServerParam& clan_server_param = clan_param->m_ClanServerParam;
        setObjectMessage(mStatus.mpOBJ_msg_clanname_m_clanname, clan_user_param.m_wstrName, 0, false);
        setMsgAnalyzerWork(0, clan_user_param.m_wstrShortName);
        setObjectMessage(mStatus.mpOBJ_msg_clanname_m_abbreviate, getGMDMsg(13, 0), 0, false);
        if (mStatus.mpOBJ_msg_clanname_m_clanname != nullptr && mStatus.mpOBJ_msg_clanname_m_abbreviate != nullptr) {
            const f32 size_x = mStatus.mpOBJ_msg_clanname_m_clanname->getMessageWidth() + 5.0f;
            mStatus.mpOBJ_msg_clanname_m_abbreviate->setPositionX(size_x + mStatus.mpOBJ_msg_clanname_m_clanname->getPositionX());
        }
        const CCharacterName& character_name = clan_server_param.m_MasterInfo.m_CharacterListElement.m_BaseInfo.m_CharacterName;
        cGUIUtility::makeCharName(char_name, character_name.m_wstrFirstName, character_name.m_wstrLastName);
        setObjectMessage(mStatus.mpOBJ_msg_clanname_m_master, char_name, 0, false);
        str_num.format("%u", clan_server_param.m_usLv);
        setObjectMessage(mStatus.mpOBJ_msg_clanname_m_clanlvnum, str_num, 0, false);
        MtStringEx<32> total_clan_point;
        cGUIUtility::makeTotalClanPoint(total_clan_point, clan_server_param.m_unTotalClanPoint, clan_server_param.m_unNextClanPoint);
        setObjectMessage(mStatus.mpOBJ_msg_clanname_m_clanpoint, total_clan_point, 0, false);
        mClanEmblem.applyParam(*clan_param);
        setMsgAnalyzerWork(0, clan_server_param.m_usMemberNum);
        setObjectMessage(mStatus.mpOBJ_msg_status00_m_member, getGMDMsg(20, 0), 0, false);
        {
            MtString date;
            cGUIUtility::makeDateString(clan_user_param.m_llCreated, date);
            setObjectMessage(mStatus.mpOBJ_msg_status00_m_date, date, 0, false);
        }
        {
            MtString clan_point;
            cGUIUtility::makeNumberString(clan_point, clan_server_param.m_unMoneyClanPoint, false);
            setObjectMessage(mStatus.mpOBJ_msg_status00_m_cpnum, clan_point, 0, false);
        }
        if (mIsMyClan) {
            const u32 clan_public_msg_id = clan_user_param.m_bIsPublish ? 95 : 96;
            setObjectMessage(mStatus.mpOBJ_msg_status00_m_title, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), clan_public_msg_id), 0, false);
        }
        mClanPolicyMessages.applyPolicy(clan_user_param.m_unMotto, clan_user_param.m_unActiveDays, clan_user_param.m_unActiveTime, clan_user_param.m_unCharacteristic);
        {
            MtString comment;
            cGUIUtility::replaceNGWord(comment, clan_user_param.m_wstrComment);
            setObjectMessage(mStatus.mpOBJ_msg_status02_m_text00, comment, 0, false);
        }
        if (mIsMyClan) {
            MtString message;
            cGUIUtility::replaceNGWord(message, clan_user_param.m_wstrBoardMessage);
            setObjectMessage(mStatus.mpOBJ_msg_status02_m_text01, message, 0, false);
        }
        cGUIUtility::setVisible(mStatus.mpOBJ_msg_status02_m_section01, mIsMyClan);
    }
}

void uGUIClanStatus::updateDispHistory() {
    f32 t0 = getDeltaTime();
    bool t1 = mHistoryList.mScrollList.uGUIBase::cScrollList::update(t0);
    u32 t3 = mHistoryList.mScrollList.mVisualInfoArray.mLength;
    if (t3 == 0) {
        bool t4 = mIsInitScrollListHistory;
        if (t4) {
            rGUIMessage* t5 = mpGUIMsgs.elems[0];
            cGUIObjMessage* t6 = mpOBJ_msg_text_m_text;
            sGUI* t7 = sGUI::getInstance();
            MT_CTSTR t8 = static_cast<sGUIExt*>(t7)->getMsgFromIdxInfo(t5, 28u);
            setObjectMessage(static_cast<cGUIObject*>(t6), t8, 0u, false);
            cGUIInstAnimation* t12 = mpINST_msg_text;
            if (t12 != nullptr) {
                t12->setVisible(t3 == 0);
                cGUIInstAnimation* t15 = mpINST_msg_text;
                if (t15 != nullptr) {
                    t15->setExecute(t3 == 0);
                }
            }
        } else {
            cGUIInstAnimation* t12 = mpINST_msg_text;
            if (t12 != nullptr) {
                t12->setVisible(t3 == 0);
                cGUIInstAnimation* t15 = mpINST_msg_text;
                if (t15 != nullptr) {
                    t15->setExecute(t3 == 0);
                }
            }
        }
    } else {
        cGUIInstAnimation* t12 = mpINST_msg_text;
        if (t12 != nullptr) {
            t12->setVisible(t3 == 0);
            cGUIInstAnimation* t15 = mpINST_msg_text;
            if (t15 != nullptr) {
                t15->setExecute(t3 == 0);
            }
        }
    }
}

__attribute__((weak)) void uGUIClanStatus::makeHistoryDetail(MtString& detail, u8 historyType, MT_CTSTR firstName, MT_CTSTR lastName, u32 param1, u32 param2, u32 param3, MT_CTSTR freeText) {
    DDON_STUB("uGUIClanStatus::makeHistoryDetail")
    /* stub */
}

void uGUIClanStatus::showHistoryListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase != nullptr && pInfoBase != nullptr) {
        static_cast<uGUIClanStatus::cHistoryItem*>(pItemBase)->show(*static_cast<uGUIClanStatus::cHistoryInfo*>(pInfoBase));
    }
}

void uGUIClanStatus::hideHistoryListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cHistoryItem* const item = static_cast<cHistoryItem*>(pItemBase);
    if (item->mpOBJ_msg_list_m_date != nullptr) {
        item->mpOBJ_msg_list_m_date->clearMessage();
    }
    if (item->mpOBJ_msg_list_m_history != nullptr) {
        item->mpOBJ_msg_list_m_history->clearMessage();
    }
    if (item->mpINST_Null_list == nullptr) {
        return;
    }
    item->mpINST_Null_list->setVisible(false);
}

MtObject* uGUIClanStatus::MyDTI::newInstance() const {
    return new (16u) uGUIClanStatus;
}

const MtDTI& uGUIClanStatus::cHistoryItem::getDTI() const {
    return uGUIClanStatus::cHistoryItem::DTI;
}

void uGUIClanStatus::cHistoryItem::show(uGUIClanStatus::cHistoryInfo& info) {
    const u64 date = info.getDate();
    {
        MtString t1;
        cGUIUtility::makeDateString(date, t1);
        cGUIObjMessage* const t3 = mpOBJ_msg_list_m_date;
        const MT_CTSTR t2 = t1.ptr();
        if (t3 != nullptr) {
            t3->setMessage(t2, static_cast<u32>(strlen(t2)));
        }
    }
    
    // workaround
    const MT_CTSTR detail = reinterpret_cast<const MtString*>(
        reinterpret_cast<const MT_CHAR*>(&info) + 0x30)->ptr();
    if (mpOBJ_msg_list_m_history != nullptr) {
        mpOBJ_msg_list_m_history->setMessage(detail, static_cast<u32>(strlen(detail)));
    }
    
    if (mpINST_Null_list != nullptr) {
        mpINST_Null_list->setPositionY(info.mTopPos);
        if (mpINST_Null_list != nullptr) {
            mpINST_Null_list->setVisible(true);
        }
    }
}

MtObject* uGUIClanStatus::cHistoryItem::MyDTI::newInstance() const {
    return new (16u) uGUIClanStatus::cHistoryItem;
}

const MtDTI& uGUIClanStatus::cHistoryInfo::getDTI() const {
    return uGUIClanStatus::cHistoryInfo::DTI;
}

MtObject* uGUIClanStatus::cHistoryInfo::MyDTI::newInstance() const {
    return new (16u) uGUIClanStatus::cHistoryInfo;
}

uGUIClanStatus::cHistoryList::~cHistoryList() {
}

__attribute__((weak)) void uGUIClanStatus::cHistoryList::setup(uGUIClanStatus& owner, uGUIClanStatus::HistoryItems& items) {
    DDON_STUB("uGUIClanStatus::cHistoryList::setup")
    /* stub */
}

const MtDTI& uGUIClanStatusBase::getDTI() const {
    return uGUIClanStatusBase::DTI;
}

uGUIClanStatusBase::~uGUIClanStatusBase() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIClanStatusBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLAN_STATUS_GUI"), 129u, 1471352082l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_STATUS_GMD", 0u);
}

void uGUIClanStatusBase::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    initMembers();
    initFlow();
    setupInstances();
    setupObjects();
    setupRefrenceUIs();
    setupControls();
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(false);
    }
    mIsSetup = true;
}

void uGUIClanStatusBase::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanStatusBase::move() {
    this->uGUIBase::move();
}

bool uGUIClanStatusBase::show() {
    if (mIsSetup) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatusBase::updateInit);
    }
    return mIsSetup;
}

void uGUIClanStatusBase::updateMemberList() {
    u32 cursor_pos = (mScrollListMember.length() != 0) ? getMemberListCursorPos() : 0;
    mScrollListMember.clearInfo();
    initScrollListMember();
    const u32 list_size = mScrollListMember.length();
    if (list_size == 0) {
        cursor_pos = 0;
    } else if (cursor_pos >= list_size) {
        cursor_pos = list_size - 1;
    }
    resetMemberListSize(list_size, cursor_pos);
    mScrollListMember.setListPos(cursor_pos, true);
}

u32 uGUIClanStatusBase::getMemberListCursorPos() {
    return 0;
}

void uGUIClanStatusBase::resetMemberListSize(u32 listSize, u32 cursorPos) {
}

void uGUIClanStatusBase::initMembers() {
}

void uGUIClanStatusBase::initFlow() {
    setFlowAndInit(10u, false);
}

void uGUIClanStatusBase::setupInstances() {
    cGUIInstance* t0 = getInstance(46u, false);
    if ((mpINST_scr_bar = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
        t0->setVisible(false);
    }
    mpINST_Null_list00 = static_cast<cGUIInstNull*>(getInstance(33u, false));
    mpINST_msg_text = static_cast<cGUIInstAnimation*>(getInstance(245u, false));
}

void uGUIClanStatusBase::setupObjects() {
    mpOBJ_msg_text_m_text = static_cast<cGUIObjMessage*>(getObjectFromId(245u, 2u));
    mpOBJ_mask_top = static_cast<cGUIObjPolygon*>(getObjectFromId(32u, 4u));
    mpOBJ_mask_center = static_cast<cGUIObjPolygon*>(getObjectFromId(32u, 2u));
    mpOBJ_mask_bottom = static_cast<cGUIObjPolygon*>(getObjectFromId(32u, 3u));
    mpOBJ_msg_select_m_sections.elems[0] = static_cast<cGUIObjMessage*>(getObjectFromId(29u, 4u));
    mpOBJ_msg_select_m_sections.elems[1] = static_cast<cGUIObjMessage*>(getObjectFromId(29u, 20u));
    mpOBJ_msg_select_m_sections.elems[2] = static_cast<cGUIObjMessage*>(getObjectFromId(29u, 23u));
    mpOBJ_msg_select_m_sections.elems[3] = static_cast<cGUIObjMessage*>(getObjectFromId(29u, 26u));
    mpOBJ_msg_select_m_sections.elems[4] = static_cast<cGUIObjMessage*>(getObjectFromId(29u, 46u));
    mpOBJ_msg_select_m_sections.elems[5] = static_cast<cGUIObjMessage*>(getObjectFromId(29u, 47u));
}

void uGUIClanStatusBase::setupRefrenceUIs() {
    mCloseButton.setup(static_cast<uGUIBase*>(this), getInstance(97u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIClanStatusBase::evCtrlCancel));
    mButtonGuide.setup(static_cast<uGUIBase*>(this), getInstance(9u, false), 0.0f);
    setupScrollListMember();
}

void uGUIClanStatusBase::setupControls() {
    mControlMgr.setup(static_cast<uGUIBase*>(this));
    mControlMgr.mIsChildPosTransfar = false;
}

u32 uGUIClanStatusBase::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIClanStatusBase::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIClanStatusBase::evCtrlDispChange(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

void uGUIClanStatusBase::updateInit() {
    onUpdateInit();
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(true);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClanStatusBase::updateWait);
}

void uGUIClanStatusBase::updateWait() {
    onUpdateWait();
}

void uGUIClanStatusBase::onUpdateInit() {
}

void uGUIClanStatusBase::onUpdateWait() {
}

__attribute__((weak)) void uGUIClanStatusBase::setColumnNames(uGUIClanStatusBase::COLUMN_TYPE columnType) {
    DDON_STUB("uGUIClanStatusBase::setColumnNames")
    /* stub */
}

__attribute__((weak)) void uGUIClanStatusBase::setupScrollListMember() {
    DDON_STUB("uGUIClanStatusBase::setupScrollListMember")
    /* stub */
}

__attribute__((weak)) void uGUIClanStatusBase::initScrollListMember() {
    DDON_STUB("uGUIClanStatusBase::initScrollListMember")
    /* stub */
}

__attribute__((weak)) void uGUIClanStatusBase::showListItemMember(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIClanStatusBase::showListItemMember")
    /* stub */
}

void uGUIClanStatusBase::hideListItemMember(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cScrollListItemMember* const item = static_cast<cScrollListItemMember*>(pItemBase);
    if (item->mpINST_Null_list == nullptr) {
        return;
    }
    item->mpINST_Null_list->setVisible(false);
    if (item->mpINST_Null_list == nullptr) {
        return;
    }
    item->mpINST_Null_list->setExecute(false);
}

void uGUIClanStatusBase::updateDispMember() {
    f32 t0 = getDeltaTime();
    bool t1 = mScrollListMember.uGUIBase::cScrollList::update(t0);
    u32 t3 = mScrollListMember.length();
    if (t3 == 0) {
        bool t4 = mIsInitScrollListMember;
        if (t4) {
            rGUIMessage* t5 = mpGUIMsgs.elems[0];
            cGUIObjMessage* t6 = mpOBJ_msg_text_m_text;
            sGUI* t7 = sGUI::getInstance();
            MT_CTSTR t8 = static_cast<sGUIExt*>(t7)->getMsgFromIdxInfo(t5, 24u);
            if (t6 != nullptr) {
                if (t8 != nullptr) {
                    size_t t10 = strlen(t8);
                    t6->setMessage(t8, static_cast<unsigned int>(t10));
                    cGUIInstAnimation* t16 = mpINST_msg_text;
                    if (t16 != nullptr) {
                        t16->setVisible(t3 == 0);
                        cGUIInstAnimation* t19 = mpINST_msg_text;
                        if (t19 != nullptr) {
                            t19->setExecute(t3 == 0);
                        }
                    }
                } else {
                    t6->clearMessage();
                    cGUIInstAnimation* t16 = mpINST_msg_text;
                    if (t16 != nullptr) {
                        t16->setVisible(t3 == 0);
                        cGUIInstAnimation* t19 = mpINST_msg_text;
                        if (t19 != nullptr) {
                            t19->setExecute(t3 == 0);
                        }
                    }
                }
            } else {
                cGUIInstAnimation* t16 = mpINST_msg_text;
                if (t16 != nullptr) {
                    t16->setVisible(t3 == 0);
                    cGUIInstAnimation* t19 = mpINST_msg_text;
                    if (t19 != nullptr) {
                        t19->setExecute(t3 == 0);
                    }
                }
            }
        } else {
            cGUIInstAnimation* t16 = mpINST_msg_text;
            if (t16 != nullptr) {
                t16->setVisible(t3 == 0);
                cGUIInstAnimation* t19 = mpINST_msg_text;
                if (t19 != nullptr) {
                    t19->setExecute(t3 == 0);
                }
            }
        }
    } else {
        cGUIInstAnimation* t16 = mpINST_msg_text;
        if (t16 != nullptr) {
            t16->setVisible(t3 == 0);
            cGUIInstAnimation* t19 = mpINST_msg_text;
            if (t19 != nullptr) {
                t19->setExecute(t3 == 0);
            }
        }
    }
}

MtObject* uGUIClanStatusBase::MyDTI::newInstance() const {
    return new (16u) uGUIClanStatusBase;
}

const MtDTI& uGUIClanStatusBase::cScrollListItemMember::getDTI() const {
    return uGUIClanStatusBase::cScrollListItemMember::DTI;
}

void uGUIClanStatusBase::cScrollListItemMember::setup(uGUIClanStatusBase* owner, cGUIInstNull* instNull) {
    if (owner == nullptr) {
        return;
    }
    if (instNull == nullptr) {
        return;
    }
    cGUIInstance* t0 = owner->ManageDuplicate(static_cast<cGUIInstance*>(instNull), instNull->getParent());
    if ((mpINST_Null_list = static_cast<cGUIInstNull*>(t0)) == nullptr) {
        return;
    }
    cGUIInstance* t1 = t0->getDuplicateInstanceFromId(31u);
    if ((mpINST_msg_list = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
        mpOBJ_msg_list_m_name = static_cast<cGUIObjMessage*>(owner->getObjectFromId(t1, 2u));
        mpOBJ_msg_list_m_lv = static_cast<cGUIObjMessage*>(owner->getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_list), 10u));
        mpOBJ_msg_list_m_lobby = static_cast<cGUIObjMessage*>(owner->getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_list), 11u));
        mpOBJ_msg_list_m_date = static_cast<cGUIObjMessage*>(owner->getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_list), 18u));
        mpOBJ_msg_list_m_comment = static_cast<cGUIObjMessage*>(owner->getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_list), 34u));
        mpOBJ_msg_list_party_icon = static_cast<cGUIObjTexture*>(owner->getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_list), 32u));
        if (mpOBJ_msg_list_m_comment != nullptr) {
            mpOBJ_msg_list_m_comment->mMsgAttr = mpOBJ_msg_list_m_comment->mMsgAttr & 0xFFFFFFF7u;
        }
        mpInstFocus = mpINST_msg_list;
        mDefaultSeqID = 0xF4240;
        mFocusSeqID = 0xF4240;
        mSelectSeqID = 0xF4240;
        mDisableSeqID = 0xF4247;
    }
    cGUIInstance* t2 = mpINST_Null_list->getDuplicateInstanceFromId(34u);
    if ((mpINST_fix_leader = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
        cGUIInstAnimation* inst_fix_job = static_cast<cGUIInstAnimation*>(t2);
        if (inst_fix_job->mpObjRoot == nullptr) {
            mpOBJ_fix_leader_f_icon = nullptr;
        } else {
            mpOBJ_fix_leader_f_icon = static_cast<cGUIObjTexture*>(inst_fix_job->mpObjRoot->getObjectFromId(3u));
        }
    }
    mpINST_comment = static_cast<cGUIInstAnimation*>(mpINST_Null_list->getDuplicateInstanceFromId(236u));
    cGUIInstance* t3 = mpINST_Null_list->getDuplicateInstanceFromId(35u);
    if (t3 != nullptr) {
        mIconJob.setup(static_cast<uGUIBase*>(owner), t3);
    }
    cGUIInstance* t4 = mpINST_Null_list->getDuplicateInstanceFromId(262u);
    if (t4 != nullptr) {
        mIconOnlineStatus.setup(static_cast<uGUIBase*>(owner), t4);
    }
    mpInstMouseCollision = static_cast<cGUIInstance*>(mpINST_msg_list);
    mpObjMouseCollision = owner->getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_list), 35u);
    if (mpINST_Null_list == nullptr) {
        return;
    }
    mpINST_Null_list->setVisible(false);
    if (mpINST_Null_list == nullptr) {
        return;
    }
    mpINST_Null_list->setExecute(false);
}

MtObject* uGUIClanStatusBase::cScrollListItemMember::MyDTI::newInstance() const {
    return new (16u) uGUIClanStatusBase::cScrollListItemMember;
}

const MtDTI& uGUIClanStatusBase::cScrollListInfoMember::getDTI() const {
    return uGUIClanStatusBase::cScrollListInfoMember::DTI;
}

MtObject* uGUIClanStatusBase::cScrollListInfoMember::MyDTI::newInstance() const {
    return new (16u) uGUIClanStatusBase::cScrollListInfoMember;
}

uGUIClanMemberSelect::~uGUIClanMemberSelect() {
}

inline uGUIClanStatusBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanStatusBase::MyDTI uGUIClanStatusBase::DTI("uGUIClanStatusBase", &::uGUIBase::DTI, 11520ul, 0u, 0u);

inline uGUIClanStatusBase::cScrollListItemMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanStatusBase::cScrollListItemMember::MyDTI uGUIClanStatusBase::cScrollListItemMember::DTI("uGUIClanStatusBase::cScrollListItemMember", &::uGUIBase::cScrollListItemBase::DTI, 352ul, 0u, 0u);

inline uGUIClanStatusBase::cScrollListInfoMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanStatusBase::cScrollListInfoMember::MyDTI uGUIClanStatusBase::cScrollListInfoMember::DTI("uGUIClanStatusBase::cScrollListInfoMember", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIClanMemberSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanMemberSelect::MyDTI uGUIClanMemberSelect::DTI("uGUIClanMemberSelect", &::uGUIClanStatusBase::DTI, 11520ul, 0u, 0u);

inline uGUIClanStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanStatus::MyDTI uGUIClanStatus::DTI("uGUIClanStatus", &::uGUIClanStatusBase::DTI, 15760ul, 0u, 0u);

inline uGUIClanStatus::cHistoryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanStatus::cHistoryInfo::MyDTI uGUIClanStatus::cHistoryInfo::DTI("uGUIClanStatus::cHistoryInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIClanStatus::cHistoryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanStatus::cHistoryItem::MyDTI uGUIClanStatus::cHistoryItem::DTI("uGUIClanStatus::cHistoryItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

