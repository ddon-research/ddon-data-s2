// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPSStore.h"
#include "Protocol/PacketData/DLCLineup.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIPSStore::MyDTI::newInstance() const {
    return new (16u) uGUIPSStore;
}

void* uGUIPSStore::operator new(size_t sz, u32 align) {
    return uGUIPSStore::getAllocator()->memAlloc(sz, align, uGUIPSStore::DTI.getID());
}

MtObject* uGUIPSStore::cStationListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPSStore::cStationListItem;
}

MtObject* uGUIPSStore::cStationListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPSStore::cStationListInfo;
}

MtObject* uGUIPSStore::cHistoryListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPSStore::cHistoryListItem;
}

MtObject* uGUIPSStore::cHistoryListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPSStore::cHistoryListInfo;
}

uGUIPSStore::uGUIPSStore() : uGUIBase(0u, false), mIsSetup(false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpCtrlCancel(nullptr), mpCtrlDecide(nullptr), mpInstNull(nullptr), mCategoryCursorOffsetY(0.0f), mStationItemNum(-1), mStationListOffsetY(0.0f), mpNoListMessage(nullptr), mpStationScrollBar(nullptr), mIsGetStationItems(false), mHistoryItemNum(-1), mHistoryListHeaderH(0.0f), mHistoryListBaseY(0.0f), mHistoryListOffsetY(0.0f), mpHistoryCaption(nullptr), mpHistoryScrollBar(nullptr), mIsGetHistoryItems(false), mpGUIDialog(nullptr), mReqItemPos(-1), mpReqItemInfo(nullptr) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPSStore"), 0u, false);
    setOpenSE(39u);
}

uGUIPSStore::~uGUIPSStore() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
}

bool uGUIPSStore::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DLC_STATION_GUI"), 129u, 1436277534l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DLC_STATION_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPSStore::updatePtr() {
    if (mpGUIDialog == nullptr) {
        return;
    }
    if (mpGUIDialog->isEnable()) {
        return;
    }
    mpGUIDialog = nullptr;
}

void uGUIPSStore::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
        setPlay(true);
        mCategoryCtrlMgr.setup(this);
        setupWindow();
        deleteControl(mpCtrlCancel);
        mpCtrlCancel = createControl<cControl>(1, nullptr, 1);
        if (mpCtrlCancel != nullptr) {
            mpCtrlCancel->setMessageEvent(&uGUIPSStore::evCtrlCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
            mpCtrlCancel->setFocus(true);
            mpCtrlCancel->setUsePresetSE(true);
        }
        deleteControl(mpCtrlDecide);
        mpCtrlDecide = createControl<cControl>(1, nullptr, 1);
        if (mpCtrlDecide != nullptr) {
            mpCtrlDecide->setMessageEvent(&uGUIPSStore::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
            mpCtrlDecide->setFocus(true);
        }
        mIsSetup = true;
        setNextFunc(&uGUIPSStore::updateWait);
    }
}

void uGUIPSStore::setupWindow() {
    cGUIInstAnimation* pinst;
    setPlayingFlow(getFlow(4), true);
    play(0.0f);
    setWindowTitle(6, 2, 3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1));
    getCastInstance(pinst, 7);
    mClose.setup(this, pinst, static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIPSStore::evCtrlClose));
    getCastInstance(mpInstWindow, 5);
    setupCategoryMenu();
    getCastInstance(mpStationScrollBar, 24);
    getCastDupliInstance(mpHistoryScrollBar, mpStationScrollBar);
    mpHistoryScrollBar->setPositionY(77.0f);
    setPlayingFlow(getFlow(4), true);
    play(0.0f);
    initStationScroll();
    setupStationWindow();
    setPlayingFlow(getFlow(5), true);
    play(0.0f);
    initHistoryScroll();
    setupHistoryCommon();
    setupHistoryWindow();
    getCastInstance(pinst, 26);
    if (pinst != nullptr) {
        mGuide.setup(this, pinst, 0.0f);
        const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblDlcGuide[1] = {
            uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_DECIDE, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16), "", nGUIExt::ICONTAGKB_2WAY)
        };
        for (u32 i = 0; i < 1; ++i) {
            mTblGuide[i].copy(tblDlcGuide[i]);
        }
        mGuide.setGuideTable(mTblGuide);
    }
    updateGuide();
    checkRequestList();
    adjustCategoryMenuCursor();
    adjustList();
    setFlow(2);
}

u32 uGUIPSStore::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUIPSStore::evCtrlDecide(cControl::Message* pMsg) {
    if (mDlcFlow == LIST_FLOW_STATION) {
        setInputEvent(72u);
    } else {
        if (mDlcFlow == LIST_FLOW_CATEGORY) {
            setInputEvent(69u);
        }
    }
    return 1;
}

void uGUIPSStore::updateWait() {
    mClose.update();
    mCategoryCursor.update();
    updateGuide();
    if (mDlcFlow == LIST_FLOW_ITEM_CONFIRM) {
        updateItemUseDialog();
    }
    mCategoryCursor.update();
    switch (getCurrentMenuIndex()) {
    case 0:
        mStationScrlList.getCursor()->update();
        if (mStationScrlList.update(getDeltaTime())) {
            adjustStationItem();
        }
        break;
    case 1:
        if (mHistoryScrlList.update(getDeltaTime())) {
            adjustHistoryItem();
        }
        break;
    default:
        break;
    }
}

void uGUIPSStore::kill() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIPSStore::moveInput() {
    mClose.execute();
    if (!mIsSetup) {
        return;
    }
    if (mDlcFlow != LIST_FLOW_ITEM_CONFIRM) {
        s32 t0 = mCategoryCtrlMgr.getCurrentPos(0u);
        if (t0 == 1) {
            mHistoryScrlList.executeCtrl();
        } else {
            if (t0 == 0) {
                mStationScrlList.executeCtrl();
            }
        }
        mCategoryCtrlMgr.moveInput();
        if (mpCtrlCancel != nullptr) {
            mpCtrlCancel->execute();
        }
        if (mpCtrlDecide != nullptr) {
            mpCtrlDecide->execute();
        }
    } else {
        if (mpCtrlCancel != nullptr) {
            mpCtrlCancel->execute();
        }
        if (mpCtrlDecide != nullptr) {
            mpCtrlDecide->execute();
        }
    }
}

void uGUIPSStore::moveEvent() {
    if (mpServerRequestFunc != nullptr) {
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_END:
        psstoreEventClose();
    case INPUTEVENT_CANCEL:
        psstoreEventCancel();
        break;
    case INPUTEVENT_STATION_DECIDE:
        psstoreEventListDecide();
        break;
    case INPUTEVENT_CATEGORY_DECIDE:
        psstoreEventCateDecide();
        break;
    case INPUTEVENT_CATE_LCLICK_DECIDE:
        psstoreEventShiftList();
        break;
    case INPUTEVENT_CATEGORY_UD:
        psstoreEventCateCursorUD();
        break;
    case INPUTEVENT_SCROLLLIST_UP:
    case INPUTEVENT_SCROLLLIST_DOWN:
    case INPUTEVENT_SCROLLLIST_LEFT:
    case INPUTEVENT_SCROLLLIST_RIGHT:
    case INPUTEVENT_SCROLLLIST_DECIDE_OUTSIDE:
        psstoreEventListCursorUD();
        break;
    case INPUTEVENT_CATE_LCLICK_UD:
        psstoreEventCateLClickUD();
        break;
    case INPUTEVENT_STAT_LCLICK:
        psstoreEventStatLClick();
        break;
    case INPUTEVENT_HIST_LCLICK:
        psstoreEventHistLClick();
        break;
    }
}

u32 uGUIPSStore::evCtrlCategoryMenuCursorUD(cControl::Message* pMsg) {
    if (mDlcFlow == LIST_FLOW_CATEGORY) {
        setInputEvent(68u);
    }
    return 1;
}

u32 uGUIPSStore::evCtrlClose(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIPSStore::evCtrlCateLClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->pSender != nullptr) {
            if (mCategoryCtrlMgr.mControl[0].mpScrollList != nullptr) {
                if (pMsg->pSender == mCategoryCtrlMgr.mControl[0].mpScrollList->getCtrl()) {
                    if (pMsg->pSender->getCurrentPos() == pMsg->pSender->mOldPos) {
                        setInputEvent(75u);
                    } else {
                        setInputEvent(74u);
                    }
                }
            } else {
                if (pMsg->pSender == mCategoryCtrlMgr.mControl[0].mpCtrl) {
                    if (pMsg->pSender->getCurrentPos() == pMsg->pSender->mOldPos) {
                        setInputEvent(75u);
                    } else {
                        setInputEvent(74u);
                    }
                }
            }
        }
    }
    return 1;
}

u32 uGUIPSStore::evCtrlListLClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->pSender != nullptr) {
            if (mStationScrlList.getCtrl() != nullptr) {
                if (pMsg->pSender == mStationScrlList.getCtrl()) {
                    setInputEvent(76u);
                }
            }
            if (mHistoryScrlList.getCtrl() != nullptr) {
                if (mHistoryScrlList.getCtrl() == pMsg->pSender) {
                    setInputEvent(77u);
                }
            }
        }
    }
    return 1;
}

void uGUIPSStore::setupCategoryMenu() {
    setPlayingFlow(getFlow(4u), true);
    play(0.0f);
    mCategoryCtrlMgr.addControl(cGUIControlMgr::KIND_VLIST, MGR_ID_CATEGORY_MENU, CONTROL_CATE_CATEGORY, CATEGORY_MAX, 0u);
    mCategoryCtrlMgr.setEvent(MGR_ID_CATEGORY_MENU, &uGUIPSStore::evCtrlCategoryMenuCursorUD, nGUIExt::TRG_UP, static_cast<MtObject*>(nullptr));
    mCategoryCtrlMgr.setEvent(MGR_ID_CATEGORY_MENU, &uGUIPSStore::evCtrlCategoryMenuCursorUD, nGUIExt::TRG_DOWN, static_cast<MtObject*>(nullptr));
    mCategoryCtrlMgr.setEvent(MGR_ID_CATEGORY_MENU, &uGUIPSStore::evCtrlCateLClick, nGUIExt::MOUSE_LCLICK, static_cast<MtObject*>(nullptr));
    mCategoryCtrlMgr.setFocus(MGR_ID_CATEGORY_MENU, true);
    cGUIInstance* pInstCtgr = getInstance(11u, false);
    if (pInstCtgr != nullptr) {
        cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(getObjectFromId(pInstCtgr, 2u));
        if (pmsg != nullptr) {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u), 0u, false);
        }
    }
    cGUIInstNull* pNull = nullptr;
    getCastInstance(pNull, 14u);
    cGUIInstAnimation* pInstOrigin = nullptr;
    getCastInstance(pInstOrigin, 15u);
    if (pNull != nullptr && pInstOrigin != nullptr) {
        mCategoryCursorOffsetY = static_cast<f32>(getVariableInitParamS32FromId(5u));
        f32 basePosY = pInstOrigin->getPositionY();
        for (u32 i = 0; i < CATEGORY_MAX; i++) {
            if (i == 0) {
                mCategoryItem[i].pInst = pInstOrigin;
            } else {
                applyCast(mCategoryItem[i].pInst, ManageDuplicate(pInstOrigin, pNull));
                if (mCategoryItem[i].pInst != nullptr) {
                    mCategoryItem[i].pInst->setPositionY(basePosY + static_cast<f32>(i) * mCategoryCursorOffsetY);
                }
            }
            cGUIObjMessage* pmsg = nullptr;
            getCastObject(pmsg, mCategoryItem[i].pInst, 3u);
            mCategoryItem[i].pMessage = pmsg;
            if (pmsg != nullptr) {
                switch (i) {
                case 0:
                    setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u), 0u, false);
                    break;
                case 1:
                    setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), 0u, false);
                    break;
                default:
                    setObjectMessage(pmsg, "", 0u, false);
                    break;
                }
            }
            mCategoryCtrlMgr.addMouseTouchList(
                MGR_ID_CATEGORY_MENU,
                mCategoryItem[i].pInst,
                mCategoryItem[i].pInst->getObjectFromId(4u),
                static_cast<s32>(i),
                nullptr,
                1u,
                1u,
                -1
            );
        }
        MtFloat2 size;
        if (mCategoryItem[0].pMessage != nullptr) {
            size = mCategoryItem[0].pMessage->getSize();
        } else {
            size = MtFloat2(10.0f, 10.0f);
        }
        mCategoryCursor.setup(this, getInstance(16u, false), size, size.y);
        mCategoryCursor.setPointerPosOfs(MtVector2(0.0f, -mCategoryCursor.getSize().y));
        mCategoryCursor.setPositionY(mCategoryItem[0].pInst->getPositionY() + mCategoryCursorOffsetY + mCategoryCursor.getSize().y);
        mCategoryCursor.setPosTargetY(mCategoryItem[0].pInst->getPositionY() + mCategoryCursorOffsetY + mCategoryCursor.getSize().y, true);
    }
}

__attribute__((weak)) void uGUIPSStore::setupStationWindow() {
    DDON_STUB("uGUIPSStore::setupStationWindow")
    /* stub */
}

void uGUIPSStore::setupHistoryCommon() {
    cGUIInstance* t0 = getInstance(56u, false);
    if (t0 != nullptr) {
        cGUIObject* t1 = getObjectFromId(t0, 2u);
        if ((mpHistoryCaption = static_cast<cGUIObjMessage*>(t1)) != nullptr) {
            t1->setVisible(false);
            cGUIInstance* t2 = getInstance(58u, false);
            if (t2 != nullptr) {
                cGUIObject* t3 = getObjectFromId(t2, 3u);
                if (t3 != nullptr) {
                    setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u), 0u, false);
                    cGUIObject* t4 = getObjectFromId(t2, 6u);
                    if (t4 != nullptr) {
                        setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    } else {
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    }
                } else {
                    cGUIObject* t4 = getObjectFromId(t2, 6u);
                    if (t4 != nullptr) {
                        setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    } else {
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    }
                }
            }
        } else {
            cGUIInstance* t2 = getInstance(58u, false);
            if (t2 != nullptr) {
                cGUIObject* t3 = getObjectFromId(t2, 3u);
                if (t3 != nullptr) {
                    setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u), 0u, false);
                    cGUIObject* t4 = getObjectFromId(t2, 6u);
                    if (t4 != nullptr) {
                        setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    } else {
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    }
                } else {
                    cGUIObject* t4 = getObjectFromId(t2, 6u);
                    if (t4 != nullptr) {
                        setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    } else {
                        cGUIObject* t5 = getObjectFromId(t2, 4u);
                        if (t5 != nullptr) {
                            setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                        }
                    }
                }
            }
        }
    } else {
        cGUIInstance* t2 = getInstance(58u, false);
        if (t2 != nullptr) {
            cGUIObject* t3 = getObjectFromId(t2, 3u);
            if (t3 != nullptr) {
                setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u), 0u, false);
                cGUIObject* t4 = getObjectFromId(t2, 6u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
                    cGUIObject* t5 = getObjectFromId(t2, 4u);
                    if (t5 != nullptr) {
                        setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                    }
                } else {
                    cGUIObject* t5 = getObjectFromId(t2, 4u);
                    if (t5 != nullptr) {
                        setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                    }
                }
            } else {
                cGUIObject* t4 = getObjectFromId(t2, 6u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
                    cGUIObject* t5 = getObjectFromId(t2, 4u);
                    if (t5 != nullptr) {
                        setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                    }
                } else {
                    cGUIObject* t5 = getObjectFromId(t2, 4u);
                    if (t5 != nullptr) {
                        setObjectMessage(t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
                    }
                }
            }
        }
    }
}

void uGUIPSStore::setupHistoryWindow() {
    cGUIInstNull* pInstNullHisotryItem;
    applyCast(pInstNullHisotryItem, getInstance(0x41, false));
    cGUIInstNull* pInstNullHisotryItemParent;
    applyCast(pInstNullHisotryItemParent, getInstance(0x3c, false));
    if (pInstNullHisotryItem != nullptr && pInstNullHisotryItemParent != nullptr) {
        for (u32 i = 0; i < 50; ++i) {
            cGUIInstNull* pInstNullDupli = nullptr;
            cGUIInstAnimation* pInstList = nullptr;
            if (i == 0) {
                applyCast(pInstList, getInstance(0x42, false));
                mHistoryListBaseY = pInstNullHisotryItem->getPositionY();
                pInstNullDupli = pInstNullHisotryItem;
            } else {
                applyCast(pInstNullDupli, ManageDuplicate(pInstNullHisotryItem, pInstNullHisotryItemParent));
                if (pInstNullDupli != nullptr) {
                    applyCast(pInstList, pInstNullDupli->getDuplicateInstanceFromId(0x42));
                }
            }
            mHistoryListItem[i].mpInstBase = pInstNullDupli;
            mHistoryListItem[i].mpInstList = pInstList;
            applyCast(mHistoryListItem[i].mpObjDate, pInstList->getObjectFromId(3));
            applyCast(mHistoryListItem[i].mpObjItemName, pInstList->getObjectFromId(6));
            applyCast(mHistoryListItem[i].mpObjCharacterName, pInstList->getObjectFromId(4));
            mHistoryListItem[i].mpObjPointerTarget = mHistoryListItem[i].mpObjDate;
            mHistoryListItem[i].mpInstMouseCollision = mHistoryListItem[i].mpInstList;
            mHistoryListItem[i].mpObjMouseCollision = mHistoryListItem[i].mpInstList->getObjectFromId(7);
            if (pInstNullDupli != nullptr) {
                pInstNullDupli->setVisible(false);
                mHistoryScrlList.addItem(&mHistoryListItem[i]);
            }
        }
        mHistoryListOffsetY = static_cast<f32>(getVariableInitParamU32FromId(4));
        cGUIInstAnimation* pInstMask;
        applyCast(pInstMask, getInstance(0x3b, false));
        mHistoryListHeaderH = pInstMask->getPositionY();
        cGUIInstAnimation* pInstCursor;
        applyCast(pInstCursor, ManageDuplicate(getInstance(0x10, false), getInstance(0x3c, false)));
        cGUIObjPolygon* pPoly;
        applyCast(pPoly, getObjectFromId(0x3b, 3));
        pInstCursor->setPositionX(0.0f);
        pInstCursor->setPositionY(0.0f);
        MtFloat2 size;
        size.x = pPoly->getSize().x;
        size.y = 0.0f;
        mHistoryScrlList.getCursor()->setup(this, pInstCursor, size, mHistoryListOffsetY);
        mHistoryScrlList.setVisibleCursor(false);
    }
}

void uGUIPSStore::checkRequestList() {
    s32 posIndex = mCategoryCtrlMgr.getCurrentPos(0u);
    if (posIndex == 1) {
        if (!mIsGetHistoryItems) {
            mHistoryScrlList.clear();
            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerHistoryList);
                mServerCommandStatusRsv = 490;
                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initHisotryCallback);
                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
            } else {
                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerHistoryList);
                mServerCommandStatus = 490;
                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initHisotryCallback);
                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                mServerRno = 0;
                mServerResult = 0;
            }
        }
    } else {
        if (posIndex == 0) {
            if (!mIsGetStationItems) {
                mStationScrlList.clear();
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerStationList);
                    mServerCommandStatusRsv = 488;
                    mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initStationCallback);
                    mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                } else {
                    mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerStationList);
                    mServerCommandStatus = 488;
                    mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initStationCallback);
                    mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    mServerRno = 0;
                    mServerResult = 0;
                }
            }
        }
    }
}

void uGUIPSStore::adjustCategoryMenuCursor() {
    switch (mDlcFlow) {
    case LIST_FLOW_STATION:
    case LIST_FLOW_HISTORY:
        mCategoryCtrlMgr.setCurrentPos(MGR_ID_CATEGORY_MENU, mDlcFlow);
        break;
    case LIST_FLOW_CATEGORY:
        {
            cGUIInstAnimation* pInst = nullptr;
            bool oldVisible = mCategoryCursor.isVisible();
            s32 posIndex = getCurrentMenuIndex();
            if (posIndex >= 0 && posIndex < CATEGORY_MAX) {
                pInst = mCategoryItem[posIndex].pInst;
            }
            if (pInst != nullptr) {
                mCategoryCursor.setPosTargetY(pInst->getPositionY() + mCategoryCursorOffsetY + mCategoryCursor.getSize().y, !oldVisible);
            }
            for (s32 i = 0; i < CATEGORY_MAX; ++i) {
                if (i == posIndex) {
                    setSequence(mCategoryItem[i].pInst, 4);
                } else {
                    setSequence(mCategoryItem[i].pInst, 1);
                }
            }
        }
        break;
    default:
        break;
    }
}

void uGUIPSStore::adjustList() {
    setVisibleStation(false);
    setVisibleHistory(false);
    mpStationScrollBar->setVisible(false);
    mpHistoryScrollBar->setVisible(false);
    mpNoListMessage->setVisible(false);
    mStationScrlList.clearCursorFocus();
    mHistoryScrlList.clearCursorFocus();
    switch (getCurrentMenuIndex()) {
    case 0:
        setPlayingFlow(getFlow(4), true);
        play(0.0f);
        if (mStationItemNum > 0) {
            setVisibleStation(true);
        }
        if (mStationItemNum == 0) {
            mpNoListMessage->setVisible(true);
        } else if (mStationItemNum > LIST_CURSOR_NUM_STATION) {
            mpStationScrollBar->setVisible(true);
        }
        mStationScrlList.setFocus(true);
        break;
    case 1:
        setPlayingFlow(getFlow(5), true);
        play(0.0f);
        if (mHistoryItemNum > 0) {
            setVisibleHistory(true);
        }
        if (mHistoryItemNum == 0) {
            mpNoListMessage->setVisible(true);
        } else if (mHistoryItemNum > LIST_CURSOR_NUM_HISTORY) {
            mpHistoryScrollBar->setVisible(true);
        }
        mHistoryScrlList.setFocus(true);
        break;
    }
}

void uGUIPSStore::setFlow(s32 categoryMenuCurrentIndex) {
    setEnableKey(mCategoryCtrlMgr.getControl(0), false);
    setEnableKey(mStationScrlList.getCtrl(), false);
    setEnableKey(mHistoryScrlList.getCtrl(), false);
    mCategoryCursor.setVisible(false);
    mStationScrlList.setVisibleCursor(false);
    mHistoryScrlList.setVisibleCursor(false);
    mStationScrlList.setAutoDispPointer(false);
    mHistoryScrlList.setAutoDispPointer(false);
    mHistoryScrlList.setAutoDispCursorPointer(false);
    mStationScrlList.setFocus(false);
    mHistoryScrlList.setFocus(false);
    mCategoryCtrlMgr.setFocus(0, true);
    if (categoryMenuCurrentIndex == 0) {
        setEnableKey(mStationScrlList.getCtrl(), true);
        mStationScrlList.setAutoDispPointer(true);
        mStationScrlList.setFocus(true);
        mStationScrlList.getCursor()->setVisible(true);
        mDlcFlow = LIST_FLOW_STATION;
    } else if (categoryMenuCurrentIndex == 1) {
        setEnableKey(mHistoryScrlList.getCtrl(), true);
        mHistoryScrlList.setAutoDispPointer(true);
        mHistoryScrlList.setAutoDispCursorPointer(true);
        mHistoryScrlList.setFocus(true);
        mHistoryScrlList.setVisibleCursor(true);
        mHistoryScrlList.getCursor()->setVisible(true);
        mDlcFlow = LIST_FLOW_HISTORY;
    } else if (categoryMenuCurrentIndex == 3) {
        mDlcFlow = LIST_FLOW_ITEM_CONFIRM;
    } else {
        if (mDlcFlow == LIST_FLOW_STATION) {
            resetStationItemScrl();
        }
        mDlcFlow = LIST_FLOW_CATEGORY;
        adjustCategoryMenuCursor();
        adjustList();
        mCategoryCursor.setVisible(true);
        setEnableKey(mCategoryCtrlMgr.getControl(0), true);
    }
}

void uGUIPSStore::updateStationItemDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pListItem == nullptr) {
        return;
    }
    if (pDispItem == nullptr) {
        return;
    }
    pDispItem->mpInstBase->setVisible(true);
    pDispItem->mpInstBase->setExecute(true);
    pDispItem->mpInstBase->setPositionY(mStationListOffsetY * static_cast<float>(Index));
    if (pListItem->mpItem == nullptr) {
        return;
    }
    cStationListItem* pdisp = static_cast<cStationListItem*>(pDispItem);
    if (pdisp->mpObjContent != nullptr) {
        cStationListInfo* pinfo = static_cast<cStationListInfo*>(pListItem);
        setObjectMessage(static_cast<cGUIObject*>(pdisp->mpObjContent), pinfo->mpItemName, 0u, false);
        if (pdisp->mpObjStack != nullptr) {
            setMsgAnalyzerWork(0u, static_cast<s32>(pinfo->mStack));
            cGUIObjMessage* t0 = pdisp->mpObjStack;
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u), 0u, false);
        }
        if (pdisp->mpInstButton != nullptr) {
            cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pdisp->mpInstButton), 24u);
            if (t1 != nullptr) {
                setObjectMessage(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u), 0u, false);
            }
        }
        pinfo->mpInstButton = pdisp->mpInstButton;
        pdisp->mItemIndex = static_cast<s32>(Index);
        pinfo->mItemBaseIndex = pdisp->mItemIndex;
    } else {
        if (pdisp->mpObjStack != nullptr) {
            cStationListInfo* pinfo = static_cast<cStationListInfo*>(pListItem);
            setMsgAnalyzerWork(0u, static_cast<s32>(pinfo->mStack));
            cGUIObjMessage* t0 = pdisp->mpObjStack;
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u), 0u, false);
            if (pdisp->mpInstButton != nullptr) {
                cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pdisp->mpInstButton), 24u);
                if (t1 != nullptr) {
                    setObjectMessage(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u), 0u, false);
                }
            }
            pinfo->mpInstButton = pdisp->mpInstButton;
            pdisp->mItemIndex = static_cast<s32>(Index);
            pinfo->mItemBaseIndex = pdisp->mItemIndex;
        } else {
            if (pdisp->mpInstButton != nullptr) {
                cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(pdisp->mpInstButton), 24u);
                if (t1 != nullptr) {
                    setObjectMessage(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u), 0u, false);
                }
            }
            cStationListInfo* pinfo = static_cast<cStationListInfo*>(pListItem);
            pinfo->mpInstButton = pdisp->mpInstButton;
            pdisp->mItemIndex = static_cast<s32>(Index);
            pinfo->mItemBaseIndex = pdisp->mItemIndex;
        }
    }
}

void uGUIPSStore::updateStationItemHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase == nullptr) {
        return;
    }
    cStationListItem* pdisp = static_cast<cStationListItem*>(pDispItem);
    pdisp->mItemIndex = -1;
    pDispItem->mpInstBase->setVisible(false);
    pDispItem->mpInstBase->setExecute(false);
}

void uGUIPSStore::setupStationScrollInfo() {
    mStationScrlList.clearInfo();
    DLCLineupBoughtVec* pStationItems = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDLCLineupBoughts();
    mStationItemNum = static_cast<s32>(pStationItems->length());
    if (mStationItemNum < 8) {
        mpStationScrollBar->setVisible(false);
    }
    if (mStationItemNum == 0) {
        if (mpNoListMessage) {
            mpNoListMessage->setVisible(true);
        }
        mStationScrlList.clear();
        if (mDlcFlow == LIST_FLOW_STATION) {
            setFlow(LIST_FLOW_CATEGORY);
        }
        return;
    }
    if (mpNoListMessage) {
        mpNoListMessage->setVisible(false);
    }
    for (s32 i = 0; i < mStationItemNum; i++) {
        if (pStationItems->at(i)->m_unNum == 0) {
            continue;
        }
        cStationListInfo* pListInfo = new (16u) cStationListInfo();
        pListInfo->mpItemName = pStationItems->at(i)->m_wstrDLCLineupName;
        pListInfo->mStack = pStationItems->at(i)->m_unNum;
        pListInfo->mItemID = pStationItems->at(i)->m_unDLCLineupId;
        pListInfo->mTopPos = mStationListOffsetY * i;
        pListInfo->mBottomPos = pListInfo->mTopPos + mStationListOffsetY;
        mStationScrlList.addInfo(pListInfo);
    }
    cGUIInstAnimation* pInstMask = static_cast<cGUIInstAnimation*>(getInstance(25, false));
    if (pInstMask) {
        mStationScrlList.setupList(pInstMask, 2, 3, 4, 0, 0.0f, true);
        mStationScrlList.setFocus(false);
        cControl* pCtrl = mStationScrlList.getCtrl();
        if (pCtrl) {
            pCtrl->setMessageEvent(&uGUIPSStore::evCtrlListLClick, nGUIExt::MOUSE_LCLICK, nullptr);
        }
        mStationScrlList.clearCursorFocus();
    }
}

void uGUIPSStore::updateHistoryItemDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cHistoryListItem* pdisp = static_cast<cHistoryListItem*>(pDispItem);
    cHistoryListInfo* pinfo = static_cast<cHistoryListInfo*>(pListItem);
    if (pinfo == nullptr || pdisp == nullptr) {
        return;
    }
    pdisp->mpInstBase->setVisible(true);
    pdisp->mpInstBase->setExecute(true);
    pdisp->mpInstBase->setPositionY(mHistoryListBaseY + Index * mHistoryListOffsetY);
    if (pinfo->mpItem == nullptr) {
        return;
    }
    if (pdisp->mpObjDate != nullptr) {
        cGUIUtility::makeDateString(pinfo->mDate, pinfo->mTmpDate);
        setObjectMessage(pdisp->mpObjDate, pinfo->mTmpDate.ptr(), 0, false);
    }
    if (pdisp->mpObjItemName != nullptr) {
        setObjectMessage(pdisp->mpObjItemName, pinfo->mTmpItemName.ptr(), 0, false);
    }
    if (pdisp->mpObjCharacterName != nullptr) {
        setObjectMessage(pdisp->mpObjCharacterName, pinfo->mTmpCharaName.ptr(), 0, false);
    }
}

void uGUIPSStore::updateHistoryItemHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase == nullptr) {
        return;
    }
    pDispItem->mpInstBase->setVisible(false);
    pDispItem->mpInstBase->setExecute(false);
}

void uGUIPSStore::setupHistoryScrollInfo() {
    mHistoryScrlList.clear();
    mHistoryScrlList.clearInfo();
    DLCLineupHistoryVec* pHisotryItems = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDLCLineupHistorys();
    mHistoryItemNum = static_cast<s32>(pHisotryItems->length());
    if (mHistoryItemNum > 15) {
        mHistoryItemNum = 15;
    }
    setNoticeNum();
    if (mHistoryItemNum == 0) {
        if (mpNoListMessage) {
            mpNoListMessage->setVisible(true);
        }
        mHistoryScrlList.clear();
        mpHistoryScrollBar->setVisible(false);
        return;
    }
    if (mpNoListMessage) {
        mpNoListMessage->setVisible(false);
    }
    if (mHistoryItemNum <= 15) {
        mpHistoryScrollBar->setVisible(false);
    }
    for (s32 i = 0; i < mHistoryItemNum; i++) {
        cHistoryListInfo* pListInfo = new (16u) cHistoryListInfo();
        pListInfo->mTmpItemName = pHisotryItems->at(i)->m_wstrDLCLineupName;
        pListInfo->mDate = pHisotryItems->at(i)->m_llUsedDate;
        cGUIUtility::makeCharName(pListInfo->mTmpCharaName, nGUIExt::NAME_TYPE_FULL_FULL, pHisotryItems->at(i)->m_wstrCharFirstName, pHisotryItems->at(i)->m_wstrCharLastName, "");
        pListInfo->mTopPos = mHistoryListBaseY + mHistoryListOffsetY * i;
        pListInfo->mBottomPos = pListInfo->mTopPos + mHistoryListOffsetY;
        mHistoryScrlList.addInfo(pListInfo);
    }
    cGUIInstAnimation* pInstMask = static_cast<cGUIInstAnimation*>(getInstance(59, false));
    if (pInstMask) {
        mHistoryScrlList.setupList(pInstMask, 2, 3, 4, 0, 0.0f, true);
        mHistoryScrlList.setFocus(false);
        cControl* pCtrl = mHistoryScrlList.getCtrl();
        if (pCtrl) {
            pCtrl->setMessageEvent(&uGUIPSStore::evCtrlListLClick, nGUIExt::MOUSE_LCLICK, nullptr);
        }
    }
}

bool uGUIPSStore::requestServerStationList() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqDLCLineupBoughts();
    return true;
}

void uGUIPSStore::initStationCallback() {
    MtTypedArray<CDataDLCLineupBought>* pStationItems = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDLCLineupBoughts();
    if (pStationItems != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mIsNoUseDLC = pStationItems->::MtArray::mLength != 0;
        mIsGetStationItems = true;
        cGUIInstAnimation* t0 = mpStationScrollBar;
        cGUIInstance* t1 = getInstance(27u, false);
        cGUIObject* t2 = getObjectFromId(25u, 3u);
        mStationScrlList.mpOwner = static_cast<uGUIBase*>(this);
        mStationScrlList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&::uGUIPSStore::updateStationItemDisp);
        mStationScrlList.mpHideFunc = static_cast<cScrollList::HideFunc>(&::uGUIPSStore::updateStationItemHide);
        mStationScrlList.mBar.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t0), t2);
        mStationScrlList.mpInstNullScroll = static_cast<cGUIInstNull*>(t1);
        if (t0 != nullptr) {
            t0->setVisible(false);
        }
        setupStationScrollInfo();
        setFlow(static_cast<s32>(mDlcFlow));
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerStationList);
            mServerCommandStatusRsv = 488;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initStationCallback);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerStationList);
            mServerCommandStatus = 488;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initStationCallback);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

bool uGUIPSStore::requestServerHistoryList() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqDLCLineupHistorys();
    return true;
}

void uGUIPSStore::initHisotryCallback() {
    MtTypedArray<CDataDLCLineupHistory>* pHisotryItems = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDLCLineupHistorys();
    if (pHisotryItems != nullptr) {
        mIsGetHistoryItems = true;
        cGUIInstAnimation* t0 = mpHistoryScrollBar;
        cGUIInstance* t1 = getInstance(60u, false);
        cGUIObject* t2 = getObjectFromId(59u, 3u);
        mHistoryScrlList.mpOwner = static_cast<uGUIBase*>(this);
        mHistoryScrlList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&::uGUIPSStore::updateHistoryItemDisp);
        mHistoryScrlList.mpHideFunc = static_cast<cScrollList::HideFunc>(&::uGUIPSStore::updateHistoryItemHide);
        mHistoryScrlList.mBar.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t0), t2);
        mHistoryScrlList.mpInstNullScroll = static_cast<cGUIInstNull*>(t1);
        if (t0 != nullptr) {
            t0->setVisible(false);
        }
        setupHistoryScrollInfo();
        setFlow(static_cast<s32>(mDlcFlow));
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerStationList);
            mServerCommandStatusRsv = 488;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initStationCallback);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPSStore::requestServerStationList);
            mServerCommandStatus = 488;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPSStore::initStationCallback);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

bool uGUIPSStore::requestServerUseItem() {
    if (mpReqItemInfo != nullptr) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqDLCLineupUse(mpReqItemInfo->mItemID);
    }
    return true;
}

void uGUIPSStore::itemUseCallback() {
    initRequestCallback();
    adjustList();
    resetButtonSequence();
    if (mStationItemNum != 0) {
        if (mReqItemPos >= mStationItemNum) {
            mReqItemPos = mStationItemNum - 1;
        }
        mStationScrlList.setListPos(mReqItemPos, false);
        adjustStationItem();
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 15), 0, mAnnounceStr.ptr(), nullptr, 0, 0, true);
    sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 15), 20, nullptr, true, mAnnounceStr.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    mpReqItemInfo = nullptr;
    mReqItemPos = -1;
    mIsGetHistoryItems = false;
    setFlow(0);
}

void uGUIPSStore::initRequestCallback() {
    cGUIInstAnimation* t0 = mpStationScrollBar;
    cGUIInstance* t1 = getInstance(27u, false);
    cGUIObject* t2 = getObjectFromId(25u, 3u);
    mStationScrlList.mpOwner = static_cast<uGUIBase*>(this);
    mStationScrlList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&::uGUIPSStore::updateStationItemDisp);
    mStationScrlList.mpHideFunc = static_cast<cScrollList::HideFunc>(&::uGUIPSStore::updateStationItemHide);
    mStationScrlList.mBar.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t0), t2);
    mStationScrlList.mpInstNullScroll = static_cast<cGUIInstNull*>(t1);
    if (t0 != nullptr) {
        t0->setVisible(false);
        setupStationScrollInfo();
        cGUIInstAnimation* t3 = mpHistoryScrollBar;
        cGUIInstance* t4 = getInstance(60u, false);
        cGUIObject* t5 = getObjectFromId(59u, 3u);
        mHistoryScrlList.mpOwner = static_cast<uGUIBase*>(this);
        mHistoryScrlList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&::uGUIPSStore::updateHistoryItemDisp);
        mHistoryScrlList.mpHideFunc = static_cast<cScrollList::HideFunc>(&::uGUIPSStore::updateHistoryItemHide);
        mHistoryScrlList.mBar.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t5);
        mHistoryScrlList.mpInstNullScroll = static_cast<cGUIInstNull*>(t4);
        if (t3 != nullptr) {
            t3->setVisible(false);
        }
        setupHistoryScrollInfo();
    } else {
        setupStationScrollInfo();
        cGUIInstAnimation* t3 = mpHistoryScrollBar;
        cGUIInstance* t4 = getInstance(60u, false);
        cGUIObject* t5 = getObjectFromId(59u, 3u);
        mHistoryScrlList.mpOwner = static_cast<uGUIBase*>(this);
        mHistoryScrlList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&::uGUIPSStore::updateHistoryItemDisp);
        mHistoryScrlList.mpHideFunc = static_cast<cScrollList::HideFunc>(&::uGUIPSStore::updateHistoryItemHide);
        mHistoryScrlList.mBar.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t5);
        mHistoryScrlList.mpInstNullScroll = static_cast<cGUIInstNull*>(t4);
        if (t3 != nullptr) {
            t3->setVisible(false);
        }
        setupHistoryScrollInfo();
    }
}

void uGUIPSStore::setupItemUseDialog() {
    s32 v0_0;
    if (mStationScrlList.mpVCtrl == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mStationScrlList.mpVCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v0_0) < mStationScrlList.mInfoArray.mLength) {
        MtObject* v1_7 = mStationScrlList.mInfoArray.getBuffer()[v0_0];
        if (v1_7 != nullptr) {
            if (mpGUIDialog != nullptr) {
                mpGUIDialog->kill();
                mpGUIDialog = nullptr;
            }
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpGUIDialog = t0) != nullptr) {
                t0->mMode = 2;
                t0->mMsgAnalyzeAutoClear = false;
                cStationListInfo* pInfo = static_cast<cStationListInfo*>(v1_7);
                t0->setMsgAnalyzerWork(0u, pInfo->mpItemName);
                uGUISystemMsg* t1 = mpGUIDialog;
                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 17u), -1);
                uGUISystemMsg* t2 = mpGUIDialog;
                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 13u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t3 = mpGUIDialog;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 14u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUIDialog->setDefaultChoicePos(1, -1);
                mpGUIDialog->setCancelChoicePos(1, -1);
                mpGUIDialog->mPointerPosPrio = 8;
                sUnit* t4 = sUnit::getInstance();
                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIDialog), getUnitGroup());
                mpGUIDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            }
        }
    }
}

void uGUIPSStore::useItem() {
    cStationListInfo* pInfo = static_cast<cStationListInfo*>(mStationScrlList.getInfo(mStationScrlList.getCurrentPos()));
    if (pInfo != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
        mAnnounceStr = pInfo->mpItemName;
        mpReqItemInfo = pInfo;
        mReqItemPos = mStationScrlList.getCurrentPos();
        setButtonSequence(mReqItemPos, 5u);
        requestServer(REQ_FLAG_ITEM_USE);
    }
}

void uGUIPSStore::psstoreEventShiftStation() {
    if (mStationItemNum != 0) {
        s32 posIndex = mCategoryCtrlMgr.getCurrentPos(0u);
        if (static_cast<unsigned int>(posIndex) <= 1) {
            if (mCategoryItem[posIndex].pInst != nullptr) {
                mCategoryItem[posIndex].pInst->setSequenceId(5u);
            }
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
        setFlow(0);
        if (mStationScrlList.getCtrl() != nullptr) {
            if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.mIsMouseMode) {
                mStationScrlList.setListPos(static_cast<u32>(mStationScrlList.getCtrl()->getCurrentPos()), false);
            }
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
    }
}

void uGUIPSStore::psstoreEventShiftHistory() {
    if (mHistoryItemNum != 0) {
        s32 posIndex = mCategoryCtrlMgr.getCurrentPos(0u);
        if (static_cast<unsigned int>(posIndex) <= 1) {
            if (mCategoryItem[posIndex].pInst != nullptr) {
                mCategoryItem[posIndex].pInst->setSequenceId(5u);
            }
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
        setFlow(1);
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.mIsMouseMode) {
            if (mHistoryScrlList.getCtrl() != nullptr) {
                mHistoryScrlList.setListPos(static_cast<u32>(mHistoryScrlList.getCtrl()->getCurrentPos()), false);
            }
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
    }
}

const MtDTI& uGUIPSStore::getDTI() const {
    return uGUIPSStore::DTI;
}

const MtDTI& uGUIPSStore::cHistoryListInfo::getDTI() const {
    return uGUIPSStore::cHistoryListInfo::DTI;
}

const MtDTI& uGUIPSStore::cHistoryListItem::getDTI() const {
    return uGUIPSStore::cHistoryListItem::DTI;
}

const MtDTI& uGUIPSStore::cStationListInfo::getDTI() const {
    return uGUIPSStore::cStationListInfo::DTI;
}

const MtDTI& uGUIPSStore::cStationListItem::getDTI() const {
    return uGUIPSStore::cStationListItem::DTI;
}

inline uGUIPSStore::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPSStore::MyDTI uGUIPSStore::DTI("uGUIPSStore", &::uGUIBase::DTI, 18304ul, 0u, 0u);

inline uGUIPSStore::cStationListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPSStore::cStationListItem::MyDTI uGUIPSStore::cStationListItem::DTI("uGUIPSStore::cStationListItem", &::uGUIBase::cScrollListItemBase::DTI, 136ul, 0u, 0u);

inline uGUIPSStore::cStationListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPSStore::cStationListInfo::MyDTI uGUIPSStore::cStationListInfo::DTI("uGUIPSStore::cStationListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

inline uGUIPSStore::cHistoryListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPSStore::cHistoryListItem::MyDTI uGUIPSStore::cHistoryListItem::DTI("uGUIPSStore::cHistoryListItem", &::uGUIBase::cScrollListItemBase::DTI, 120ul, 0u, 0u);

inline uGUIPSStore::cHistoryListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPSStore::cHistoryListInfo::MyDTI uGUIPSStore::cHistoryListInfo::DTI("uGUIPSStore::cHistoryListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 88ul, 0u, 0u);

