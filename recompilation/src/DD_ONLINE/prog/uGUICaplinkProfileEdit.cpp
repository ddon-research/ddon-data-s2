// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkProfileEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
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
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkImageSelect.h"
#include "uGUICaplinkMailNotice.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTag.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUICaplinkProfileEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::MyDTI uGUICaplinkProfileEdit::DTI("uGUICaplinkProfileEdit", &::uGUIBase::DTI, 17536ul, 0u, 0u);

inline uGUICaplinkProfileEdit::cContentItemBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cContentItemBase::MyDTI uGUICaplinkProfileEdit::cContentItemBase::DTI("uGUICaplinkProfileEdit::cContentItemBase", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUICaplinkProfileEdit::cPulldownContent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cPulldownContent::MyDTI uGUICaplinkProfileEdit::cPulldownContent::DTI("uGUICaplinkProfileEdit::cPulldownContent", &::uGUICaplinkProfileEdit::cContentItemBase::DTI, 1680ul, 0u, 0u);

inline uGUICaplinkProfileEdit::cBtnContent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cBtnContent::MyDTI uGUICaplinkProfileEdit::cBtnContent::DTI("uGUICaplinkProfileEdit::cBtnContent", &::uGUICaplinkProfileEdit::cContentItemBase::DTI, 512ul, 0u, 0u);

inline uGUICaplinkProfileEdit::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cListInfo::MyDTI uGUICaplinkProfileEdit::cListInfo::DTI("uGUICaplinkProfileEdit::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUICaplinkProfileEdit::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit;
}

void* uGUICaplinkProfileEdit::operator new(size_t sz, u32 align) {
    return uGUICaplinkProfileEdit::getAllocator()->memAlloc(sz, align, uGUICaplinkProfileEdit::DTI.getID());
}

MtObject* uGUICaplinkProfileEdit::cContentItemBase::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cContentItemBase;
}

MtObject* uGUICaplinkProfileEdit::cPulldownContent::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cPulldownContent;
}

MtObject* uGUICaplinkProfileEdit::cBtnContent::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cBtnContent;
}

MtObject* uGUICaplinkProfileEdit::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cListInfo;
}

uGUICaplinkProfileEdit::uGUICaplinkProfileEdit() : uGUIBase(0u, false), mpSysMsg(nullptr), mpImgSlct(nullptr), mpTagEdit(nullptr), mpMailNotice(nullptr), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mFlowIdOld(FLOW_NONE), mDlgType(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpProfileCtrl(nullptr), mpVCtrl(nullptr), mpHCtrl(nullptr), mpBtnCtrl(nullptr) {
    for (u32 i = 0; i < CPE_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkProfileEdit"), 0, false);
}

uGUICaplinkProfileEdit::~uGUICaplinkProfileEdit() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkProfileEdit::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkProfileEdit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_SETTING_GUI"), 129u, 1430136508l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkProfileEdit::kill() {
    if (uGUIBase* t1 = mpSysMsg) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpSysMsg = nullptr;
    
    if (uGUIBase* t1 = mpImgSlct) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpImgSlct = nullptr;
    
    if (uGUIBase* t1 = mpTagEdit) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpTagEdit = nullptr;
    
    if (uGUIBase* t1 = mpMailNotice) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpMailNotice = nullptr;
    
    uGUIBase::kill();
}

void uGUICaplinkProfileEdit::move() {
    this->uGUIBase::move();
}

void uGUICaplinkProfileEdit::updatePtr() {
    if (mpSysMsg != nullptr) {
        if (!mpSysMsg->isEnable()) {
            mpSysMsg = nullptr;
        }
    }
    if (mpImgSlct != nullptr) {
        if (!mpImgSlct->isEnable()) {
            mpImgSlct = nullptr;
        }
    }
    if (mpTagEdit != nullptr) {
        if (!mpTagEdit->isEnable()) {
            mpTagEdit = nullptr;
        }
    }
    if (mpMailNotice != nullptr) {
        if (!mpMailNotice->isEnable()) {
            mpMailNotice = nullptr;
        }
    }
}

void uGUICaplinkProfileEdit::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkProfileEdit::setup() {
    DDON_STUB("uGUICaplinkProfileEdit::setup")
    /* stub */
}

u32 uGUICaplinkProfileEdit::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(69u);
    return 0;
}

void uGUICaplinkProfileEdit::initContent(cGUIInstance* pNull, const u32 instIdx, const u32 objIdx, uGUICaplinkProfileEdit::cContentItemBase(&Item)[3]) {
    for (u32 cnt = 0; cnt < 3; cnt++) {
        cContentItemBase& item = Item[cnt];
        if (cnt == 0) {
            applyCast(item.mpInstBase, pNull);
            applyCast(item.mpInst, getInstance(instIdx, false));
            cGUIInstNull* pset = static_cast<cGUIInstNull*>(item.mpInstBase->getInstanceFromId  (178));
            pset->setVisible(false);
            pset = static_cast<cGUIInstNull*>(item.mpInstBase->getInstanceFromId(268));
            pset->setVisible(false);
        } else {
            applyCast(item.mpInstBase, pNull != nullptr ? ManageDuplicateAuto(pNull) : nullptr);
            if (item.mpInstBase != nullptr) {
                setInstanceExecuteTree(item.mpInstBase, true);
                applyCast(item.mpInst, item.mpInstBase->getDuplicateInstanceFromId(instIdx));
                cGUIInstNull* pset = static_cast<cGUIInstNull*>(item.mpInstBase->getDuplicateInstanceFromId(178));
                pset->setVisible(false);
                pset = static_cast<cGUIInstNull*>(item.mpInstBase->getDuplicateInstanceFromId(268));
                pset->setVisible(false);
            }
        }
        applyCast(item.mpObjMsg, getObjectFromId(item.mpInst, objIdx));
        mDetail.mScrollList.addVisualItem(&item);
    }
}

void uGUICaplinkProfileEdit::initContent(cGUIInstance* pNull, const u32 instIdx, const u32 objIdx, uGUICaplinkProfileEdit::cPulldownContent(&Item)[6]) {
    for (u32 cnt = 0; cnt < PULLDOWN_NUM; cnt++) {
        cPulldownContent& item = Item[cnt];
        const s32 visible_size_max = 4;
        if (cnt == 0) {
            applyCast(item.mpInstBase, pNull);
            applyCast(item.mpInst, getInstance(instIdx, false));
            item.mPullDown.setup(this, getInstance(179, false), getInstance(180, false), getInstance(182, false), getInstance(280, false), getInstance(183, false), getInstance(186, false), getInstance(181, false), getInstance(184, false), getInstance(279, false), 0.0f, visible_size_max);
            if (item.mpInstBase != nullptr) {
                item.mpInstBase->setPriority(20 - cnt);
            }
        } else {
            getCastDupliInstance(item.mpInstBase, pNull);
            if (item.mpInstBase != nullptr) {
                setInstanceExecuteTree(item.mpInstBase, true);
                applyCast(item.mpInst, item.mpInstBase->getDuplicateInstanceFromId(instIdx));
                item.mPullDown.setup(this, item.mpInstBase->getDuplicateInstanceFromId(179), item.mpInstBase->getDuplicateInstanceFromId(180), item.mpInstBase->getDuplicateInstanceFromId(182), item.mpInstBase->getDuplicateInstanceFromId(280), item.mpInstBase->getDuplicateInstanceFromId(183), item.mpInstBase->getDuplicateInstanceFromId(186), item.mpInstBase->getDuplicateInstanceFromId(181), item.mpInstBase->getDuplicateInstanceFromId(184), item.mpInstBase->getDuplicateInstanceFromId(279), 0.0f, visible_size_max);
                if (item.mpInstBase != nullptr) {
                    item.mpInstBase->setPriority(20 - cnt);
                }
            }
        }
        applyCast(item.mpObjMsg, getObjectFromId(item.mpInst, objIdx));
        item.mpRefUIFocus = &item.mPullDown;
        item.mIndex = cnt;
        item.mItemType = cnt;
        switch (cnt) {
        case PULL_PLAY_INFO:
            item.mPullDown.addMessage(getGMDMsg(41, 0), true);
            item.mPullDown.addMessage(getGMDMsg(39, 0), true);
            item.mPullDown.setVisibleSize(2);
            break;
        case PULL_ONLINE_PRIVACY:
        case PULL_PROF_PRIVACY:
            item.mPullDown.addMessage(getGMDMsg(40, 0), true);
            item.mPullDown.addMessage(getGMDMsg(38, 0), true);
            item.mPullDown.addMessage(getGMDMsg(166, 0), true);
            item.mPullDown.addMessage(getGMDMsg(39, 0), true);
            item.mPullDown.setVisibleSize(4);
            break;
        case PULL_FIND_SEARCH:
            item.mPullDown.addMessage(getGMDMsg(37, 0), true);
            item.mPullDown.addMessage(getGMDMsg(34, 0), true);
            item.mPullDown.setVisibleSize(2);
            break;
        case PULL_CAPTALK_PRIVACY:
            item.mPullDown.addMessage(getGMDMsg(35, 0), true);
            item.mPullDown.addMessage(getGMDMsg(167, 0), true);
            item.mPullDown.setVisibleSize(2);
            break;
        case PULL_MAIL_RECEIVE:
            item.mPullDown.addMessage(getGMDMsg(33, 0), true);
            item.mPullDown.addMessage(getGMDMsg(31, 0), true);
            item.mPullDown.setVisibleSize(2);
            break;
        }
        mDetail.mScrollList.addItem(&item);
    }
}

__attribute__((weak)) void uGUICaplinkProfileEdit::initContent(cGUIInstance* pNull, const u32 instIdx, const u32 objIdx, uGUICaplinkProfileEdit::cBtnContent(&Item)[2]) {
    DDON_STUB("uGUICaplinkProfileEdit::initContent")
    /* stub */
}

void uGUICaplinkProfileEdit::updateScrollListDisp(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 index) {
    if (pListInfo == nullptr) {
        return;
    }
    cListInfo* pInfo = static_cast<cListInfo*>(pListInfo);
    if (pInfo->mKind != 2) {
        if (pInfo->mKind == 1) {
            if (pListItem != nullptr) {
                cPulldownContent* pItem = static_cast<cPulldownContent*>(pListItem);
                setObjectMessage(static_cast<cGUIObject*>(pItem->::uGUICaplinkProfileEdit::cContentItemBase::mpObjMsg), pInfo->mpName, 0u, false);
                if (pListItem->mpInstBase != nullptr) {
                    pListItem->mpInstBase->setPositionY(pListInfo->mBottomPos - static_cast<float>(mDetail.mVarList));
                }
            }
        } else {
            if (pInfo->mKind == 0) {
                if (pListItem != nullptr) {
                    cContentItemBase* pItem = static_cast<cContentItemBase*>(pListItem);
                    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), pInfo->mpName, 0u, false);
                }
            }
        }
    } else {
        if (pListItem != nullptr) {
            cPulldownContent* pItem = static_cast<cPulldownContent*>(pListItem);
            setObjectMessage(static_cast<cGUIObject*>(pItem->::uGUICaplinkProfileEdit::cContentItemBase::mpObjMsg), pInfo->mpName, 0u, false);
            if (pListItem->mpInstBase != nullptr) {
                pListItem->mpInstBase->setPositionY(pListInfo->mBottomPos - static_cast<float>(mDetail.mVarList));
            }
        }
    }
}

void uGUICaplinkProfileEdit::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

void uGUICaplinkProfileEdit::setupContent() {
    mDetail.mScrollList.clear();
    mDetail.mScrollList.clearInfo();
    s32 top = 0;
    s32 listPos = 0;
    setupContentSub(getGMDMsg(53, 0), top, listPos, 0, 0);
    setupContentSub(getGMDMsg(52, 0), top, listPos, 1, 0);
    setupContentSub(getGMDMsg(51, 0), top, listPos, 1, 1);
    top += mDetail.mVarHeadMargin;
    listPos += mDetail.mVarHeadMargin;
    setupContentSub(getGMDMsg(50, 0), top, listPos, 0, 1);
    setupContentSub(getGMDMsg(49, 0), top, listPos, 1, 2);
    setupContentSub(getGMDMsg(48, 0), top, listPos, 1, 3);
    top += mDetail.mVarHeadMargin;
    listPos += mDetail.mVarHeadMargin;
    setupContentSub(getGMDMsg(47, 0), top, listPos, 0, 2);
    setupContentSub(getGMDMsg(46, 0), top, listPos, 2, 0);
    setupContentSub(getGMDMsg(45, 0), top, listPos, 1, 4);
    setupContentSub(getGMDMsg(209, 0), top, listPos, 1, 5);
    setupContentSub("", top, listPos, 2, 1);
    const f32 disp_range = cGUIUtility::getSize(mDetail.mpObjPolyMaskCenter).y;
    const f32 visible_top = -cGUIUtility::getSize(mDetail.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mDetail.mpObjPolyMaskBottom).y;
    mDetail.mScrollList.setupList(disp_range, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    uGUIBase::cVerticalList* pCtrl = mDetail.mScrollList.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUICaplinkProfileEdit::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
        pCtrl->setMessageEvent(&uGUICaplinkProfileEdit::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
        pCtrl->setMessageEvent(&uGUICaplinkProfileEdit::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        pCtrl->setScrollList(false);
    }
}

u32 uGUICaplinkProfileEdit::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(0u);
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos == 0) {
            if (mpHCtrl != nullptr) {
                if (mpHCtrl->mCurrentPos == 1) {
                    if (mDetail.mScrollList.mListPos < mDetail.mScrollList.mInfoArray.mLength) {
                        if (mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)] != nullptr) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 48)) == 2) {
                                cBtnContent* pItem = reinterpret_cast<cBtnContent*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8));
                                if (pItem != nullptr) {
                                    if (pItem->mButton.mIsEnable) {
                                        if (msg != nullptr) {
                                            msg->changeSE = 4;
                                        }
                                        setInputEvent(66u);
                                    } else {
                                        if (msg != nullptr) {
                                            msg->changeSE = 20;
                                        }
                                        setInputEvent(2u);
                                    }
                                }
                            } else {
                                if (msg != nullptr) {
                                    msg->changeSE = 4;
                                }
                                setInputEvent(66u);
                            }
                        }
                    }
                } else {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(66u);
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 4;
            }
            setInputEvent(66u);
        }
    } else {
        if (mpHCtrl != nullptr) {
            if (mpHCtrl->mCurrentPos == 1) {
                if (mDetail.mScrollList.mListPos < mDetail.mScrollList.mInfoArray.mLength) {
                    if (mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 48)) == 2) {
                            cBtnContent* pItem = reinterpret_cast<cBtnContent*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8));
                            if (pItem != nullptr) {
                                if (pItem->mButton.mIsEnable) {
                                    if (msg != nullptr) {
                                        msg->changeSE = 4;
                                    }
                                    setInputEvent(66u);
                                } else {
                                    if (msg != nullptr) {
                                        msg->changeSE = 20;
                                    }
                                    setInputEvent(2u);
                                }
                            }
                        } else {
                            if (msg != nullptr) {
                                msg->changeSE = 4;
                            }
                            setInputEvent(66u);
                        }
                    }
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 4;
            }
            setInputEvent(66u);
        }
    }
    return 0;
}

u32 uGUICaplinkProfileEdit::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

u32 uGUICaplinkProfileEdit::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg) {
        if (msg->pSender) {
            const bool isUp = msg->reason == nGUIExt::TRG_UP;
            const bool isDown = msg->reason == nGUIExt::TRG_DOWN;
            if (msg->pSender == mDetail.mScrollList.getCtrl() || msg->pSender == mpProfileCtrl) {
                if (msg->pSender->isBottomLimit()) {
                    msg->pSender->setLoop(true);
                } else {
                    msg->pSender->setLoop(false);
                    msg->pSender->setTrgLoop(true);
                }
                if ((isUp && msg->pSender->isBottomLimit()) ||
                    (isDown && msg->pSender->getCurrentPos() == 0)) {
                    if (mpVCtrl) {
                        mpVCtrl->setCurrentPos(1, false);
                    }
                }
            } else if (msg->pSender == mpVCtrl) {
                const bool isLeft = mpHCtrl && mpHCtrl->getCurrentPos() != 0;
                uGUIBase::cVerticalList* pCtrl = isLeft ? mDetail.mScrollList.getCtrl() : mpProfileCtrl;
                const s32 pos = isUp && pCtrl ? pCtrl->getItemNum() - 1 : 0;
                if (pCtrl) {
                    pCtrl->setCurrentPos(pos, false);
                }
            } else if (msg->pSender == mpBtnCtrl || msg->pSender == mpHCtrl) {
                if (mpBtnCtrl) {
                    mpBtnCtrl->setCurrentPos(msg->current, false);
                }
                if (mpHCtrl) {
                    mpHCtrl->setCurrentPos(msg->current, false);
                }
                if (msg->current == 0) {
                    if (!mDetail.mScrollList.getCtrl()) {
                        if (mpProfileCtrl) { mpProfileCtrl->setCurrentPos(0, false); }
                    } else {
                        switch (mDetail.mScrollList.getCtrl()->getCurrentPos()) {
                        case 0: case 1:
                            if (mpProfileCtrl) { mpProfileCtrl->setCurrentPos(0, false); }
                            break;
                        case 2: case 3:
                            if (mpProfileCtrl) { mpProfileCtrl->setCurrentPos(1, false); }
                            break;
                        case 4: case 5: case 6: case 7:
                            if (mpProfileCtrl) { mpProfileCtrl->setCurrentPos(2, false); }
                            break;
                        }
                    }
                } else {
                    if (!mpProfileCtrl || mpProfileCtrl->getCurrentPos() == 0) {
                        if (mDetail.mScrollList.getCtrl()) { mDetail.mScrollList.getCtrl()->setCurrentPos(0, false); }
                    } else if (mpProfileCtrl->getCurrentPos() == 1) {
                        if (mDetail.mScrollList.getCtrl()) { mDetail.mScrollList.getCtrl()->setCurrentPos(2, false); }
                    } else if (mpProfileCtrl->getCurrentPos() == 2) {
                        if (mDetail.mScrollList.getCtrl()) { mDetail.mScrollList.getCtrl()->setCurrentPos(4, false); }
                    }
                }
            }
        }
        msg->changeSE = 2;
    }
    setInputEvent(0x44);
    return 0;
}

u32 uGUICaplinkProfileEdit::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr && msg->pSender != nullptr) {
        if (msg->pSender == mpProfileCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(0, false);
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->setCurrentPos(0, false);
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->setCurrentPos(0, false);
            }
        } else if (msg->pSender == mDetail.mScrollList.mpVCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(1, false);
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->setCurrentPos(1, false);
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->setCurrentPos(0, false);
            }
        } else if (msg->pSender == mpBtnCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(msg->current, false);
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->setCurrentPos(1, false);
            }
        }
        adjustCursor();
        evCtrlDecide(msg);
    }
    return 0;
}

void uGUICaplinkProfileEdit::setFlowId(u32 flow_id) {
    do {
        mFlowIdOld = mFlowId;
        mFlowId = flow_id;
        u32 next_flow = flow_id;
        if (mpDecideCtrl) { mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpCancelCtrl) { mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpProfileCtrl) { mpProfileCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpVCtrl) { mpVCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpHCtrl) { mpHCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpProfileCtrl) { mpProfileCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpBtnCtrl) { mpBtnCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        mDetail.mScrollList.setEnableKey(false);
        mDetail.mScrollList.setAutoDispPointer(false);
        switch (mFlowId) {
        case FLOW_INIT:
            if (mpDecideCtrl) { mpDecideCtrl->setFocus(true); }
            if (mpCancelCtrl) { mpCancelCtrl->setFocus(true); }
            if (mpProfileCtrl) { mpProfileCtrl->setFocus(true); }
            if (mpVCtrl) { mpVCtrl->setFocus(true); }
            if (mpHCtrl) { mpHCtrl->setFocus(true); }
            if (mpBtnCtrl) { mpBtnCtrl->setFocus(true); }
            init();
            next_flow = FLOW_SELECT;
            break;
        case FLOW_SELECT:
            if (mpDecideCtrl) { mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            if (mpCancelCtrl) { mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            adjustCursor();
            break;
        case FLOW_SAVE_DLG:
            createDlg(mDlgType);
            break;
        case FLOW_SAVE_PROFILE:
            if (isModifyProf()) { reqSaveProfile(); } else { next_flow = FLOW_SAVE_CONTENT; }
            break;
        case FLOW_UPDATE_PROFILE:
            reqUpdateProfile();
            break;
        case FLOW_SAVE_CONTENT:
            if (isModifyContent()) { reqSaveContent(); } else { next_flow = FLOW_SAVE_DEVICE_SETTING; }
            break;
        case FLOW_SAVE_DEVICE_SETTING:
            if (isModifyDeviceSetting()) { reqSaveDeviceSetting(); } else { next_flow = FLOW_SAVE_NOTIFY_TIME; }
            break;
        case FLOW_SAVE_NOTIFY_TIME:
            if (isModifyNotifyTime()) { reqSaveNotifyTime(); } else { next_flow = FLOW_END; }
            break;
        case FLOW_END:
            setDraw(false);
            setNextFunc(&uGUICaplinkProfileEdit::updateExit);
            break;
        }
        flow_id = next_flow;
    } while (mFlowId != flow_id);
}

__attribute__((weak)) void uGUICaplinkProfileEdit::updateMove() {
    DDON_STUB("uGUICaplinkProfileEdit::updateMove")
    /* stub */
}

void uGUICaplinkProfileEdit::setupContentSub(MT_CTSTR pName, s32& top_pos, s32& list_pos, u8 kind, u32 kind_index) {
    cListInfo* pInfo = new (16u) cListInfo;
    pInfo->mTopPos = static_cast<f32>(top_pos);
    pInfo->mBottomPos = static_cast<f32>(list_pos + mDetail.mVarList);
    pInfo->mpName = pName;
    pInfo->mKind = kind;
    pInfo->mKindIndex = kind_index;
    list_pos += mDetail.mVarList;
    switch (kind) {
    case 0: {
        mDetail.mScrollList.addVisualInfo(pInfo);
        break;
    }
    case 1: {
        pInfo->mItemType = static_cast<u8>(kind_index);
        mDetail.mScrollList.addInfo(pInfo);
        top_pos = list_pos;
        break;
    }
    case 2: {
        pInfo->mItemType = static_cast<u8>(kind_index + 6);
        mDetail.mScrollList.addInfo(pInfo);
        top_pos = list_pos;
        break;
    }
    }
}

void uGUICaplinkProfileEdit::updateExit() {
    end();
}

void uGUICaplinkProfileEdit::init() {
    mModifyProf = sCaplinkManager::getInstance()->mMyProfile;
    mProfile.mIcon.mProfIcon.request(mModifyProf.mIconIndex);
    mProfile.mTxtCapname.setMessage(mModifyProf.mNickname.ptr());
    mProfile.mTxtComment.setMessage(mModifyProf.mComment.ptr());
    auto& pulldown = mDetail.mContentItem.mPullContent;
    pulldown[0].mPullDown.setIdx(invIndex(mModifyProf.mContentVisible));
    pulldown[1].mPullDown.setIdx(convOpenIndex(mModifyProf.mOnlinePrivacy));
    pulldown[2].mPullDown.setIdx(convOpenIndex(mModifyProf.mProfilePrivacy));
    pulldown[3].mPullDown.setIdx(invIndex(mModifyProf.mFindSearch));
    pulldown[4].mPullDown.setIdx(invIndex(mModifyProf.mCaptalkPrivacy));
    pulldown[5].mPullDown.setIdx(invIndex(mModifyProf.mNotifyAll));
    const bool isMailSettingEnable = mModifyProf.mNotifyAll == 1;
    mDetail.mContentItem.mBtnContent[1].mButton.setEnable(isMailSettingEnable);
}

void uGUICaplinkProfileEdit::createDlg(u32 type) {
    if (type != DLG_SAVE) {
        return;
    }
    
    if (mpSysMsg != nullptr) {
        mpSysMsg->*&uGUICaplinkProfileEdit::mEndType = ENDTYPE_KILL;
        (mpSysMsg->*&uGUICaplinkProfileEdit::end)();
    }
    mpSysMsg = nullptr;
    
    mpSysMsg = new (16u) uGUISystemMsg(uGUISystemMsg::ERRTYPE_NONE, 0u, false);
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(mpSysMsg) + 0x1d64) = uGUISystemMsg::MODE_YON;
    
    mpSysMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                         // workaround
                         *reinterpret_cast<rGUIMessage* const*>(reinterpret_cast<const u8*>(this) + 0x810),
                         208u), -1);
    
    mpSysMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                               static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u),
                           0u, static_cast<nHuman::JOB_ENUM>(255u), -1, true);
    mpSysMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                               static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u),
                           0u, static_cast<nHuman::JOB_ENUM>(255u), -1, true);
    mpSysMsg->setDefaultChoicePos(uGUISystemMsg::INSTYON_YES, -1);
    mpSysMsg->setCancelChoicePos(uGUISystemMsg::INSTYON_NO, -1);
    
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpSysMsg, getUnitGroup());
    
    uGUISystemMsg* const t1 = mpSysMsg;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t1) + 0x69c) =
        getBasePointerPriority() -
        // workaround
        *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + 0x6a0);
}

void uGUICaplinkProfileEdit::adjustCursor() {
    mProfile.mIcon.setFocus(false);
    mProfile.mTxtCapname.setFocus(false);
    mProfile.mTxtComment.setFocus(false);
    mTop.mBtn[0].setFocus(false);
    mTop.mBtn[1].setFocus(false);
    for (u32 i = 0; i < 6; ++i) {
        mDetail.mContentItem.mPullContent[i].mPullDown.setFocus(false);
    }
    for (u32 i = 0; i < 2; ++i) {
        mDetail.mContentItem.mBtnContent[i].mButton.setFocus(false);
    }
    if (mpProfileCtrl) { mpProfileCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpVCtrl) { mpVCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpHCtrl) { mpHCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpBtnCtrl) { mpBtnCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    mDetail.mScrollList.setEnableKey(false);
    mDetail.mScrollList.setAutoDispPointer(false);
    if (!mpVCtrl || mpVCtrl->getCurrentPos() == 0) {
        if (mpHCtrl) { mpHCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (!mpHCtrl || mpHCtrl->getCurrentPos() == 0) {
            if (mpProfileCtrl) { mpProfileCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            switch (mpProfileCtrl ? mpProfileCtrl->getCurrentPos() : 0) {
            case 0: mProfile.mIcon.setFocus(true); break;
            case 1: mProfile.mTxtCapname.setFocus(true); break;
            case 2: mProfile.mTxtComment.setFocus(true); break;
            }
        } else {
            mDetail.mScrollList.setListPos(false);
            mDetail.mScrollList.setEnableKey(true);
            mDetail.mScrollList.setAutoDispPointer(true);
        }
    } else {
        mpVCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        if (mpBtnCtrl) { mpBtnCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        const u32 pos = mpBtnCtrl ? mpBtnCtrl->getCurrentPos() : 0;
        if (pos < 2) { mTop.mBtn[pos].setFocus(true); }
    }
}

void uGUICaplinkProfileEdit::moveInput() {
    switch (mFlowId - 2u) {
        case 0:
        {
            mTop.mClose.execute();
            if (mpCancelCtrl == nullptr) {
                if (mpDecideCtrl == nullptr) {
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                } else {
                    mpDecideCtrl->execute();
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                }
            } else {
                mpCancelCtrl->execute();
                if (mpDecideCtrl == nullptr) {
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                } else {
                    mpDecideCtrl->execute();
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        case 2:
        {
            mProfile.mTxtCapname.execute();
            break;
        }
        case 3:
        {
            mProfile.mTxtComment.execute();
            break;
        }
        case 4:
        {
            if (mDetail.mIdxExePulldown != -1) {
                mDetail.mContentItem.mPullContent[mDetail.mIdxExePulldown].mPullDown.execute();
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICaplinkProfileEdit::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            eventDecide();
            break;
        }
        case 1:
        {
            if (mFlowId == 2) {
                setFlowId(15u);
            }
            break;
        }
        case 2:
        {
            adjustCursor();
            break;
        }
        case 3:
        {
            setFlowId(15u);
            break;
        }
        default:
        {
            mDetail.mContentItem.mPullContent[mDetail.mIdxExePulldown].mPullDown.moveEvent();
            break;
        }
    }
}

void uGUICaplinkProfileEdit::eventDecide() {
    if (mFlowId != FLOW_SELECT) { return; }
    u32 next_flow = FLOW_SELECT;
    if (mpVCtrl && mpVCtrl->getCurrentPos() != 0) {
        next_flow = FLOW_END;
        if (!(mpBtnCtrl && mpBtnCtrl->getCurrentPos() != 0)) {
            if (isModifyProf() || isModifyContent() || isModifyDeviceSetting() || isModifyNotifyTime()) {
                mDlgType = DLG_SAVE;
                next_flow = FLOW_SAVE_DLG;
            }
        }
    } else if (mpHCtrl && mpHCtrl->getCurrentPos() != 0) {
        cListInfo* pInfo = getListInfo();
        if (!pInfo) { return; }
        if (pInfo->mKind == KIND_PULLDOWN) {
            cPulldownContent* pItem = static_cast<cPulldownContent*>(pInfo->mpItem);
            if (!pItem) { return; }
            mDetail.mIdxExePulldown = pItem->mIndex;
            pItem->mPullDown.wakeup();
            next_flow = FLOW_PULLDOWN_EXE;
        } else if (pInfo->mKind == KIND_BUTTON) {
            if (pInfo->mKindIndex == BTN_RENAME_TAG) {
                if (mpTagEdit) { mpTagEdit->kill(); mpTagEdit = nullptr; }
                mpTagEdit = new (16u) uGUICaplinkTag;
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpTagEdit, getUnitGroup());
                mpTagEdit->setBasePointerPriority(getNextBasePointerPriority(), 0);
                next_flow = FLOW_TAGBTN_EXE;
            } else {
                if (mpMailNotice) { mpMailNotice->kill(); mpMailNotice = nullptr; }
                mpMailNotice = new (16u) uGUICaplinkMailNotice;
                mpMailNotice->setProf(mModifyProf);
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpMailNotice, getUnitGroup());
                mpMailNotice->setBasePointerPriority(getNextBasePointerPriority(), 0);
                next_flow = FLOW_NOTICEBTN_EXE;
            }
        } else { return; }
    } else {
        const u32 select = mpProfileCtrl ? mpProfileCtrl->getCurrentPos() : 0;
        switch (select) {
        case LIST_IMG:
            if (mpImgSlct) { mpImgSlct->kill(); mpImgSlct = nullptr; }
            mpImgSlct = new (16u) uGUICaplinkImageSelect;
            mpImgSlct->setDefaultIndex(mModifyProf.mIconIndex);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpImgSlct, getUnitGroup());
            mpImgSlct->setBasePointerPriority(getNextBasePointerPriority(), 0);
            next_flow = FLOW_IMG_SLCT_WAIT;
            break;
        case LIST_NAME_TEXT:
            if (mProfile.mTxtCapname.wakeupKeyboard()) { setFlowId(FLOW_NAME_INP_WAIT); return; }
            break;
        case LIST_COMMENT_TEXT:
            if (mProfile.mTxtComment.wakeupKeyboard()) { setFlowId(FLOW_COMMENT_INP_WAIT); return; }
            break;
        default: return;
        }
    }
    setFlowId(next_flow);
}

const MtDTI& uGUICaplinkProfileEdit::getDTI() const {
    return uGUICaplinkProfileEdit::DTI;
}

const MtDTI& uGUICaplinkProfileEdit::cPulldownContent::getDTI() const {
    return uGUICaplinkProfileEdit::cPulldownContent::DTI;
}

const MtDTI& uGUICaplinkProfileEdit::cListInfo::getDTI() const {
    return uGUICaplinkProfileEdit::cListInfo::DTI;
}

void uGUICaplinkProfileEdit::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (pCtrl == nullptr || mpItem == nullptr) {
        return;
    }
    if (mKind == KIND_PULLDOWN) {
        static_cast<uGUICaplinkProfileEdit::cPulldownContent*>(mpItem)->mPullDown.addMouseTouchList(pCtrl, pos, -1, true);
    } else if (mKind == KIND_BUTTON) {
        static_cast<uGUICaplinkProfileEdit::cBtnContent*>(mpItem)->mButton.addMouseTouchList(pCtrl, pos, -1, true);
    }
}

const MtDTI& uGUICaplinkProfileEdit::cBtnContent::getDTI() const {
    return uGUICaplinkProfileEdit::cBtnContent::DTI;
}

const MtDTI& uGUICaplinkProfileEdit::cContentItemBase::getDTI() const {
    return uGUICaplinkProfileEdit::cContentItemBase::DTI;
}

