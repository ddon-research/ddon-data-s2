// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIFreeGroupChat.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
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
#include "uGUICommunityList.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIFreeGroupChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIFreeGroupChat::MyDTI uGUIFreeGroupChat::DTI("uGUIFreeGroupChat", &::uGUIsMenuBase::DTI, 4240ul, 0u, 0u);

inline uGUIFreeGroupChat::cPlInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIFreeGroupChat::cPlInfo::MyDTI uGUIFreeGroupChat::cPlInfo::DTI("uGUIFreeGroupChat::cPlInfo", &::MtObject::DTI, 848ul, 0u, 0u);

MtObject* uGUIFreeGroupChat::MyDTI::newInstance() const {
    return new (16u) uGUIFreeGroupChat;
}

MtObject* uGUIFreeGroupChat::cPlInfo::MyDTI::newInstance() const {
    return new (16u) uGUIFreeGroupChat::cPlInfo;
}

uGUIFreeGroupChat::uGUIFreeGroupChat() : uGUIsMenuBase(0u, false) {
    mpGUIRes = nullptr;
    mpCtrl = nullptr;
    mpVCtrl = nullptr;
    mpHCtrl = nullptr;
    mpPageCtrl = nullptr;
    memset(&mGUIFreeGrpChatInst, 0, sizeof(mGUIFreeGrpChatInst));
    memset(&mGUIFreeGrpChatObj, 0, sizeof(mGUIFreeGrpChatObj));
    mCurrentPos = 0;
    mProc = 0;
    mpCommList = nullptr;
    mIsListComplete = false;
    mDispMode = DM_DEFAULT;
    mPlInfoArray.setAutoDelete(true);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIFreeGroupChat"), 0, false);
    setOpenSE(36);
}

uGUIFreeGroupChat::~uGUIFreeGroupChat() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpCommList == nullptr) {
        return;
    }
    mpCommList->kill();
    mpCommList = nullptr;
}

void uGUIFreeGroupChat::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIFreeGroupChat::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_FREEGROUP_GUI"), 129u, 1428922128l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_FREEGROUPCHAT_GMD", 0u);
}

__attribute__((weak)) void uGUIFreeGroupChat::setup() {
    DDON_STUB("uGUIFreeGroupChat::setup")
    /* stub */
}

u32 uGUIFreeGroupChat::evCtrlEnd(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuGroupChatMemberList.mMenuRno[0] == 3) {
        setInputEvent(5u);
    }
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlSwitch(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlBtnClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(mpVCtrl->getItemNum() - 1, false);
        }
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(msg->click_vol, false);
        }
        setInputEvent(4u);
    }
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlVMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlLClick(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlPageMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIFreeGroupChat::evCtrlHMove(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) void uGUIFreeGroupChat::setupListInfo() {
    DDON_STUB("uGUIFreeGroupChat::setupListInfo")
    /* stub */
}

void uGUIFreeGroupChat::changeDisp() {
    if (mDispMode != 0) {
        mGUIFreeGrpChatObj.msg_slct_union->setVisible(false);
        cGUIObjMessage* t0 = mGUIFreeGrpChatObj.msg_slct_lobby;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 6u), 0u, false);
    } else {
        mGUIFreeGrpChatObj.msg_slct_union->setVisible(true);
        cGUIObjMessage* t1 = mGUIFreeGrpChatObj.msg_slct_lobby;
        setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u), 0u, false);
    }
    for (u32 i = 0; i != 15; i = i + 1u) {
        if (mDispMode != 0) {
            static_cast<cPlInfo*>(mPlInfoArray.getBuffer()[i])->mpOBJ_msg_list_m_loby->setVisible(false);
            static_cast<cPlInfo*>(mPlInfoArray.getBuffer()[i])->mpOBJ_msg_list_m_union->setVisible(false);
            static_cast<cPlInfo*>(mPlInfoArray.getBuffer()[i])->mpOBJ_msg_list_m_comment->setVisible(true);
        } else {
            static_cast<cPlInfo*>(mPlInfoArray.getBuffer()[i])->mpOBJ_msg_list_m_loby->setVisible(true);
            static_cast<cPlInfo*>(mPlInfoArray.getBuffer()[i])->mpOBJ_msg_list_m_union->setVisible(true);
            static_cast<cPlInfo*>(mPlInfoArray.getBuffer()[i])->mpOBJ_msg_list_m_comment->setVisible(false);
        }
    }
}

void uGUIFreeGroupChat::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpCommList == nullptr) {
        return;
    }
    mpCommList->kill();
    mpCommList = nullptr;
}

void uGUIFreeGroupChat::move() {
    this->uGUIsMenuBase::move();
}

void uGUIFreeGroupChat::updateInit() {
    if (mpCtrl == nullptr) {
        return;
    }
    if (mpVCtrl == nullptr) {
        return;
    }
    if (mpHCtrl == nullptr) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIFreeGroupChat::updateWait);
}

void uGUIFreeGroupChat::updateWait() {
    if (this->mpVCtrl == nullptr) {
        return;
    }
    if (this->mpHCtrl == nullptr) {
        return;
    }
    
    for (u32 i = 0; i < this->mRefrenceUIArray.length(); ++i) {
        this->mRefrenceUIArray[i]->setFocus(false);
    }
    
    const s32 idxV = this->mpVCtrl->getCurrentPos();
    const s32 idxH = this->mpHCtrl->getCurrentPos();
    const s32& num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGroupChatMemberListRef().length();
    if (num > 0) {
        this->mBtn[BTN_LEAVE].setEnable(true);
    } else {
        this->mBtn[BTN_LEAVE].setEnable(false);
    }
    
    this->mCloseBtn.update();
    this->mNumPager.update();
    this->mBtn[BTN_INVITE].update();
    this->mBtn[BTN_LEAVE].update();
    this->mSlctCursor.update();
    
    if (idxV < this->mpVCtrl->getItemNum() - 1) {
        this->mSlctCursor.setVisible(true);
        this->mSlctCursor.setCtrlPos(idxV, false);
        this->setPointerPosReq(this->mSlctCursor.getPointerPos());
    } else {
        this->mSlctCursor.setVisible(false);
        this->mBtn[idxH].setFocus(true);
        this->setPointerPosReq(this->mBtn[idxH].getPointerPos());
    }
    
    this->updateDisp();
}

__attribute__((weak)) void uGUIFreeGroupChat::updateList() {
    DDON_STUB("uGUIFreeGroupChat::updateList")
    /* stub */
}

void uGUIFreeGroupChat::setMemberInfo(const CDataCharacterListElement* pData, u32 dispIndex) {
    if (dispIndex >= mPlInfoArray.length()) {
        return;
    }
    cPlInfo* pInfo = mPlInfoArray[dispIndex];
    if (pInfo == nullptr) {
        return;
    }
    if (pData == nullptr) {
        pInfo->mInst.setVisible(false);
        mpVCtrl->eraseMouseTouchList(dispIndex);
        return;
    }
    mpVCtrl->addMouseTouchList(pInfo->mpINST_msg_list, pInfo->mpObj_msg_list_mouseover, dispIndex, nullptr, 1, 1, -1);
    MtString charName;
    cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pData->m_BaseInfo.m_CharacterName.m_wstrFirstName.ptr(), pData->m_BaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
    pInfo->mName = charName;
    if (pData->m_CurrentJobInfo.m_ucLv != 0) {
        pInfo->mLv = static_cast<s32>(pData->m_CurrentJobInfo.m_ucLv);
        cGUIUtility::setVisible(pInfo->mpINST_fix_job, true);
        setCurrentFrame(pInfo->mpINST_fix_job, static_cast<f32>(pData->m_CurrentJobInfo.m_ucJob - 1), true);
        MtStringEx<32> tmpStr;
        u32 server = static_cast<u8>(pData->m_usServerID);
        u32 lobby = 0;
        if (server != 0) {
            cGUIUtility::getServerLobbyStr(tmpStr, server, lobby, 1);
        } else {
            tmpStr = "";
        }
        pInfo->mLobbyName = tmpStr;
    } else {
        pInfo->mLv = "";
        pInfo->mLobbyName = "";
        cGUIUtility::setVisible(pInfo->mpINST_fix_job, false);
    }
    pInfo->mUnionName = pData->m_BaseInfo.m_wstrClanName.ptr();
    MT_CHAR tmpComment[61];
    cGUIUtility::getStrFromCharNum(tmpComment, pData->m_wstrMatchingPlofile.ptr(), 20, 61);
    MtString replaceWord;
    cGUIUtility::replaceNGWord(replaceWord, tmpComment, 0);
    pInfo->mCommentName = replaceWord.ptr();
    MT_CTSTR pComment = pInfo->mCommentName.getStr();
    if (*pComment != '\0') {
        cGUIUtility::setVisible(pInfo->mInst.getInstance(229), true);
    } else {
        cGUIUtility::setVisible(pInfo->mInst.getInstance(229), false);
    }
    const CFriendInfo* pFriendInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendInfoCharId(pData->m_BaseInfo.m_unCharacterID);
    bool bFavorite = false;
    if (pFriendInfo != nullptr) {
        bFavorite = pFriendInfo->m_bFavorite;
    }
    cGUIUtility::setVisible(pInfo->mInst.getInstance(228), bFavorite);
    pInfo->mOnlineStatusIcon.setOnlineStatus(pData->m_ucOnlineStatus);
    pInfo->mInst.setVisible(true);
}

void uGUIFreeGroupChat::updateExit() {
    if (mGUIFreeGrpChatInst.Null_all != nullptr) {
        mGUIFreeGrpChatInst.Null_all->setVisible(false);
    }
    end();
}

void uGUIFreeGroupChat::moveInput() {
    if (sMenu::getInstance()->mMenuGroupChatMemberList.mMenuRno[cMenuGroupChatMemberList::GROUP_CHAT_MEMBER_LIST_RNO_BASE] != cMenuGroupChatMemberList::RNO_LIST) {
        return;
    }
    mCloseBtn.execute();
    if (!mIsListComplete) {
        setInputEvent(INPUTEVENT_LIST_UPDATE);
        return;
    }
    if (mpVCtrl->getCurrentPos() < mpVCtrl->getItemNum() - 1) {
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->execute();
        }
    } else {
        if (mpHCtrl != nullptr) {
            mpHCtrl->execute();
        }
    }
    if (mpVCtrl != nullptr) {
        mpVCtrl->execute();
    }
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
    }
    mNumPager.execute();
}

void uGUIFreeGroupChat::moveEvent() {
    // Approximate from the ELF
    if (static_cast<int>(getInputEvent()) <= 51) {
        if (getInputEvent() != 4) {
            if (getInputEvent() == 5) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIFreeGroupChat::updateExit);
            }
        } else {
            if (mpVCtrl != nullptr) {
                mSlctCursor.setCtrlPos(mpVCtrl->getCurrentPos(), false);
            }
        }
    } else {
        if (static_cast<int>(getInputEvent()) <= 65) {
            if ((getInputEvent() - 52u) <= 1u) {
                updateList();
            }
        } else {
            switch (getInputEvent() - 66u) {
                case 0:
                {
                    if (mpVCtrl != nullptr) {
                        mSlctCursor.setCtrlPos(mpVCtrl->getCurrentPos(), false);
                    }
                    break;
                }
                case 1:
                {
                    updateList();
                    break;
                }
                case 3:
                {
                    mDispMode = (~mDispMode) & 1u;
                    changeDisp();
                    break;
                }
                case 4:
                {
                    updateList();
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
}

s32 uGUIFreeGroupChat::getSMenuCursorX() {
    return mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() : DISABLE_IDX;
}

s32 uGUIFreeGroupChat::getSMenuCursorY() {
    if (mpVCtrl != nullptr && mpHCtrl != nullptr) {
        if (mpVCtrl->getCurrentPos() < mpVCtrl->getItemNum() - 1) {
            return mpVCtrl->getCurrentPos();
        }
        if (mBtn[0].isFocus()) {
            return sMenu::getInstance()->mMenuGroupChatMemberList.getConvertCursorIdx(cMenuGroupChatMemberList::GROUP_CHAT_MEMBER_LIST_INVITE);
        }
        if (mBtn[1].isFocus()) {
            return sMenu::getInstance()->mMenuGroupChatMemberList.getConvertCursorIdx(cMenuGroupChatMemberList::GROUP_CHAT_MEMBER_LIST_LEAVE);
        }
    }
    return DISABLE_IDX;
}

void uGUIFreeGroupChat::updatePtr() {
}

const MtDTI& uGUIFreeGroupChat::getDTI() const {
    return uGUIFreeGroupChat::DTI;
}

const MtDTI& uGUIFreeGroupChat::cPlInfo::getDTI() const {
    return uGUIFreeGroupChat::cPlInfo::DTI;
}

template MtTypedArray<uGUIFreeGroupChat::cPlInfo>::~MtTypedArray();

template uGUIBase::cExGUIMessageObj<64>& uGUIBase::cExGUIMessageObj<64>::operator=(int);

