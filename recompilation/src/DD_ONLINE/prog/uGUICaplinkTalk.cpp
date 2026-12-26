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

const MtDTI& uGUICaplinkTalk::getDTI() const {
    return uGUICaplinkTalk::DTI;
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

__attribute__((weak)) void uGUICaplinkTalk::setup() {
    DDON_STUB("uGUICaplinkTalk::setup")
    /* stub */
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

__attribute__((weak)) void uGUICaplinkTalk::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkTalk::setFlowId")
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
    // Approximate from the ELF
    if (static_cast<int>(getInputEvent()) <= 65) {
        if ((getInputEvent() - 52u) <= 1u) {
            if ((mFlowId | 8u) == 10) {
                if (mpPageCtrl != nullptr) {
                    mMain.mPage.mNum = mpPageCtrl->getCurrentPos();
                } else {
                    mMain.mPage.mNum = 0;
                }
                mMain.mPage.changeString();
                adjustListPage();
            }
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                eventDecide();
                break;
            }
            case 1:
            {
                if (mFlowId == 10) {
                    if (mMode == 0) {
                        setFlowId(2u, true);
                    } else {
                        setFlowId(25u, true);
                    }
                } else {
                    if (mFlowId == 2) {
                        setFlowId(25u, true);
                    }
                }
                break;
            }
            case 2:
            {
                if (mFlowId == 10) {
                    adjustMemberListCursor();
                } else {
                    if (mFlowId == 2) {
                        adjustTalkListCursor();
                    }
                }
                break;
            }
            case 3:
            {
                if ((mFlowId | 8u) == 10) {
                    if (mpPageCtrl != nullptr) {
                        mMain.mPage.mNum = mpPageCtrl->getCurrentPos();
                        mMain.mPage.changeString();
                        adjustListPage();
                    } else {
                        mMain.mPage.mNum = 0;
                        mMain.mPage.changeString();
                        adjustListPage();
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUICaplinkTalk::updateMove() {
    DDON_STUB("uGUICaplinkTalk::updateMove")
    /* stub */
}

void uGUICaplinkTalk::updateExit() {
    end();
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

__attribute__((weak)) void uGUICaplinkTalk::initTalkList() {
    DDON_STUB("uGUICaplinkTalk::initTalkList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::setupTalkListItem(u32 list_index, u32 index) {
    DDON_STUB("uGUICaplinkTalk::setupTalkListItem")
    /* stub */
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

void uGUICaplinkTalk::returnFlow() {
    setTopFlow(false);
}

void uGUICaplinkTalk::returnEnd() {
    setFlowId(25u, true);
}

__attribute__((weak)) void uGUICaplinkTalk::initTalkListSubMenu() {
    DDON_STUB("uGUICaplinkTalk::initTalkListSubMenu")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::updateNew() {
    DDON_STUB("uGUICaplinkTalk::updateNew")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::initMemberList() {
    DDON_STUB("uGUICaplinkTalk::initMemberList")
    /* stub */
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

__attribute__((weak)) void uGUICaplinkTalk::updateMemberListReq() {
    DDON_STUB("uGUICaplinkTalk::updateMemberListReq")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::initMemberListSubMenu() {
    DDON_STUB("uGUICaplinkTalk::initMemberListSubMenu")
    /* stub */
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

__attribute__((weak)) void uGUICaplinkTalk::updateAdd() {
    DDON_STUB("uGUICaplinkTalk::updateAdd")
    /* stub */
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

__attribute__((weak)) void uGUICaplinkTalk::setupList() {
    DDON_STUB("uGUICaplinkTalk::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::initPage(u32 list_num) {
    DDON_STUB("uGUICaplinkTalk::initPage")
    /* stub */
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

u32 uGUICaplinkTalk::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

u32 uGUICaplinkTalk::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkTalk::evCtrlAdjustPage(cControl::Message* msg) {
    setInputEvent(69u);
    return 1;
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

inline uGUICaplinkTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTalk::MyDTI uGUICaplinkTalk::DTI("uGUICaplinkTalk", &::uGUICaplinkMenuBase::DTI, 7920ul, 0u, 0u);

MtObject* uGUICaplinkTalk::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTalk;
}

uGUICaplinkTalk::stMain::stMain() : mpInstNullProfile(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgGroupName(nullptr), mpObjMsgOwnerName(nullptr), mpObjMsgName(nullptr), mpObjMsgGroup(nullptr), mpObjMsgNumber(nullptr), mpObjMsgState(nullptr), mpObjMsgDate(nullptr), mpObjMsgPass(nullptr), mpObjMsgNotice(nullptr), mpObjMsgSort(nullptr), mpObjMsgMemberNum(nullptr) {
}

