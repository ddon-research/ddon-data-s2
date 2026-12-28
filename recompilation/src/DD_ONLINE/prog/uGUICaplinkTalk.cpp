// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUICaplinkTalk.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkChatGroupListGet.h"
#include "../../XFramework/cCaplinkChatGroupMemberListGet.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkUserProfileGet.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkFriendList.h"
#include "uGUICaplinkMenuBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkProfileEdit.h"
#include "uGUICaplinkTopMenu.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUICaplinkTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTalk::MyDTI uGUICaplinkTalk::DTI("uGUICaplinkTalk", &::uGUICaplinkMenuBase::DTI, 7920ul, 0u, 0u);

MtObject* uGUICaplinkTalk::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTalk;
}

void* uGUICaplinkTalk::operator new(size_t sz, u32 align) {
    return uGUICaplinkTalk::getAllocator()->memAlloc(sz, align, uGUICaplinkTalk::DTI.getID());
}

uGUICaplinkTalk::uGUICaplinkTalk() : uGUICaplinkMenuBase(0u), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mSubFlowId(0u), mMode(MODE_TALK), mListNum(0u), mIsSelectList(false), mpMyInfo(nullptr), mpChatTarget(nullptr), mChatIdType(0), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpListCtrl(nullptr), mpPageCtrl(nullptr), mpGUICaplinkFriendList(nullptr), mpGUICaplinkProfileEdit(nullptr) {
    setEndType(ENDTYPE_EXIT);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkTalk"), 0u, false);
}

uGUICaplinkTalk::~uGUICaplinkTalk() {
    if (mpMyInfo != nullptr) {
        delete mpMyInfo;
        mpMyInfo = nullptr;
    }
    if (mpChatTarget != nullptr) {
        delete mpChatTarget;
        mpChatTarget = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUICaplinkTalk::createProperty(MtPropertyList& s) {
    this->uGUICaplinkMenuBase::createProperty(s);
}

bool uGUICaplinkTalk::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_TALK_GUI"), 129u, 1448867480l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkTalk::kill() {
    if (mpGUICaplinkFriendList != nullptr) {
        mpGUICaplinkFriendList->mEndType = 0;
        mpGUICaplinkFriendList->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkFriendList) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkFriendList) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            mpGUICaplinkFriendList->callbackChangeVisibleTrueToFalse();
        }
        mpGUICaplinkFriendList = nullptr;
        if (mpGUICaplinkProfileEdit != nullptr) {
            mpGUICaplinkProfileEdit->mEndType = 0;
            mpGUICaplinkProfileEdit->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkProfileEdit) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkProfileEdit) + 16) = t1 & 0xFFFFF7FFu;
            if ((t1 & 18439u) == 18434) {
                mpGUICaplinkProfileEdit->callbackChangeVisibleTrueToFalse();
            }
            mpGUICaplinkProfileEdit = nullptr;
            this->uGUICaplinkMenuBase::kill();
        } else {
            mpGUICaplinkProfileEdit = nullptr;
            this->uGUICaplinkMenuBase::kill();
        }
    } else {
        mpGUICaplinkFriendList = nullptr;
        if (mpGUICaplinkProfileEdit != nullptr) {
            mpGUICaplinkProfileEdit->mEndType = 0;
            mpGUICaplinkProfileEdit->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkProfileEdit) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkProfileEdit) + 16) = t1 & 0xFFFFF7FFu;
            if ((t1 & 18439u) == 18434) {
                mpGUICaplinkProfileEdit->callbackChangeVisibleTrueToFalse();
            }
            mpGUICaplinkProfileEdit = nullptr;
            this->uGUICaplinkMenuBase::kill();
        } else {
            mpGUICaplinkProfileEdit = nullptr;
            this->uGUICaplinkMenuBase::kill();
        }
    }
}

void uGUICaplinkTalk::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTalk::updatePtr() {
    this->uGUICaplinkMenuBase::updatePtr();
    if (mpGUICaplinkFriendList != nullptr) {
        if (!mpGUICaplinkFriendList->isEnable()) {
            mpGUICaplinkFriendList = nullptr;
        }
    }
    if (mpGUICaplinkProfileEdit == nullptr) {
        return;
    }
    if (mpGUICaplinkProfileEdit->isEnable()) {
        return;
    }
    mpGUICaplinkProfileEdit = nullptr;
}

void uGUICaplinkTalk::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkTalk::setup() {
    DDON_STUB("uGUICaplinkTalk::setup")
    /* stub */
}

u32 uGUICaplinkTalk::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

u32 uGUICaplinkTalk::evCtrlDecide(cControl::Message* msg) {
    if (mMain.mButton.uGUIBase::cReferenceUIButton::isFocus() && !mMain.mButton.mIsEnable) {
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 204u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
        setInputEvent(2u);
        return 0;
    }
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkTalk::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkTalk::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if ((msg->pSender != nullptr) && (msg->pSender == mpListCtrl)) {
            if (mFlowId == 10) {
                adjustMemberListCursor();
            } else {
                if (mFlowId == 2) {
                    adjustTalkListCursor();
                }
            }
            return evCtrlDecide(msg);
        }
    }
    setInputEvent(0u);
    return 0;
}

u32 uGUICaplinkTalk::evCtrlAdjustPage(cControl::Message* msg) {
    setInputEvent(69u);
    return 1;
}

__attribute__((weak)) void uGUICaplinkTalk::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkTalk::setFlowId")
    /* stub */
}

void uGUICaplinkTalk::updateMove() {
    mMain.mGuide.update();
    mMain.mClose.update();
    mMain.mPage.update();
    mMain.mCursor.update();
    callPointer();
    switch (mFlowId) {
    case FLOW_TALK_LIST:
    case FLOW_MEMBER_LIST:
    case FLOW_MEMBER_LIST_REQ:
        mMain.mButton.update();
        break;
    default:
        break;
    }
    for (u32 i = 0; i < stMain::member_num; i++) {
        mMain.mMember[i].mProfIcon.update();
    }
    switch (mFlowId) {
    case FLOW_INIT: updateInit(); break;
    case FLOW_TALK_SUB_MENU: updateTalkListSubMenu(); break;
    case FLOW_NEW: updateNew(); break;
    case FLOW_TALK_LEAVE:
    case FLOW_MEMBER_LEAVE:
        if (!updateLeave()) {
            setOwnerChatInfo(0, "");
            if (mSubResult == SUB_RESULT_TALK_LIST) {
                if (mMode == MODE_TALK) {
                    setFlowId(FLOW_TALK_LIST, true);
                } else {
                    setFlowId(FLOW_END, true);
                }
            } else {
                setTopFlow(false);
            }
        }
        break;
    case FLOW_TALK_RENAME:
        if (!updateRename()) { returnFlow(); }
        break;
    case FLOW_TALK_RESIGN:
        if (!updateResign()) {
            setOwnerChatInfo(0, "");
            const bool isInit = mSubResult == SUB_RESULT_TALK_LIST;
            setTopFlow(isInit);
        }
        break;
    case FLOW_TALK_DELETE:
        if (!updateDelete()) {
            setOwnerChatInfo(0, "");
            const bool isInit = mSubResult == SUB_RESULT_TALK_LIST;
            setTopFlow(isInit);
        }
        break;
    case FLOW_MEMBER_LIST_REQ: updateMemberListReq(); break;
    case FLOW_MEMBER_SUB_MENU: updateMemberListSubMenu(); break;
    case FLOW_MEMBER_PROF: updateProf(); break;
    case FLOW_MEMBER_FRIEND_REQ: updateFriendRequest(); break;
    case FLOW_MEMBER_INVITE: updateInvite(); break;
    case FLOW_MEMBER_TALK:
        if (!updateBeginTalk()) {
            if (mSubResult == SUB_RESULT_CHAT) { returnEnd(); } else { returnFlow(); }
        }
        break;
    case FLOW_MEMBER_KICK: updateKick(); break;
    case FLOW_MEMBER_REPORT: updateReport(); break;
    case FLOW_MEMBER_RELEASE:
        if (!updateRelease()) {
            const bool isInit = mSubResult == SUB_RESULT_SUCCESS;
            setTopFlow(isInit);
        }
        break;
    case FLOW_MEMBER_ATTRIBUTE:
        if (!updateAttribute()) { returnFlow(); }
        break;
    case FLOW_MEMBER_TAG: updateTag(); break;
    case FLOW_MEMBER_PROF_EDIT: updateProfEdit(); break;
    case FLOW_ADD: updateAdd(); break;
    default: break;
    }
}

void uGUICaplinkTalk::updateExit() {
    end();
}

void uGUICaplinkTalk::updateNew() {
    enum {
        RNO_SELECT = 0,
        RNO_SELECT_WAIT = 1,
        RNO_FRIEND_LIST = 2,
        RNO_SEARCH_LIST = 3,
        RNO_LIST_WAIT = 4,
        RNO_END = 5,
    };
    switch (mSubFlowId) {
        case RNO_SELECT: {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->exitGUI();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
            mpGUISystemMsg->setMode(1u);
            mpGUISystemMsg->setText(getGMDMsg(134u, 0u), -1);
            mpGUISystemMsg->addChoiceInfo(getGMDMsg(151u, 0u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->addChoiceInfo(getGMDMsg(152u, 0u), 0u, nHuman::JOB_ID_NONE, -1, true);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(static_cast<u32>(getMoveLine()))), mpGUISystemMsg, getUnitGroup());
            mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0u);
            mSubFlowId = RNO_SELECT_WAIT;
            break;
        }
        case RNO_SELECT_WAIT: {
            if (mpGUISystemMsg == nullptr || mpGUISystemMsg->mResult == RESULT_EXIT) {
                if (mpGUISystemMsg != nullptr) {
                    switch (mpGUISystemMsg->getChoicePos(-1)) {
                        case 0: {
                            mSubFlowId = RNO_FRIEND_LIST;
                            break;
                        }
                        case 1: {
                            mSubFlowId = RNO_SEARCH_LIST;
                            break;
                        }
                        default: {
                            mSubFlowId = RNO_END;
                            break;
                        }
                    }
                }
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->exitGUI();
                }
                mpGUISystemMsg = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            }
            break;
        }
        case RNO_FRIEND_LIST:
        case RNO_SEARCH_LIST: {
            if (mpGUICaplinkFriendList != nullptr) {
                mpGUICaplinkFriendList->kill();
                mpGUICaplinkFriendList = nullptr;
            }
            mpGUICaplinkFriendList = new (16u) uGUICaplinkFriendList();
            mpGUICaplinkFriendList->setOwner(getOwner());
            if (mSubFlowId == RNO_FRIEND_LIST) {
                mpGUICaplinkFriendList->beginNewTalkFriend();
            } else {
                mpGUICaplinkFriendList->beginNewTalkSearch();
            }
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpGUICaplinkFriendList, getUnitGroup());
            mpGUICaplinkFriendList->setBasePointerPriority(getNextBasePointerPriority(), 0u);
            setDraw(false);
            mSubFlowId = RNO_LIST_WAIT;
            break;
        }
        case RNO_LIST_WAIT: {
            if (mpGUICaplinkFriendList == nullptr || mpGUICaplinkFriendList->mResult == RESULT_EXIT) {
                if (mpGUICaplinkFriendList != nullptr) {
                    mSubResult = mpGUICaplinkFriendList->getSubMenuResult();
                    mpGUICaplinkFriendList->requestExit();
                }
                mpGUICaplinkFriendList = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
                mSubFlowId = RNO_END;
            }
            break;
        }
        case RNO_END: {
            if (mSubResult == uGUICaplinkMenuBase::SUB_RESULT_CHAT || mSubResult == uGUICaplinkMenuBase::SUB_RESULT_TALK_LIST) {
                setFlowId(25u, true);
            } else {
                setTopFlow(false);
            }
            break;
        }
        default: {
            break;
        }
    }
}

void uGUICaplinkTalk::updateMemberListReq() {
    enum {
        RNO_INIT = 0,
        RNO_PROF_REQ = 1,
        RNO_PROF_REQ_WAIT = 2,
        RNO_MEMBER_LIST_REQ = 3,
        RNO_MEMBER_LIST_REQ_WAIT = 4,
        RNO_END = 5
    };
    switch (mSubFlowId) {
    case RNO_INIT:
        if (mGroupData.mIdType == 1) {
            mSubFlowId = RNO_PROF_REQ;
        } else {
            mSubFlowId = RNO_MEMBER_LIST_REQ;
        }
        break;
    case RNO_PROF_REQ:
        sCaplinkManager::getInstance()->userProfileGet(mGroupData.mId);
        mSubFlowId = RNO_PROF_REQ_WAIT;
        break;
    case RNO_PROF_REQ_WAIT: {
        const nCaplink::UserProfileGetAns& listener = sCaplinkManager::getInstance()->mUserProfileGetAns;
        if (listener.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            const nCaplink::cUserProfile* pProf = &listener.mUserProfile;
            if (mpChatTarget != nullptr) {
                delete mpChatTarget;
                mpChatTarget = nullptr;
            }
            mpChatTarget = new (16u) nCaplink::cUserBaseInfo(pProf->getUniqueId(), pProf->getNickname(), pProf->getIconNormalUrl(), pProf->getIconSmallUrl());
            initPage(2);
            mSubFlowId = RNO_END;
        } else if (listener.getStatus() == nCaplink::ContextListener::STATUS_NONE || listener.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mSubFlowId = RNO_END;
        }
        break;
    }
    case RNO_MEMBER_LIST_REQ:
        sCaplinkManager::getInstance()->chatGroupMemberListGet(mGroupData.mId, 0, 16);
        mSubFlowId = RNO_MEMBER_LIST_REQ_WAIT;
        break;
    case RNO_MEMBER_LIST_REQ_WAIT:
        if (sCaplinkManager::getInstance()->mChatGroupMemberListGetAns.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            initPage(sCaplinkManager::getInstance()->mChatGroupMemberListGetAns.getUserInfoTotal());
            mSubFlowId = RNO_END;
        } else if (sCaplinkManager::getInstance()->mChatGroupMemberListGetAns.getStatus() == nCaplink::ContextListener::STATUS_NONE || sCaplinkManager::getInstance()->mChatGroupMemberListGetAns.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mSubFlowId = RNO_END;
        }
        break;
    case RNO_END:
        setTopFlow(false);
        break;
    }
}

void uGUICaplinkTalk::updateKick() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE_REQ = 4,
        RNO_UPDATE_REQ_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
        case RNO_DIALOG:
            mRnoSubMenu = RNO_END;
            {
                const nCaplink::cUserBaseInfo* pInfo = getMemberInfo();
                if (pInfo != nullptr) {
                    mName = pInfo->getNickname();
                    mUniqueId = pInfo->getUniqueId();
                    reqDialog(getGMDMsg(121, 0), mName.ptr(), mGroupData.mGroupName, 0);
                    mRnoSubMenu = RNO_DIALOG_WAIT;
                }
            }
            break;
        case RNO_DIALOG_WAIT:
            switch (updateDialog()) {
                case 0:
                    mRnoSubMenu = RNO_REQ;
                    break;
                case 1:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_REQ:
            sCaplinkManager::getInstance()->chatGroupMemberReject(mGroupData.mId, mUniqueId.ptr());
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mChatGroupMemberRejectAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    mRnoSubMenu = RNO_UPDATE_REQ;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_UPDATE_REQ:
            sCaplinkManager::getInstance()->reqGroupChatListUpdate(true);
            mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
            break;
        case RNO_UPDATE_REQ_WAIT:
            if (sCaplinkManager::getInstance()->isCompleteRequest()) {
                updateGroupData();
                mRnoSubMenu = RNO_NOTICE;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(120, 0), mName.ptr(), mGroupData.mGroupName);
            mRnoSubMenu = RNO_NOTICE_WAIT;
            break;
        case RNO_NOTICE_WAIT:
            if (isEndNotice()) {
                mSubResult = SUB_RESULT_SUCCESS;
                mRnoSubMenu = RNO_END;
            }
            break;
        default: {
            clearString();
            const bool isInit = mSubResult == SUB_RESULT_SUCCESS;
            setTopFlow(isInit);
            break;
        }
    }
}

void uGUICaplinkTalk::updateAdd() {
    enum { RNO_SELECT = 0, RNO_SELECT_WAIT = 1, RNO_FRIEND_LIST = 2, RNO_SEARCH_LIST = 3, RNO_LIST_WAIT = 4, RNO_END = 5 };
    switch (mSubFlowId) {
    case RNO_SELECT:
        if (mpGUISystemMsg) {
            mpGUISystemMsg->exitGUI();
        }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
        mpGUISystemMsg->setMode(1);
        mpGUISystemMsg->setText(getGMDMsg(118, 0), -1);
        mpGUISystemMsg->addChoiceInfo(getGMDMsg(119, 0), 0, nHuman::JOB_ID_NONE, -1, true);
        mpGUISystemMsg->addChoiceInfo(getGMDMsg(117, 0), 0, nHuman::JOB_ID_NONE, -1, true);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
        mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
        mSubFlowId = RNO_SELECT_WAIT;
        break;
    case RNO_SELECT_WAIT:
        if (mpGUISystemMsg) {
            if (mpGUISystemMsg->getResult() != RESULT_EXIT) {
                break;
            }
            switch (mpGUISystemMsg->getChoicePos(-1)) {
            case 0: mSubFlowId = RNO_FRIEND_LIST; break;
            case 1: mSubFlowId = RNO_SEARCH_LIST; break;
            default: mSubFlowId = RNO_END; break;
            }
        }
        if (mpGUISystemMsg) {
            mpGUISystemMsg->exitGUI();
        }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        break;
    case RNO_FRIEND_LIST:
    case RNO_SEARCH_LIST:
        if (mpGUICaplinkFriendList) {
            mpGUICaplinkFriendList->kill();
            mpGUICaplinkFriendList = nullptr;
        }
        mpGUICaplinkFriendList = new (16u) uGUICaplinkFriendList();
        mpGUICaplinkFriendList->setOwner(getOwner());
        if (mSubFlowId == RNO_FRIEND_LIST) {
            mpGUICaplinkFriendList->beginAddTalkFriend(mGroupData.mId, mGroupData.mIdType);
        } else {
            mpGUICaplinkFriendList->beginAddTalkSearch(mGroupData.mId, mGroupData.mIdType);
        }
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpGUICaplinkFriendList, getUnitGroup());
        mpGUICaplinkFriendList->setBasePointerPriority(getNextBasePointerPriority(), 0);
        setDraw(false);
        mSubFlowId = RNO_LIST_WAIT;
        break;
    case RNO_LIST_WAIT:
        if (mpGUICaplinkFriendList) {
            if (mpGUICaplinkFriendList->getResult() != RESULT_EXIT) {
                break;
            }
            mSubResult = mpGUICaplinkFriendList->getSubMenuResult();
            mpGUICaplinkFriendList->requestExit();
        }
        mpGUICaplinkFriendList = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        updateGroupData();
        mSubFlowId = RNO_END;
        break;
    case RNO_END:
        if (mSubResult == uGUICaplinkMenuBase::SUB_RESULT_CHAT || mSubResult == uGUICaplinkMenuBase::SUB_RESULT_TALK_LIST) {
            setFlowId(FLOW_END, true);
        } else {
            setTopFlow(true);
        }
        break;
    }
}

void uGUICaplinkTalk::setMemberListInfo(s32 id_type, MT_CTSTR id) {
    sCaplinkManager* t0 = sCaplinkManager::getInstance();
    u32 t1 = t0->getGroupChatIndex(static_cast<signed char>(id_type), id);
    if (t1 < t0->mGroupChatData.mLength) {
        MtObject* t3 = t0->mGroupChatData.getBuffer()[static_cast<int>(t1)];
        if (t3 != nullptr) {
            const sCaplinkManager::cGroupChatData* pData = static_cast<const sCaplinkManager::cGroupChatData*>(t3);
            snprintf(&mGroupData.mId[0], 33ul, "%s", &pData->mId[0]);
            snprintf(&mGroupData.mGroupName[0], 81ul, "%s", &pData->mGroupName[0]);
            snprintf(&mGroupData.mOwnerUniqueId[0], 33ul, "%s", &pData->mOwnerUniqueId[0]);
            snprintf(&mGroupData.mOwnerNickname[0], 81ul, "%s", &pData->mOwnerNickname[0]);
            mGroupData.mOwnerIconIndex = pData->mOwnerIconIndex;
            mGroupData.mUpdatedAt.mYear = pData->mUpdatedAt.mYear;
            mGroupData.mUpdatedAt.mMonth = pData->mUpdatedAt.mMonth;
            mGroupData.mUpdatedAt.mDay = pData->mUpdatedAt.mDay;
            mGroupData.mUpdatedAt.mHour = pData->mUpdatedAt.mHour;
            mGroupData.mUpdatedAt.mMin = pData->mUpdatedAt.mMin;
            mGroupData.mUpdatedAt.mSec = pData->mUpdatedAt.mSec;
            mGroupData.mGroupSkinId = pData->mGroupSkinId;
            mGroupData.mLastChatId = pData->mLastChatId;
            mGroupData.mReadChatId = pData->mReadChatId;
            mGroupData.mMemberTotal = pData->mMemberTotal;
            mGroupData.mMemberLimit = pData->mMemberLimit;
            const s8 t4 = pData->mIdType;
            mGroupData.mIdType = t4;
            mGroupData.mStatus = pData->mStatus;
            size_t t5 = strlen(&mGroupData.mId[0]);
            mChatId.mLength = (static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u;
            if (((static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u) != 0) {
                memcpy(static_cast<void*>(&mChatId.mStr[0]), static_cast<const void*>(&mGroupData.mId[0]), (static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u);
                mChatId.mStr[(static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u] = 0;
                mChatIdType = mGroupData.mIdType;
            } else {
                mChatId.mStr[0] = 0;
                mChatIdType = t4;
            }
        }
    }
    mMode = 1;
}

void uGUICaplinkTalk::updateGroupData() {
    sCaplinkManager* t1 = sCaplinkManager::getInstance();
    const sCaplinkManager::cGroupChatData* pData = nullptr;
    const u32 t2 = t1->getGroupChatIndex(mGroupData.mIdType, mGroupData.mId);
    if (t2 < t1->mGroupChatData.length()) {
        pData = t1->mGroupChatData[t2];
    }
    if (pData == nullptr) {
        return;
    }
    
    snprintf(mGroupData.mId, sizeof(mGroupData.mId), "%s", pData->mId);
    snprintf(mGroupData.mGroupName, sizeof(mGroupData.mGroupName), "%s", pData->mGroupName);
    snprintf(mGroupData.mOwnerUniqueId, sizeof(mGroupData.mOwnerUniqueId), "%s", pData->mOwnerUniqueId);
    snprintf(mGroupData.mOwnerNickname, sizeof(mGroupData.mOwnerNickname), "%s", pData->mOwnerNickname);
    mGroupData.mOwnerIconIndex = pData->mOwnerIconIndex;
    mGroupData.mUpdatedAt.mYear = pData->mUpdatedAt.mYear;
    mGroupData.mUpdatedAt.mMonth = pData->mUpdatedAt.mMonth;
    mGroupData.mUpdatedAt.mDay = pData->mUpdatedAt.mDay;
    mGroupData.mUpdatedAt.mHour = pData->mUpdatedAt.mHour;
    mGroupData.mUpdatedAt.mMin = pData->mUpdatedAt.mMin;
    mGroupData.mUpdatedAt.mSec = pData->mUpdatedAt.mSec;
    mGroupData.mGroupSkinId = pData->mGroupSkinId;
    mGroupData.mLastChatId = pData->mLastChatId;
    mGroupData.mReadChatId = pData->mReadChatId;
    mGroupData.mMemberTotal = pData->mMemberTotal;
    mGroupData.mMemberLimit = pData->mMemberLimit;
    mGroupData.mIdType = pData->mIdType;
    mGroupData.mStatus = pData->mStatus;
}

void uGUICaplinkTalk::initTalkList() {
    setPlayingFlow(getFlow(3), true);
    play(0.0f);
    setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(198, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgTitleSub, getGMDMsg(2, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgName, getGMDMsg(138, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgGroup, getGMDMsg(139, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgNumber, getGMDMsg(137, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgState, getGMDMsg(136, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgDate, getGMDMsg(135, 0), 0, false);
    mMain.mButton.setMessage(getGMDMsg(134, 0));
    mMain.mButton.setEnable(true);
    const MtFloat2 size(static_cast<f32>(mVar.mParam_cr_list_x), static_cast<f32>(mVar.mParam_cr_list_y));
    cGUIUtility::setPosY(mMain.mCursor.getInstance(), 0.0f);
    mMain.mCursor.setup(this, mMain.mCursor.getInstance(), size, size.y);
    initPage(sCaplinkManager::getInstance()->getGroupChatNum());
    if (mChatId.length() != 0) {
        const u32 index = sCaplinkManager::getInstance()->getGroupChatIndex(mChatIdType, mChatId.ptr());
        if (index < sCaplinkManager::getInstance()->getGroupChatNum()) {
            const s32 page = index / 15;
            mMain.mPage.setNum(page);
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->setCurrentPos(page, false);
            }
        } else {
            mMain.mPage.setNum(0);
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->setCurrentPos(0, false);
            }
            if (mpListCtrl != nullptr) {
                mpListCtrl->setCurrentPos(0, false);
            }
            mMain.mCursor.setCtrlPos(0, true);
            mChatId = "";
        }
    }
}

void uGUICaplinkTalk::adjustTalkListCursor() {
    const s32 item_num = mpListCtrl != nullptr ? mpListCtrl->getItemNum() : 0;
    const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
    mMain.mCursor.setVisible(false);
    mMain.mButton.setFocus(false);
    mpInstNullPointer = nullptr;
    mSubMenuPos = MtVector3::Zero;
    if (static_cast<s32>(select) < item_num - 1) {
        const bool isImmediate = (mpListCtrl != nullptr ? mpListCtrl->getOldPos() : 0) + 1 == item_num;
        mMain.mCursor.setCtrlPos(select, isImmediate);
        mMain.mCursor.setVisible(true);
        if (select < 15) {
            mpInstNullPointer = mMain.mTalk[select].mpInstNullPointer;
        }
        const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(getListIndex());
        if (pData != nullptr) {
            mChatIdType = pData->mIdType;
            mChatId = pData->mId;
        }
    } else {
        mMain.mButton.setFocus(true);
        mChatIdType = -1;
        mChatId = "";
    }
}

void uGUICaplinkTalk::initTalkListSubMenu() {
    const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(mChatIdType, mChatId.ptr());
    if (pData == nullptr) {
        setFlowId(getTopFlow(), false);
        return;
    }
    
    mGroupData = *pData;
    sCaplinkManager::getInstance()->initChatGroupMemberList();
    
    if (pData->mStatus == 1) {
        if (pData->mIdType == 1) {
            uGUICaplinkMenuBase::stSubMenuInfo info_list[] = {
                { FLOW_TALK_LOG,    true, getGMDMsg(131, 0) },
                { FLOW_MEMBER_LIST, true, getGMDMsg(130, 0) },
                { FLOW_TALK_DELETE, true, getGMDMsg(124, 0) },
            };
            initSubMenu(info_list);
        } else {
            const bool isOwner = sCaplinkManager::getInstance()->isMyUniqueId(pData->mOwnerUniqueId);
            uGUICaplinkMenuBase::stSubMenuInfo info_list[] = {
                { FLOW_TALK_LOG,    true,    getGMDMsg(131, 0) },
                { FLOW_MEMBER_LIST, true,    getGMDMsg(130, 0) },
                { FLOW_TALK_LEAVE,  true,    getGMDMsg(133, 0) },
                { FLOW_TALK_RENAME, isOwner, getGMDMsg(129, 0) },
                { FLOW_TALK_RESIGN, isOwner, getGMDMsg(128, 0) },
            };
            const u32 list_num = sizeof(info_list) / sizeof(info_list[0]);
            (void)list_num;
            if (pData->mMemberTotal == 1) {
                const u32 delete_index = 2;
                info_list[delete_index].ret = FLOW_TALK_DELETE;
                info_list[delete_index].enable = true;
                info_list[delete_index].msg = getGMDMsg(124, 0);
            }
            initSubMenu(info_list);
        }
    } else {
        uGUICaplinkMenuBase::stSubMenuInfo info_list[] = {
            { FLOW_TALK_LOG,    true, getGMDMsg(125, 0) },
            { FLOW_TALK_DELETE, true, getGMDMsg(124, 0) },
        };
        initSubMenu(info_list);
    }
}

void uGUICaplinkTalk::initMemberList() {
    setPlayingFlow(getFlow(17), true);
    play(0.0f);
    setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(198, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgTitleSub, getGMDMsg(164, 0), 0, false);
    setObjectMessageFit(mMain.mpObjMsgGroupName, mGroupData.mGroupName);
    setObjectMessageFit(mMain.mpObjMsgOwnerName, mGroupData.mOwnerNickname);
    setMessageHorizontalInterval(mMain.mpObjMsgGroupName, mMain.mpObjMsgOwnerName, 8.0f, true);
    setObjectMessage(mMain.mpObjMsgName, getGMDMsg(64, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgPass, getGMDMsg(63, 0), 0, false);
    mMain.mButton.setMessage(getGMDMsg(149, 0));
    const MtFloat2 size(static_cast<f32>(mVar.mParam_cr_list_x), static_cast<f32>(mVar.mParam_cr_list_y01));
    cGUIUtility::setPosY(mMain.mCursor.getInstance(), 0.0f);
    mMain.mCursor.setup(this, mMain.mCursor.getInstance(), size, size.y);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(0, false);
    }
    initPage(0);
    clearList();
}

void uGUICaplinkTalk::adjustMemberListCursor() {
    s32 sPos = 0;
    s32 sNum = 0;
    if (mpListCtrl != nullptr) {
        sNum = mpListCtrl->getItemNum();
        sPos = mpListCtrl->getCurrentPos();
    }
    mMain.mCursor.setVisible(false);
    mMain.mButton.setFocus(false);
    mpInstNullPointer = nullptr;
    mSubMenuPos = MtVector3::Zero;
    if (sPos < sNum - 1) {
        mMain.mCursor.setCtrlPos(sPos, (mpListCtrl != nullptr ? mpListCtrl->getOldPos() : 0) + 1 == sNum);
        mMain.mCursor.setVisible(true);
        if (static_cast<u32>(sPos) < 8) {
            mpInstNullPointer = mMain.mMember[static_cast<u32>(sPos)].mpInstNullPointer;
            MtVector2 vPos = getInstanceScreenPos(mMain.mMember[static_cast<u32>(sPos)].mpInstNullSubMenu, getPos());
            mSubMenuPos = MtVector3(vPos.x, vPos.y, 0.0f);
        }
    } else {
        mMain.mButton.setFocus(true);
    }
}

__attribute__((weak)) void uGUICaplinkTalk::initMemberListSubMenu() {
    DDON_STUB("uGUICaplinkTalk::initMemberListSubMenu")
    /* stub */
}

void uGUICaplinkTalk::moveInput() {
    if ((mFlowId | 8u) != 10) {
        return;
    }
    mMain.mClose.execute();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->execute();
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    mMain.mPage.execute();
}

void uGUICaplinkTalk::moveEvent() {
    switch (static_cast<s32>(getInputEvent())) {
    case 66:
        eventDecide();
        break;
    case 67:
        eventCancel();
        break;
    case 68:
        eventAdjustCursor();
        break;
    case 52:
    case 53:
    case 69:
        eventAdjustPage();
        break;
    default:
        break;
    }
}

void uGUICaplinkTalk::eventDecide() {
    if (mFlowId == 10) {
        if (mpListCtrl != nullptr) {
            if (mpListCtrl->mCurrentPos == (mpListCtrl->mItemNum - 1)) {
                setFlowId(24u, true);
            } else {
                setFlowId(12u, true);
            }
        } else {
            setFlowId(12u, true);
        }
    } else {
        if (mFlowId == 2) {
            if (mpListCtrl != nullptr) {
                if (mpListCtrl->mCurrentPos == (mpListCtrl->mItemNum - 1)) {
                    setFlowId(9u, true);
                } else {
                    setFlowId(3u, true);
                }
            } else {
                setFlowId(3u, true);
            }
        }
    }
}

void uGUICaplinkTalk::adjustListPage() {
    if (mFlowId == 10) {
        setupList();
        cGUIObjMessage* t0 = mMain.mpObjMsgSort;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 116u), 0u, false);
        MtStringEx<16> str;
        str.format("%d/%d", mListNum, 16);
        setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgMemberNum), &str.mStr[0], 0u, false);
        mMain.mButton.setEnable(mListNum <= 15u);
        adjustMemberListCursor();
    } else {
        if (mFlowId == 2) {
            setupList();
            setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgSort), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgMemberNum), "", 0u, false);
            adjustTalkListCursor();
        }
    }
}

void uGUICaplinkTalk::initPage(u32 list_num) {
    mListNum = list_num;
    const u32 page_max = cGUIUtility::CalcPageNum(list_num, getListNum());
    mMain.mPage.setMax(page_max);
    mMain.mPage.setNum(0);
    if (mpPageCtrl) {
        const bool isMovePage = page_max > 1;
        mpPageCtrl->setFocus(isMovePage);
        if (mpPageCtrl) {
            if (isMovePage) {
                mpPageCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            } else {
                mpPageCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
        if (page_max) {
            mpPageCtrl->resetItemNum(page_max, nullptr, 0);
        }
    }
}

void uGUICaplinkTalk::setupList() {
    {
        const u32 num_par_page = getListNum();
        const s32 page = mMain.mPage.getNum();
        const u32 disp_num = cGUIUtility::CalcDispNum(mListNum, num_par_page, page);
        if (disp_num == 0 && page > 0) {
            mMain.mPage.setNum(page - 1);
            setupList();
            return;
        }
        const u32 offset = page * num_par_page;
        const bool isTalkList = getTopFlow() == FLOW_TALK_LIST;
        clearList();
        for (u32 i = 0; i < num_par_page && i < disp_num; i++) {
            const u32 index = offset + i;
            if (isTalkList) {
                setupTalkListItem(i, index);
            } else {
                setupMemberListItem(i, index);
            }
        }
        if (mpListCtrl) {
            mpListCtrl->setFocus(true);
            if (mpListCtrl) {
                mpListCtrl->clrCtrlF(8);
            }
            const u32 old_pos = mpListCtrl ? mpListCtrl->getCurrentPos() : 0;
            mpListCtrl->resetItemNum(disp_num + 1, nullptr, old_pos);
            if (isTalkList && mChatId.length()) {
                const u32 index = sCaplinkManager::getInstance()->getGroupChatIndex(mChatIdType, mChatId.ptr());
                if (index < sCaplinkManager::getInstance()->mGroupChatData.length()) {
                    const s32 pos = index % 15;
                    mpListCtrl->setCurrentPos(pos, false);
                    mMain.mCursor.setCtrlPos(pos, true);
                }
            } else if (mMain.mButton.isFocus()) {
                mpListCtrl->setCurrentPos(mpListCtrl->getItemNum() - 1, false);
            }
            mpListCtrl->clearMouseTouchList();
            for (u32 i = 0; i < disp_num; i++) {
                if (isTalkList) {
                    if (i < stMain::talk_num) {
                        stTalkItem& list = mMain.mTalk[i];
                        mpListCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjNullMouseCollision, i, -1);
                    }
                } else {
                    if (i < stMain::member_num) {
                        stMemberItem& list = mMain.mMember[i];
                        mpListCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjNullMouseCollision, i, -1);
                    }
                }
            }
            mMain.mButton.addMouseTouchList(mpListCtrl, disp_num, -1, true);
        }
    }
}

void uGUICaplinkTalk::setupTalkListItem(u32 list_index, u32 index) {
    if (list_index >= stMain::talk_num) {
        return;
    }
    const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(index);
    if (pData == nullptr) {
        return;
    }
    stTalkItem& list = mMain.mTalk[list_index];
    setInstanceVisible(list.mpInstNull, true);
    setObjectMessageFit(list.mpObjMsgGroup, pData->mGroupName);
    setObjectMessageFit(list.mpObjMsgName, pData->mOwnerNickname);
    MtStringEx<21> str;
    setObjectMessage(list.mpObjMsgDate, pData->mUpdatedAt.makeStrYMDHM(str), 0, false);
    mTempStr.format("%d", pData->mMemberTotal);
    setObjectMessage(list.mpObjMsgNumber, mTempStr.ptr(), 0, false);
    static const u32 msg_index[5] = {0, 132, 133, 133, 133};
    const u32 status_index = pData->mStatus < sizeof(msg_index) / sizeof(msg_index[0]) ? pData->mStatus : 0;
    setObjectMessage(list.mpObjMsgState, getGMDMsg(msg_index[status_index], 0), 0, false);
    if (sCaplinkManager::getInstance()->isMyUniqueId(pData->mOwnerUniqueId)) {
        list.mIcon.setStatus(uGUIBase::cReferenceUIIconFriend::OWNER);
        list.mIcon.setVisible(true);
    }
    const bool isNew = pData->mStatus == 1 && pData->mReadChatId < pData->mLastChatId;
    setInstanceVisible(list.mpInstAnimNew, isNew);
}

void uGUICaplinkTalk::clearList() {
    for (u32 i = 0; i < 15; i++) {
        stTalkItem& list = mMain.mTalk[i];
        setInstanceVisible(list.mpInstNull, false);
        setObjectMessage(list.mpObjMsgName, "", 0, false);
        setObjectMessage(list.mpObjMsgGroup, "", 0, false);
        setObjectMessage(list.mpObjMsgNumber, "", 0, false);
        setObjectMessage(list.mpObjMsgState, "", 0, false);
        setObjectMessage(list.mpObjMsgDate, "", 0, false);
        list.mIcon.setVisible(false);
    }
    for (u32 i = 0; i < 8; i++) {
        stMemberItem& list = mMain.mMember[i];
        setInstanceVisible(list.mpInstNull, false);
        setObjectMessage(list.mpObjMsgName, "", 0, false);
        setObjectMessage(list.mpObjMsgPass, "", 0, false);
        setObjectMessage(list.mpObjMsgDate, "", 0, false);
        list.mProfIcon.clear();
        list.mIcon.setVisible(false);
    }
}

void uGUICaplinkTalk::setupMemberListItem(u32 list_index, u32 index) {
    if (list_index <= 7u) {
        if (mGroupData.mIdType == 1) {
            if (index != 0) {
                nCaplink::cUserBaseInfo* t0 = mpChatTarget;
                if (t0 != nullptr) {
                    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mMember[list_index].mpInstNull), true);
                    mMain.mMember[list_index].mProfIcon.request(&t0->mIconNormalUrl[0]);
                    setObjectMessageFit(mMain.mMember[list_index].mpObjMsgName, &t0->mNickname[0], 81ul);
                    setObjectMessageFit(mMain.mMember[list_index].mpObjMsgPass, &t0->mUniqueId[0], 33ul);
                    if (strcmp(&mGroupData.mOwnerUniqueId[0], &t0->mUniqueId[0]) == 0) {
                        mMain.mMember[list_index].mIcon.setStatus(4u);
                        if (mMain.mMember[list_index].mIcon.mpInstance != nullptr) {
                            mMain.mMember[list_index].mIcon.mpInstance->setVisible(true);
                        }
                    }
                }
            } else {
                nCaplink::cUserBaseInfo* t2 = mpMyInfo;
                if (t2 != nullptr) {
                    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mMember[list_index].mpInstNull), true);
                    mMain.mMember[list_index].mProfIcon.request(&t2->mIconNormalUrl[0]);
                    setObjectMessageFit(mMain.mMember[list_index].mpObjMsgName, &t2->mNickname[0], 81ul);
                    setObjectMessageFit(mMain.mMember[list_index].mpObjMsgPass, &t2->mUniqueId[0], 33ul);
                    if (strcmp(&mGroupData.mOwnerUniqueId[0], &t2->mUniqueId[0]) == 0) {
                        mMain.mMember[list_index].mIcon.setStatus(4u);
                        if (mMain.mMember[list_index].mIcon.mpInstance != nullptr) {
                            mMain.mMember[list_index].mIcon.mpInstance->setVisible(true);
                        }
                    }
                }
            }
        } else {
            if (index < sCaplinkManager::getInstance()->mChatGroupMemberListGetAns.mUserInfoTbl.mLength) {
                MtObject* t1 = sCaplinkManager::getInstance()->mChatGroupMemberListGetAns.mUserInfoTbl.mpArray[index];
                if (t1 != nullptr) {
                    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mMember[list_index].mpInstNull), true);
                    mMain.mMember[list_index].mProfIcon.request(&static_cast<nCaplink::cUserBaseInfo*>(t1)->mIconNormalUrl[0]);
                    setObjectMessageFit(mMain.mMember[list_index].mpObjMsgName, &static_cast<nCaplink::cUserBaseInfo*>(t1)->mNickname[0], 81ul);
                    setObjectMessageFit(mMain.mMember[list_index].mpObjMsgPass, &static_cast<nCaplink::cUserBaseInfo*>(t1)->mUniqueId[0], 33ul);
                    if (strcmp(&mGroupData.mOwnerUniqueId[0], &static_cast<nCaplink::cUserBaseInfo*>(t1)->mUniqueId[0]) == 0) {
                        mMain.mMember[list_index].mIcon.setStatus(4u);
                        if (mMain.mMember[list_index].mIcon.mpInstance != nullptr) {
                            mMain.mMember[list_index].mIcon.mpInstance->setVisible(true);
                        }
                    }
                }
            }
        }
    }
}

const MtDTI& uGUICaplinkTalk::getDTI() const {
    return uGUICaplinkTalk::DTI;
}

void uGUICaplinkTalk::returnFlow() {
    setTopFlow(false);
}

void uGUICaplinkTalk::returnEnd() {
    setFlowId(25u, true);
}

uGUICaplinkTalk::stMain::stMain() : mpInstNullProfile(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgGroupName(nullptr), mpObjMsgOwnerName(nullptr), mpObjMsgName(nullptr), mpObjMsgGroup(nullptr), mpObjMsgNumber(nullptr), mpObjMsgState(nullptr), mpObjMsgDate(nullptr), mpObjMsgPass(nullptr), mpObjMsgNotice(nullptr), mpObjMsgSort(nullptr), mpObjMsgMemberNum(nullptr) {
}

template void uGUICaplinkMenuBase::initSubMenu<8>(uGUICaplinkMenuBase::stSubMenuInfo(&)[8]);

