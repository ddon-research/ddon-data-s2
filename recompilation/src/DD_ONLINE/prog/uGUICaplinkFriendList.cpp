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

inline uGUICaplinkFriendList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFriendList::MyDTI uGUICaplinkFriendList::DTI("uGUICaplinkFriendList", &::uGUICaplinkMenuBase::DTI, 6832ul, 0u, 0u);

inline uGUICaplinkFriendList::cIndex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFriendList::cIndex::MyDTI uGUICaplinkFriendList::cIndex::DTI("uGUICaplinkFriendList::cIndex", &::cUIObject::DTI, 64ul, 0u, 0u);

MtObject* uGUICaplinkFriendList::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFriendList;
}

void* uGUICaplinkFriendList::operator new(size_t sz, u32 align) {
    return uGUICaplinkFriendList::getAllocator()->memAlloc(sz, align, uGUICaplinkFriendList::DTI.getID());
}

MtObject* uGUICaplinkFriendList::cIndex::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFriendList::cIndex(0);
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

void uGUICaplinkFriendList::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    
    mVar.mParam_cr_txt_x = getVariableInitParamS32FromId(7);
    mVar.mParam_cr_txt_y = getVariableInitParamS32FromId(8);
    mVar.mParam_txt00_y = getVariableInitParamS32FromId(12);
    mVar.mParam_txt00_x = getVariableInitParamS32FromId(13);
    
    cGUIInstance* pInst = getInstance(0x6, false);
    applyCast<cGUIObjMessage*>(mMain.mpObjMsgTitle, getObjectFromId(pInst, 0x9));
    applyCast<cGUIObjMessage*>(mMain.mpObjMsgTitleSub, getObjectFromId(pInst, 0xa));
    applyCast<cGUIObjMessage*>(mMain.mpObjMsgNotice, getObjectFromId(0x127, 0x2));
    
    pInst = getInstance(0x160, false);
    applyCast<cGUIObjMessage*>(mMain.mpObjMsgSort, getObjectFromId(pInst, 0x3));
    applyCast<cGUIObjMessage*>(mMain.mpObjMsgNum, getObjectFromId(pInst, 0x2));
    
    const u32 obj_id[] = { 0xb, 0xc, 0xd, 0xe, 0x13 };
    const u32 title_num = 5;
    cGUIObjMessage** obj_ptr[title_num] = {
        &mMain.mpObjMsgName,
        &mMain.mpObjMsgPass,
        &mMain.mpObjMsgStatus,
        &mMain.mpObjMsgDate,
        &mMain.mpObjMsgContent,
    };
    pInst = getInstance(0xc9, false);
    for (u32 i = 0; i < title_num; i++) {
        cGUIObjChildAnimationRoot* pObjAnimRoot = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(pInst, obj_id[i]));
        if (pObjAnimRoot != nullptr) {
            applyCast<cGUIObjMessage*>(*obj_ptr[i], pObjAnimRoot->getChildAnimationObjectFromId(3));
        }
    }
    
    setObjectMessage(mMain.mpObjMsgName, getGMDMsg(0x40, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgPass, getGMDMsg(0x3f, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgStatus, getGMDMsg(0x44, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgContent, getGMDMsg(0xd5, 0), 0, false);
    
    const MtFloat2 size(static_cast<f32>(mVar.mParam_cr_txt_x), static_cast<f32>(mVar.mParam_cr_txt_y));
    mMain.mCursor.setup(this, getInstance(0xe2, false), size, size.y);
    mMain.mCursor.setVisible(false);
    mMain.mCursor.setIsPosPointerReqAuto(false);
    
    const f32 width = getTabWidth(0x2, 0x3);
    mMain.mTab.setup(this, getInstance(0xdd, false), TAB_NUM, width, uGUIBase::cReferenceUITab::ALIGN_CENTER);
    mMain.mTab.setTabMessage(TAB_FRIEND, getGMDMsg(0x1, 0));
    mMain.mTab.setTabMessage(TAB_REQUEST, getGMDMsg(0x41, 0));
    mMain.mTab.setTabMessage(TAB_RECEIVE, getGMDMsg(0x42, 0));
    mMain.mTab.setTabMessage(TAB_IGNORE, getGMDMsg(0x43, 0));
    mMain.mTab.setTabMessage(TAB_INVITED, getGMDMsg(0xd7, 0));
    mMain.mTab.setTabMessage(TAB_SEARCH, getGMDMsg(0x1a, 0));
    
    mMain.mPage.setup(this, getInstance(0x163, false), 0, 1, 0);
    mMain.mPage.addMouseWheelTouchListInstScissorMask(0x16f);
    mMain.mGuide.setup(this, getInstance(0xe0, false), 0.0f);
    mMain.mClose.setup(this, getInstance(0xdf, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUICaplinkFriendList::evCtrlClose));
    mMain.mButton[BUTTON_LEFT].setup(this, getInstance(0x15f, false), "", -1.0f);
    mMain.mButton[BUTTON_RIGHT].setup(this, getInstance(0x16e, false), "", -1.0f);
    
    for (u32 i = 0; i < stMain::list_num; i++) {
        stListItem& list = mMain.mList[i];
        if (i == 0) {
            applyCast<cGUIInstNull*>(list.mpInstNull, getInstance(0xd5, false));
            applyCast<cGUIInstNull*>(list.mpInstNullPointer, getInstance(0x16c, false));
            applyCast<cGUIInstAnimation*>(list.mpInstAnim, getInstance(0xb, false));
            applyCast<cGUIInstAnimation*>(list.mpInstAnimNew, getInstance(0x167, false));
            list.mCheckBox.setup(this, static_cast<cGUIInstAnimation*>(getInstance(0x166, false)));
            list.mFriendIcon.setup(this, getInstance(0x164, false));
        } else {
            stListItem& origin = mMain.mList[0];
            applyCast<cGUIInstNull*>(list.mpInstNull, ManageDuplicateAuto(origin.mpInstNull));
            if (list.mpInstNull != nullptr) {
                setInstanceExecuteTree(list.mpInstNull, true);
                const f32 pos = cGUIUtility::getPosY(origin.mpInstNull) + static_cast<f32>(mVar.mParam_cr_txt_y * i);
                cGUIUtility::setPosY(list.mpInstNull, pos);
                applyCast<cGUIInstNull*>(list.mpInstNullPointer, list.mpInstNull->getDuplicateInstanceFromId(0x16c));
                applyCast<cGUIInstAnimation*>(list.mpInstAnim, list.mpInstNull->getDuplicateInstanceFromId(0xb));
                applyCast<cGUIInstAnimation*>(list.mpInstAnimNew, list.mpInstNull->getDuplicateInstanceFromId(0x167));
                list.mCheckBox.setup(this, static_cast<cGUIInstAnimation*>(list.mpInstNull->getDuplicateInstanceFromId(0x166)));
                list.mFriendIcon.setup(this, list.mpInstNull->getDuplicateInstanceFromId(0x164));
            }
        }
        applyCast<cGUIObjMessage*>(list.mpObjMsgName, getObjectFromId(list.mpInstAnim, 0x2));
        applyCast<cGUIObjMessage*>(list.mpObjMsgPass, getObjectFromId(list.mpInstAnim, 0x1a));
        applyCast<cGUIObjMessage*>(list.mpObjMsgContentName, getObjectFromId(list.mpInstAnim, 0x2e));
        applyCast<cGUIObjMessage*>(list.mpObjMsgDate, getObjectFromId(list.mpInstAnim, 0x28));
        applyCast<cGUIObjPolygon*>(list.mpObjPolyMouseCollision, getObjectFromId(list.mpInstAnim, 0x29));
        cGUIUtility::setAnalyzeTag(list.mpObjMsgName, false);
        list.mProfIcon.setup(getObjectFromId(list.mpInstAnim, 0x3));
        list.mProfIcon.setVisible(false);
        cGUIUtility::setVisible(list.mpInstNull, false);
        cGUIUtility::setVisible(list.mpInstAnimNew, false);
        list.mCheckBox.setVisible(false);
        list.mFriendIcon.setVisible(false);
    }
    
    mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpDecideCtrl->setFocus(false);
        mpDecideCtrl->setUsePresetSE(true);
    }
    mpCancelCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCancelCtrl->setFocus(false);
        mpCancelCtrl->setUsePresetSE(true);
    }
    mpListCtrl = createControl<uGUIBase::cVerticalList>(1, nullptr, 1);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
        mpListCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
        mpListCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpListCtrl->setTrgLoop(true);
        mpListCtrl->setFocus(false);
        mpListCtrl->setUsePresetSE(true);
    }
    mpButtonCtrl = createControl<uGUIBase::cHorizontalList>(BUTTON_NUM, nullptr, 1);
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustCursor, nGUIExt::TRG_LEFT, nullptr);
        mpButtonCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustCursor, nGUIExt::TRG_RIGHT, nullptr);
        mpButtonCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpButtonCtrl->setTrgLoop(true);
        mpButtonCtrl->setFocus(false);
        mpButtonCtrl->setUsePresetSE(true);
    }
    mpPageCtrl = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustPage, nGUIExt::TRG_LEFT, nullptr);
        mpPageCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustPage, nGUIExt::TRG_RIGHT, nullptr);
        mpPageCtrl->setTrgLoop(true);
        mpPageCtrl->setFocus(false);
        mpPageCtrl->setUsePresetSE(true);
        mMain.mPage.setOwnerCtrl(mpPageCtrl);
    }
    if (mMode == MODE_NORMAL) {
        mpTabCtrl = createControl<uGUIBase::cHorizontalList>(TAB_NUM, nullptr, TAB_NUM);
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustTab, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
            mpTabCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustTab, nGUIExt::TRG_LB, nullptr);
            mpTabCtrl->setMessageEvent(&uGUICaplinkFriendList::evCtrlAdjustTab, nGUIExt::TRG_RB, nullptr);
            mpTabCtrl->setTabType(true);
            mpTabCtrl->setTrgLoop(true);
            mpTabCtrl->setFocus(false);
            mpTabCtrl->setUsePresetSE(true);
            mMain.mTab.setupMouseTouchList(mpTabCtrl, -1);
        }
    }
    
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setFocus(true);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(true);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setFocus(true);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setFocus(true);
    }
    
    sCaplinkManager::getInstance()->clearChatMember();
    
    setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(0x7, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgTitleSub, getGMDMsg(0x1, 0), 0, false);
    setMessageHorizontalInterval(mMain.mpObjMsgTitle, mMain.mpObjMsgTitleSub, 8.0f, true);
    
    setFlowId(FLOW_INIT, true);
    setNextFunc(&uGUICaplinkFriendList::updateMove);
}

u32 uGUICaplinkFriendList::evCtrlClose(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

__attribute__((weak)) u32 uGUICaplinkFriendList::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICaplinkFriendList::evCtrlDecide")
    return {};
}

u32 uGUICaplinkFriendList::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkFriendList::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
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

u32 uGUICaplinkFriendList::evCtrlAdjustPage(cControl::Message* msg) {
    setInputEvent(69u);
    return 1;
}

u32 uGUICaplinkFriendList::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

__attribute__((weak)) void uGUICaplinkFriendList::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkFriendList::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFriendList::updateMove() {
    DDON_STUB("uGUICaplinkFriendList::updateMove")
    /* stub */
}

void uGUICaplinkFriendList::updateExit() {
    end();
}

void uGUICaplinkFriendList::updateSearchInput() {
    u32 next_flow = 43;
    if (mpGUITextBox != nullptr) {
        if (mpGUITextBox->mResult != RESULT_EXIT) {
            return;
        }
        if (!mpGUITextBox->mIsCancel) {
            MT_CHAR buf[81];
            cGUIUtility::convSJIStoUTF8(mpGUITextBox->getMsg(), buf, 81);
            if (sCaplinkManager::getInstance()->isEnableMessage(buf)) {
                if (mSearchMode != 0) {
                    sCaplinkManager::getInstance()->userSearch(0, buf, 0, 100);
                } else {
                    sCaplinkManager::getInstance()->userSearch(1, buf, 0, 100);
                }
                next_flow = 46;
            } else {
                if (mSearchMode != 0) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(203, 0), 1, nullptr, nullptr, 0, 0, true);
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(202, 0), 1, nullptr, nullptr, 0, 0, true);
                }
                next_flow = 45;
            }
        }
        if (mpGUITextBox != nullptr) {
            mpGUITextBox->exitGUI();
        }
        mpGUITextBox = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    }
    setFlowId(next_flow, true);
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

void uGUICaplinkFriendList::initFriend() {
    if (mMode != MODE_NORMAL) {
        setFlowProcess(19);
    } else {
        setFlowProcess(3);
    }
    mIndexList.deleteAll(true);
    MtTypedArray<cIndex> list;
    list.setAutoDelete(false);
    const u32 tag_bit = sCaplinkManager::getInstance()->getFreeTagDisp();
    for (u32 i = 0; i < sCaplinkManager::getInstance()->getFriendNum(); i++) {
        const sCaplinkManager::cFriendData* pData = sCaplinkManager::getInstance()->getFriendData(i);
        if (pData == nullptr) {
            continue;
        }
        if (mMode == MODE_NORMAL) {
            if (!sCaplinkManager::getInstance()->isFriendAttrDisp(pData->mAttribute)) {
                continue;
            }
            if (!(pData->mFreeTag == 0 && sCaplinkManager::getInstance()->mIsDispNoneTag) && (tag_bit & pData->mFreeTag) == 0) {
                continue;
            }
            if (!(pData->mContent.checkNone() && sCaplinkManager::getInstance()->mIsDispNoneContent) && !sCaplinkManager::getInstance()->isContentDisp(pData->mContent)) {
                continue;
            }
        }
        cIndex* pIndex = new (16u) cIndex(i);
        pIndex->mSortDate = pData->mAccordAt.getSortVal();
        cGUIUtility::convUTF8toSJIS(pData->mName, pIndex->mName, sizeof(pIndex->mName));
        switch (pData->mAttribute) {
        case 0:
            pIndex->mSortAttr = 3;
            break;
        case 1:
            pIndex->mSortAttr = 1;
            break;
        case 2:
            pIndex->mSortAttr = 0;
            break;
        case 3:
            pIndex->mSortAttr = 2;
            break;
        }
        for (u32 j = 0; j < 10; j++) {
            if (pData->mFreeTag & (1 << j)) {
                pIndex->mSortTag++;
            }
        }
        list.add(pIndex);
    }
    sortFriendList(list);
    for (u32 i = 0; i < list.length(); i++) {
        mIndexList.add(list[i]);
    }
    initPage(8, true);
    setObjectMessage(mMain.mpObjMsgDate, getGMDMsg(142, 0), 0, false);
    if (mMode == MODE_NORMAL) {
        mMain.mButton[BUTTON_LEFT].setMessage(getGMDMsg(75, 0));
        mMain.mButton[BUTTON_RIGHT].setMessage(getGMDMsg(74, 0));
    } else {
        mMain.mButton[BUTTON_LEFT].setMessage(getGMDMsg(114, 0));
    }
    setTab(uGUICaplinkFriendList::TAB_FRIEND);
}

void uGUICaplinkFriendList::setupList() {
    const u32 page = mMain.mPage.getNum();
    const u32 disp_num = cGUIUtility::CalcDispNum(mIndexList.length(), stMain::list_num, page);
    const u32 offset = page * stMain::list_num;
    clearList();
    for (u32 i = 0; i < stMain::list_num; i++) {
        stListItem& list = mMain.mList[i];
        const bool isDisp = i < disp_num && offset + i < mIndexList.length();
        cGUIUtility::setVisible(list.mpInstNull, isDisp);
        cGUIUtility::setSequenceId(list.mpInstAnim, cGUIUtility::getSequenceId(mMain.mList[0].mpInstAnim), false);
        if (isDisp) {
            const u32 index = mIndexList[offset + i]->mIndex;
            switch (mFlowId) {
            case FLOW_FRIEND:
                setupFriendListItem(list, index);
                break;
            case FLOW_REQUEST:
                setupRequestListItem(list, index);
                break;
            case FLOW_RECEIVE:
                setupReceiveListItem(list, index);
                break;
            case FLOW_IGNORE:
                setupIgnoreListItem(list, index);
                break;
            case FLOW_INVITED:
                setupInvitedListItem(list, index);
                break;
            case FLOW_SEARCH:
                setupSearchListItem(list, index);
                break;
            default:
                break;
            }
        }
    }
    const bool isButtonLeft = cGUIUtility::isExecute(mMain.mButton[BUTTON_LEFT].getInstance());
    const bool isButtonRight = cGUIUtility::isExecute(mMain.mButton[BUTTON_RIGHT].getInstance());
    mButtonNum = 0;
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->clearMouseTouchList();
    }
    if (isButtonLeft) {
        mButtonNum++;
    }
    if (isButtonRight) {
        mButtonNum++;
    }
    if (mpListCtrl != nullptr) {
        const bool isButton = mButtonNum != 0;
        const bool isMoveList = disp_num != 0 || isButton;
        mpListCtrl->setFocus(isMoveList);
        if (mpListCtrl != nullptr) {
            if (isMoveList) {
                mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            } else {
                mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
        mpListCtrl->clearMouseTouchList();
        if (isMoveList) {
            const u32 old_pos = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
            const u32 list_num = disp_num + (isButton ? 1 : 0);
            const u32 new_pos = old_pos < list_num - 1 ? old_pos : list_num - 1;
            mpListCtrl->resetItemNum(list_num, nullptr, new_pos);
            if (isButton && mIsSelectButton) {
                mpListCtrl->setCurrentPos(disp_num, false);
            }
            for (u32 i = 0; i < disp_num && i < stMain::list_num; i++) {
                stListItem& list = mMain.mList[i];
                mpListCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjPolyMouseCollision, i, 0);
                if (mMode != MODE_NORMAL) {
                    list.mCheckBox.addMouseTouchListDefault(mpListCtrl, i, 1);
                }
            }
            if (isButton) {
                if (mpButtonCtrl != nullptr) {
                    mpButtonCtrl->resetItemNum(mButtonNum, nullptr, mpButtonCtrl->getCurrentPos());
                }
                if (isButtonLeft) {
                    mMain.mButton[BUTTON_LEFT].addMouseTouchList(mpButtonCtrl, 0, -1, true);
                }
                if (isButtonRight) {
                    mMain.mButton[BUTTON_RIGHT].addMouseTouchList(mpButtonCtrl, 1, -1, true);
                }
            }
        }
    }
    if (disp_num == 0) {
        setObjectMessage(mMain.mpObjMsgNotice, getGMDMsg(145, 0), 0, false);
    } else {
        setObjectMessage(mMain.mpObjMsgNotice, "", 0, false);
    }
}

void uGUICaplinkFriendList::adjustListCursor() {
    const bool isSelectButtonOld = mButtonNum != 0 && mIsSelectButton;
    mMain.mpInstNullPointer = nullptr;
    mMain.mCursor.setVisible(false);
    mMain.mButton[0].setFocus(false);
    mMain.mButton[1].setFocus(false);
    mIsSelectButton = false;
    for (u32 i = 0; i < 8; ++i) {
        mMain.mList[i].mCheckBox.setFocus(false);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(8);
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->orCtrlF(8);
    }
    if (isSelectButton()) {
        if (mButtonNum <= 1) {
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->clrCtrlF(8);
            }
        } else {
            if (mpButtonCtrl != nullptr) {
                mpButtonCtrl->clrCtrlF(8);
            }
        }
        const u32 pos = mpButtonCtrl != nullptr ? mpButtonCtrl->getCurrentPos() : 0;
        if (pos < 2) {
            mMain.mButton[pos].setFocus(true);
        }
        mIsSelectButton = true;
    } else if (mIndexList.length() != 0) {
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->clrCtrlF(8);
        }
        const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
        if (select < 8) {
            mMain.mCursor.setCtrlPos(select, isSelectButtonOld);
            mMain.mCursor.setVisible(true);
            stListItem& list = mMain.mList[select];
            if (list.mCheckBox.isVisible()) {
                list.mCheckBox.setFocus(true);
            } else {
                mMain.mpInstNullPointer = list.mpInstNullPointer;
            }
        }
    }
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

void uGUICaplinkFriendList::clearList() {
    for (u32 i = 0; i < stMain::list_num; i++) {
        stListItem& list = mMain.mList[i];
        cGUIUtility::setVisible(list.mpInstNull, false);
        cGUIUtility::setVisible(list.mpInstAnimNew, false);
        setObjectMessage(list.mpObjMsgName, "", 0, false);
        setObjectMessage(list.mpObjMsgPass, "", 0, false);
        setObjectMessage(list.mpObjMsgContentName, "", 0, false);
        setObjectMessage(list.mpObjMsgDate, "", 0, false);
        list.mProfIcon.clear();
        list.mFriendIcon.setVisible(false);
        list.mCheckBox.setVisible(false);
        list.mCheckBox.setCheck(false);
        list.mCheckBox.setForbid(false, false);
    }
}

void uGUICaplinkFriendList::initRequest() {
    setFlowProcess(9);
    mIndexList.deleteAll(true);
    const nCaplink::FriendEntrySendListGetAns& listener = sCaplinkManager::getInstance()->mFriendEntrySendListGetAns;
    for (s32 i = 0; i < listener.mTotal; i++) {
        mIndexList.add(new (16u) cIndex(i));
    }
    initPage(8, false);
    setObjectMessage(mMain.mpObjMsgDate, getGMDMsg(141, 0), 0, false);
    setTab(TAB_REQUEST);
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

void uGUICaplinkFriendList::initReceive() {
    setFlowProcess(21);
    mIndexList.deleteAll(true);
    for (u32 i = 0; i < sCaplinkManager::getInstance()->getFriendRecvNum(); i++) {
        mIndexList.add(new (16u) cIndex(i));
    }
    initPage(8, true);
    setObjectMessage(mMain.mpObjMsgDate, getGMDMsg(141, 0), 0, false);
    setTab(TAB_RECEIVE);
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

void uGUICaplinkFriendList::initIgnore() {
    setFlowProcess(FLOW_RECEIVE);
    mIndexList.deleteAll(true);
    const nCaplink::UserIgnoreListGetAns& listener = sCaplinkManager::getInstance()->mUserIgnoreListGetAns;
    for (s32 i = 0; i < listener.mTotal; i++) {
        mIndexList.add(new (16u) cIndex(i));
    }
    initPage(8, false);
    setObjectMessage(mMain.mpObjMsgDate, getGMDMsg(212, 0), 0, false);
    setTab(3);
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

void uGUICaplinkFriendList::initInvited() {
    setFlowProcess(25);
    setInstanceExecute(mMain.mButton[BUTTON_LEFT].getInstance(), false);
    setInstanceExecute(mMain.mButton[BUTTON_RIGHT].getInstance(), false);
    mIndexList.deleteAll(true);
    const nCaplink::ContentInviteListGetAns& listener = sCaplinkManager::getInstance()->mContentInviteListGetAns;
    for (u32 i = 0; i < listener.mTotal; i++) {
        mIndexList.add(new (16u) cIndex(i));
    }
    initPage(8, false);
    setObjectMessage(mMain.mpObjMsgDate, getGMDMsg(214, 0), 0, false);
    setTab(TAB_INVITED);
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
    if (mpGUITextBox != nullptr) {
        mpGUITextBox->exitGUI();
    }
    mpGUITextBox = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpGUITextBox = new (16u) uGUIDialogTextBox;
    if (mpGUITextBox != nullptr) {
        if (mSearchMode == 0) {
            mpGUITextBox->setTitle(getGMDMsg(24, 0));
            mpGUITextBox->setMsgMax(10);
            mpGUITextBox->setKIType(2);
        } else {
            mpGUITextBox->setTitle(getGMDMsg(22, 0));
            mpGUITextBox->setMsgMax(32);
            mpGUITextBox->setKIType(1);
        }
        sUnit* unit = sUnit::getInstance();
        unit->addBottom(static_cast<MOVE_LINE>(unit->getNextMoveLineId(getMoveLine())), mpGUITextBox, getUnitGroup());
        mpGUITextBox->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
}

__attribute__((weak)) void uGUICaplinkFriendList::initSearchSubMenu() {
    DDON_STUB("uGUICaplinkFriendList::initSearchSubMenu")
    /* stub */
}

MT_CTSTR uGUICaplinkFriendList::getUniqueId() {
    switch (getTopFlow()) {
    case FLOW_FRIEND: {
        const sCaplinkManager::cFriendData* pInfo = getFriendListInfo();
        if (pInfo) { return pInfo->mUniqueId; }
        break;
    }
    case FLOW_REQUEST: {
        const nCaplink::cFriendEntryInfo* pInfo = getRequestListInfo();
        if (pInfo) { return pInfo->getUniqueId(); }
        break;
    }
    case FLOW_RECEIVE: {
        const sCaplinkManager::cFriendRecvData* pInfo = getReceiveListInfo();
        if (pInfo) { return pInfo->mUniqueId; }
        break;
    }
    case FLOW_IGNORE: {
        const nCaplink::cIgnoreUserInfo* pInfo = getIgnoreListInfo();
        if (pInfo) { return pInfo->getUniqueId(); }
        break;
    }
    case FLOW_INVITED: {
        const nCaplink::cContentInviteUserInfo* pInfo = getInvitedListInfo();
        if (pInfo) { return pInfo->getUniqueId(); }
        break;
    }
    case FLOW_SEARCH: {
        const nCaplink::cUserBaseInfo* pInfo = getSearchListInfo();
        if (pInfo) { return pInfo->getUniqueId(); }
        break;
    }
    }
    return nullptr;
}

MT_CTSTR uGUICaplinkFriendList::getNickName() {
    switch (getTopFlow()) {
    case FLOW_FRIEND: {
        const sCaplinkManager::cFriendData* pInfo = getFriendListInfo();
        if (pInfo) { return pInfo->mName; }
        break;
    }
    case FLOW_REQUEST: {
        const nCaplink::cFriendEntryInfo* pInfo = getRequestListInfo();
        if (pInfo) { return pInfo->getNickname(); }
        break;
    }
    case FLOW_RECEIVE: {
        const sCaplinkManager::cFriendRecvData* pInfo = getReceiveListInfo();
        if (pInfo) { return pInfo->mNickname; }
        break;
    }
    case FLOW_IGNORE: {
        const nCaplink::cIgnoreUserInfo* pInfo = getIgnoreListInfo();
        if (pInfo) { return pInfo->getNickname(); }
        break;
    }
    case FLOW_INVITED: {
        const nCaplink::cContentInviteUserInfo* pInfo = getInvitedListInfo();
        if (pInfo) { return pInfo->getNickname(); }
        break;
    }
    case FLOW_SEARCH: {
        const nCaplink::cUserBaseInfo* pInfo = getSearchListInfo();
        if (pInfo) { return pInfo->getNickname(); }
        break;
    }
    }
    return nullptr;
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

void uGUICaplinkFriendList::initReceiveConsent() {
    const sCaplinkManager::cFriendRecvData* pInfo = getReceiveListInfo();
    if (pInfo != nullptr) {
        mUniqueId = pInfo->mUniqueId;
        mName = pInfo->mNickname;
        mMessage = pInfo->mMessage;
    }
    mRnoSubMenu = 0;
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

void uGUICaplinkFriendList::initInvitedDelete() {
    const nCaplink::cContentInviteUserInfo* pInfo = getInvitedListInfo();
    if (pInfo != nullptr) {
        mUniqueId = pInfo->getUniqueId();
        mName = pInfo->getNickname();
        mMessage = pInfo->getMessage();
        mContentId = pInfo->getContentId();
        const sCaplinkManager::cContentData* pData = sCaplinkManager::getInstance()->getContentData(mContentId);
        if (pData != nullptr) {
            mContentName = pData->mContentName;
        }
    }
    mRnoSubMenu = 0;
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
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        eventDecide();
        break;
    case INPUTEVENT_CANCEL:
        eventCancel();
        break;
    case INPUTEVENT_ADJUST_CURSOR:
        adjustListCursor();
        break;
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
    case INPUTEVENT_ADJUST_PAGE:
        eventAdjustPage();
        break;
    case INPUTEVENT_ADJUST_TAB:
        eventAdjustTab();
        break;
    default:
        break;
    }
}

void uGUICaplinkFriendList::eventDecide() {
    switch (mFlowId) {
    case FLOW_FRIEND:
        if (isSelectButton()) {
            switch (mMode) {
            case MODE_NORMAL:
                if (mpButtonCtrl && mpButtonCtrl->getCurrentPos() != 0) {
                    setFlowId(FLOW_FRIEND_FILTER, true);
                } else {
                    setFlowId(FLOW_FRIEND_SORT, true);
                }
                break;
            case MODE_NEW_TALK:
                setFlowId(FLOW_FRIEND_TALK, true);
                break;
            case MODE_ADD_TALK:
                setFlowId(FLOW_FRIEND_ADD_TALK, true);
                break;
            }
        } else if (mMode == MODE_NORMAL) {
            setFlowId(FLOW_FRIEND_SUB_MENU, true);
        } else {
            MT_CTSTR unique_id = getUniqueId();
            if (sCaplinkManager::getInstance()->isChatMember(unique_id)) {
                sCaplinkManager::getInstance()->deleteChatMember(unique_id);
            } else {
                sCaplinkManager::getInstance()->addChatMember(unique_id, getNickName(), "");
            }
            const u32 select = mpListCtrl ? mpListCtrl->getCurrentPos() : 0;
            if (select < 8) {
                setupFriendListItem(mMain.mList[select], getListIndex());
            }
            bool isEnable = true;
            if (mMode == MODE_NEW_TALK) {
                isEnable = sCaplinkManager::getInstance()->getChatMemberNum() + 1 < 17;
            } else {
                const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(mIdType, mGroupId.ptr());
                if (pData) {
                    const u32 member_num = sCaplinkManager::getInstance()->getChatMemberNum() + pData->mMemberTotal;
                    isEnable = member_num < 17;
                }
            }
            mMain.mButton[0].setEnable(isEnable);
        }
        break;
    case FLOW_REQUEST:
        setFlowId(FLOW_REQUEST_SUB_MENU, true);
        break;
    case FLOW_RECEIVE:
        setFlowId(FLOW_RECEIVE_SUB_MENU, true);
        break;
    case FLOW_IGNORE:
        setFlowId(FLOW_IGNORE_SUB_MENU, true);
        break;
    case FLOW_INVITED:
        setFlowId(FLOW_INVITED_SUB_MENU, true);
        break;
    case FLOW_SEARCH:
        if (isSelectButton()) {
            setFlowId(FLOW_SEARCH_SELECT, false);
        } else {
            setFlowId(FLOW_SEARCH_SUB_MENU, true);
        }
        break;
    }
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

void uGUICaplinkFriendList::setupFriendListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    const sCaplinkManager::cFriendData* pInfo = getFriendListInfo(index);
    if (pInfo == nullptr) {
        return;
    }
    setObjectMessageFit(list.mpObjMsgName, pInfo->mName);
    setObjectMessageFit(list.mpObjMsgPass, pInfo->mUniqueId);
    setObjectMessage(list.mpObjMsgDate, getDateStr(pInfo->mAccordAt), 0, false);
    list.mProfIcon.request(pInfo->mIconIndex);
    if (mMode == MODE_NEW_TALK) {
        list.mCheckBox.setVisible(true);
        list.mCheckBox.setCheck(sCaplinkManager::getInstance()->isChatMember(pInfo->mUniqueId));
    } else if (mMode == MODE_ADD_TALK) {
        list.mCheckBox.setVisible(true);
        if (isAlreadyTalking(pInfo->mUniqueId)) {
            list.mCheckBox.setForbid(true, false);
        } else {
            list.mCheckBox.setCheck(sCaplinkManager::getInstance()->isChatMember(pInfo->mUniqueId));
        }
    }
    static const u32 status[4] = { 0, 3, 1, 2 };
    if (pInfo->mAttribute >= 0 && pInfo->mAttribute < 4) {
        list.mFriendIcon.setStatus(status[pInfo->mAttribute]);
        list.mFriendIcon.setVisible(true);
    }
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

void uGUICaplinkFriendList::setupReceiveListItem(uGUICaplinkFriendList::stListItem& list, u32 index) {
    const sCaplinkManager::cFriendRecvData* pInfo = getReceiveListInfo(index);
    if (pInfo != nullptr) {
        setObjectMessageFit(list.mpObjMsgName, pInfo->mNickname);
        setObjectMessageFit(list.mpObjMsgPass, pInfo->mUniqueId);
        setObjectMessage(list.mpObjMsgDate, getDateStr(pInfo->mRequestAt), 0, false);
        list.mProfIcon.request(pInfo->mIconIndex);
    }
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

const MtDTI& uGUICaplinkFriendList::getDTI() const {
    return uGUICaplinkFriendList::DTI;
}

void uGUICaplinkFriendList::returnFlow() {
    setTopFlow(false);
}

void uGUICaplinkFriendList::returnEnd() {
    setFlowId(53u, true);
}

uGUICaplinkFriendList::stMain::stMain() : mpInstNullPointer(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgName(nullptr), mpObjMsgPass(nullptr), mpObjMsgStatus(nullptr), mpObjMsgDate(nullptr), mpObjMsgContent(nullptr), mpObjMsgNotice(nullptr), mpObjMsgNum(nullptr), mpObjMsgSort(nullptr) {
}

const MtDTI& uGUICaplinkFriendList::cIndex::getDTI() const {
    return uGUICaplinkFriendList::cIndex::DTI;
}

template MtTypedArray<uGUICaplinkFriendList::cIndex>::~MtTypedArray();

