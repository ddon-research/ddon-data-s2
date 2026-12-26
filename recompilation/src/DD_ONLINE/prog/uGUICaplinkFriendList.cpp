// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "uGUICaplinkFriendList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkChatGroupMemberListGet.h"
#include "../../XFramework/cCaplinkContentInviteListGet.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkFriendEntrySendListGet.h"
#include "../../XFramework/cCaplinkUserIgnoreListGet.h"
#include "../../XFramework/cCaplinkUserSearch.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkFilter.h"
#include "uGUICaplinkMenuBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUIDialogTextBox.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkFriendList::getDTI() const {
    return uGUICaplinkFriendList::DTI;
}

void* uGUICaplinkFriendList::operator new(size_t sz, u32 align) {
    return uGUICaplinkFriendList::getAllocator()->memAlloc(sz, align, uGUICaplinkFriendList::DTI.getID());
}

uGUICaplinkFriendList::uGUICaplinkFriendList() : uGUICaplinkMenuBase(0u), mpGUIRes(nullptr), mMode(0), mFlowId(0), mRequestFlowId(2), mSortNo(3), mSearchMode(0), mButtonNum(0), mIsSelectButton(false), mIdType(0) {
    mpGUICaplinkFilter = nullptr;
    mpTabCtrl = nullptr;
    mpPageCtrl = nullptr;
    mpButtonCtrl = nullptr;
    mpListCtrl = nullptr;
    mpCancelCtrl = nullptr;
    mpDecideCtrl = nullptr;
    mEndType = 1u;
    mIndexList.mAutoDelete = true;
    mBaseF |= 80u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUICaplinkFriendList"), 0u, false);
}

uGUICaplinkFriendList::~uGUICaplinkFriendList() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUICaplinkFriendList::createProperty(MtPropertyList& s) {
    this->uGUICaplinkMenuBase::createProperty(s);
}

bool uGUICaplinkFriendList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_LIST_GUI"), 129u, 1448864191l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkFriendList::setup() {
    DDON_STUB("uGUICaplinkFriendList::setup")
    /* stub */
}

void uGUICaplinkFriendList::kill() {
    sCaplinkManager* v0_10 = sCaplinkManager::getInstance();
    v0_10->mUserSearchAns.nCaplink::ContextListener::init();
    v0_10->mUserSearchAns.mUserInfoTbl.mAutoDelete = true;
    if (v0_10->mUserSearchAns.mUserInfoTbl.mLength != 0) {
        u32 v0_0 = v0_10->mUserSearchAns.mUserInfoTbl.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_10->mUserSearchAns.mUserInfoTbl.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_10->mUserSearchAns.mUserInfoTbl.mpArray[i0_3];
                v1_0 = v0_10->mUserSearchAns.mUserInfoTbl.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_10->mUserSearchAns.mUserInfoTbl.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_10->mUserSearchAns.mUserInfoTbl.mpArray));
    }
    v0_10->mUserSearchAns.mUserInfoTbl.mpArray = nullptr;
    v0_10->mUserSearchAns.mUserInfoTbl.mBufsiz = 0;
    v0_10->mUserSearchAns.mUserInfoTbl.mLength = 0;
    if (mpGUICaplinkFilter != nullptr) {
        mpGUICaplinkFilter->mEndType = 0;
        mpGUICaplinkFilter->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkFilter) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkFilter) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            mpGUICaplinkFilter->callbackChangeVisibleTrueToFalse();
        }
    }
    mpGUICaplinkFilter = nullptr;
    this->uGUICaplinkMenuBase::kill();
}

void uGUICaplinkFriendList::move() {
    this->uGUIBase::move();
}

void uGUICaplinkFriendList::updatePtr() {
    this->uGUICaplinkMenuBase::updatePtr();
    if (mpGUICaplinkFilter == nullptr) {
        return;
    }
    if (mpGUICaplinkFilter->isEnable()) {
        return;
    }
    mpGUICaplinkFilter = nullptr;
}

void uGUICaplinkFriendList::beginSearch() {
    mRequestFlowId = 44;
}

void uGUICaplinkFriendList::beginNewTalkFriend() {
    mMode = 1;
    mRequestFlowId = 2;
}

void uGUICaplinkFriendList::beginNewTalkSearch() {
    mMode = 1;
    mRequestFlowId = 44;
}

void uGUICaplinkFriendList::beginAddTalkFriend(MT_CTSTR unique_id, s32 id_type) {
    mMode = 2;
    mRequestFlowId = 2;
    if (unique_id != nullptr) {
        if (unique_id != (&mGroupId.mStr[0])) {
            size_t t0 = strlen(unique_id);
            mGroupId.mLength = (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u;
            if (((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u) != 0) {
                memcpy(static_cast<void*>(&mGroupId.mStr[0]), static_cast<const void*>(unique_id), (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u);
                mGroupId.mStr[(static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u] = 0;
            } else {
                mGroupId.mStr[0] = 0;
            }
            mIdType = id_type;
        } else {
            mIdType = id_type;
        }
    } else {
        mGroupId.mStr[0] = 0;
        mGroupId.mLength = 0;
        mIdType = id_type;
    }
}

void uGUICaplinkFriendList::beginAddTalkSearch(MT_CTSTR unique_id, s32 id_type) {
    mMode = MODE_ADD_TALK;
    mRequestFlowId = FLOW_SEARCH_SELECT;
    if (unique_id != nullptr) {
        // workaround
        if ((reinterpret_cast<char*>(&mGroupId) + sizeof(u32)) != unique_id) {
            s32 t1 = static_cast<s32>(strlen(unique_id));
            if (t1 > 32) {
                t1 = 32;
            }
            *reinterpret_cast<u32*>(&mGroupId) = static_cast<u32>(t1);
            if (*reinterpret_cast<u32*>(&mGroupId) != 0u) {
                memcpy(reinterpret_cast<char*>(&mGroupId) + sizeof(u32), unique_id, *reinterpret_cast<u32*>(&mGroupId));
                (reinterpret_cast<char*>(&mGroupId) + sizeof(u32))[*reinterpret_cast<u32*>(&mGroupId)] = '\0';
            } else {
                (reinterpret_cast<char*>(&mGroupId) + sizeof(u32))[0] = '\0';
            }
        }
    } else {
        new (&mGroupId) MtStringEx<33>();
    }
    mIdType = id_type;
}

__attribute__((weak)) void uGUICaplinkFriendList::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkFriendList::setFlowId")
    /* stub */
}

void uGUICaplinkFriendList::setFlowProcess(u32 flow_id) {
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
    const u32 seq_id = cGUIUtility::getSequenceId(mMain.mList[0].mpInstAnim);
    const f32 pos_new = cGUIUtility::getPosX(mMain.mList[0].mpInstAnimNew);
    const f32 pos_icon = cGUIUtility::getPosX(mMain.mList[0].mFriendIcon.getInstance());
    for (u32 i = 1; i < 8; i++) {
        setSequenceId(mMain.mList[i].mpInstAnim, seq_id, false);
        cGUIUtility::setPosX(mMain.mList[i].mpInstAnimNew, pos_new);
        cGUIUtility::setPosX(mMain.mList[i].mFriendIcon.getInstance(), pos_icon);
    }
    mMain.mButton[BUTTON_LEFT].setEnable(true);
    mMain.mButton[BUTTON_RIGHT].setEnable(true);
}

void uGUICaplinkFriendList::moveInput() {
    if (mFlowId <= 43u) {
        if (((0x81020204004ul >> (mFlowId & 63u)) & 1ul) != 0) {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
            }
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->execute();
            }
            if (mpButtonCtrl != nullptr) {
                mpButtonCtrl->execute();
            }
            if (mpListCtrl != nullptr) {
                mpListCtrl->execute();
            }
            mMain.mPage.execute();
        }
    }
}

void uGUICaplinkFriendList::moveEvent() {
    // Approximate from the ELF
    if (static_cast<int>(getInputEvent()) <= 65) {
        if ((getInputEvent() - 52u) <= 1u) {
            eventAdjustPage();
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
                if (mFlowId <= 43u) {
                    if (((0x81020204004ul >> (mFlowId & 63u)) & 1ul) != 0) {
                        setFlowId(53u, true);
                    }
                }
                break;
            }
            case 2:
            {
                adjustListCursor();
                break;
            }
            case 3:
            {
                eventAdjustPage();
                break;
            }
            case 4:
            {
                eventAdjustTab();
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUICaplinkFriendList::updateMove() {
    DDON_STUB("uGUICaplinkFriendList::updateMove")
    /* stub */
}

void uGUICaplinkFriendList::updateExit() {
    end();
}

void uGUICaplinkFriendList::setupInit() {
    u32 t0 = mMode;
    u32 t1 = mRequestFlowId;
    if (t0 != 0) {
        if (t1 != 44) {
            sCaplinkManager::getInstance()->resetFriendList();
            sCaplinkManager::getInstance()->reqFriendListUpdate(true);
            sCaplinkManager::getInstance()->reqFriendContentUpdate(true);
            sCaplinkManager::getInstance()->reqFriendFreeTagListUpdate(true);
            sCaplinkManager::getInstance()->reqFriendRecvUpdate(true);
            sCaplinkManager::getInstance()->reqFriendInviteEnableUpdate(true);
            setFlowProcess((t0 == 0) ? 3u : 19u);
        } else {
            setFlowProcess((t0 == 0) ? 10u : 20u);
        }
    } else {
        sCaplinkManager::getInstance()->resetFriendList();
        sCaplinkManager::getInstance()->reqFriendListUpdate(true);
        sCaplinkManager::getInstance()->reqFriendContentUpdate(true);
        sCaplinkManager::getInstance()->reqFriendFreeTagListUpdate(true);
        sCaplinkManager::getInstance()->reqFriendRecvUpdate(true);
        sCaplinkManager::getInstance()->reqFriendInviteEnableUpdate(true);
        if (t1 == 44) {
            setFlowProcess((t0 == 0) ? 10u : 20u);
        } else {
            setFlowProcess((t0 == 0) ? 3u : 19u);
        }
    }
}

__attribute__((weak)) void uGUICaplinkFriendList::adjustListCursor() {
    DDON_STUB("uGUICaplinkFriendList::adjustListCursor")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFriendList::clearList() {
    DDON_STUB("uGUICaplinkFriendList::clearList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFriendList::setupList() {
    DDON_STUB("uGUICaplinkFriendList::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFriendList::initFriend() {
    DDON_STUB("uGUICaplinkFriendList::initFriend")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFriendList::setupFriendListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    DDON_STUB("uGUICaplinkFriendList::setupFriendListItem")
    /* stub */
}

void uGUICaplinkFriendList::initFriendSort() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 1;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 147u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 89u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 90u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpGUISystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 91u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t4 = mpGUISystemMsg;
            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 92u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(mSortNo), -1);
            mpGUISystemMsg->setCancelChoicePos(-1, -1);
            sUnit* t5 = sUnit::getInstance();
            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 1;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 147u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 89u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 90u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpGUISystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 91u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t4 = mpGUISystemMsg;
            t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 92u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(mSortNo), -1);
            mpGUISystemMsg->setCancelChoicePos(-1, -1);
            sUnit* t5 = sUnit::getInstance();
            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

void uGUICaplinkFriendList::initFriendSubMenu() {
    sCaplinkManager* t0 = sCaplinkManager::getInstance();
    u32 t1 = t0->getFriendIndex(getUniqueId());
    if (t1 < t0->mFriendNum) {
        if ((&t0->mFriendData[t1]) != nullptr) {
            u8 t2 = t0->mFriendData[t1].mFlag;
            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
            MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 69u);
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 70u);
            MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u);
            MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
            MT_CTSTR t8 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 72u);
            MT_CTSTR t9 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
            createSubMenu();
            addSubMenu(t3, true, 6u);
            addSubMenu(t4, true, 7u);
            addSubMenu(t5, true, 8u);
            addSubMenu(t6, static_cast<bool>(t2 & 1), 9u);
            addSubMenu(t7, true, 10u);
            addSubMenu(t8, true, 11u);
            addSubMenu(t9, true, 12u);
        } else {
            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
            MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 69u);
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 70u);
            MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u);
            MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
            MT_CTSTR t8 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 72u);
            MT_CTSTR t9 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
            createSubMenu();
            addSubMenu(t3, true, 6u);
            addSubMenu(t4, true, 7u);
            addSubMenu(t5, true, 8u);
            addSubMenu(t6, false, 9u);
            addSubMenu(t7, true, 10u);
            addSubMenu(t8, true, 11u);
            addSubMenu(t9, true, 12u);
        }
    } else {
        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
        MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 69u);
        MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 70u);
        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u);
        MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
        MT_CTSTR t8 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 72u);
        MT_CTSTR t9 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
        createSubMenu();
        addSubMenu(t3, true, 6u);
        addSubMenu(t4, true, 7u);
        addSubMenu(t5, true, 8u);
        addSubMenu(t6, false, 9u);
        addSubMenu(t7, true, 10u);
        addSubMenu(t8, true, 11u);
        addSubMenu(t9, true, 12u);
    }
}

__attribute__((weak)) void uGUICaplinkFriendList::initRequest() {
    DDON_STUB("uGUICaplinkFriendList::initRequest")
    /* stub */
}

void uGUICaplinkFriendList::setupRequestListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    const nCaplink::cFriendEntryInfo* pInfo = getRequestListInfo(index);
    if (pInfo != nullptr) {
        setObjectMessageFit(list.mpObjMsgName, pInfo->getNickname(), 81);
        setObjectMessageFit(list.mpObjMsgPass, pInfo->getUniqueId(), 33);
        setObjectMessage(list.mpObjMsgDate, getDateStr(pInfo->getRequestAt()), 0, false);
        list.mProfIcon.request(pInfo->getIcon());
    }
}

void uGUICaplinkFriendList::initRequestSubMenu() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 158u);
    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
    createSubMenu();
    addSubMenu(t0, true, 17u);
    addSubMenu(t1, true, 18u);
    addSubMenu(t2, true, 19u);
    addSubMenu(t3, true, 20u);
}

__attribute__((weak)) void uGUICaplinkFriendList::initReceive() {
    DDON_STUB("uGUICaplinkFriendList::initReceive")
    /* stub */
}

void uGUICaplinkFriendList::setupReceiveListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    const sCaplinkManager::cFriendRecvData* pInfo = getReceiveListInfo(index);
    if (pInfo != nullptr) {
        setObjectMessageFit(list.mpObjMsgName, pInfo->mNickname);
        setObjectMessageFit(list.mpObjMsgPass, pInfo->mUniqueId);
        setObjectMessage(list.mpObjMsgDate, getDateStr(pInfo->mRequestAt), 0, false);
        list.mProfIcon.request(pInfo->mIconIndex);
    }
}

void uGUICaplinkFriendList::initReceiveSubMenu() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 95u);
    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 96u);
    MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 159u);
    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
    createSubMenu();
    addSubMenu(t0, true, 23u);
    addSubMenu(t1, true, 24u);
    addSubMenu(t2, true, 25u);
    addSubMenu(t3, true, 26u);
    addSubMenu(t4, true, 27u);
    addSubMenu(t5, true, 28u);
}

__attribute__((weak)) void uGUICaplinkFriendList::initIgnore() {
    DDON_STUB("uGUICaplinkFriendList::initIgnore")
    /* stub */
}

void uGUICaplinkFriendList::setupIgnoreListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    const nCaplink::cIgnoreUserInfo* pInfo = getIgnoreListInfo(index);
    if (pInfo != nullptr) {
        setObjectMessageFit(list.mpObjMsgName, pInfo->getNickname(), 81);
        setObjectMessageFit(list.mpObjMsgPass, pInfo->getUniqueId(), 33);
        setObjectMessage(list.mpObjMsgDate, getDateStr(pInfo->getIgnoreAt()), 0, false);
        list.mProfIcon.request(pInfo->getIconNormalUrl());
    }
}

void uGUICaplinkFriendList::initIgnoreSubMenu() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 160u);
    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
    createSubMenu();
    addSubMenu(t0, true, 32u);
    addSubMenu(t1, true, 33u);
    addSubMenu(t2, true, 34u);
    addSubMenu(t3, true, 35u);
}

__attribute__((weak)) void uGUICaplinkFriendList::initInvited() {
    DDON_STUB("uGUICaplinkFriendList::initInvited")
    /* stub */
}

void uGUICaplinkFriendList::setupInvitedListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    const nCaplink::cContentInviteUserInfo* pInfo = getInvitedListInfo(index);
    if (pInfo != nullptr) {
        setObjectMessageFit(list.mpObjMsgName, pInfo->getNickname(), 81);
        setObjectMessageFit(list.mpObjMsgPass, pInfo->getUniqueId(), 33);
        const sCaplinkManager::cContentData* pData = sCaplinkManager::getInstance()->getContentData(pInfo->getContentId());
        if (pData != nullptr) {
            setObjectMessageFit(list.mpObjMsgContentName, pData->mContentName);
        }
        setObjectMessage(list.mpObjMsgDate, getDateStr(pInfo->getCreateAt()), 0, false);
        list.mProfIcon.request(pInfo->getIcon());
    }
}

void uGUICaplinkFriendList::initInvitedSubMenu() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 216u);
    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 73u);
    createSubMenu();
    addSubMenu(t0, true, 39u);
    addSubMenu(t1, true, 40u);
    addSubMenu(t2, true, 41u);
    addSubMenu(t3, true, 42u);
}

__attribute__((weak)) void uGUICaplinkFriendList::initInvitedDelete() {
    DDON_STUB("uGUICaplinkFriendList::initInvitedDelete")
    /* stub */
}

void uGUICaplinkFriendList::updateInvitedDelete() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_NOTICE = 4,
        RNO_NOTICE_WAIT = 5,
        RNO_END = 6,
    };
    switch (mRnoSubMenu) {
        case RNO_DIALOG:
            reqMessageDialog(getGMDMsg(181, 0), mMessage.ptr(), getGMDMsg(217, 0), mName.ptr(),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), false);
            mRnoSubMenu = RNO_DIALOG_WAIT;
            break;
        case RNO_DIALOG_WAIT:
            switch (updateMessageDialog()) {
                case 0:
                    mRnoSubMenu = RNO_REQ;
                    break;
                case 1:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_REQ:
            sCaplinkManager::getInstance()->contentInviteRemove(mUniqueId.ptr(), mContentId.ptr());
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mContentInviteRemoveAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(218, 0), mName.ptr(), nullptr);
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

void uGUICaplinkFriendList::initSearch() {
    if (mMode != 0) {
        setFlowProcess(20u);
        cGUIObjMessage* t0 = mMain.mpObjMsgTitle;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 7u), 0u, false);
        cGUIObjMessage* t1 = mMain.mpObjMsgTitleSub;
        setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 26u), 0u, false);
        setMessageHorizontalInterval(static_cast<cGUIObj2D*>(mMain.mpObjMsgTitle), static_cast<cGUIObj2D*>(mMain.mpObjMsgTitleSub), 8.0f, true);
        clearList();
        mMain.mButton[0].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 115u));
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->setCurrentPos(5, false);
        }
        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(5u, true, true);
    } else {
        setFlowProcess(10u);
        clearList();
        mMain.mButton[0].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 115u));
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->setCurrentPos(5, false);
        }
        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(5u, true, true);
    }
}

void uGUICaplinkFriendList::initSearchList() {
    mIndexList.deleteAll(true);
    const nCaplink::UserSearchAns& listener = sCaplinkManager::getInstance()->getUserSearchAns();
    for (u32 i = 0; i < listener.getUserCount(); i++) {
        mIndexList.add(new (16) cIndex(i));
    }
    initPage(8, true);
}

void uGUICaplinkFriendList::initSearchSelect() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 1;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 24u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(-1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 1;
            t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u), -1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 24u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(-1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

void uGUICaplinkFriendList::initSearchInput() {
    // Approximate from the ELF
    if (mpGUITextBox != nullptr) {
        mpGUITextBox->mEndType = 0;
        mpGUITextBox->end();
        mpGUITextBox = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUIDialogTextBox* t0 = new (16u) uGUIDialogTextBox;
        if ((mpGUITextBox = t0) != nullptr) {
            if (mSearchMode != 0) {
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u);
                if (t1 != nullptr) {
                    if (t1 != (&t0->mTitle.mStr[0])) {
                        size_t t2 = strlen(t1);
                        t0->mTitle.mLength = (static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u;
                        if (((static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u) != 0) {
                            memcpy(static_cast<void*>(&t0->mTitle.mStr[0]), static_cast<const void*>(t1), (static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u);
                            t0->mTitle.mStr[(static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u] = 0;
                            mpGUITextBox->mMsgMax = 32;
                            mpGUITextBox->mKIType = 1;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        } else {
                            t0->mTitle.mStr[0] = 0;
                            mpGUITextBox->mMsgMax = 32;
                            mpGUITextBox->mKIType = 1;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        }
                    } else {
                        mpGUITextBox->mMsgMax = 32;
                        mpGUITextBox->mKIType = 1;
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                    }
                } else {
                    t0->mTitle.mStr[0] = 0;
                    t0->mTitle.mLength = 0;
                    mpGUITextBox->mMsgMax = 32;
                    mpGUITextBox->mKIType = 1;
                    sUnit* t5 = sUnit::getInstance();
                    t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                }
            } else {
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 24u);
                if (t3 != nullptr) {
                    if (t3 != (&t0->mTitle.mStr[0])) {
                        size_t t4 = strlen(t3);
                        t0->mTitle.mLength = (static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u;
                        if (((static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u) != 0) {
                            memcpy(static_cast<void*>(&t0->mTitle.mStr[0]), static_cast<const void*>(t3), (static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u);
                            t0->mTitle.mStr[(static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u] = 0;
                            mpGUITextBox->mMsgMax = 10;
                            mpGUITextBox->mKIType = 2;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        } else {
                            t0->mTitle.mStr[0] = 0;
                            mpGUITextBox->mMsgMax = 10;
                            mpGUITextBox->mKIType = 2;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        }
                    } else {
                        mpGUITextBox->mMsgMax = 10;
                        mpGUITextBox->mKIType = 2;
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                    }
                } else {
                    t0->mTitle.mStr[0] = 0;
                    t0->mTitle.mLength = 0;
                    mpGUITextBox->mMsgMax = 10;
                    mpGUITextBox->mKIType = 2;
                    sUnit* t5 = sUnit::getInstance();
                    t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                }
            }
            mpGUITextBox->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    } else {
        mpGUITextBox = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUIDialogTextBox* t0 = new (16u) uGUIDialogTextBox;
        if ((mpGUITextBox = t0) != nullptr) {
            if (mSearchMode != 0) {
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u);
                if (t1 != nullptr) {
                    if (t1 != (&t0->mTitle.mStr[0])) {
                        size_t t2 = strlen(t1);
                        t0->mTitle.mLength = (static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u;
                        if (((static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u) != 0) {
                            memcpy(static_cast<void*>(&t0->mTitle.mStr[0]), static_cast<const void*>(t1), (static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u);
                            t0->mTitle.mStr[(static_cast<int>(t2) <= 127) ? static_cast<unsigned int>(t2) : 127u] = 0;
                            mpGUITextBox->mMsgMax = 32;
                            mpGUITextBox->mKIType = 1;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        } else {
                            t0->mTitle.mStr[0] = 0;
                            mpGUITextBox->mMsgMax = 32;
                            mpGUITextBox->mKIType = 1;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        }
                    } else {
                        mpGUITextBox->mMsgMax = 32;
                        mpGUITextBox->mKIType = 1;
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                    }
                } else {
                    t0->mTitle.mStr[0] = 0;
                    t0->mTitle.mLength = 0;
                    mpGUITextBox->mMsgMax = 32;
                    mpGUITextBox->mKIType = 1;
                    sUnit* t5 = sUnit::getInstance();
                    t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                }
            } else {
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 24u);
                if (t3 != nullptr) {
                    if (t3 != (&t0->mTitle.mStr[0])) {
                        size_t t4 = strlen(t3);
                        t0->mTitle.mLength = (static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u;
                        if (((static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u) != 0) {
                            memcpy(static_cast<void*>(&t0->mTitle.mStr[0]), static_cast<const void*>(t3), (static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u);
                            t0->mTitle.mStr[(static_cast<int>(t4) <= 127) ? static_cast<unsigned int>(t4) : 127u] = 0;
                            mpGUITextBox->mMsgMax = 10;
                            mpGUITextBox->mKIType = 2;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        } else {
                            t0->mTitle.mStr[0] = 0;
                            mpGUITextBox->mMsgMax = 10;
                            mpGUITextBox->mKIType = 2;
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                        }
                    } else {
                        mpGUITextBox->mMsgMax = 10;
                        mpGUITextBox->mKIType = 2;
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                    }
                } else {
                    t0->mTitle.mStr[0] = 0;
                    t0->mTitle.mLength = 0;
                    mpGUITextBox->mMsgMax = 10;
                    mpGUITextBox->mKIType = 2;
                    sUnit* t5 = sUnit::getInstance();
                    t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUITextBox), getUnitGroup());
                }
            }
            mpGUITextBox->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

void uGUICaplinkFriendList::updateSearchInput() {
    // Approximate from the ELF
    if (mpGUITextBox != nullptr) {
        if (mpGUITextBox->mResult == RESULT_EXIT) {
            if (!mpGUITextBox->mIsCancel) {
                MT_CHAR buf[81];
                cGUIUtility::convSJIStoUTF8(mpGUITextBox->mMsg.ptr(), buf, 81u);
                if (sCaplinkManager::getInstance()->isEnableMessage(buf)) {
                    if (mSearchMode != 0) {
                        sCaplinkManager::getInstance()->userSearch(0, buf, 0, 100);
                    } else {
                        sCaplinkManager::getInstance()->userSearch(1, buf, 0, 100);
                    }
                    if (mpGUITextBox != nullptr) {
                        mpGUITextBox->mEndType = 0;
                        mpGUITextBox->end();
                    }
                    mpGUITextBox = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    setFlowId(46u, true);
                } else {
                    sGUI* t0 = sGUI::getInstance();
                    if (mSearchMode != 0) {
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 203u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    } else {
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 202u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    }
                    if (mpGUITextBox != nullptr) {
                        mpGUITextBox->mEndType = 0;
                        mpGUITextBox->end();
                    }
                    mpGUITextBox = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    setFlowId(45u, true);
                }
            } else {
                if (mpGUITextBox != nullptr) {
                    mpGUITextBox->mEndType = 0;
                    mpGUITextBox->end();
                }
                mpGUITextBox = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                setFlowId(43u, true);
            }
        }
    } else {
        setFlowId(43u, true);
    }
}

void uGUICaplinkFriendList::updateSearchWait() {
    switch (sCaplinkManager::getInstance()->getUserSearchAns().getStatus()) {
    case nCaplink::ContextListener::STATUS_FINISH:
        mTempStr.format("%s %s", getGMDMsg(23, 0), getGMDMsg(21, 0));
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(mTempStr.ptr(), 0, nullptr, nullptr, sCaplinkManager::getInstance()->getUserSearchAns().getUserCount(), 0, true);
        setFlowId(FLOW_SEARCH, true);
        break;
    case nCaplink::ContextListener::STATUS_NONE:
    case nCaplink::ContextListener::STATUS_ERROR:
        setFlowId(FLOW_SEARCH, false);
        break;
    }
}

__attribute__((weak)) void uGUICaplinkFriendList::initSearchSubMenu() {
    DDON_STUB("uGUICaplinkFriendList::initSearchSubMenu")
    /* stub */
}

__attribute__((weak)) MT_CTSTR uGUICaplinkFriendList::getUniqueId() {
    DDON_STUB("uGUICaplinkFriendList::getUniqueId")
    return {};
}

__attribute__((weak)) MT_CTSTR uGUICaplinkFriendList::getNickName() {
    DDON_STUB("uGUICaplinkFriendList::getNickName")
    return {};
}

void uGUICaplinkFriendList::initRequestCancel() {
    MT_CTSTR t0 = getUniqueId();
    if (t0 == mUniqueId.ptr()) {
        MT_CTSTR t3 = getNickName();
        if (t3 == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (t3 != nullptr) {
                size_t t4 = strlen(t3);
                if (static_cast<unsigned int>(t4) != 0) {
                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t5);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t4);
                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (t0 == nullptr) {
                mUniqueId.value = nullptr;
                MT_CTSTR t3 = getNickName();
                if (t3 == mName.ptr()) {
                    mRnoSubMenu = 0;
                } else {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (t3 != nullptr) {
                        size_t t4 = strlen(t3);
                        if (static_cast<unsigned int>(t4) != 0) {
                            void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t5);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t4);
                            strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                size_t t1 = strlen(t0);
                if (static_cast<unsigned int>(t1) != 0) {
                    void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t2);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t1);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

void uGUICaplinkFriendList::updateRequestCancel() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_NOTICE = 4,
        RNO_NOTICE_WAIT = 5,
        RNO_END = 6
    };
    switch (mRnoSubMenu) {
        case RNO_DIALOG:
            reqDialog(getGMDMsg(93, 0), mName.ptr(), nullptr, 0);
            mRnoSubMenu = RNO_DIALOG_WAIT;
            break;
        case RNO_DIALOG_WAIT: {
            s32 result = updateDialog();
            if (result == 0) {
                mRnoSubMenu = RNO_REQ;
            } else if (result == 1) {
                mRnoSubMenu = RNO_END;
            }
            break;
        }
        case RNO_REQ:
            sCaplinkManager::getInstance()->friendEntryCancel(mUniqueId.ptr());
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mFriendEntryCancelAns.getStatus()) {
                case 2:
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case 0:
                case 3:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(94, 0), mName.ptr(), nullptr);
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

__attribute__((weak)) void uGUICaplinkFriendList::initReceiveConsent() {
    DDON_STUB("uGUICaplinkFriendList::initReceiveConsent")
    /* stub */
}

void uGUICaplinkFriendList::updateReceiveConsent() {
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
            reqMessageDialog(getGMDMsg(181, 0), mMessage.ptr(), getGMDMsg(182, 0), mName.ptr(),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), false);
            mRnoSubMenu = RNO_DIALOG_WAIT;
            break;
        case RNO_DIALOG_WAIT:
            switch (updateMessageDialog()) {
                case 0:
                    mRnoSubMenu = RNO_REQ;
                    break;
                case 1:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_REQ:
            sCaplinkManager::getInstance()->friendEntryReply(mUniqueId.ptr(), 1);
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mFriendEntryReplyAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    sCaplinkManager::getInstance()->deleteFriendRecvData(mUniqueId.ptr());
                    mRnoSubMenu = RNO_UPDATE_REQ;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_UPDATE_REQ:
            sCaplinkManager::getInstance()->reqFriendListUpdate(true);
            mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
            break;
        case RNO_UPDATE_REQ_WAIT:
            if (sCaplinkManager::getInstance()->isCompleteRequest()) {
                mRnoSubMenu = RNO_NOTICE;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(201, 0), mName.ptr(), nullptr);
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

void uGUICaplinkFriendList::initReceiveDelete() {
    MT_CTSTR t0 = getUniqueId();
    if (t0 == mUniqueId.ptr()) {
        MT_CTSTR t3 = getNickName();
        if (t3 == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (t3 != nullptr) {
                size_t t4 = strlen(t3);
                if (static_cast<unsigned int>(t4) != 0) {
                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t5);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t4);
                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (t0 == nullptr) {
                mUniqueId.value = nullptr;
                MT_CTSTR t3 = getNickName();
                if (t3 == mName.ptr()) {
                    mRnoSubMenu = 0;
                } else {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (t3 != nullptr) {
                        size_t t4 = strlen(t3);
                        if (static_cast<unsigned int>(t4) != 0) {
                            void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t5);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t4);
                            strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                size_t t1 = strlen(t0);
                if (static_cast<unsigned int>(t1) != 0) {
                    void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t2);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t1);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

void uGUICaplinkFriendList::updateReceiveDelete() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_NOTICE = 4,
        RNO_NOTICE_WAIT = 5,
        RNO_END = 6
    };
    switch (mRnoSubMenu) {
        case RNO_DIALOG:
            reqDialog(getGMDMsg(97, 0), mName.ptr(), nullptr, 0);
            mRnoSubMenu = RNO_DIALOG_WAIT;
            break;
        case RNO_DIALOG_WAIT: {
            s32 result = updateDialog();
            if (result == 0) {
                mRnoSubMenu = RNO_REQ;
            } else if (result == 1) {
                mRnoSubMenu = RNO_END;
            }
            break;
        }
        case RNO_REQ:
            sCaplinkManager::getInstance()->friendEntryReply(mUniqueId.ptr(), 2);
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mFriendEntryReplyAns.getStatus()) {
                case 2:
                    sCaplinkManager::getInstance()->deleteFriendRecvData(mUniqueId.ptr());
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case 0:
                case 3:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(98, 0), mName.ptr(), nullptr);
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

void uGUICaplinkFriendList::initReceiveInvisible() {
    MT_CTSTR t0 = getUniqueId();
    if (t0 == mUniqueId.ptr()) {
        MT_CTSTR t3 = getNickName();
        if (t3 == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (t3 != nullptr) {
                size_t t4 = strlen(t3);
                if (static_cast<unsigned int>(t4) != 0) {
                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t5);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t4);
                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (t0 == nullptr) {
                mUniqueId.value = nullptr;
                MT_CTSTR t3 = getNickName();
                if (t3 == mName.ptr()) {
                    mRnoSubMenu = 0;
                } else {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (t3 != nullptr) {
                        size_t t4 = strlen(t3);
                        if (static_cast<unsigned int>(t4) != 0) {
                            void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t5);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t4);
                            strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                size_t t1 = strlen(t0);
                if (static_cast<unsigned int>(t1) != 0) {
                    void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t2);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t1);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

void uGUICaplinkFriendList::updateReceiveInvisible() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_NOTICE = 4,
        RNO_NOTICE_WAIT = 5,
        RNO_END = 6,
    };
    switch (mRnoSubMenu) {
        case RNO_DIALOG:
            reqDialog(getGMDMsg(99, 0), mName.ptr(), nullptr, 0);
            mRnoSubMenu = RNO_DIALOG_WAIT;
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
            sCaplinkManager::getInstance()->friendEntryReply(mUniqueId.ptr(), 3);
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mFriendEntryReplyAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    sCaplinkManager::getInstance()->deleteFriendRecvData(mUniqueId.ptr());
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(100, 0), mName.ptr(), nullptr);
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

void uGUICaplinkFriendList::initIgnoreCancel() {
    MT_CTSTR t0 = getUniqueId();
    if (t0 == mUniqueId.ptr()) {
        MT_CTSTR t3 = getNickName();
        if (t3 == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (t3 != nullptr) {
                size_t t4 = strlen(t3);
                if (static_cast<unsigned int>(t4) != 0) {
                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t5);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t4);
                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (t0 == nullptr) {
                mUniqueId.value = nullptr;
                MT_CTSTR t3 = getNickName();
                if (t3 == mName.ptr()) {
                    mRnoSubMenu = 0;
                } else {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (t3 != nullptr) {
                        size_t t4 = strlen(t3);
                        if (static_cast<unsigned int>(t4) != 0) {
                            void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t5);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t4);
                            strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                size_t t1 = strlen(t0);
                if (static_cast<unsigned int>(t1) != 0) {
                    void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t2);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t1);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (t0 != nullptr) {
                    size_t t1 = strlen(t0);
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc((t1 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t2);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), t0);
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        MT_CTSTR t3 = getNickName();
                        if (t3 == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (t3 != nullptr) {
                                size_t t4 = strlen(t3);
                                if (static_cast<unsigned int>(t4) != 0) {
                                    void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t5);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t4);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    MT_CTSTR t3 = getNickName();
                    if (t3 != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (t3 != nullptr) {
                            size_t t4 = strlen(t3);
                            if (static_cast<unsigned int>(t4) != 0) {
                                void* t5 = (MtString::mpAllocator)->memAlloc((t4 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t5);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t4);
                                strcpy(reinterpret_cast<char*>(mName.value->str), t3);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

void uGUICaplinkFriendList::updateIgnoreCancel() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE = 4,
        RNO_UPDATE_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
        case RNO_DIALOG:
            reqDialog(getGMDMsg(101, 0), mName.ptr(), nullptr, 0);
            mRnoSubMenu = RNO_DIALOG_WAIT;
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
            sCaplinkManager::getInstance()->userIgnoreRemove(mUniqueId.ptr());
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->mUserIgnoreRemoveAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    mRnoSubMenu = RNO_UPDATE;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_UPDATE:
            sCaplinkManager::getInstance()->reqFriendRecvUpdate(true);
            mRnoSubMenu = RNO_UPDATE_WAIT;
            break;
        case RNO_UPDATE_WAIT:
            if (sCaplinkManager::getInstance()->isCompleteRequest()) {
                mRnoSubMenu = RNO_NOTICE;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(102, 0), mName.ptr(), nullptr);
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

void uGUICaplinkFriendList::returnFlow() {
    setTopFlow(false);
}

void uGUICaplinkFriendList::returnEnd() {
    setFlowId(53u, true);
}

__attribute__((weak)) void uGUICaplinkFriendList::eventDecide() {
    DDON_STUB("uGUICaplinkFriendList::eventDecide")
    /* stub */
}

void uGUICaplinkFriendList::eventAdjustPage() {
    if (mpPageCtrl != nullptr) {
        mMain.mPage.mNum = mpPageCtrl->getCurrentPos();
    } else {
        mMain.mPage.mNum = 0;
    }
    mMain.mPage.changeString();
    if (static_cast<int>(mFlowId) <= 13) {
        if (mFlowId == 2) {
            setupList();
            adjustListCursor();
        }
    } else {
        if (static_cast<int>(mFlowId) <= 20) {
            if (mFlowId == 14) {
                setFlowId(15u, true);
            }
        } else {
            if (static_cast<int>(mFlowId) <= 28) {
                if (mFlowId == 21) {
                    setupList();
                    adjustListCursor();
                }
            } else {
                if (mFlowId != 29) {
                    if (mFlowId == 36) {
                        setFlowId(37u, true);
                    } else {
                        if (mFlowId == 43) {
                            setupList();
                            adjustListCursor();
                        }
                    }
                } else {
                    setFlowId(30u, true);
                }
            }
        }
    }
}

void uGUICaplinkFriendList::eventAdjustTab() {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(0, false);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setCurrentPos(0, false);
    }
    mButtonNum = 0;
    mIsSelectButton = false;
    if (mpTabCtrl != nullptr) {
        switch (mpTabCtrl->mCurrentPos) {
            case 0:
            {
                setFlowId(2u, true);
                break;
            }
            case 1:
            {
                setFlowId(14u, true);
                break;
            }
            case 2:
            {
                setFlowId(21u, true);
                break;
            }
            case 3:
            {
                setFlowId(29u, true);
                break;
            }
            case 4:
            {
                setFlowId(36u, true);
                break;
            }
            case 5:
            {
                setFlowId(43u, true);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        setFlowId(2u, true);
    }
}

__attribute__((weak)) u32 uGUICaplinkFriendList::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICaplinkFriendList::evCtrlDecide")
    return {};
}

u32 uGUICaplinkFriendList::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkFriendList::evCtrlClose(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkFriendList::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkFriendList::evCtrlAdjustPage(cControl::Message* msg) {
    setInputEvent(69u);
    return 1;
}

u32 uGUICaplinkFriendList::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUICaplinkFriendList::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender != mpListCtrl) {
                if (msg->pSender != mpButtonCtrl) {
                    return 0;
                }
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(mpListCtrl->getItemNum() - 1, false);
                }
            }
            adjustListCursor();
            return evCtrlDecide(msg);
        }
    }
    return 0;
}

inline uGUICaplinkFriendList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFriendList::MyDTI uGUICaplinkFriendList::DTI("uGUICaplinkFriendList", &::uGUICaplinkMenuBase::DTI, 6832ul, 0u, 0u);

MtObject* uGUICaplinkFriendList::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFriendList;
}

uGUICaplinkFriendList::stMain::stMain() : mpInstNullPointer(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgName(nullptr), mpObjMsgPass(nullptr), mpObjMsgStatus(nullptr), mpObjMsgDate(nullptr), mpObjMsgContent(nullptr), mpObjMsgNotice(nullptr), mpObjMsgNum(nullptr), mpObjMsgSort(nullptr) {
}

const MtDTI& uGUICaplinkFriendList::cIndex::getDTI() const {
    return uGUICaplinkFriendList::cIndex::DTI;
}

inline uGUICaplinkFriendList::cIndex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFriendList::cIndex::MyDTI uGUICaplinkFriendList::cIndex::DTI("uGUICaplinkFriendList::cIndex", &::cUIObject::DTI, 64ul, 0u, 0u);

MtObject* uGUICaplinkFriendList::cIndex::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFriendList::cIndex(0);
}

template MtTypedArray<uGUICaplinkFriendList::cIndex>::~MtTypedArray();

