// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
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

__attribute__((noinline)) uGUICaplinkTalk::~uGUICaplinkTalk() {
    DDON_STUB("uGUICaplinkTalk::~uGUICaplinkTalk")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    sCaplinkManager* t0 = sCaplinkManager::getInstance();
    u32 t1 = t0->getGroupChatIndex(static_cast<signed char>(id_type), id);
    if (t1 < t0->mGroupChatData.mLength) {
        MtObject* t3 = t0->mGroupChatData.mpArray[static_cast<int>(t1)];
        if (t3 != nullptr) {
            snprintf(&mGroupData.mId[0], 33ul, "%s", &static_cast<sCaplinkManager::cGroupChatData*>(t3)->mId[0]);
            snprintf(&mGroupData.mGroupName[0], 81ul, "%s", &static_cast<sCaplinkManager::cGroupChatData*>(t3)->mGroupName[0]);
            snprintf(&mGroupData.mOwnerUniqueId[0], 33ul, "%s", &static_cast<sCaplinkManager::cGroupChatData*>(t3)->mOwnerUniqueId[0]);
            snprintf(&mGroupData.mOwnerNickname[0], 81ul, "%s", &static_cast<sCaplinkManager::cGroupChatData*>(t3)->mOwnerNickname[0]);
            mGroupData.mOwnerIconIndex = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mOwnerIconIndex;
            mGroupData.mUpdatedAt.mYear = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mUpdatedAt.mYear;
            mGroupData.mUpdatedAt.mMonth = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mUpdatedAt.mMonth;
            mGroupData.mUpdatedAt.mDay = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mUpdatedAt.mDay;
            mGroupData.mUpdatedAt.mHour = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mUpdatedAt.mHour;
            mGroupData.mUpdatedAt.mMin = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mUpdatedAt.mMin;
            mGroupData.mUpdatedAt.mSec = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mUpdatedAt.mSec;
            mGroupData.mGroupSkinId = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mGroupSkinId;
            mGroupData.mLastChatId = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mLastChatId;
            mGroupData.mReadChatId = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mReadChatId;
            mGroupData.mMemberTotal = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mMemberTotal;
            mGroupData.mMemberLimit = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mMemberLimit;
            s8 t4 = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mIdType;
            mGroupData.mIdType = t4;
            mGroupData.mStatus = static_cast<sCaplinkManager::cGroupChatData*>(t3)->mStatus;
            size_t t5 = strlen(&mGroupData.mId[0]);
            mChatId.mLength = (static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u;
            if (((static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u) != 0) {
                memcpy(static_cast<void*>(&mChatId.mStr[0]), static_cast<const void*>(&mGroupData.mId[0]), static_cast<size_t>((static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u));
                mChatId.mStr[(static_cast<int>(t5) <= 32) ? static_cast<unsigned int>(t5) : 32u] = 0;
                mChatIdType = mGroupData.mIdType;
            } else {
                mChatId.mStr[0] = 0;
                mChatIdType = t4;
            }
            mMode = 1;
        } else {
            mMode = 1;
        }
    } else {
        mMode = 1;
    }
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

__attribute__((weak)) void uGUICaplinkTalk::updateGroupData() {
    sCaplinkManager* t1 = sCaplinkManager::getInstance();
    const sCaplinkManager::cGroupChatData* pData =
        t1->mGroupChatData.at(t1->getGroupChatIndex(mGroupData.mIdType, mGroupData.mId));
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

__attribute__((weak)) void uGUICaplinkTalk::adjustTalkListCursor() {
    DDON_STUB("uGUICaplinkTalk::adjustTalkListCursor")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::returnFlow() {
    DDON_STUB("uGUICaplinkTalk::returnFlow")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICaplinkTalk::adjustMemberListCursor() {
    DDON_STUB("uGUICaplinkTalk::adjustMemberListCursor")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::updateMemberListReq() {
    DDON_STUB("uGUICaplinkTalk::updateMemberListReq")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::initMemberListSubMenu() {
    DDON_STUB("uGUICaplinkTalk::initMemberListSubMenu")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::updateKick() {
    DDON_STUB("uGUICaplinkTalk::updateKick")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::updateAdd() {
    DDON_STUB("uGUICaplinkTalk::updateAdd")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::clearList() {
    DDON_STUB("uGUICaplinkTalk::clearList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::setupList() {
    DDON_STUB("uGUICaplinkTalk::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::initPage(u32 list_num) {
    DDON_STUB("uGUICaplinkTalk::initPage")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::adjustListPage() {
    DDON_STUB("uGUICaplinkTalk::adjustListPage")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTalk::eventDecide() {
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

__attribute__((weak)) u32 uGUICaplinkTalk::evCtrlDecide(cControl::Message* msg) {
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

__attribute__((weak)) MtObject* uGUICaplinkTalk::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkTalk::MyDTI::newInstance")
    return nullptr;
}

uGUICaplinkTalk::stMain::stMain() {
    DDON_STUB("uGUICaplinkTalk::stMain::stMain")
    /* stub */
}

