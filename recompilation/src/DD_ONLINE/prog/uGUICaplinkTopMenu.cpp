// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUICaplinkTopMenu.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContentAchievementGet.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkChat.h"
#include "uGUICaplinkFriendList.h"
#include "uGUICaplinkMenuBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkProfileEdit.h"
#include "uGUICaplinkTalk.h"
#include "uGUICaplinkTrophyList.h"
#include "uGUICaplinkTrophyReceive.h"
#include "uGUICaplinkTrophyTop.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) MtObject* uGUICaplinkTopMenu::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkTopMenu::MyDTI::newInstance")
    return nullptr;
}

MtObject* cCaptrophyData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyData;
}

MtObject* cCaptrophyRewardData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyRewardData;
}

MtObject* cCaptrophyRelationData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyRelationData;
}

MtObject* cCaptrophyContentData::MyDTI::newInstance() const {
    return new (16u) cCaptrophyContentData;
}

uGUICaplinkTopMenu::~uGUICaplinkTopMenu() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTopMenu::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTopMenu::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_MENU_GUI"), 129u, 1452048295l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINKERROR_RES_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINKERROR_RES_GMD", 1u);
        }
    }
    return false;
}

void uGUICaplinkTopMenu::kill() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    if (mpGUICaplinkFriendList != nullptr) {
        mpGUICaplinkFriendList->kill();
        mpGUICaplinkFriendList = nullptr;
    }
    if (mpGUICaplinkProfileEdit != nullptr) {
        mpGUICaplinkProfileEdit->kill();
        mpGUICaplinkProfileEdit = nullptr;
    }
    if (mpGUICaplinkTalk != nullptr) {
        mpGUICaplinkTalk->kill();
        mpGUICaplinkTalk = nullptr;
    }
    if (mpGUICaplinkChat != nullptr) {
        mpGUICaplinkChat->kill();
        mpGUICaplinkChat = nullptr;
    }
    if (mpGUICaplinkTrophyTop != nullptr) {
        mpGUICaplinkTrophyTop->kill();
        mpGUICaplinkTrophyTop = nullptr;
    }
    if (mpGUICaplinkTrophyList != nullptr) {
        mpGUICaplinkTrophyList->kill();
        mpGUICaplinkTrophyList = nullptr;
    }
    if (mpGUICaplinkTrophyReceive != nullptr) {
        mpGUICaplinkTrophyReceive->kill();
        mpGUICaplinkTrophyReceive = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteCaplinkIcon();
    this->uGUIBase::kill();
}

void uGUICaplinkTopMenu::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTopMenu::updatePtr() {
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUICaplinkProfile != nullptr) {
        if (!mpGUICaplinkProfile->isEnable()) {
            mpGUICaplinkProfile = nullptr;
        }
    }
    if (mpGUICaplinkFriendList != nullptr) {
        if (!mpGUICaplinkFriendList->isEnable()) {
            mpGUICaplinkFriendList = nullptr;
        }
    }
    if (mpGUICaplinkProfileEdit != nullptr) {
        if (!mpGUICaplinkProfileEdit->isEnable()) {
            mpGUICaplinkProfileEdit = nullptr;
        }
    }
    if (mpGUICaplinkTalk != nullptr) {
        if (!mpGUICaplinkTalk->isEnable()) {
            mpGUICaplinkTalk = nullptr;
        }
    }
    if (mpGUICaplinkChat != nullptr) {
        if (!mpGUICaplinkChat->isEnable()) {
            mpGUICaplinkChat = nullptr;
        }
    }
    if (mpGUICaplinkTrophyTop != nullptr) {
        if (!mpGUICaplinkTrophyTop->isEnable()) {
            mpGUICaplinkTrophyTop = nullptr;
        }
    }
    if (mpGUICaplinkTrophyList != nullptr) {
        if (!mpGUICaplinkTrophyList->isEnable()) {
            mpGUICaplinkTrophyList = nullptr;
        }
    }
    if (mpGUICaplinkTrophyReceive != nullptr) {
        if (!mpGUICaplinkTrophyReceive->isEnable()) {
            mpGUICaplinkTrophyReceive = nullptr;
        }
    }
}

__attribute__((weak)) void uGUICaplinkTopMenu::setup() {
    DDON_STUB("uGUICaplinkTopMenu::setup")
    /* stub */
}

u32 uGUICaplinkTopMenu::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkTopMenu::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkTopMenu::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkTopMenu::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkTopMenu::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpListCtrl) {
                msg->changeSE = 4;
                setInputEvent(66u);
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) void uGUICaplinkTopMenu::updateMove() {
    DDON_STUB("uGUICaplinkTopMenu::updateMove")
    /* stub */
}

void uGUICaplinkTopMenu::setFlowId(u32 flow_id, bool is_init) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) { mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpCancelCtrl != nullptr) { mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpListCtrl != nullptr) { mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    deleteProf();
    mMain.mGuide.clearGuide();
    setDraw(false);
    switch (mFlowId) {
    case FLOW_LOAD_ICON:
        setupLoadIcon();
        break;
    case FLOW_LIST:
        if (!sCaplinkManager::getInstance()->isLogin()) {
            setFlowId(FLOW_END, true);
            break;
        }
        setDraw(true);
        if (mpDecideCtrl != nullptr) { mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpCancelCtrl != nullptr) { mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpListCtrl != nullptr) { mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        setupList();
        adjustListCursor();
        break;
    case FLOW_FRIEND: setupFriend(); break;
    case FLOW_TALK: setupTalk(); break;
    case FLOW_CHAT: setupChat(); break;
    case FLOW_SEARCH: setupSearch(); break;
    case FLOW_PROFILE: setupProfile(); break;
    case FLOW_ABOUT: setupAbout(); break;
    case FLOW_TROPHY:
        if (is_init) { mContentId = ""; }
        setupTrophy();
        break;
    case FLOW_TROPHY_LIST: setupTrophyList(); break;
    case FLOW_TROPHY_GET: setupTrophyGet(); break;
    case FLOW_END:
        if (!sCaplinkManager::getInstance()->mIsConnection) {
            if (sCaplinkManager::getInstance()->isMaintenanceNow()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(36, 1), 1, nullptr, nullptr, 0, 0, true);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(43, 1), 1, nullptr, nullptr, 0, 0, true);
            }
        }
        sCaplinkManager::getInstance()->setConfirmInformation();
        setNextFunc(&uGUICaplinkTopMenu::updateExit);
        break;
    default: break;
    }
}

void uGUICaplinkTopMenu::updateExit() {
    end();
}

void uGUICaplinkTopMenu::updateTrophy() {
    if (mpGUICaplinkTrophyTop != nullptr) {
        if (mpGUICaplinkTrophyTop->mResult != uGUIBase::RESULT_EXIT) {
            return;
        }
        mpGUICaplinkTrophyTop->exitGUI();
    }
    mpGUICaplinkTrophyTop = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    u32 flow_id = FLOW_LIST;
    if (mContentId.length() != 0) {
        if (mContentId.compare(sCaplinkManager::getInstance()->getContentId()) == 0) {
            flow_id = FLOW_TROPHY_LIST;
        } else {
            flow_id = FLOW_TROPHY_GET;
        }
    }
    setFlowId(flow_id, true);
}

void uGUICaplinkTopMenu::setupList() {
    cGUIObjMessage* t0 = mMain.mList[0].mpObjMsg;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u), 0u, false);
    cGUIObjMessage* t1 = mMain.mList[1].mpObjMsg;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), 0u, false);
    cGUIObjMessage* t2 = mMain.mList[2].mpObjMsg;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), 0u, false);
    cGUIObjMessage* t3 = mMain.mList[3].mpObjMsg;
    setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u), 0u, false);
    cGUIObjMessage* t4 = mMain.mList[4].mpObjMsg;
    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    cGUIObjMessage* t5 = mMain.mList[5].mpObjMsg;
    setObjectMessage(static_cast<cGUIObject*>(t5), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 0u), 0u, false);
    if (mpListCtrl != nullptr) {
        mMain.mCursor.setCtrlPos(mpListCtrl->getCurrentPos(), true);
    } else {
        mMain.mCursor.setCtrlPos(0, true);
    }
    if (mMain.mCursor.mpInstance != nullptr) {
        mMain.mCursor.mpInstance->setVisible(true);
    }
    createProf(&(sCaplinkManager::mpInstance)->mMyProfile.mUniqueId.mStr[0], 0u);
    mMain.mGuide.setDispBit(1u);
}

void uGUICaplinkTopMenu::adjustListCursor() {
    const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
    mMain.mCursor.setCtrlPos(select, false);
    for (u32 i = 0; i < MENU_NUM; i++) {
        stListItem& list = mMain.mList[i];
        const bool isFocus = i == select;
        const u32 seq_id = isFocus ? 4 : 1;
        setSequenceId(list.mpInstAnim, seq_id, false);
    }
    const bool isFocus = select == MENU_TROPHY;
    const MtColor color(isFocus ? 0xFF64AABC : 0xFF508C9E);
    setMessageColor(mMain.mList[MENU_TROPHY].mpObjMsg, color);
}

void uGUICaplinkTopMenu::setupFriend() {
    if (mpGUICaplinkFriendList != nullptr) {
        mpGUICaplinkFriendList->kill();
        mpGUICaplinkFriendList = nullptr;
    }
    
    uGUICaplinkFriendList* t1 = new (16u) uGUICaplinkFriendList;
    mpGUICaplinkFriendList = t1;
    constexpr u32 t4 = 0x940;
    // workaround
    *reinterpret_cast<uGUICaplinkTopMenu**>(reinterpret_cast<u8*>(t1) + t4) = this;
    
    sUnit* t2 = sUnit::getInstance();
    t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkFriendList, getUnitGroup());
    
    uGUICaplinkFriendList* t3 = mpGUICaplinkFriendList;
    constexpr u32 t5 = 0x69c;
    constexpr u32 t6 = 0x6a0;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t3) + t5) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + t6);
    mChatIdType = 0;
    if (mChatId.mStr != static_cast<MT_CTSTR>("")) {
        mChatId.mLength = 0;
        mChatId.mStr[0] = 0;
    }
}

void uGUICaplinkTopMenu::setupTalk() {
    if (mpGUICaplinkTalk != nullptr) {
        mpGUICaplinkTalk->kill();
        mpGUICaplinkTalk = nullptr;
    }
    
    uGUICaplinkTalk* t1 = new (16u) uGUICaplinkTalk;
    mpGUICaplinkTalk = t1;
    constexpr u32 t4 = 0x940;
    // workaround
    *reinterpret_cast<uGUICaplinkTopMenu**>(reinterpret_cast<u8*>(t1) + t4) = this;
    
    constexpr u32 t7 = 0x1e28;
    constexpr u32 t8 = 0x1e00;
    // workaround
    s8 t11 = mChatIdType;
    MT_CTSTR t12 = mChatId.mStr;
    *reinterpret_cast<s8*>(reinterpret_cast<u8*>(t1) + t7) = t11;
    MtStringEx<33>& t9 = *reinterpret_cast<MtStringEx<33>*>(reinterpret_cast<u8*>(t1) + t8);
    if (t9.mStr != t12) {
        s32 t10 = static_cast<s32>(strlen(t12));
        t10 = t10 <= 32 ? t10 : 32;
        t9.mLength = t10;
        if (t10 != 0) {
            memcpy(t9.mStr, t12, static_cast<u32>(t10));
            t9.mStr[static_cast<u32>(t10)] = 0;
        } else {
            t9.mStr[0] = 0;
        }
    }
    
    sUnit* t2 = sUnit::getInstance();
    t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkTalk, getUnitGroup());
    
    uGUICaplinkTalk* t3 = mpGUICaplinkTalk;
    constexpr u32 t5 = 0x69c;
    constexpr u32 t6 = 0x6a0;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t3) + t5) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + t6);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(2, false);
    }
    mChatIdType = 0;
    if (mChatId.mStr != static_cast<MT_CTSTR>("")) {
        mChatId.mLength = 0;
        mChatId.mStr[0] = 0;
    }
}

void uGUICaplinkTopMenu::setupChat() {
    if (mpGUICaplinkChat != nullptr) {
        mpGUICaplinkChat->kill();
        mpGUICaplinkChat = nullptr;
    }
    
    uGUICaplinkChat* t1 = new (16u) uGUICaplinkChat;
    mpGUICaplinkChat = t1;
    constexpr u32 t4 = 0x940;
    // workaround
    *reinterpret_cast<uGUICaplinkTopMenu**>(reinterpret_cast<u8*>(t1) + t4) = this;
    t1->setData(mChatIdType, mChatId.mStr);
    
    sUnit* t2 = sUnit::getInstance();
    t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkChat, getUnitGroup());
    
    uGUICaplinkChat* t3 = mpGUICaplinkChat;
    constexpr u32 t5 = 0x69c;
    constexpr u32 t6 = 0x6a0;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t3) + t5) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + t6);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(2, false);
    }
}

void uGUICaplinkTopMenu::setupSearch() {
    if (mpGUICaplinkFriendList != nullptr) {
        mpGUICaplinkFriendList->kill();
        mpGUICaplinkFriendList = nullptr;
    }
    
    uGUICaplinkFriendList* t1 = new (16u) uGUICaplinkFriendList;
    mpGUICaplinkFriendList = t1;
    constexpr u32 t4 = 0x940;
    // workaround
    *reinterpret_cast<uGUICaplinkTopMenu**>(reinterpret_cast<u8*>(t1) + t4) = this;
    t1->beginSearch();
    
    sUnit* t2 = sUnit::getInstance();
    t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkFriendList, getUnitGroup());
    
    uGUICaplinkFriendList* t3 = mpGUICaplinkFriendList;
    constexpr u32 t5 = 0x69c;
    constexpr u32 t6 = 0x6a0;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t3) + t5) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + t6);
    mChatIdType = 0;
    if (mChatId.mStr != static_cast<MT_CTSTR>("")) {
        mChatId.mLength = 0;
        mChatId.mStr[0] = 0;
    }
}

void uGUICaplinkTopMenu::moveInput() {
    if (mFlowId != 2) {
        return;
    }
    mMain.mClose.execute();
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpListCtrl == nullptr) {
        return;
    }
    mpListCtrl->execute();
}

void uGUICaplinkTopMenu::moveEvent() {
    if (getInputEvent() != 68) {
        if (getInputEvent() == 67) {
            if (mFlowId == 2) {
                setFlowId(12u, true);
            }
        } else {
            if (getInputEvent() == 66) {
                if (mFlowId == 2) {
                    adjustListCursor();
                }
                eventDecide();
            }
        }
    } else {
        if (mFlowId == 2) {
            adjustListCursor();
        }
    }
}

void uGUICaplinkTopMenu::eventDecide() {
    if (mFlowId != 2) {
        return;
    }
    if (mpListCtrl != nullptr) {
        switch (mpListCtrl->mCurrentPos) {
            case 0:
            {
                setFlowId(9u, true);
                break;
            }
            case 1:
            {
                setFlowId(3u, true);
                break;
            }
            case 2:
            {
                setFlowId(4u, true);
                break;
            }
            case 3:
            {
                setFlowId(6u, true);
                break;
            }
            case 4:
            {
                setFlowId(7u, true);
                break;
            }
            case 5:
            {
                setFlowId(8u, true);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        setFlowId(9u, true);
    }
}

void uGUICaplinkTopMenu::createProf(MT_CTSTR unique_id, u32 mode) {
    if (unique_id == nullptr) {
        return;
    }
    
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    
    mpGUICaplinkProfile = new (16u) uGUICaplinkProfile(mode);
    if (mpGUICaplinkProfile == nullptr) {
        return;
    }
    
    mpGUICaplinkProfile->setUniqueId(this, unique_id);
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine())),
                  mpGUICaplinkProfile, getUnitGroup());
    
    uGUIBase* t2 = mpGUICaplinkProfile;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t2) + 0x69c) =
        getBasePointerPriority() - *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(static_cast<const uGUIBase*>(this)) + 0x6a0);
}

void uGUICaplinkTopMenu::setChatInfo(s32 id_type, MT_CTSTR id) {
    mChatIdType = static_cast<s8>(static_cast<unsigned char>(id_type));
    if (id != nullptr) {
        if (id != (&mChatId.mStr[0])) {
            size_t t0 = strlen(id);
            mChatId.mLength = (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u;
            if (((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u) != 0) {
                memcpy(static_cast<void*>(&mChatId.mStr[0]), static_cast<const void*>(id), (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u);
                mChatId.mStr[(static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u] = 0;
            } else {
                mChatId.mStr[0] = 0;
            }
        }
    } else {
        mChatId.mStr[0] = 0;
        mChatId.mLength = 0;
    }
}

void uGUICaplinkTopMenu::setupCaptrophyInfo() {
    MT_CTSTR achievement = sCaplinkManager::getInstance()->mContentAchievementGetAns.getAchievement();
    const u32 buf_size = strlen(achievement);
    if (buf_size != 0) {
        void* buf = MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(buf_size, 16);
        MtMemory::clear(buf, buf_size);
        const s32 dec_size = MtNetBase64Url::decode(achievement, strlen(achievement), buf, buf_size);
        if (dec_size > 0) {
            for (u32 i = 0; i < mCaptrophyContentData.length(); i++) {
                cCaptrophyContentData* pContent = mCaptrophyContentData[i];
                if (pContent) {
                    MtTypedArray<cCaptrophyRelationData>& trophy = pContent->mTrophy;
                    for (u32 j = 0; j < trophy.length(); j++) {
                        cCaptrophyRelationData* pTrophy = trophy[j];
                        if (pTrophy) {
                            const u32 id = pTrophy->mTrophy.mId;
                            const u32 byte = id / 8;
                            const u32 bit = id % 8;
                            if (byte < static_cast<u32>(dec_size)) {
                                const u32 val = static_cast<u8*>(buf)[byte];
                                if (val & (1 << bit)) {
                                    pTrophy->mTrophy.mReceive = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(buf);
    }
}

void uGUICaplinkTopMenu::setupCaptrophyListInfo() {
    const MtTypedArray<nCaplink::cAchievementListInfo>& list = sCaplinkManager::getInstance()->getContentAchievementListGetAns().mAchievementList;
    for (u32 i = 0; i < list.length(); i++) {
        const nCaplink::cAchievementListInfo* pList = list[i];
        if (pList != nullptr) {
            cCaptrophyData* pData = getCaptrophyData(pList->getId());
            if (pData == nullptr) {
                pData = new (16u) cCaptrophyData;
                mCaptrophyData.add(pData);
            }
            pData->mName = pList->getDetail();
            pData->mText = pList->getText();
            pData->mId = pList->getId();
            pData->mDifficulty = pList->getDifficulty();
            pData->mComplete = pList->getBit();
            if (mDDOIconUrl.length() == 0) {
                mDDOIconUrl = pList->getIconUrl();
            }
        }
    }
}

cCaptrophyData* uGUICaplinkTopMenu::getCaptrophyData(s32 id) {
    if (mCaptrophyData.mLength != 0) {
        u32 i = 0;
        do {
            cCaptrophyData* pData = static_cast<cCaptrophyData*>(mCaptrophyData.getBuffer()[static_cast<int>(i)]);
            if (pData != nullptr) {
                if (pData->mId == id) {
                    return pData;
                }
            }
            i += 1u;
        } while (i < mCaptrophyData.mLength);
    }
    return nullptr;
}

__attribute__((weak)) void uGUICaplinkTopMenu::setupCaptrophyRelationInfo() {
    DDON_STUB("uGUICaplinkTopMenu::setupCaptrophyRelationInfo")
    /* stub */
}

cCaptrophyContentData* uGUICaplinkTopMenu::getCaptrophyContentData(MT_CTSTR content_id) {
    MtObject* v2_8;
    if (content_id == nullptr) {
        v2_8 = nullptr;
    } else {
        u32 v0_9 = mCaptrophyContentData.mLength;
        if (v0_9 == 0) {
            v2_8 = nullptr;
        } else {
            MtObject* * v0_8 = mCaptrophyContentData.getBuffer();
            for (unsigned int i0_3 = 0;;) {
                cCaptrophyContentData* pData = static_cast<cCaptrophyContentData*>(v0_8[static_cast<int>(i0_3)]);
                if (pData != nullptr) {
                    if (content_id == (&pData->mContentId.mStr[0])) {
                        v2_8 = pData;
                        break;
                    } else {
                        if (strcmp(&pData->mContentId.mStr[0], content_id) == 0) {
                            v2_8 = pData;
                            break;
                        }
                    }
                }
                if ((i0_3 + 1u) < v0_9) {
                    i0_3 += 1u;
                } else {
                    v2_8 = nullptr;
                    break;
                }
            }
        }
    }
    return static_cast<cCaptrophyContentData*>(v2_8);
}

cCaptrophyRelationData* uGUICaplinkTopMenu::getCaptrophyRelationData(MT_CTSTR content_id, s32 id) {
    cCaptrophyContentData* pContent = getCaptrophyContentData(content_id);
    if (pContent != nullptr) {
        MtTypedArray<cCaptrophyRelationData>& list = pContent->mTrophy;
        for (u32 i = 0; i < list.length(); i++) {
            cCaptrophyRelationData* pList = list[i];
            if (pList != nullptr && pList->mTrophy.mId == id) {
                return pList;
            }
        }
    }
    return nullptr;
}

void uGUICaplinkTopMenu::getCaptrophyCompleteNum(u32& out_num, u32& out_total) {
    out_num = 0;
    out_total = 0;
    if (mCaptrophyData.mLength != 0) {
        u32 i = 0;
        do {
            const cCaptrophyData* pTrophy = static_cast<const cCaptrophyData*>(mCaptrophyData.getBuffer()[static_cast<int>(i)]);
            if (pTrophy != nullptr) {
                out_total = (out_total) + 1u;
                if (pTrophy->mComplete == 1) {
                    out_num = (out_num) + 1u;
                }
            }
            i += 1u;
        } while (i < mCaptrophyData.mLength);
    }
}

void uGUICaplinkTopMenu::getCaptrophyCompleteNum(const cCaptrophyContentData* pContent, u32& out_num, u32& out_total, u32& out_receive) {
    out_num = 0;
    out_total = 0;
    out_receive = 0;
    if (pContent == nullptr) {
        return;
    }
    if (pContent->mTrophy.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        const cCaptrophyRelationData* pTrophy = static_cast<const cCaptrophyRelationData*>(pContent->mTrophy.mpArray[i]);
        if (pTrophy != nullptr) {
            out_total = (out_total) + 1u;
            if (pTrophy->mTrophy.mComplete == 1) {
                out_num = (out_num) + 1u;
            }
            if (pTrophy->mTrophy.mReceive == 1) {
                out_receive = (out_receive) + 1u;
            }
        }
        i += 1u;
    } while (i < pContent->mTrophy.mLength);
}

const MtDTI& uGUICaplinkTopMenu::getDTI() const {
    return uGUICaplinkTopMenu::DTI;
}

const MtDTI& cCaptrophyContentData::getDTI() const {
    return cCaptrophyContentData::DTI;
}

const MtDTI& cCaptrophyRelationData::getDTI() const {
    return cCaptrophyRelationData::DTI;
}

const MtDTI& cCaptrophyRewardData::getDTI() const {
    return cCaptrophyRewardData::DTI;
}

const MtDTI& cCaptrophyData::getDTI() const {
    return cCaptrophyData::DTI;
}

inline uGUICaplinkTopMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTopMenu::MyDTI uGUICaplinkTopMenu::DTI("uGUICaplinkTopMenu", &::uGUIBase::DTI, 3488ul, 0u, 0u);

inline cCaptrophyData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyData::MyDTI cCaptrophyData::DTI("cCaptrophyData", &::cUIObject::DTI, 800ul, 0u, 0u);

inline cCaptrophyRewardData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyRewardData::MyDTI cCaptrophyRewardData::DTI("cCaptrophyRewardData", &::cUIObject::DTI, 24ul, 0u, 0u);

inline cCaptrophyRelationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyRelationData::MyDTI cCaptrophyRelationData::DTI("cCaptrophyRelationData", &::cUIObject::DTI, 840ul, 0u, 0u);

inline cCaptrophyContentData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCaptrophyContentData::MyDTI cCaptrophyContentData::DTI("cCaptrophyContentData", &::cUIObject::DTI, 608ul, 0u, 0u);

template MtTypedArray<cCaptrophyContentData>::~MtTypedArray();

template MtTypedArray<cCaptrophyData>::~MtTypedArray();

template MtTypedArray<cCaptrophyRelationData>::~MtTypedArray();

template MtTypedArray<cCaptrophyRewardData>::~MtTypedArray();

