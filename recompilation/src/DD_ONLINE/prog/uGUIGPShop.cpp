// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGPShop.h"
#include "Protocol/PacketData/Common.h"
#include "../../generated/shared/Error.h"
#include "Protocol/PacketData/GP.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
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
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGPConfirm.h"
#include "uGUIGPShopDialog.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIGPShop::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop;
}

void* uGUIGPShop::operator new(size_t sz, u32 align) {
    return uGUIGPShop::getAllocator()->memAlloc(sz, align, uGUIGPShop::DTI.getID());
}

MtObject* uGUIGPShop::cScrollShopItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollShopItemList;
}

MtObject* uGUIGPShop::cScrollShopDispList::MyDTI::newInstance() const {
    return new (16u) cScrollShopDispList;
}

MtObject* uGUIGPShop::cScrollChargeItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollChargeItemList;
}

MtObject* uGUIGPShop::cScrollChargeDispList::MyDTI::newInstance() const {
    return new (16u) cScrollChargeDispList;
}

MtObject* uGUIGPShop::cScrollStatusDispBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIGPShop::cScrollTicketItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollTicketItemList;
}

MtObject* uGUIGPShop::cScrollTicketDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollTicketDispList;
}

MtObject* uGUIGPShop::cScrollStatusItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollStatusItemList;
}

MtObject* uGUIGPShop::cScrollStatusDispList::MyDTI::newInstance() const {
    return new (16u) cScrollStatusDispList;
}

MtObject* uGUIGPShop::cScrollHistoryItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollHistoryItemList;
}

MtObject* uGUIGPShop::cScrollHistoryDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollHistoryDispList;
}

MtObject* uGUIGPShop::cScrollCOGItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollCOGItemList;
}

MtObject* uGUIGPShop::cScrollCOGDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShop::cScrollCOGDispList;
}

uGUIGPShop::~uGUIGPShop() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGPDialog != nullptr) {
        mpGPDialog->exitGUI();
    }
    mpGPDialog = nullptr;
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->exitGUI();
    }
    mpGPConfirm = nullptr;
    if (mpDialog != nullptr) {
        mpDialog->exitGUI();
    }
    mpDialog = nullptr;
    if (mpDialog2 != nullptr) {
        mpDialog2->exitGUI();
    }
    mpDialog2 = nullptr;
    for (u32 idx = 0; idx < MENU_LIST_MAX; idx++) {
        mLineup[idx].deleteAll(true);
    }
}

bool uGUIGPShop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPSHOP_GUI"), 129u, 1473837398l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPSHOP_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGPShop::updatePtr() {
    if (mpGPDialog != nullptr) {
        if (!mpGPDialog->isEnable()) {
            mpGPDialog = nullptr;
        }
    }
    if (mpGPConfirm != nullptr) {
        if (!mpGPConfirm->isEnable()) {
            mpGPConfirm = nullptr;
        }
    }
    if (mpDialog == nullptr) {
        return;
    }
    if (mpDialog->isEnable()) {
        return;
    }
    mpDialog = nullptr;
}

void uGUIGPShop::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    mShopControl.setup(static_cast<uGUIBase*>(this));
    mStatusControl.setup(static_cast<uGUIBase*>(this));
    initCommon();
    initShopCommon();
    initShop();
    initCharge();
    initStatusCommon();
    initUsed();
    initNoUse();
    initHistory();
    setupStatusMenu();
    setType(mType);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::initRequestServer);
        mServerCommandStatusRsv = 204;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::initRequestServer);
        mServerCommandStatus = 204;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::initCommon() {
    cGUIInstance* t0 = getInstance(311u, false);
    mpTitleEng = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 2u));
    mpTitleJp = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 3u));
    mGuide.setup(static_cast<uGUIBase*>(this), getInstance(388u, false), 0.0f);
    cGUIInstance* t1 = getInstance(606u, false);
    if ((mpNoList = static_cast<cGUIInstAnimation*>(t1)) != nullptr) {
        t1->setVisible(false);
        cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(mpNoList), 2u);
        if (t2 != nullptr) {
            setObjectMessage(t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        } else {
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        }
    } else {
        cGUIObject* t2 = getObjectFromId(t1, 2u);
        if (t2 != nullptr) {
            setObjectMessage(t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        } else {
            cGUIInstance* t3 = getInstance(622u, false);
            if ((mpNoListUsed = static_cast<cGUIInstAnimation*>(t3)) != nullptr) {
                t3->setVisible(false);
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpNoListUsed), 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            } else {
                cGUIObject* t4 = getObjectFromId(t3, 2u);
                if (t4 != nullptr) {
                    setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 52u), 0u, false);
                }
                mClose.setup(static_cast<uGUIBase*>(this), getInstance(349u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShop::evCtrlStart));
            }
        }
    }
}

void uGUIGPShop::initShopCommon() {
    cGUIInstAnimation* pinst;
    cGUIObjMessage* pmsg;
    getCastInstance(mCharge.pInst, 315u);
    getCastObject(mCharge.pMessage, mCharge.pInst, 5u);
    getCastObject(pmsg, 616u, 2u);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 54u), 0u, false);
    }
    getCastInstance(mpChargeBuy, 313u);
    getCastObject(pmsg, mpChargeBuy, 2u);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u), 0u, false);
    }
    mShopStatus.setup(this, getInstance(601u, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 43u), static_cast<f32>(getVariableInitParamS32FromId(25u)));
    getCastInstance(mShopMenuList[0].pInst, 314u);
    if (mShopMenuList[0].pInst != nullptr) {
        mShopMenuList[0].pInst->setVisible(false);
    }
    getCastObject(mShopMenuList[0].pMessage, mShopMenuList[0].pInst, 2u);
    MtFloat2 size;
    if (mShopMenuList[0].pMessage != nullptr) {
        size = mShopMenuList[0].pMessage->getSize();
    } else {
        size = { 12.0f, 12.0f };
    }
    mShopMenuCursor.setup(this, getInstance(353u, false), size, size.y);
    mShopMenuCursor.setPointerPosOfs(MtVector2(0.0f, 0.0f));
    mShopMenuCursor.setVisible(false);
    getCastInstance(pinst, 587u);
    if (pinst != nullptr) {
        pinst->setVisible(false);
    }
    mShopControl.addControl(cGUIControlMgr::KIND_VLIST, MGR_ID_ITEM, CONTROL_CATEGORY_GPSHOP, 1u, 0u);
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopCancel, nGUIExt::TRG_CANCEL, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopDecide, nGUIExt::TRG_DECIDE, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopCursorUD, nGUIExt::TRG_UP, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopCursorUD, nGUIExt::TRG_DOWN, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopCursorLR, nGUIExt::TRG_LEFT, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopCursorLR, nGUIExt::TRG_RIGHT, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopToBrowser, nGUIExt::TRG_CHKOUT, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopMenuChangeStatus, nGUIExt::TRG_TOPBTN, static_cast<MtObject*>(nullptr));
    mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlShopMouseClick, nGUIExt::MOUSE_LCLICK, static_cast<MtObject*>(nullptr));
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(this)) {
        mShopControl.setEvent(MGR_ID_ITEM, &uGUIGPShop::evCtrlStart, nGUIExt::TRG_START, static_cast<MtObject*>(nullptr));
    }
}

__attribute__((weak)) void uGUIGPShop::initShop() {
    DDON_STUB("uGUIGPShop::initShop")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initCharge() {
    DDON_STUB("uGUIGPShop::initCharge")
    /* stub */
}

void uGUIGPShop::initStatusCommon() {
    mStatusShop.setup(this, getInstance(602, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 43), static_cast<f32>(getVariableInitParamS32FromId(25)));
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, 623, 2);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 54), 0, false);
    }
    getCastInstance(mStatusMenuList[0].pInst, 471);
    if (mStatusMenuList[0].pInst != nullptr) {
        mStatusMenuList[0].pInst->setVisible(false);
    }
    getCastObject(mStatusMenuList[0].pMessage, mStatusMenuList[0].pInst, 2);
    MtFloat2 size;
    if (mStatusMenuList[0].pMessage != nullptr) {
        size = mStatusMenuList[0].pMessage->getSize();
    } else {
        size = MtFloat2(12.0f, 12.0f);
    }
    mStatusMenuCursor.setup(this, getInstance(469, false), size, size.y);
    mStatusMenuCursor.setPointerPosOfs(MtVector2(0.0f, 0.0f));
    mStatusMenuCursor.setVisible(false);
    cGUIInstAnimation* pinst;
    getCastInstance(pinst, 588);
    if (pinst != nullptr) {
        pinst->setVisible(false);
    }
}

__attribute__((weak)) void uGUIGPShop::initUsed() {
    DDON_STUB("uGUIGPShop::initUsed")
    /* stub */
}

__attribute__((weak)) void uGUIGPShop::initNoUse() {
    DDON_STUB("uGUIGPShop::initNoUse")
    /* stub */
}

void uGUIGPShop::initHistory() {
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, 505, 3);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 18), 0, false);
    }
    getCastObject(pmsg, 610, 2);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 49), 0, false);
    }
    _HistoryList& item = mHistoryList[0].mInst;
    getCastInstance(item.pInst, 459);
    if (item.pInst != nullptr) {
        item.pInst->setVisible(false);
        mHistoryBaseY = item.pInst->getPositionY();
    } else {
        mHistoryBaseY = 0.0f;
    }
    getCastObject(item.pTime, item.pInst, 3);
    getCastObject(item.pItemName, item.pInst, 14);
    getCastObject(item.pNum, item.pInst, 5);
    applyCast(mHistoryList[0].mpInstMouseCollision, item.pInst);
    cGUIInstNull* pnull;
    getCastInstance(pnull, 457);
    for (u32 idx = 1; idx < HISTORY_LIST_MAX; idx++) {
        _HistoryList& list = mHistoryList[idx].mInst;
        applyCast(list.pInst, ManageDuplicate(item.pInst, pnull));
        if (list.pInst != nullptr) {
            getCastObject(list.pTime, list.pInst, 3);
            getCastObject(list.pItemName, list.pInst, 14);
            getCastObject(list.pNum, list.pInst, 5);
            applyCast(mHistoryList[idx].mpInstMouseCollision, list.pInst);
            list.pInst->setExecute(true);
        } else {
            list.pTime = list.pItemName = list.pNum = nullptr;
        }
    }
    cGUIInstance* pInstScrollBar = getInstance(576, false);
    cGUIObject* pObjWheelArea = getObjectFromId(519, 11);
    mHistoryScrollbar.mpOwner = this;
    mHistoryScrollbar.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIGPShop::updateScrollHistoryListDisp);
    mHistoryScrollbar.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIGPShop::updateScrollHistoryListHide);
    mHistoryScrollbar.cScrollCtrl::setup(this, pInstScrollBar, pnull, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (s32 idx = 0; idx < HISTORY_LIST_MAX; idx++) {
        mHistoryScrollbar.addItem(&mHistoryList[idx]);
    }
    mStatusControl.addControl(&mHistoryScrollbar, MGR_ID_HISTORY, CONTROL_CATEGORY_STATUS);
    f32 ofsh = static_cast<f32>(getVariableInitParamU32FromId(10));
    mHistoryOfsH = ofsh;
    f32 curh = static_cast<f32>(getVariableInitParamS32FromId(10));
    MtFloat2 size(450.0f, curh);
    mHistoryScrollbar.setupCursor(getInstance(458, false), size, ofsh);
    mHistoryScrollbar.setFocusCursor(false);
}

void uGUIGPShop::setupStatusMenu() {
    mStatusControl.addControl(cGUIControlMgr::KIND_VLIST, 0, 2, 2, 0);
    mStatusControl.setEvent(0, &uGUIGPShop::evCtrlStatusMenuCancel, nGUIExt::TRG_CANCEL, nullptr);
    mStatusControl.setEvent(0, &uGUIGPShop::evCtrlStatusMenuDecide, nGUIExt::TRG_DECIDE, nullptr);
    mStatusControl.setEvent(0, &uGUIGPShop::evCtrlStatusMenuCursorUD, nGUIExt::TRG_UP, nullptr);
    mStatusControl.setEvent(0, &uGUIGPShop::evCtrlStatusMenuCursorUD, nGUIExt::TRG_DOWN, nullptr);
    mStatusControl.setEvent(0, &uGUIGPShop::evCtrlStatusMenuChangeShop, nGUIExt::TRG_TOPBTN, nullptr);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(this)) {
        mStatusControl.setEvent(0, &uGUIGPShop::evCtrlStart, nGUIExt::TRG_START, nullptr);
    }
    mStatusControl.addChildControl(0, 0, 0, cGUIControlMgr::KIND_VLIST, 1, 3, 0);
    mStatusControl.setEvent(1, &uGUIGPShop::evCtrlStatusMenuCursorUD, nGUIExt::TRG_UP, nullptr);
    mStatusControl.setEvent(1, &uGUIGPShop::evCtrlStatusMenuCursorUD, nGUIExt::TRG_DOWN, nullptr);
    mStatusControl.setEvent(1, &uGUIGPShop::evCtrlStatusMenuMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
    mStatusControl.addChildControl(0, 1, 0, cGUIControlMgr::KIND_VLIST, 2, 1, 0);
    mStatusControl.setEvent(2, &uGUIGPShop::evCtrlStatusMenuMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
    mStatusControl.addMouseTouchListLight(2, mStatusShop.getInstance(), mStatusShop.getMouseOverObject(), 0, 0);
    mStatusMenuNum = 3;
    if (mStatusMenuList[0].pInst) {
        mStatusMenuList[0].pInst->setVisible(true);
        if (mStatusMenuList[0].pMessage) {
            setObjectMessage(mStatusMenuList[0].pMessage, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 19), 0, false);
        }
        mStatusControl.addMouseTouchListLight(1, mStatusMenuList[0].pInst, nullptr, 0, -1);
        cGUIInstNull* pnull = static_cast<cGUIInstNull*>(getInstance(0x1d3, false));
        f32 ofsy = static_cast<f32>(getVariableInitParamS32FromId(3));
        f32 posy = mStatusMenuList[0].pInst->getPositionY();
        for (s32 idx = 1; idx < mStatusMenuNum; idx++) {
            posy += ofsy;
            applyCast(mStatusMenuList[idx].pInst, ManageDuplicate(mStatusMenuList[0].pInst, pnull));
            if (mStatusMenuList[idx].pInst) {
                mStatusMenuList[idx].pInst->setPositionY(posy);
            }
            getCastObject(mStatusMenuList[idx].pMessage, mStatusMenuList[idx].pInst, 2);
            if (mStatusMenuList[idx].pMessage) {
                setObjectMessage(mStatusMenuList[idx].pMessage, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, mCTStatusMenuNameTable[idx]), 0, false);
            }
            mStatusControl.addMouseTouchListLight(1, mStatusMenuList[idx].pInst, nullptr, idx, -1);
        }
    }
}

void uGUIGPShop::setType(u32 Type) {
    mType = Type;
    switch (Type) {
        case 0:
        {
            setPlayingFlow(getFlow(4u), true);
            cGUIObjMessage* t0 = mpTitleEng;
            cGUIObjMessage* t1 = mpTitleJp;
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
            setWindowTitle(t0, t1, t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
            play(0.0f);
            break;
        }
        case 1:
        {
            setPlayingFlow(getFlow(12u), true);
            cGUIObjMessage* t0 = mpTitleEng;
            cGUIObjMessage* t1 = mpTitleJp;
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
            setWindowTitle(t0, t1, t2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
            play(0.0f);
            break;
        }
        case 2:
        {
            setPlayingFlow(getFlow(6u), true);
            cGUIObjMessage* t3 = mpTitleEng;
            cGUIObjMessage* t4 = mpTitleJp;
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t3, t4, t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            break;
        }
        case 3:
        {
            setPlayingFlow(getFlow(9u), true);
            cGUIObjMessage* t3 = mpTitleEng;
            cGUIObjMessage* t4 = mpTitleJp;
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t3, t4, t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            break;
        }
        case 4:
        {
            setPlayingFlow(getFlow(8u), true);
            cGUIObjMessage* t3 = mpTitleEng;
            cGUIObjMessage* t4 = mpTitleJp;
            MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t3, t4, t5, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            break;
        }
        default:
        {
            play(0.0f);
            break;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
}

bool uGUIGPShop::initRequestServer() {
    return sItemManager::getInstance()->reqGetGP() != 2;
}

void uGUIGPShop::initCallBack() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isCOGLogin()) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::capRequestServer);
            mServerCommandStatusRsv = 207;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack2);
            mpServerFailedFuncRsv = static_cast<ServerFailedCallBack>(&::uGUIGPShop::funcErrorGetCAPCallBack);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::capRequestServer);
            mServerCommandStatus = 207;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack2);
            mpServerFailedFunc = static_cast<ServerFailedCallBack>(&::uGUIGPShop::funcErrorGetCAPCallBack);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        mIsGetCAPSuccess = false;
        mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
        updateCAP();
        mChargeScrollbar.setupAllItem();
        updateChargeCursor(false);
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
            mServerCommandStatusRsv = 222;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
            mServerCommandStatus = 222;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

void uGUIGPShop::kill() {
    mHoldBrowserType = 1;
    mReqBrowserType = 0;
    if (mpGPConfirm == nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
    }
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGPDialog != nullptr) {
        mpGPDialog->mEndType = 0;
        mpGPDialog->end();
    }
    mpGPDialog = nullptr;
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->mEndType = 0;
        mpGPConfirm->end();
    }
    mpGPConfirm = nullptr;
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
    }
    mpDialog = nullptr;
    if (mpDialog2 != nullptr) {
        mpDialog2->mEndType = 0;
        mpDialog2->end();
    }
    mpDialog2 = nullptr;
}

void uGUIGPShop::adjustScale() {
    this->uGUIBase::adjustScale();
    if (mpGPConfirm != nullptr) {
        return;
    }
    if (mpGPDialog != nullptr) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isExecBrowser()) {
        return;
    }
    f32 scale = getScaleForDefaultResolution(1.0f);
    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserPos(mBrowserPos.x * scale, mBrowserPos.y * scale);
}

void uGUIGPShop::moveInput() {
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        return;
    }
    if (manageGPDialog()) {
        return;
    }
    if (mIsPageChange) {
        return;
    }
    if (mpGPConfirm == nullptr) {
        if (!mIsCAPChargeBrowserExec) {
            mClose.execute();
            bool t0 = mIsBrowserExec;
            bool t1 = static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser();
            if (!t0) {
                if (t1) {
                    mIsBrowserExec = true;
                    mGuide.setVisible(false);
                } else {
                    switch (mType) {
                        case 0:
                        {
                            mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogShop()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mShopControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogGS()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mIsCAPChargeBrowserExec) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    } else {
                                        mShopControl.moveInput();
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            if (moveDialogUse()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mStatusControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 4:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                            break;
                        }
                    }
                }
            } else {
                if (!t1) {
                    if (mIsBrowserExec) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                    }
                    mIsBrowserExec = false;
                    mGuide.setVisible(true);
                } else {
                    switch (mType) {
                        case 0:
                        {
                            mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogShop()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mShopControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                            if (moveDialogGS()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mIsCAPChargeBrowserExec) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    } else {
                                        mShopControl.moveInput();
                                        if (mIsBrowserExec) {
                                            if (mInputEventId != 0) {
                                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                                mIsBrowserExec = false;
                                                mGuide.setVisible(true);
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            if (moveDialogUse()) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                } else {
                                    mStatusControl.moveInput();
                                    if (mIsBrowserExec) {
                                        if (mInputEventId != 0) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                            mIsBrowserExec = false;
                                            mGuide.setVisible(true);
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 4:
                        {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mStatusControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                            break;
                        }
                    }
                }
            }
        } else {
            switch (mType) {
                case 0:
                {
                    mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                    if (moveDialogShop()) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mShopControl.moveInput();
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        }
                    }
                    break;
                }
                case 1:
                {
                    mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                    if (moveDialogGS()) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        if (mIsCAPChargeBrowserExec) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            } else {
                                mShopControl.moveInput();
                                if (mIsBrowserExec) {
                                    if (mInputEventId != 0) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                        mIsBrowserExec = false;
                                        mGuide.setVisible(true);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 2:
                {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mStatusControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                    break;
                }
                case 3:
                {
                    if (moveDialogUse()) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mStatusControl.moveInput();
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        }
                    }
                    break;
                }
                case 4:
                {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mStatusControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                    break;
                }
                default:
                {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                    break;
                }
            }
        }
    } else {
        switch (mType) {
            case 0:
            {
                mShopScrollbar.mIsAutoUpdateMouseOperation = false;
                if (moveDialogShop()) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    mShopScrollbar.mIsAutoUpdateMouseOperation = true;
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mShopControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                }
                break;
            }
            case 1:
            {
                mChargeScrollbar.mIsAutoUpdateMouseOperation = false;
                if (moveDialogGS()) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    if (mIsCAPChargeBrowserExec) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mChargeScrollbar.mIsAutoUpdateMouseOperation = true;
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        } else {
                            mShopControl.moveInput();
                            if (mIsBrowserExec) {
                                if (mInputEventId != 0) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                    mIsBrowserExec = false;
                                    mGuide.setVisible(true);
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 2:
            {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    mStatusControl.moveInput();
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                }
                break;
            }
            case 3:
            {
                if (moveDialogUse()) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    } else {
                        mStatusControl.moveInput();
                        if (mIsBrowserExec) {
                            if (mInputEventId != 0) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                                mIsBrowserExec = false;
                                mGuide.setVisible(true);
                            }
                        }
                    }
                }
                break;
            }
            case 4:
            {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                } else {
                    mStatusControl.moveInput();
                    if (mIsBrowserExec) {
                        if (mInputEventId != 0) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                            mIsBrowserExec = false;
                            mGuide.setVisible(true);
                        }
                    }
                }
                break;
            }
            default:
            {
                if (mIsBrowserExec) {
                    if (mInputEventId != 0) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
                        mIsBrowserExec = false;
                        mGuide.setVisible(true);
                    }
                }
                break;
            }
        }
    }
}

bool uGUIGPShop::manageGPDialog() {
    uGUIGPShopDialog* v0_1 = mpGPDialog;
    if (v0_1 != nullptr) {
        if (v0_1->mResult != RESULT_EXIT) {
            return true;
        } else {
            uGUIGPShopDialog* v1_4;
            if (!v0_1->isSelectedGSBuy()) {
                v1_4 = v0_1;
            } else {
                setInputEvent(69u);
                v1_4 = mpGPDialog;
            }
            if (v1_4 != nullptr) {
                v1_4->mEndType = 0;
                v1_4->end();
            }
            mpGPDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            mIsBrowserExec = false;
            mGuide.setVisible(true);
        }
    }
    return false;
}

bool uGUIGPShop::moveDialogShop() {
    if (mpGPConfirm != nullptr) {
        if (mpGPConfirm->mResult == RESULT_EXIT) {
            if (mpGPConfirm->isPushOK()) {
                const CDataGPShopDisplayLineup* pitem = getItemInfo();
                if (pitem != nullptr) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->saveString(1, pitem->m_wstrName, pitem->m_unCategory);
                    if (mpServerRequestFunc != static_cast<ServerRequestFunc>(0)) {
                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::buyRequestServer);
                        mServerCommandStatusRsv = cNetGameServer::COM_GP_SHOP_BUY_REQ;
                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::buyCallBack);
                        mpServerFailedFuncRsv = nullptr;
                    } else {
                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::buyRequestServer);
                        mServerCommandStatus = cNetGameServer::COM_GP_SHOP_BUY_REQ;
                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::buyCallBack);
                        mpServerFailedFunc = nullptr;
                        mServerRno = 0;
                        mServerResult = 0;
                    }
                }
            }
            if (mpGPConfirm != nullptr) {
                mpGPConfirm->exitGUI();
            }
            mpGPConfirm = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            setMyWindowStatusForBrowserExec(false);
        }
        return true;
    }
    if (mpDialog != nullptr) {
        if (mpDialog->mResult == RESULT_EXIT) {
            const CDataGPShopDisplayLineup* pitem = getItemInfo();
            if (pitem != nullptr && pitem->m_unCategory == 1) {
                mIsUsedRequest = false;
                mIsNoUseRequest = false;
                mIsHistoryRequest = false;
                if (mpDialog->getChoicePos(-1) == 0) {
                    if (mpServerRequestFunc != static_cast<ServerRequestFunc>(0)) {
                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::use2RequestServer);
                        mServerCommandStatusRsv = cNetGameServer::COM_GP_COURSE_USE_FROM_AVAILABLE;
                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::useCallBack2);
                        mpServerFailedFuncRsv = nullptr;
                    } else {
                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::use2RequestServer);
                        mServerCommandStatus = cNetGameServer::COM_GP_COURSE_USE_FROM_AVAILABLE;
                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::useCallBack2);
                        mpServerFailedFunc = nullptr;
                        mServerRno = 0;
                        mServerResult = 0;
                    }
                } else {
                    setDetail(true);
                    updateLineupForBuy();
                }
            }
            if (mpDialog != nullptr) {
                mpDialog->exitGUI();
            }
            mpDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            setMyWindowStatusForBrowserExec(false);
        }
        return true;
    }
    if (mpDialog2 != nullptr) {
        if (mpDialog2->mResult == RESULT_EXIT) {
            setDetail(true);
            updateLineupForBuy();
            if (mpDialog2 != nullptr) {
                mpDialog2->exitGUI();
            }
            mpDialog2 = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            setMyWindowStatusForBrowserExec(false);
        }
        return true;
    }
    return false;
}

bool uGUIGPShop::moveDialogGS() {
    if (mpGPConfirm != nullptr) {
        if (mpGPConfirm->mResult == RESULT_EXIT) {
            if (mpGPConfirm->isPushOK()) {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::buyGoldStoneRequestServer);
                    mServerCommandStatusRsv = 209;
                    mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::buyGSCallBack);
                    mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                } else {
                    mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::buyGoldStoneRequestServer);
                    mServerCommandStatus = 209;
                    mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::buyGSCallBack);
                    mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    mServerRno = 0;
                    mServerResult = 0;
                }
            }
            mpGPConfirm->mEndType = 0;
            mpGPConfirm->end();
            mpGPConfirm = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            mIsBrowserExec = false;
            mGuide.setVisible(true);
        }
        return true;
    } else {
        return false;
    }
}

bool uGUIGPShop::moveDialogUse() {
    if (mpDialog != nullptr) {
        if (mpDialog->mResult == RESULT_EXIT) {
            if (mpDialog->getChoicePos(-1) == 0) {
                if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                    mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::useRequestServer);
                    mServerCommandStatusRsv = 218;
                    mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::useCallBack);
                    mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                } else {
                    mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::useRequestServer);
                    mServerCommandStatus = 218;
                    mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::useCallBack);
                    mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                    mServerRno = 0;
                    mServerResult = 0;
                }
            }
            if (mpDialog != nullptr) {
                mpDialog->mEndType = 0;
                mpDialog->end();
            }
            mpDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mIsBrowserExec) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserActive(false);
            }
            mIsBrowserExec = false;
            mGuide.setVisible(true);
        }
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUIGPShop::moveEvent() {
    DDON_STUB("uGUIGPShop::moveEvent")
    /* stub */
}

void uGUIGPShop::updateUsedButton(bool IsOperate) {
    for (u32 idx = 0; idx < 8; idx++) {
        if (mUsedList[idx].mIndex == mStatusControl.getCurrentPos(3)) {
            setButtonSequence(IsOperate, mUsedList[idx].mInst, mUsedCursorX);
            break;
        }
    }
}

void uGUIGPShop::updateUsedCursor(bool IsOperate) {
    s32 instno = getUsedListInstNo();
    if (mUsedCursorX < 0 && instno >= 0) {
        mUsedCursorX = BUTTON_DETAIL;
    } else if (mUsedCursorX >= 0 && instno < 0) {
        mUsedCursorX = -1;
    }
    for (u32 idx = 0; idx < USED_LIST_MAX; idx++) {
        if (mUsedList[idx].mInst.pPlate != nullptr) {
            mUsedList[idx].mInst.pPlate->setSequenceId(6);
        }
        setButtonSequence(false, mUsedList[idx].mInst, mUsedCursorX);
    }
    mUsedCursor.setVisible(false);
    if (!IsOperate) {
        return;
    }
    if (instno < 0) {
        for (u32 idx = 0; idx < TICKET_LIST_MAX; idx++) {
            if (mTicketList[idx].mIndex == mStatusControl.getCurrentPos(MGR_ID_USED)) {
                if (mTicketList[idx].mpInst != nullptr) {
                    mUsedCursor.setPosTargetY(mTicketList[idx].mpInst->getPosition().y, false);
                }
                mUsedCursor.setVisible(true);
                break;
            }
        }
    } else {
        _ShopList& item = mUsedList[instno].mInst;
        if (item.pPlate != nullptr) {
            item.pPlate->setSequenceId(5);
        }
        setButtonSequence(true, item, mUsedCursorX);
        if (item.pNull != nullptr) {
            mUsedCursor.setPosTargetY(item.pNull->getPosition().y, false);
        }
    }
}

void uGUIGPShop::updateNoUseButton(bool IsOperate) {
    for (u32 idx = 0; idx < 8; idx++) {
        if (mNoUseList[idx].mIndex == mStatusControl.getCurrentPos(4)) {
            setButtonSequence(IsOperate, mNoUseList[idx].mInst, mNoUseCursorX);
            break;
        }
    }
}

void uGUIGPShop::setUseItemDialog() {
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
        if (ppacket != nullptr) {
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpDialog = t0) != nullptr) {
                t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t0->mPointerPrioRange = 1;
                s32 t1 = mStatusControl.getCurrentPos(4u);
                t0->setMsgAnalyzeWorkText(0u, static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(t1)])->m_wstrName.ptr(), -1);
                uGUISystemMsg* t2 = mpDialog;
                t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), -1);
                mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
                mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t3 = mpDialog;
                t3->mMode = 2;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t4 = mpDialog;
                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpDialog->setDefaultChoicePos(1, -1);
                mpDialog->setCancelChoicePos(1, -1);
                sUnit* t5 = sUnit::getInstance();
                t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
            }
        }
    } else {
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
        if (ppacket != nullptr) {
            uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpDialog = t0) != nullptr) {
                t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t0->mPointerPrioRange = 1;
                s32 t1 = mStatusControl.getCurrentPos(4u);
                t0->setMsgAnalyzeWorkText(0u, static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(t1)])->m_wstrName.ptr(), -1);
                uGUISystemMsg* t2 = mpDialog;
                t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), -1);
                mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
                mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t3 = mpDialog;
                t3->mMode = 2;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t4 = mpDialog;
                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpDialog->setDefaultChoicePos(1, -1);
                mpDialog->setCancelChoicePos(1, -1);
                sUnit* t5 = sUnit::getInstance();
                t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
            }
        }
    }
}

__attribute__((weak)) void uGUIGPShop::updateNoUseCursor(bool IsOperate) {
    DDON_STUB("uGUIGPShop::updateNoUseCursor")
    /* stub */
}

void uGUIGPShop::shiftHistoryList() {
    setMenuCursorSequence(mStatusMenuList[STATUSMENU_HISTORY].pInst);
    setKeyStatus(MODE_CONTENTS);
    updateHistoryCursor(true);
}

void uGUIGPShop::updateShopMenuCursor() {
    for (s32 idx = 0; idx < mShopMenuNum; idx++) {
        if (mShopMenuList[idx].pInst != nullptr) {
            mShopMenuList[idx].pInst->setVisible(true);
            mShopMenuList[idx].pInst->setExecute(true);
        }
    }
    for (s32 idx = 0; idx < mShopMenuNum; idx++) {
        if (mShopMenuList[idx].pInst != nullptr) {
            mShopMenuList[idx].pInst->setSequenceId(1);
        }
    }
    if (mpChargeBuy != nullptr) {
        mpChargeBuy->setSequenceId(1);
    }
    mShopStatus.setFocus(false);
    cGUIInstAnimation* pinst = nullptr;
    bool oldvisible = mShopMenuCursor.isVisible();
    f32 ofsy = 0.0f;
    s32 cur = mShopControl.getCurrentPos(MGR_ID_MENU);
    if (cur == SHOPMENU_LIST_MENU) {
        mShopMenuCursor.setVisible(true);
        pinst = mShopMenuList[mShopControl.getCurrentPos(MGR_ID_MENU_MENU)].pInst;
    } else if (cur == SHOPMENU_LIST_GP) {
        mShopMenuCursor.setVisible(true);
        pinst = mpChargeBuy;
        ofsy = -10.0f;
    } else {
        mShopMenuCursor.setVisible(false);
        mShopStatus.setFocus(true);
        pinst = mShopStatus.getInstance();
    }
    if (pinst != nullptr) {
        pinst->setSequenceId(4);
        mShopMenuCursor.setPosTargetY(ofsy + pinst->getPosition().y, !oldvisible);
    }
}

void uGUIGPShop::changeShopMenu() {
    s32 t0 = mShopControl.getCurrentPos(0u);
    if (t0 == 1) {
        mType = 0;
        setPlayingFlow(getFlow(4u), true);
        cGUIObjMessage* t1 = mpTitleEng;
        cGUIObjMessage* t2 = mpTitleJp;
        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
        setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
        play(0.0f);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
        startType();
    } else {
        if (t0 == 0) {
            mType = 1;
            setPlayingFlow(getFlow(12u), true);
            cGUIObjMessage* t1 = mpTitleEng;
            cGUIObjMessage* t2 = mpTitleJp;
            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u);
            setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
            play(0.0f);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
            startType();
        } else {
            mGuide.clearGuide();
            mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
            mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
            mReqBrowserType = 1;
        }
    }
}

void uGUIGPShop::updateStatusMenuCursor() {
    for (s32 idx = 0; idx < mStatusMenuNum; idx++) {
        if (mStatusMenuList[idx].pInst != nullptr) {
            mStatusMenuList[idx].pInst->setVisible(true);
            mStatusMenuList[idx].pInst->setExecute(true);
        }
    }
    for (s32 idx = 0; idx < mStatusMenuNum; idx++) {
        if (mStatusMenuList[idx].pInst != nullptr) {
            mStatusMenuList[idx].pInst->setSequenceId(1);
        }
    }
    mStatusShop.setFocus(false);
    cGUIInstAnimation* pinst = nullptr;
    bool oldvisible = mStatusMenuCursor.isVisible();
    if (mStatusControl.getCurrentPos(MGR_ID_MENU2) == STATUSMENU_LIST_MENU) {
        mStatusMenuCursor.setVisible(true);
        pinst = mStatusMenuList[mStatusControl.getCurrentPos(MGR_ID_MENU2_MENU)].pInst;
    } else {
        mStatusMenuCursor.setVisible(false);
        mStatusShop.setFocus(true);
        pinst = mStatusShop.getInstance();
    }
    if (pinst != nullptr) {
        mStatusMenuCursor.setPosTargetY(pinst->getPositionY(), !oldvisible);
    }
}

void uGUIGPShop::changeStatusList() {
    if (mStatusControl.getCurrentPos(0u) == 0) {
        s32 t0 = mStatusControl.getCurrentPos(1u);
        if (t0 != 2) {
            if (t0 == 1) {
                mType = 3;
                setPlayingFlow(getFlow(9u), true);
                cGUIObjMessage* t1 = mpTitleEng;
                cGUIObjMessage* t2 = mpTitleJp;
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
                setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
                play(0.0f);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
                startType();
                mReqBrowserType = 1;
                mHoldBrowserType = 0;
                mIsCAPChargeBrowserExec = false;
            } else {
                if (t0 == 0) {
                    mType = 2;
                    setPlayingFlow(getFlow(6u), true);
                    cGUIObjMessage* t1 = mpTitleEng;
                    cGUIObjMessage* t2 = mpTitleJp;
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
                    setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
                    play(0.0f);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
                    startType();
                    mReqBrowserType = 1;
                    mHoldBrowserType = 0;
                    mIsCAPChargeBrowserExec = false;
                } else {
                    mReqBrowserType = 1;
                    mHoldBrowserType = 0;
                    mIsCAPChargeBrowserExec = false;
                }
            }
        } else {
            mType = 4;
            setPlayingFlow(getFlow(8u), true);
            cGUIObjMessage* t1 = mpTitleEng;
            cGUIObjMessage* t2 = mpTitleJp;
            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
            setWindowTitle(t1, t2, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 48u));
            play(0.0f);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShop::updateWait);
            startType();
            mReqBrowserType = 1;
            mHoldBrowserType = 0;
            mIsCAPChargeBrowserExec = false;
        }
    } else {
        mReqBrowserType = 1;
        mHoldBrowserType = 0;
        mIsCAPChargeBrowserExec = false;
    }
}

__attribute__((weak)) void uGUIGPShop::startType() {
    DDON_STUB("uGUIGPShop::startType")
    /* stub */
}

void uGUIGPShop::shiftShopList() {
    setKeyStatus(1u);
    updateShopCursor(true);
    updateShopButton(true);
    cGUIInstAnimation* t0 = mShopMenuList[mShopControl.getCurrentPos(2u)].pInst;
    if (mShopMenuCursor.mpInstance != nullptr) {
        mShopMenuCursor.mpInstance->setVisible(false);
    }
    if (mStatusMenuCursor.mpInstance != nullptr) {
        mStatusMenuCursor.mpInstance->setVisible(false);
    }
    if (t0 != nullptr) {
        t0->setSequenceId(5u);
    }
    mIsBrowserLowPriority = true;
}

void uGUIGPShop::updateShopCursor(bool IsOperate) {
    for (u32 idx = 0; idx < 9; idx++) {
        if (mShopItem[idx].mInst.pPlate != nullptr) {
            mShopItem[idx].mInst.pPlate->setSequenceId(6);
        }
        setButtonSequence(false, mShopItem[idx].mInst, mShopCursorX);
    }
    if (IsOperate) {
        mShopScrollbar.setListPos(mShopControl.getCurrentPos(4), false);
        s32 idx = getShopCursorInstNo();
        if (idx >= 0) {
            if (mShopItem[idx].mInst.pPlate != nullptr) {
                mShopItem[idx].mInst.pPlate->setSequenceId(5);
            }
            updateShopButton(true);
        }
        setDetail(true);
    } else {
        setDetail(false);
    }
}

void uGUIGPShop::setBuyItemDialog() {
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->exitGUI();
    }
    mpGPConfirm = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return;
    }
    switch (pitem->m_unCategory) {
    case 1:
    case 2:
        checkBuyCallBack();
        break;
    case 8:
    case 9:
        checkBuyCallBack();
        break;
    case 3:
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyPawnRequestServer);
            mServerCommandStatusRsv = 232;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawn);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyPawnRequestServer);
            mServerCommandStatus = 232;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawn);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
        break;
    case 7:
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyVoiceRequestServer);
            mServerCommandStatusRsv = 233;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawnVoice);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::checkBuyVoiceRequestServer);
            mServerCommandStatus = 233;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::checkBuyCallBackPawnVoice);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
        break;
    }
}

void uGUIGPShop::updateShopButton(bool IsOperate) {
    s32 v0_0 = mShopControl.getCurrentPos(4u);
    int i0_1 = 0;
    for (s32* v0_2 = &mShopItem[0].mIndex; i0_1 <= 8; i0_1 = i0_1 + 1, v0_2 += 54) {
        if ((*v0_2) == v0_0) {
            if (i0_1 > -1) {
                s32 t0 = mShopCursorX;
                setButtonSequenceCore(mShopItem[i0_1].mInst.pBuyButton, IsOperate, t0 == 0, mShopItem[i0_1].mInst.isEnable);
                if (mShopItem[i0_1].mInst.pDetailButton != nullptr) {
                    if (mType == 2) {
                        if (t0 == 0) {
                            mShopItem[i0_1].mInst.pDetailButton->setSequenceId(7u);
                        } else {
                            if (IsOperate) {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(4u);
                            } else {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(1u);
                            }
                        }
                    } else {
                        if (IsOperate) {
                            if (t0 != 0) {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(4u);
                            } else {
                                mShopItem[i0_1].mInst.pDetailButton->setSequenceId(6u);
                            }
                        } else {
                            mShopItem[i0_1].mInst.pDetailButton->setSequenceId(1u);
                        }
                    }
                }
            }
            return;
        }
    }
}

void uGUIGPShop::setKeyStatus(u32 Mode) {
    mMode = Mode;
    switch (mType) {
        case 0:
        {
            mShopControl.setFocus(0u, true);
            mShopControl.setFocus(4u, true);
            mShopControl.setFocus(5u, false);
            if (Mode != 0) {
                mShopControl.disablePadControl(0u);
                mShopControl.enablePadControl(4u);
            } else {
                mShopControl.enablePadControl(0u);
                mShopControl.disablePadControl(4u);
            }
            break;
        }
        case 1:
        {
            mShopControl.setFocus(0u, true);
            mShopControl.setFocus(5u, true);
            mShopControl.setFocus(4u, false);
            if (Mode != 0) {
                mShopControl.disablePadControl(0u);
                mShopControl.enablePadControl(5u);
            } else {
                mShopControl.enablePadControl(0u);
                mShopControl.disablePadControl(5u);
            }
            break;
        }
        case 2:
        {
            mStatusControl.setFocus(0u, true);
            mStatusControl.setFocus(3u, true);
            mStatusControl.setFocus(4u, false);
            mStatusControl.setFocus(5u, false);
            if (Mode != 0) {
                mStatusControl.disablePadControl(0u);
                mStatusControl.enablePadControl(3u);
            } else {
                mStatusControl.enablePadControl(0u);
                mStatusControl.disablePadControl(3u);
            }
            break;
        }
        case 3:
        {
            mStatusControl.setFocus(0u, true);
            mStatusControl.setFocus(3u, false);
            mStatusControl.setFocus(4u, true);
            mStatusControl.setFocus(5u, false);
            if (Mode != 0) {
                mStatusControl.disablePadControl(0u);
                mStatusControl.enablePadControl(4u);
            } else {
                mStatusControl.enablePadControl(0u);
                mStatusControl.disablePadControl(4u);
            }
            break;
        }
        case 4:
        {
            mStatusControl.setFocus(0u, true);
            mStatusControl.setFocus(3u, false);
            mStatusControl.setFocus(4u, false);
            mStatusControl.setFocus(5u, true);
            if (Mode != 0) {
                mStatusControl.disablePadControl(0u);
                mStatusControl.enablePadControl(5u);
            } else {
                mStatusControl.enablePadControl(0u);
                mStatusControl.disablePadControl(5u);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIGPShop::updateChargeCursor(bool IsOperate) {
    for (u32 idx = 0; idx < 7; idx++) {
        if (mChargeItem[idx].mInst.pPlate != nullptr) {
            mChargeItem[idx].mInst.pPlate->setSequenceId(6);
        }
        if (mChargeItem[idx].mInst.pBuyButton != nullptr) {
            if (mChargeItem[idx].mInst.isEnable) {
                mChargeItem[idx].mInst.pBuyButton->setSequenceId(1);
            } else {
                mChargeItem[idx].mInst.pBuyButton->setSequenceId(7);
            }
        }
    }
    if (mpCAPChargeButton != nullptr) {
        if (isPossibleCAPCharge()) {
            mpCAPChargeButton->setSequenceId(1);
        } else {
            mpCAPChargeButton->setSequenceId(7);
        }
    }
    if (IsOperate) {
        if (mShopControl.getCurrentPos(5) == 1) {
            mChargeScrollbar.setListPos(mShopControl.getCurrentPos(7), false);
            s32 idx = getChargeCursorInstNo();
            if (idx >= 0) {
                _ShopList& item = mChargeItem[idx].mInst;
                if (item.pPlate != nullptr) {
                    item.pPlate->setSequenceId(5);
                }
                if (item.pBuyButton != nullptr) {
                    if (item.isEnable) {
                        item.pBuyButton->setSequenceId(4);
                    } else {
                        item.pBuyButton->setSequenceId(1000028);
                    }
                }
            }
        } else if (mpCAPChargeButton != nullptr) {
            if (isPossibleCAPCharge()) {
                mpCAPChargeButton->setSequenceId(0xf425e);
            } else {
                mpCAPChargeButton->setSequenceId(0xf425c);
            }
        }
    }
}

void uGUIGPShop::setBuyGSDialog() {
    if (mpGPConfirm != nullptr) {
        mpGPConfirm->mEndType = 0;
        mpGPConfirm->end();
        mpGPConfirm = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
        if (plist != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            if ((mpGPConfirm = new (16u) uGUIGPConfirm) != nullptr) {
                s32 index = mShopControl.getCurrentPos(7u);
                mpGPConfirm->setGoldStoneInfo(static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unGP, static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unCAP);
                mpGPConfirm->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mpGPConfirm->mPointerPrioRange = 1;
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGPConfirm), getUnitGroup());
            }
        }
    } else {
        mpGPConfirm = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
        if (plist != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
            if ((mpGPConfirm = new (16u) uGUIGPConfirm) != nullptr) {
                s32 index = mShopControl.getCurrentPos(7u);
                mpGPConfirm->setGoldStoneInfo(static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unGP, static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[index])->m_unCAP);
                mpGPConfirm->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                mpGPConfirm->mPointerPrioRange = 1;
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGPConfirm), getUnitGroup());
            }
        }
    }
}

void uGUIGPShop::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
}

void uGUIGPShop::updateShop() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
    manageExecBrowser();
    if (mIsBrowserLowPriority) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLowPriorityBrowser();
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
    }
    mShopMenuCursor.uGUIBase::cReferenceUIVlCursor::update();
    mShopScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
    }
    if (mMode != 1) {
        if (mMode == 0) {
            updateShopMenuPointer();
            return;
        }
    } else {
        s32 v0_0 = mShopControl.getCurrentPos(4u);
        int i0_1 = 0;
        for (s32* v0_2 = &mShopItem[0].mIndex; i0_1 <= 8; i0_1 = i0_1 + 1, v0_2 += 54) {
            if ((*v0_2) == v0_0) {
                if (i0_1 > -1) {
                    if (mShopCursorX == 1) {
                        setPointerPos(static_cast<cGUIObject*>(mShopItem[i0_1].mInst.pDetailPointerPos), MtVector2::Zero);
                    } else {
                        if (mShopCursorX == 0) {
                            setPointerPos(static_cast<cGUIObject*>(mShopItem[i0_1].mInst.pBuyPointerPos), MtVector2::Zero);
                        }
                    }
                }
                return;
            }
        }
    }
}

void uGUIGPShop::updateShopMenuPointer() {
    if (mIsWindowActive) {
        cGUIInstAnimation* t0 = mShopMenuCursor.mpInstance;
        if (t0 == nullptr || (*reinterpret_cast<u32*>(reinterpret_cast<char*>(t0) + 0x58) & 1u) == 0u) {
            MtVector2 vec;
            f32 t1;
            s32 t2 = mShopControl.getCurrentPos(0u);
            if (t2 == 0) {
                t1 = -15.0f;
            } else if (t2 == 2) {
                t1 = -10.0f;
            } else {
                return;
            }
            MtVector2 t3 = mShopMenuCursor.getPointerPos();
            f32 t6 = 0.0f + t3.x;
            f32 t7 = t1 + t3.y;
            f32 t8 = t6 + mPos.x;
            f32 t9 = t7 + mPos.y;
            vec.x = t8;
            vec.y = t9;
            u32 t4 = mBasePointerPrio - mPointerPrioRange;
            sGUI* t5 = sGUI::getInstance();
            static_cast<sGUIExt*>(t5)->setPointerPosReq(static_cast<uGUIBase*>(this), vec, t4, static_cast<sGUIExt*>(t5)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
        }
    }
}

void uGUIGPShop::setPointerPos(cGUIObject* pObj, const MtVector2& Ofs) {
    MtVector3 pos;
    pos.x = mPos.x + Ofs.x;
    pos.y = mPos.y + Ofs.y;
    pos.z = mPos.z;
    if (pObj != nullptr) {
        MtVector2 t1 = getObjectScreenPos(pObj, pos);
        u32 t2 = mBasePointerPrio - mPointerPrioRange;
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(
            static_cast<uGUIBase*>(this),
            t1,
            t2,
            static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx),
            nullptr);
    } else {
        MtVector2 t3;
        t3.x = pos.x;
        t3.y = pos.y;
        u32 t4 = mBasePointerPrio - mPointerPrioRange;
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(
            static_cast<uGUIBase*>(this),
            t3,
            t4,
            static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx),
            nullptr);
    }
}

void uGUIGPShop::updateCharge() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
    manageExecBrowser();
    if (mIsBrowserLowPriority) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLowPriorityBrowser();
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
    }
    mShopMenuCursor.uGUIBase::cReferenceUIVlCursor::update();
    mChargeScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    if (mMode != 1) {
        if (mMode == 0) {
            updateShopMenuPointer();
        }
        return;
    } else {
        if (mShopControl.getCurrentPos(5u) != 0) {
            s32 v0_0 = mShopControl.getCurrentPos(7u);
            int i0_1 = 0;
            for (s32* v0_2 = &mChargeItem[0].mIndex; i0_1 <= 6; i0_1 = i0_1 + 1, v0_2 += 54) {
                if ((*v0_2) == v0_0) {
                    if (i0_1 > -1) {
                        setPointerPos(static_cast<cGUIObject*>(mChargeItem[i0_1].mInst.pBuyPointerPos), MtVector2::Zero);
                        return;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    setPointerPos(static_cast<cGUIObject*>(mpCAPChargePointerPos), MtVector2::Zero);
}

void uGUIGPShop::updateUsed() {
    updateCommon();
    manageBrowser();
    
    mStatusMenuCursor.update();
    mUsedCursor.update();
    mUsedScrollbar.update(getDeltaTime());
    
    switch (mMode) {
    case MODE_MENU:
        updateStatusMenuPointer();
        break;
    case MODE_CONTENTS:
        {
            s32 instno = getUsedListInstNo();
            if (instno >= 0) {
                switch (mUsedCursorX) {
                case BUTTON_LEFT:
                    setPointerPos(mUsedList[instno].mInst.pBuyPointerPos, MtVector2::Zero);
                    break;
                case BUTTON_DETAIL:
                    setPointerPos(mUsedList[instno].mInst.pDetailPointerPos, MtVector2::Zero);
                    break;
                }
            } else {
                updateStatusMenuPointer();
            }
        }
        break;
    }
}

void uGUIGPShop::updateStatusMenuPointer() {
    if (mIsWindowActive) {
        cGUIInstAnimation* t0 = mStatusMenuCursor.mpInstance;
        if (t0 == nullptr || (*reinterpret_cast<u32*>(reinterpret_cast<char*>(t0) + 0x58) & 1u) == 0u) {
            if (mStatusControl.getCurrentPos(0u) == 1) {
                MtVector2 vec;
                MtVector2 t3 = mStatusMenuCursor.getPointerPos();
                f32 t6 = 0.0f + t3.x;
                f32 t7 = t3.y + -10.0f;
                f32 t8 = t6 + mPos.x;
                f32 t9 = t7 + mPos.y;
                vec.x = t8;
                vec.y = t9;
                u32 t4 = mBasePointerPrio - mPointerPrioRange;
                sGUI* t5 = sGUI::getInstance();
                static_cast<sGUIExt*>(t5)->setPointerPosReq(static_cast<uGUIBase*>(this), vec, t4, static_cast<sGUIExt*>(t5)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
            }
        }
    }
}

void uGUIGPShop::updateNoUse() {
    updateCommon();
    manageBrowser();
    mStatusMenuCursor.update();
    mNoUseScrollbar.update(getDeltaTime());
    updateIndicator();
    switch (mMode) {
    case 0:
        updateStatusMenuPointer();
        break;
    case 1: {
        s32 instno = getNoUseListInstNo();
        if (instno >= 0) {
            switch (mNoUseCursorX) {
            case 0:
                setPointerPos(mNoUseList[instno].mInst.pBuyPointerPos, MtVector2::Zero);
                break;
            case 1:
                setPointerPos(mNoUseList[instno].mInst.pDetailPointerPos, MtVector2::Zero);
                break;
            }
        }
        break;
    }
    }
}

void uGUIGPShop::updateHistory() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    updateGP();
    manageExecBrowser();
    if (mIsBrowserLowPriority) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setLowPriorityBrowser();
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetPriorityBrowser();
    }
    mStatusMenuCursor.uGUIBase::cReferenceUIVlCursor::update();
    mHistoryScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
    updateStatusMenuPointer();
}

void uGUIGPShop::updateChangePage() {
    if (mRoutine != 2) {
        if (mRoutine == 1) {
            mCount = mCount - mDeltaTime;
            if (0.0f >= mCount) {
                mCount = 0.2f;
                mRoutine = 2;
            }
        } else {
            if (mRoutine == 0) {
                mRoutine = 1;
                mCount = sMain::getInstance()->getFps() * 0.3f;
                unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 & 0xFFFFBFFFu;
                if ((t1 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    } else {
        mCount = mCount - mDeltaTime;
        if (0.0f >= mCount) {
            mIsPageChange = false;
            setType(mType);
            startType();
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 16384u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
        }
    }
}

void uGUIGPShop::updateGP() {
    if (sItemManager::getInstance()->getGp() != mGPNum) {
        mGPNum = static_cast<u32>(sItemManager::getInstance()->getGp());
        if (mCharge.pMessage != nullptr) {
            MtString str;
            str.format("%d", mGPNum);
            setObjectMessage(mCharge.pMessage, str.ptr(), 0u, false);
        }
    }
}

u32 uGUIGPShop::evCtrlStart(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

bool uGUIGPShop::goldstoneRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeCAPToGP();
}

void uGUIGPShop::chargeCallBack() {
    mIsChargeRequest = true;
    mShopControl.setCurrentPos(5u, 1);
    mShopControl.setCurrentPos(7u, 0);
    setupCharge();
    if (mType != 1) {
        return;
    }
    updateChargeCursor(false);
    if (mpNoList == nullptr) {
        return;
    }
    mpNoList->setVisible(mChargeNum == 0);
}

bool uGUIGPShop::legendpawnRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFreeRentalPawnList();
}

void uGUIGPShop::legendpawnCallBack() {
    mIsLegendPawnRequest = true;
    if (mIsUsedRequest) {
        mIsUsedRequest = true;
        setupStatusUsed();
        mStatusControl.setCurrentPos(3u, 0);
        mUsedCursorX = 1;
        if (mType == 2) {
            if (mpNoListUsed != nullptr) {
                mpNoListUsed->setVisible(mUsedListNum <= 1);
            }
        }
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::usedRequestServer);
            mServerCommandStatusRsv = 219;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::usedCallBack);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::usedRequestServer);
            mServerCommandStatus = 219;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::usedCallBack);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

bool uGUIGPShop::usedRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPValidList();
}

void uGUIGPShop::usedCallBack() {
    mIsUsedRequest = true;
    setupStatusUsed();
    mStatusControl.setCurrentPos(3u, 0);
    mUsedCursorX = 1;
    if (mType != 2) {
        return;
    }
    if (mpNoListUsed == nullptr) {
        return;
    }
    mpNoListUsed->setVisible(mUsedListNum <= 1);
}

bool uGUIGPShop::nouseRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPAvailableList();
}

void uGUIGPShop::nouseCallBack() {
    mIsNoUseRequest = true;
    setupStatusNoUse();
    mStatusControl.setCurrentPos(4u, 0);
    mNoUseCursorX = 0;
    if (mType != 3) {
        return;
    }
    if (mpNoList == nullptr) {
        return;
    }
    mpNoList->setVisible(mNoUseListNum == 0);
}

bool uGUIGPShop::historyRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPBuyHistory();
}

void uGUIGPShop::historyCallBack() {
    mIsHistoryRequest = true;
    setupStatusHistory();
    mStatusControl.setCurrentPos(5u, 0);
    if (mType != 4) {
        return;
    }
    if (mpNoList == nullptr) {
        return;
    }
    mpNoList->setVisible(mHistoryListNum == 0);
}

u32 uGUIGPShop::evCtrlShopCancel(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUIGPShop::evCtrlShopDecide(cControl::Message* pMsg) {
    u32 b2_3;
    if (mShopCursorX == 1) {
        setInputEvent(80u);
        b2_3 = 1;
    } else {
        if (mShopCursorX != 0) {
            b2_3 = 0;
        } else {
            s32 v0_0 = mShopControl.getCurrentPos(4u);
            int i0_1 = 0;
            for (s32* v0_2 = &mShopItem[0].mIndex; i0_1 <= 8; i0_1 = i0_1 + 1, v0_2 += 54) {
                if ((*v0_2) == v0_0) {
                    if (i0_1 > -1) {
                        if (mShopItem[i0_1].mInst.isEnable) {
                            setInputEvent(78u);
                        }
                    }
                    b2_3 = 1;
                    return b2_3;
                }
            }
            b2_3 = 1;
        }
    }
    return b2_3;
}

u32 uGUIGPShop::evCtrlShopCursorUD(cControl::Message* pMsg) {
    setInputEvent(75u);
    return 0;
}

u32 uGUIGPShop::evCtrlShopCursorLR(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
            mShopCursorX = static_cast<s32>((mShopCursorX - (((mShopCursorX + (static_cast<unsigned int>(mShopCursorX + 3) >> 31)) + 3u) & 0xFFFFFFFEu)) + 3u);
        } else {
            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                mShopCursorX = static_cast<s32>((mShopCursorX - (((mShopCursorX + (static_cast<unsigned int>(mShopCursorX + 1) >> 31)) + 1u) & 0xFFFFFFFEu)) + 1u);
            }
        }
        setInputEvent(79u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopToBrowser(cControl::Message* pMsg) {
    if (mHoldBrowserType == 2) {
        setInputEvent(71u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopMenuChangeStatus(cControl::Message* pMsg) {
    setInputEvent(88u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        mShopControl.setCurrentPos(4u, pMsg->mouse_hit_id);
        s32 t0 = pMsg->click_vol;
        mShopCursorX = t0;
        if (t0 != 0) {
            setInputEvent(77u);
        } else {
            setInputEvent(76u);
        }
        return 1;
    } else {
        return 0;
    }
}

void uGUIGPShop::updateScrollShopListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollShopDispList* pdisp = static_cast<cScrollShopDispList*>(pDispItem);
    cScrollShopItemList* pinfo = static_cast<cScrollShopItemList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    pdisp->mIndex = Index;
    u32 menuId = mShopControl.getCurrentPos(MGR_ID_MENU_MENU);
    if (menuId >= 8) {
        return;
    }
    MtTypedArray<CDataGPShopDisplayLineup>& list = mLineup[menuId];
    if (Index >= list.length()) {
        return;
    }
    const CDataGPShopDisplayLineup* pItem = list.at(Index);
    if (pItem == nullptr) {
        return;
    }
    if (pdisp->mInst.pNull != nullptr) {
        setInstanceVisibleTree(pdisp->mInst.pNull, true);
        pdisp->mInst.pNull->setPositionY(mShopBaseY + Index * mShopOfsH);
        pdisp->mInst.pNull->setExecute(true);
    }
    if (pdisp->mInst.pCategory != nullptr) {
        pdisp->mInst.pCategory->setVisible(true);
        setObjectMessage(pdisp->mInst.pCategory, getCategoryName(pItem->m_unCategory), 0, false);
    }
    if (pdisp->mInst.pName != nullptr) {
        setObjectMessage(pdisp->mInst.pName, pItem->m_wstrName.ptr(), 0, false);
    }
    if (pdisp->mInst.pPrice != nullptr) {
        MtString str;
        str.format("%d", pItem->m_unGP);
        setObjectMessage(pdisp->mInst.pPrice, str, 0, false);
    }
    pdisp->mInst.isEnable = mGPNum >= pItem->m_unGP;
    if (pdisp->mInst.pSaleMark != nullptr) {
        pdisp->mInst.pSaleMark->setVisible(pItem->m_unDiscountType != 0);
    }
    setItemIcon(pdisp->mInst.Icon, pItem->m_unBackIconID, pItem->m_unFrameIconID);
    cControl* pControl = mShopControl.getControl(MGR_ID_ITEM);
    if (pControl != nullptr) {
        pControl->setMouseTouchListPos(pdisp->mInstId * 2, Index);
        pControl->setMouseTouchListPos(pdisp->mInstId * 2 + 1, Index);
    }
    if (mMode == MODE_CONTENTS && mShopControl.getCurrentPos(MGR_ID_ITEM) == Index) {
        if (pdisp->mInst.pPlate != nullptr) {
            pdisp->mInst.pPlate->setSequenceId(5);
        }
        setButtonSequence(true, pdisp->mInst, mShopCursorX);
    } else {
        setButtonSequence(false, pdisp->mInst, mShopCursorX);
    }
}

void uGUIGPShop::updateScrollShopListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollShopDispList* pdisp = static_cast<cScrollShopDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

void uGUIGPShop::initDetail(uGUIGPShop::_ItemDetail& Detail, u32 NullInstId, u32 InfoInstId, u32 FrameInstId, u32 IconId) {
    cGUIInstAnimation* pinst;
    cGUIObjMessage* pmsg;
    cGUIObjPolygon* ppoly;
    
    getCastInstance(Detail.pNull, NullInstId);
    setInstanceVisibleTree(Detail.pNull, false);
    
    getCastInstance(pinst, InfoInstId);
    getCastObject(Detail.pItemCategory, pinst, 25);
    getCastObject(Detail.pItemName, pinst, 26);
    getCastObject(Detail.pNum, pinst, 27);
    getCastObject(Detail.pDetail, pinst, 40);
    getCastObject(Detail.pMoney, pinst, 52);
    getCastObject(Detail.pMoneyNum, pinst, 54);
    
    getCastObject(pmsg, pinst, 53);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 58), 0, false);
    }
    getCastObject(pmsg, pinst, 2);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 57), 0, false);
    }
    getCastObject(Detail.pGP, pinst, 46);
    if (Detail.pGP != nullptr) {
        applyCast(Detail.pSaleIcon, Detail.pGP->getChildAnimationObjectFromId(42));
        applyCast(Detail.pNum0, Detail.pGP->getChildAnimationObjectFromId(40));
        applyCast(Detail.pNum1, Detail.pGP->getChildAnimationObjectFromId(40));
        applyCast(Detail.pArrow, Detail.pGP->getChildAnimationObjectFromId(41));
        applyCast(Detail.pNum2, Detail.pGP->getChildAnimationObjectFromId(25));
    } else {
        Detail.pSaleIcon = nullptr;
        Detail.pNum0 = nullptr;
        Detail.pNum1 = nullptr;
        Detail.pArrow = nullptr;
        Detail.pNum2 = nullptr;
    }
    
    getCastInstance(pinst, FrameInstId);
    getCastObject(Detail.pWindowLC, pinst, 44);
    getCastObject(Detail.pWindowCC, pinst, 46);
    getCastObject(Detail.pWindowRC, pinst, 45);
    getCastObject(Detail.pWindowLD, pinst, 41);
    getCastObject(Detail.pWindowCD, pinst, 42);
    getCastObject(Detail.pWindowRD, pinst, 43);
    
    getCastObject(ppoly, pinst, 48);
    if (ppoly != nullptr && Detail.pWindowCC != nullptr) {
        Detail.BaseH = ppoly->getPositionY() + Detail.pWindowCC->getSize().y * 0.5f;
    }
    
    getCastInstance(pinst, IconId);
    getCastObject(Detail.Icon.pItem, pinst, 28);
    getCastObject(Detail.Icon.pAttr, pinst, 40);
}

MT_CTSTR uGUIGPShop::getCategoryName(u32 CategoryId) {
    switch (CategoryId - 1u) {
        case 0:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 71u);
        }
        case 1:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 72u);
        }
        case 2:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 74u);
        }
        case 6:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 38u);
        }
        case 7:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 83u);
        }
        case 8:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 84u);
        }
        default:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 73u);
        }
    }
}

void uGUIGPShop::updateScrollChargeListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollChargeDispList* pdisp = static_cast<cScrollChargeDispList*>(pDispItem);
    cScrollChargeItemList* pinfo = static_cast<cScrollChargeItemList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    pdisp->mIndex = Index;
    nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
    if (plist == nullptr) {
        return;
    }
    const CDataCAPtoGPChangeElement* pitem = plist->m_List.at(Index);
    if (pitem == nullptr) {
        return;
    }
    if (pdisp->mInst.pNull != nullptr) {
        setInstanceVisibleTree(pdisp->mInst.pNull, true);
        pdisp->mInst.pNull->setPositionY(mChargeBaseY + Index * mChargeOfsH);
    }
    if (pdisp->mInst.pName != nullptr) {
        setMsgAnalyzerWork(0, static_cast<s32>(pitem->m_unGP));
        setObjectMessage(pdisp->mInst.pName, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 34), 0, false);
    }
    if (pdisp->mInst.pPrice != nullptr) {
        MtString str;
        str.format("%d", pitem->m_unCAP);
        setObjectMessage(pdisp->mInst.pPrice, str, 0, false);
    }
    pdisp->mInst.isEnable = mCAPNum >= pitem->m_unCAP;
    setItemIcon(pdisp->mInst.Icon, pitem->m_unBackIconID, pitem->m_unFrameIconID);
    if (mMode == MODE_CONTENTS) {
        if (mShopControl.getCurrentPos(MGR_ID_GP_ITEM) == Index) {
            if (pdisp->mInst.pPlate != nullptr) {
                pdisp->mInst.pPlate->setSequenceId(5);
            }
            setButtonSequenceCore(pdisp->mInst.pBuyButton, true, true, pdisp->mInst.isEnable);
        }
    }
}

void uGUIGPShop::updateScrollChargeListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollChargeDispList* pdisp = static_cast<cScrollChargeDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

u32 uGUIGPShop::evCtrlChargeCancel(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 1;
}

u32 uGUIGPShop::evCtrlChargeDecide(cControl::Message* pMsg) {
    if (mpCAPChargeButton != nullptr) {
        if (mShopControl.getCurrentPos(MGR_ID_GP) == GP_LIST_CAP) {
            if (isPossibleCAPCharge()) {
                setInputEvent(INPUTEVENT_CHARGESTARTLIST);
            } else {
                setInputEvent(INPUTEVENT_DONTCHARGE);
            }
            return 1;
        }
    }
    if (isBuySelectedChargeItem()) {
        setInputEvent(INPUTEVENT_GSBUY);
    }
    return 1;
}

u32 uGUIGPShop::evCtrlChargeCursorUD(cControl::Message* pMsg) {
    setInputEvent(82u);
    return 1;
}

u32 uGUIGPShop::evCtrlChargeToBrowser(cControl::Message* pMsg) {
    setInputEvent(89u);
    return 1;
}

u32 uGUIGPShop::evCtrlChargeMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol == 1) {
            mShopControl.setCurrentPos(5u, 1);
            mShopControl.setCurrentPos(7u, pMsg->mouse_hit_id);
            setInputEvent(84u);
        } else {
            mShopControl.setCurrentPos(5u, 0);
            setInputEvent(83u);
        }
        return 1;
    } else {
        return 0;
    }
}

void uGUIGPShop::setButtonSequenceCore(cGUIInstAnimation* pButton, bool IsOperate, bool IsFocus, bool Enable) {
    if (pButton == nullptr) {
        return;
    }
    if (mType == SHOPTYPE_USED && !IsFocus) {
        pButton->setSequenceId(7);
        return;
    }
    if (!IsOperate) {
        if (Enable) {
            pButton->setSequenceId(1);
        } else {
            pButton->setSequenceId(7);
        }
    } else {
        if (IsFocus) {
            if (Enable) {
                pButton->setSequenceId(4);
            } else {
                pButton->setSequenceId(1000028);
            }
        } else {
            if (Enable) {
                pButton->setSequenceId(6);
            } else {
                pButton->setSequenceId(7);
            }
        }
    }
}

__attribute__((weak)) void uGUIGPShop::updateScrollUsedListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShop::updateScrollUsedListDisp")
    /* stub */
}

void uGUIGPShop::updateScrollUsedListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollStatusDispBase* pbase = static_cast<cScrollStatusDispBase*>(pDispItem);
    s32 idx = pbase->mIndex;
    if (idx == -1) {
        return;
    }
    pbase->mIndex = -1;
    if (idx > 0) {
        cScrollStatusDispList* pdisp = static_cast<cScrollStatusDispList*>(pDispItem);
        setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    } else {
        cScrollTicketDispList* pdisp = static_cast<cScrollTicketDispList*>(pDispItem);
        if (pdisp->mpInst != nullptr) {
            pdisp->mpInst->cGUIInstance::setVisible(false);
        }
    }
}

void uGUIGPShop::updateScrollNoUseListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollStatusDispList* pdisp = static_cast<cScrollStatusDispList*>(pDispItem);
    cScrollStatusItemList* pinfo = static_cast<cScrollStatusItemList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
    if (ppacket == nullptr) {
        return;
    }
    CDataGPCourseAvailable* pitem = ppacket->m_Items.at(Index);
    if (pitem == nullptr) {
        return;
    }
    pdisp->mIndex = Index;
    setItemIcon(pdisp->mInst.Icon, pitem->m_unBackIconID, pitem->m_unFrameIconID);
    if (pdisp->mInst.pNull != nullptr) {
        setInstanceVisibleTree(pdisp->mInst.pNull, true);
        pdisp->mInst.pNull->setPositionY(mNoUseBaseY + Index * mNoUseOfsH);
    }
    if (pdisp->mInst.pName != nullptr) {
        setObjectMessage(pdisp->mInst.pName, pitem->m_wstrName.ptr(), 0, false);
    }
    if (pdisp->mInst.pPrice != nullptr && pdisp->mInst.pTimeUnit != nullptr) {
        MtString str;
        cGUIUtility::makeFutureTimeLimit(pitem->m_ullUseLimitTime, str);
        setObjectMessage(pdisp->mInst.pTimeUnit, str, 0, false);
    }
    if (mMode == MODE_CONTENTS) {
        if (mStatusControl.getCurrentPos(MGR_ID_NOUSE) == Index) {
            if (pdisp->mInst.pPlate != nullptr) {
                pdisp->mInst.pPlate->setSequenceId(5);
            }
            setButtonSequence(true, pdisp->mInst, mNoUseCursorX);
        }
    }
}

void uGUIGPShop::updateScrollNoUseListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollStatusDispList* pdisp = static_cast<cScrollStatusDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

void uGUIGPShop::updateScrollHistoryListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    cScrollHistoryItemList* pinfo = static_cast<cScrollHistoryItemList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    
    nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES* ppacket =
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopBuyHistoryPacket();
    if (ppacket == nullptr) {
        return;
    }
    
    pdisp->mIndex = Index;
    
    if (pdisp->mInst.pInst != nullptr) {
        pdisp->mInst.pInst->setVisible(true);
        pdisp->mInst.pInst->setPositionY(mHistoryBaseY + mHistoryOfsH * static_cast<f32>(Index));
    }
    
    if (pdisp->mInst.pTime != nullptr) {
        MtString str;
        cGUIUtility::makeDateTimeString(ppacket->m_Items.at(Index)->m_ullAcquisitionTime, str, cGUIUtility::MTSTYPE_ALL);
        setObjectMessage(pdisp->mInst.pTime, str, 0, false);
    }
    
    if (pdisp->mInst.pItemName != nullptr) {
        setObjectMessage(pdisp->mInst.pItemName, ppacket->m_Items.at(Index)->m_wstrName.ptr(), 0, false);
    }
    
    if (pdisp->mInst.pNum != nullptr) {
        MtString str;
        str.format("%d", ppacket->m_Items.at(Index)->m_unPrice);
        setObjectMessage(pdisp->mInst.pNum, str, 0, false);
    }
    
    if (mMode == MODE_CONTENTS) {
        if (mStatusControl.getCurrentPos(MGR_ID_HISTORY) == static_cast<s32>(Index)) {
            if (pdisp->mInst.pInst != nullptr) {
                mHistoryScrollbar.setFocusCursor(true);
            }
        }
    }
}

void uGUIGPShop::updateScrollHistoryListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    if (pdisp->mInst.pInst == nullptr) {
        return;
    }
    pdisp->mInst.pInst->setVisible(false);
    pdisp->mIndex = -1;
}

bool uGUIGPShop::capRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCAP();
}

void uGUIGPShop::initCallBack2() {
    mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
    updateCAP();
    mChargeScrollbar.setupAllItem();
    updateChargeCursor(false);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatusRsv = 222;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatus = 222;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::funcErrorGetCAPCallBack(nError::ERROR_CODE Error) {
    mIsGetCAPSuccess = false;
    mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
    updateCAP();
    mChargeScrollbar.setupAllItem();
    updateChargeCursor(false);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatusRsv = 222;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::menuRequestServer);
        mServerCommandStatus = 222;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack3);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::initGetCAPCallBack() {
    mCAPNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGetCAP();
    updateCAP();
    mChargeScrollbar.setupAllItem();
    updateChargeCursor(false);
}

bool uGUIGPShop::menuRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopMenuList();
}

void uGUIGPShop::initCallBack3() {
    setupShopMenu();
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::nouseRequestServer);
        mServerCommandStatusRsv = 217;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack4);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::nouseRequestServer);
        mServerCommandStatus = 217;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack4);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::setupShopMenu() {
    nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES* pmenu = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopMenuListPacket();
    if (pmenu != nullptr) {
        mShopMenuNum = static_cast<s32>(pmenu->m_Items.length());
    } else {
        mShopMenuNum = 0;
    }
    if (mShopMenuNum >= MENU_LIST_MAX) {
        mShopMenuNum = MENU_LIST_MAX;
    }
    
    mShopControl.addControl(cGUIControlMgr::KIND_VLIST, MGR_ID_MENU, CONTROL_CATEGORY_GPSHOP, SHOPMENU_LIST_NUM, SHOPMENU_LIST_MENU);
    mShopControl.setEvent(MGR_ID_MENU, &uGUIGPShop::evCtrlShopMenuCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
    mShopControl.setEvent(MGR_ID_MENU, &uGUIGPShop::evCtrlShopMenuDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
    mShopControl.setEvent(MGR_ID_MENU, &uGUIGPShop::evCtrlShopMenuChangeStatus, static_cast<nGUIExt::MSG_REASON>(7), nullptr);
    mShopControl.setEvent(MGR_ID_MENU, &uGUIGPShop::evCtrlShopMenuCursorUD, nGUIExt::TRG_UP, nullptr);
    mShopControl.setEvent(MGR_ID_MENU, &uGUIGPShop::evCtrlShopMenuCursorUD, nGUIExt::TRG_DOWN, nullptr);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(this)) {
        mShopControl.setEvent(MGR_ID_MENU, &uGUIGPShop::evCtrlStart, nGUIExt::TRG_START, nullptr);
    }
    mShopControl.addChildControl(MGR_ID_MENU, SHOPMENU_LIST_GP, 0, cGUIControlMgr::KIND_VLIST, MGR_ID_MENU_GP, 1, 0);
    mShopControl.setEvent(MGR_ID_MENU_GP, &uGUIGPShop::evCtrlChargeToBrowser, static_cast<nGUIExt::MSG_REASON>(6), nullptr);
    mShopControl.setEvent(MGR_ID_MENU_GP, &uGUIGPShop::evCtrlShopMenuMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    
    mShopControl.addChildControl(MGR_ID_MENU, SHOPMENU_LIST_MENU, 0, cGUIControlMgr::KIND_VLIST, MGR_ID_MENU_MENU, mShopMenuNum, 0);
    mShopControl.setEvent(MGR_ID_MENU_MENU, &uGUIGPShop::evCtrlShopToBrowser, static_cast<nGUIExt::MSG_REASON>(6), nullptr);
    mShopControl.setEvent(MGR_ID_MENU_MENU, &uGUIGPShop::evCtrlShopMenuCursorUD, nGUIExt::TRG_UP, nullptr);
    mShopControl.setEvent(MGR_ID_MENU_MENU, &uGUIGPShop::evCtrlShopMenuCursorUD, nGUIExt::TRG_DOWN, nullptr);
    mShopControl.setEvent(MGR_ID_MENU_MENU, &uGUIGPShop::evCtrlShopMenuMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    
    mShopControl.addChildControl(MGR_ID_MENU, SHOPMENU_LIST_BUTTON, 0, cGUIControlMgr::KIND_VLIST, MGR_ID_MENU_BTN, 1, 0);
    mShopControl.setEvent(MGR_ID_MENU_BTN, &uGUIGPShop::evCtrlShopMenuMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    
    mShopControl.addMouseTouchListLight(MGR_ID_MENU_GP, mpChargeBuy, getObjectFromId(mpChargeBuy, 10), 0, SHOPMENU_LIST_GP);
    mShopStatus.addMouseTouchList(mShopControl.getControl(MGR_ID_MENU_BTN), 0, SHOPMENU_LIST_BUTTON, true);
    initShopMenuCursorPos();
    
    if (mShopMenuList[0].pInst != nullptr && mShopMenuNum > 0) {
        mShopMenuList[0].pInst->setVisible(true);
        mShopControl.addMouseTouchListLight(MGR_ID_MENU_MENU, mShopMenuList[0].pInst, nullptr, 0, SHOPMENU_LIST_MENU);
        if (mShopMenuList[0].pMessage != nullptr) {
            setObjectMessage(mShopMenuList[0].pMessage, getShopMenuName(0), 0, false);
        }
    
        cGUIInstNull* pnull = static_cast<cGUIInstNull*>(getInstance(347, false));
        f32 ofsy = static_cast<f32>(getVariableInitParamS32FromId(3));
        f32 posy = mShopMenuList[0].pInst->getPositionY() + ofsy;
        for (s32 idx = 1; idx < mShopMenuNum; ++idx) {
            applyCast(mShopMenuList[idx].pInst, ManageDuplicate(mShopMenuList[0].pInst, pnull));
            mShopControl.addMouseTouchListLight(MGR_ID_MENU_MENU, mShopMenuList[idx].pInst, nullptr, idx, SHOPMENU_LIST_MENU);
            if (mShopMenuList[idx].pInst != nullptr) {
                mShopMenuList[idx].pInst->setPositionY(posy);
            }
            getCastObject(mShopMenuList[idx].pMessage, mShopMenuList[idx].pInst, 2);
            if (mShopMenuList[idx].pMessage != nullptr) {
                setObjectMessage(mShopMenuList[idx].pMessage, getShopMenuName(idx), 0, false);
            }
            posy += ofsy;
        }
    }
}

void uGUIGPShop::initCallBack4() {
    mIsNoUseRequest = true;
    setupStatusNoUse();
    mStatusControl.setCurrentPos(4u, 0);
    mNoUseCursorX = 0;
    if (mType == 3) {
        if (mpNoList != nullptr) {
            mpNoList->setVisible(mNoUseListNum == 0);
        }
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mNetMgr.mData.ReceiveGetCogId) {
        if (mpCOGId != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(mpCOGId), "", 0u, false);
        }
        startType();
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShop::cogidRequestServer);
            mServerCommandStatusRsv = 210;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack5);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShop::cogidRequestServer);
            mServerCommandStatus = 210;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShop::initCallBack5);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

bool uGUIGPShop::cogidRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCogId();
}

void uGUIGPShop::initCallBack5() {
    if (mpCOGId != nullptr) {
        setObjectMessage(static_cast<cGUIObject*>(mpCOGId), "", 0u, false);
    }
    startType();
}

__attribute__((weak)) void uGUIGPShop::lineupCallBack() {
    DDON_STUB("uGUIGPShop::lineupCallBack")
    /* stub */
}

void uGUIGPShop::urlCallBack() {
    mBrowserPos = MtFloat2(1015.0f, 120.0f);
    static_cast<sGUIExt*>(sGUI::getInstance())->startBrowser(nullptr, 1015.0f, 120.0f, 750.0f, 500.0f, false, true, 0);
    setMyWindowStatusForBrowserExec(true);
}

void uGUIGPShop::setupCharge() {
    nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
    if (ppacket != nullptr) {
        mChargeNum = ppacket->m_List.length();
    } else {
        mChargeNum = 0;
    }
    
    f32 top = 0.0f;
    f32 ofsh = static_cast<f32>(getVariableInitParamU32FromId(4));
    mChargeOfsH = ofsh;
    
    for (s32 idx = 0; idx < mChargeNum; idx++) {
        cScrollChargeItemList* plist = new (16u) cScrollChargeItemList(top, top + ofsh);
        mChargeScrollbar.addInfo(plist);
        top += ofsh;
    }
    
    for (s32 idx = 0; idx < CHARGE_ITEM_MAX; idx++) {
        mChargeScrollbar.addItem(&mChargeItem[idx]);
    }
    
    cGUIObjPolygon* ppoly = nullptr;
    f32 sizeh = 100.0f;
    getCastObject(ppoly, 0x187, 0xb);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    f32 barh = ofsh * 5.0f;
    mChargeScrollbar.setupList(sizeh, barh, 0.0f, sizeh, 0, 0.0f, true);
    
    mShopControl.resetItemNum(MGR_ID_GP_ITEM, mChargeNum, 0);
    resetChargeCursor();
}

__attribute__((weak)) void uGUIGPShop::setupStatusUsed() {
    DDON_STUB("uGUIGPShop::setupStatusUsed")
    /* stub */
}

void uGUIGPShop::setupStatusNoUse() {
    mNoUseScrollbar.clearInfo();
    nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
    mNoUseListNum = ppacket != nullptr ? ppacket->m_Items.length() : 0;
    f32 top = 0.0f;
    f32 ofsh = static_cast<f32>(getVariableInitParamU32FromId(4));
    mNoUseOfsH = ofsh;
    for (s32 idx = 0; idx < mNoUseListNum; idx++) {
        cScrollStatusItemList* plist = new (16u) cScrollStatusItemList(top, top + ofsh, 0);
        top += ofsh;
        mNoUseScrollbar.addInfo(plist);
    }
    cGUIObjPolygon* ppoly;
    f32 sizeh = 100.0f;
    getCastObject(ppoly, 545u, 11u);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    f32 barh = ofsh * 6.0f;
    mNoUseScrollbar.setupList(sizeh, barh, 0.0f, sizeh, 0, 0.0f, true);
    mStatusControl.resetItemNum(4, mNoUseListNum, 0);
    mStatusControl.setEvent(4, &uGUIGPShop::evCtrlNoUseCancel, nGUIExt::TRG_CANCEL, nullptr);
    mStatusControl.setEvent(4, &uGUIGPShop::evCtrlNoUseDecide, nGUIExt::TRG_DECIDE, nullptr);
    mStatusControl.setEvent(4, &uGUIGPShop::evCtrlNoUseCursorLR, nGUIExt::TRG_LEFT, nullptr);
    mStatusControl.setEvent(4, &uGUIGPShop::evCtrlNoUseCursorLR, nGUIExt::TRG_RIGHT, nullptr);
    mStatusControl.setEvent(4, &uGUIGPShop::evCtrlStatusMenuChangeShop, nGUIExt::TRG_TOPBTN, nullptr);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(this)) {
        mStatusControl.setEvent(4, &uGUIGPShop::evCtrlStart, nGUIExt::TRG_START, nullptr);
    }
    mNoUseScrollbar.offLRKeyPageSkip();
    mNoUseCursorX = 0;
    setKeyStatus(mMode);
}

void uGUIGPShop::nouseCallBackForDetail() {
    mIsNoUseRequest = true;
    setupStatusNoUse();
    mStatusControl.setCurrentPos(4u, 0);
    mNoUseCursorX = 0;
    if (mType == 3) {
        if (mpNoList != nullptr) {
            mpNoList->setVisible(mNoUseListNum == 0);
        }
    }
    updateDetail();
}

__attribute__((weak)) bool uGUIGPShop::updateDetail() {
    DDON_STUB("uGUIGPShop::updateDetail")
    return {};
}

void uGUIGPShop::setupStatusHistory() {
    mHistoryScrollbar.clearInfo();
    nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopBuyHistoryPacket();
    if (ppacket != nullptr) {
        mHistoryListNum = ppacket->m_Items.length();
    } else {
        mHistoryListNum = 0;
    }
    f32 top = 0.0f;
    f32 ofsh = mHistoryOfsH;
    for (s32 idx = 0; idx < mHistoryListNum; idx++) {
        cScrollHistoryItemList* plist = new (16u) cScrollHistoryItemList(top, top + ofsh);
        top += ofsh;
        mHistoryScrollbar.addInfo(plist);
    }
    cGUIObjPolygon* ppoly;
    f32 sizeh = 100.0f;
    getCastObject(ppoly, 519, 11);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    f32 barh = ofsh * 15.0f;
    mHistoryScrollbar.setupList(sizeh, barh, 0.0f, sizeh, 0, 0.0f, true);
    mStatusControl.resetItemNum(5, mHistoryListNum, 0);
    mStatusControl.setEvent(5, &uGUIGPShop::evCtrlHistoryCancel, nGUIExt::TRG_CANCEL, nullptr);
    mStatusControl.setEvent(5, &uGUIGPShop::evCtrlHistoryDecide, nGUIExt::TRG_DECIDE, nullptr);
    mStatusControl.setEvent(5, &uGUIGPShop::evCtrlStatusMenuChangeShop, nGUIExt::TRG_TOPBTN, nullptr);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(this)) {
        mStatusControl.setEvent(5, &uGUIGPShop::evCtrlStart, nGUIExt::TRG_START, nullptr);
    }
    setKeyStatus(mMode);
}

void uGUIGPShop::updateCAP() {
    if (mpCapNum != nullptr) {
        MtString str;
        if (mIsGetCAPSuccess) {
            str.format("%d", mCAPNum);
        } else {
            str.format("-");
        }
        setObjectMessage(mpCapNum, str.ptr(), 0u, false);
    }
}

void uGUIGPShop::funcErrorGetCAPCallBackAfterBrowser(nError::ERROR_CODE Error) {
    mIsGetCAPSuccess = false;
}

u32 uGUIGPShop::evCtrlShopMenuCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopMenuDecide(cControl::Message* pMsg) {
    if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
        s32 t0 = mShopControl.getCurrentPos(0u);
        if (t0 != 2) {
            if (t0 == 1) {
                if (mShopItemNum > 0) {
                    setInputEvent(72u);
                }
            } else {
                if (t0 == 0) {
                    if (mChargeNum > 0) {
                        setInputEvent(81u);
                    }
                }
            }
        } else {
            if (mIsGPDialogOpen) {
                setInputEvent(66u);
            } else {
                setInputEvent(67u);
            }
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlShopMenuCursorUD(cControl::Message* pMsg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIGPShop::evCtrlShopMenuMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol != 2) {
            if (pMsg->click_vol == 1) {
                if (mShopControl.getCurrentPos(0u) == 1) {
                    s32 t0 = mShopControl.getOldPos(2u);
                    if (pMsg->mouse_hit_id != t0) {
                        mShopControl.setCurrentPos(0u, 1);
                        mShopControl.setCurrentPos(2u, pMsg->mouse_hit_id);
                        setInputEvent(74u);
                    } else {
                        if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            s32 t2 = mShopControl.getCurrentPos(0u);
                            if (t2 != 2) {
                                if (t2 == 1) {
                                    if (mShopItemNum > 0) {
                                        setInputEvent(72u);
                                    }
                                } else {
                                    if (t2 == 0) {
                                        if (mChargeNum > 0) {
                                            setInputEvent(81u);
                                        }
                                    }
                                }
                            } else {
                                if (mIsGPDialogOpen) {
                                    setInputEvent(66u);
                                } else {
                                    setInputEvent(67u);
                                }
                            }
                            return 1;
                        }
                    }
                    return 1;
                } else {
                    mShopControl.setCurrentPos(0u, 1);
                    mShopControl.setCurrentPos(2u, pMsg->mouse_hit_id);
                    setInputEvent(74u);
                    return 1;
                }
            } else {
                if (pMsg->click_vol == 0) {
                    s32 t1 = mShopControl.getCurrentPos(0u);
                    if (pMsg->click_vol == t1) {
                        if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            s32 t2 = mShopControl.getCurrentPos(0u);
                            if (t2 != 2) {
                                if (t2 == 1) {
                                    if (mShopItemNum > 0) {
                                        setInputEvent(72u);
                                    }
                                } else {
                                    if (t2 == 0) {
                                        if (mChargeNum > 0) {
                                            setInputEvent(81u);
                                        }
                                    }
                                }
                            } else {
                                if (mIsGPDialogOpen) {
                                    setInputEvent(66u);
                                } else {
                                    setInputEvent(67u);
                                }
                            }
                            return 1;
                        }
                    } else {
                        mShopControl.setCurrentPos(0u, 0);
                        setInputEvent(74u);
                    }
                    return 1;
                } else {
                    return 0;
                }
            }
        } else {
            mShopControl.setCurrentPos(0u, 2);
            if (mpServerRequestFunc == static_cast<uGUIBase::ServerRequestFunc>(0)) {
                s32 t2 = mShopControl.getCurrentPos(0u);
                if (t2 != 2) {
                    if (t2 == 1) {
                        if (mShopItemNum > 0) {
                            setInputEvent(72u);
                        }
                    } else {
                        if (t2 == 0) {
                            if (mChargeNum > 0) {
                                setInputEvent(81u);
                            }
                        }
                    }
                } else {
                    if (mIsGPDialogOpen) {
                        setInputEvent(66u);
                    } else {
                        setInputEvent(67u);
                    }
                }
                return 1;
            } else {
                return 1;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlStatusMenuCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShop::evCtrlStatusMenuDecide(cControl::Message* pMsg) {
    if (mStatusControl.getCurrentPos(0u) == 1) {
        if (mIsGPDialogOpen) {
            setInputEvent(66u);
        } else {
            setInputEvent(68u);
        }
        return 1;
    } else {
        s32 t0 = mStatusControl.getCurrentPos(1u);
        if (t0 != 2) {
            if (t0 == 1) {
                if (mNoUseListNum > 0) {
                    setInputEvent(100u);
                }
            } else {
                if (t0 == 0) {
                    if (mUsedListNum > 0) {
                        setInputEvent(94u);
                    }
                }
            }
        } else {
            if (mHistoryListNum > 0) {
                setInputEvent(103u);
            }
        }
        return 1;
    }
}

u32 uGUIGPShop::evCtrlStatusMenuCursorUD(cControl::Message* pMsg) {
    setInputEvent(90u);
    return 1;
}

u32 uGUIGPShop::evCtrlStatusMenuChangeShop(cControl::Message* pMsg) {
    setInputEvent(93u);
    return 1;
}

u32 uGUIGPShop::evCtrlStatusMenuMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->click_vol != 0) {
            s32 t0 = pMsg->mouse_hit_id;
            if (t0 == mStatusControl.getOldPos(1u)) {
                evCtrlStatusMenuDecide(static_cast<cControl::Message*>(nullptr));
            } else {
                setInputEvent(91u);
            }
            return 1;
        } else {
            mStatusControl.setCurrentPos(0u, 1);
            if (mIsGPDialogOpen) {
                setInputEvent(66u);
            } else {
                setInputEvent(68u);
            }
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlUsedCancel(cControl::Message* pMsg) {
    setInputEvent(92u);
    return 0;
}

u32 uGUIGPShop::evCtrlUsedDecide(cControl::Message* pMsg) {
    if (mStatusControl.getCurrentPos(3u) > 0) {
        setInputEvent(97u);
    } else {
        setInputEvent(107u);
    }
    return 1;
}

u32 uGUIGPShop::evCtrlNoUseCancel(cControl::Message* pMsg) {
    setInputEvent(92u);
    return 0;
}

u32 uGUIGPShop::evCtrlNoUseDecide(cControl::Message* pMsg) {
    if (mNoUseCursorX != 0) {
        setInputEvent(99u);
        return 0;
    } else {
        setInputEvent(98u);
        return 1;
    }
}

u32 uGUIGPShop::evCtrlNoUseCursorLR(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
            mNoUseCursorX = static_cast<s32>((mNoUseCursorX - (((mNoUseCursorX + (static_cast<unsigned int>(mNoUseCursorX + 3) >> 31)) + 3u) & 0xFFFFFFFEu)) + 3u);
        } else {
            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                mNoUseCursorX = static_cast<s32>((mNoUseCursorX - (((mNoUseCursorX + (static_cast<unsigned int>(mNoUseCursorX + 1) >> 31)) + 1u) & 0xFFFFFFFEu)) + 1u);
            }
        }
        setInputEvent(102u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIGPShop::evCtrlHistoryCancel(cControl::Message* pMsg) {
    setInputEvent(92u);
    return 1;
}

u32 uGUIGPShop::evCtrlHistoryDecide(cControl::Message* pMsg) {
    setInputEvent(104u);
    return 1;
}

void uGUIGPShop::updateShopPage(u32 MenuId) {
    if (mpNoList != nullptr) {
        mpNoList->setVisible(mShopItemNum == 0);
    }
    mShopScrollbar.clearInfo();
    f32 top = 0.0f;
    f32 ofsh = static_cast<f32>(getVariableInitParamU32FromId(4u));
    mShopOfsH = ofsh;
    for (s32 idx = 0; idx < mShopItemNum; idx++) {
        cScrollShopItemList* plist = new (16u) cScrollShopItemList(top, top + ofsh);
        top += ofsh;
        mShopScrollbar.addInfo(plist);
    }
    cGUIObjPolygon* ppoly = nullptr;
    f32 sizeh = 100.0f;
    getCastObject(ppoly, 0x22fu, 0xbu);
    if (ppoly != nullptr) {
        sizeh = ppoly->getSize().y;
    }
    f32 barh = ofsh * 7.0f;
    mShopScrollbar.setupList(sizeh, barh, 0.0f, sizeh, 0, 0.0f, true);
    s32 pos = mShopControl.getCurrentPos(4u);
    mShopControl.resetItemNum(4u, mShopItemNum, 0u);
    if (pos < mShopItemNum) {
        mShopControl.setCurrentPos(4u, pos);
    } else {
        mShopControl.setCurrentPos(4u, mShopItemNum - 1);
    }
}

void uGUIGPShop::setDetail(bool IsDisp) {
    if (!IsDisp || !isEnableDetailDisp()) {
        setInstanceVisibleTree(mShopDetail.pNull, false);
        return;
    }
    if (updateDetail()) {
        setInstanceVisibleTree(mShopDetail.pNull, true);
    }
}

void uGUIGPShop::setDetailExplain(uGUIGPShop::_ItemDetail& Detail, MT_CTSTR pExplain) {
    if (Detail.pDetail != nullptr) {
        setObjectMessage(Detail.pDetail, pExplain, 0, false);
        f32 winh = Detail.pDetail->getMessageHeight() + (getVariableInitParamS32FromId(21) / 2 + 8.0f);
        if (winh < getVariableInitParamS32FromId(21)) {
            winh = getVariableInitParamS32FromId(21);
        } else if (winh > getVariableInitParamS32FromId(22)) {
            winh = getVariableInitParamS32FromId(22);
        }
        setCenterWindowSize(Detail.pWindowLC, winh);
        setCenterWindowSize(Detail.pWindowCC, winh);
        setCenterWindowSize(Detail.pWindowRC, winh);
        setBottomWindowPos(Detail.pWindowLD, winh);
        setBottomWindowPos(Detail.pWindowCD, winh);
        setBottomWindowPos(Detail.pWindowRD, winh);
    }
}

bool uGUIGPShop::lineupRequestServer() {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    s32 t1 = mShopControl.getCurrentPos(2u);
    nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES* t2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopMenuListPacket();
    if (static_cast<unsigned int>(t1) < t2->m_Items.mLength) {
        return t0->getGPShopLineup(static_cast<CDataGPShopDisplayType*>(t2->m_Items.getBuffer()[t1])->m_unID);
    } else {
        return t0->getGPShopLineup(0u);
    }
}

bool uGUIGPShop::urlRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCAPChargeURL();
}

bool uGUIGPShop::buyGoldStoneRequestServer() {
    nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
    if (plist != nullptr) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->changeCAPToGP(static_cast<CDataCAPtoGPChangeElement*>(plist->m_List.getBuffer()[mShopControl.getCurrentPos(7u)])->m_unID);
    } else {
        return false;
    }
}

bool uGUIGPShop::buyRequestServer() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->reqGPShopBuyItem(pitem->m_unID);
}

bool uGUIGPShop::useRequestServer() {
    nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
    if (ppacket != nullptr) {
        cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        return t0->getGPUseAvailableItem(static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(mStatusControl.getCurrentPos(4u))])->m_unID);
    } else {
        return false;
    }
}

bool uGUIGPShop::use2RequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPUseAvailableItem(mBuyId);
}

void uGUIGPShop::checkBuyCallBack() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->endBrowser();
        mpGPConfirm = new (16u) uGUIGPConfirm();
        if (mpGPConfirm != nullptr) {
            mpGPConfirm->setBasePointerPriority(getNextBasePointerPriority(), 1);
            mpGPConfirm->setItemInfo(getCategoryName(pitem->m_unCategory), pitem->m_wstrName.ptr(), pitem->m_unGP, pitem->m_ucIconId, pitem->m_unLineupID);
            sUnit* psUnit = sUnit::getInstance();
            psUnit->addBottom(static_cast<MOVE_LINE>(psUnit->getNextMoveLineId(getMoveLine())), mpGPConfirm, getUnitGroup());
        }
    }
}

bool uGUIGPShop::checkBuyPawnRequestServer() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getGPShopCanBuyPawn(pitem->m_unLineupID);
}

void uGUIGPShop::checkBuyCallBackPawn() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGPShopCanBuyPawn()) {
        checkBuyCallBack();
    } else {
        setAlreadyBuyDialog();
    }
}

bool uGUIGPShop::checkBuyVoiceRequestServer() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->getGPShopCanBuyPawnVoice(pitem->m_unLineupID);
}

void uGUIGPShop::checkBuyCallBackPawnVoice() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRecvGPShopCanBuyPawnVoice()) {
        checkBuyCallBack();
    } else {
        setAlreadyBuyDialog();
    }
}

void uGUIGPShop::setAlreadyBuyDialog() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem != nullptr) {
        mpDialog = new (16u) uGUISystemMsg(0, 0, false);
        if (mpDialog != nullptr) {
            mpDialog->setBasePointerPriority(getNextBasePointerPriority(), 1);
            mpDialog->setMsgAnalyzeWorkText(0, pitem->m_wstrName.ptr(), -1);
            mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x52), -1);
            mpDialog->setMode(0);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpDialog, getUnitGroup());
        }
    }
}

void uGUIGPShop::buyCallBack() {
    clearAllShopMenuRequest();
    if (isRequestServerMove()) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::lineupRequestServer);
        mServerCommandStatusRsv = 223;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::lineupCallBackForBuy);
        mpServerFailedFuncRsv = static_cast<ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::lineupRequestServer);
        mServerCommandStatus = 223;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::lineupCallBackForBuy);
        mpServerFailedFunc = static_cast<ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
}

void uGUIGPShop::useCallBack2() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return;
    }
    if (mBuyIdList.length() > 0) {
        mBuyId = mBuyIdList.at(0)->m_unvalue;
        mBuyIdList.erase(0);
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::use2RequestServer);
            mServerCommandStatusRsv = cNetGameServer::COM_GP_COURSE_USE_FROM_AVAILABLE;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::useCallBack2);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::use2RequestServer);
            mServerCommandStatus = cNetGameServer::COM_GP_COURSE_USE_FROM_AVAILABLE;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::useCallBack2);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
        pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 0x28), 0, pitem->m_wstrName.ptr(), nullptr, 0, 0, true);
        updateDetail();
        updateLineupForBuy();
    }
}

__attribute__((weak)) void uGUIGPShop::lineupCallBackForBuy() {
    DDON_STUB("uGUIGPShop::lineupCallBackForBuy")
    /* stub */
}

void uGUIGPShop::useCallBack3() {
    const CDataGPShopDisplayLineup* pitem = getItemInfo();
    if (pitem == nullptr) {
        return;
    }
    if (mBuyIdList.length() > 0) {
        mBuyId = mBuyIdList.at(0)->m_unvalue;
        mBuyIdList.erase(0);
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIGPShop::use2RequestServer);
            mServerCommandStatusRsv = cNetGameServer::COM_GP_COURSE_USE_FROM_AVAILABLE;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIGPShop::useCallBack3);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIGPShop::use2RequestServer);
            mServerCommandStatus = cNetGameServer::COM_GP_COURSE_USE_FROM_AVAILABLE;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIGPShop::useCallBack3);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x28),
            0,
            pitem->m_wstrName.ptr(),
            nullptr,
            0,
            0,
            true);
        mpDialog2 = new (16u) uGUISystemMsg(0, 0, false);
        if (mpDialog2 != nullptr) {
            mpDialog2->setBasePointerPriority(getNextBasePointerPriority(), 1);
            mpDialog2->setMsgAnalyzeWorkText(0, pitem->m_wstrName.ptr(), -1);
            mpDialog2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x28), -1);
            mpDialog2->setMode(0);
            sUnit::getInstance()->addBottom(
                static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())),
                mpDialog2,
                getUnitGroup());
        }
    }
}

void uGUIGPShop::buyGSCallBack() {
    nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getChangeCAPToGPPacket();
    if (ppacket != nullptr) {
        mCAPNum = ppacket->CAP();
        updateCAP();
    }
    mChargeScrollbar.setupAllItem();
    nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCAPToGPChangeListPacket();
    if (plist != nullptr) {
        MtString str;
        str.format("%d", plist->m_List[mShopControl.getCurrentPos(7)]->m_unGP);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 416), 0, str, nullptr, 0, 0, true);
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 416), 20, nullptr, true, str.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 240);
    }
}

void uGUIGPShop::useCallBack() {
    nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
    if (ppacket == nullptr) {
        return;
    }
    sGUI* t0 = sGUI::getInstance();
    MT_CTSTR t1 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 41u);
    s32 t2 = mStatusControl.getCurrentPos(4u);
    static_cast<sGUIExt*>(t0)->requestAnnounce(t1, 0u, static_cast<CDataGPCourseAvailable*>(ppacket->m_Items.mpArray[static_cast<unsigned int>(t2)])->m_wstrName.ptr(), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    mIsUsedRequest = false;
    mIsNoUseRequest = false;
    startType();
}

__attribute__((weak)) void uGUIGPShop::manageExecBrowser() {
    DDON_STUB("uGUIGPShop::manageExecBrowser")
    /* stub */
}

void uGUIGPShop::setItemURL(MtString& Str) {
    MtString strid;
    strid.format("");
    
    switch (mType) {
        case 0: {
            const CDataGPShopDisplayLineup* pitem = getItemInfo();
            if (pitem != nullptr) {
                cGUIUtility::setItemAddURL(strid, pitem->m_unCategory, pitem->m_unLineupID, 0);
            }
            break;
        }
        case 2: {
            if (mStatusControl.getCurrentPos(3) > 0) {
                if (mStatusControl.getCurrentPos(3) < mUsedCourseNum + 1) {
                    nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseValidListPacket();
                    if (ppacket != nullptr) {
                        CDataGPCourseValid* pitem = ppacket->Items()[mStatusControl.getCurrentPos(3) - 1];
                        if (pitem != nullptr) {
                            cGUIUtility::setItemAddURL(strid, 1, 0, pitem->m_unCourseID);
                        }
                    }
                } else if (mStatusControl.getCurrentPos(3) < mLegendPawnNum + mUsedCourseNum + 1) {
                    nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES* plist = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetFreeRentalPawnListPacket();
                    if (plist != nullptr) {
                        const CDataFreeRentalPawnList* ppawn = plist->FreeRentalPawnList().at(mStatusControl.getCurrentPos(3) - 1 - mUsedCourseNum);
                        if (ppawn != nullptr) {
                            cGUIUtility::setItemAddURL(strid, 3, 0, ppawn->m_unPawnId);
                        }
                    }
                } else if (mStatusControl.getCurrentPos(3) < mLegendPawnNum + mUsedCourseNum + mCpResetNum + 1) {
                    cGUIUtility::setItemAddURL(strid, 8, 0, 0);
                }
            }
            break;
        }
        case 3: {
            nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* ppacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPShopCourseAvailableListPacket();
            if (ppacket != nullptr) {
                CDataGPCourseAvailable* pitem = ppacket->Items()[mStatusControl.getCurrentPos(4)];
                if (pitem != nullptr) {
                    cGUIUtility::setItemAddURL(strid, 1, pitem->m_unLineupID, 0);
                }
            }
            break;
        }
    }
    
    cGUIUtility::setURL(Str, 3, strid);
}

void uGUIGPShop::setStartType(uGUIGPShop::SHOPMENU_TYPE Type) {
    switch (Type) {
        case SHOPMENU_CHARGE:
        {
            mType = 1;
            break;
        }
        case SHOPMENU_USED:
        {
            mType = 2;
            break;
        }
        case SHOPMENU_VOICE_PICKUP:
        {
            mType = 0;
            break;
        }
        case SHOPMENU_VOICE_MAN:
        {
            mType = 0;
            break;
        }
        case SHOPMENU_VOICE_WOMAN:
        {
            mType = 0;
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIGPShop::setSystemMessageForBuy() {
    MtString str;
    u32 category;
    static_cast<sGUIExt*>(sGUI::getInstance())->getSaveString(1, str, &category);
    sChat::getInstance()->addMessage(
        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19f),
        sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
        nullptr,
        true,
        str.ptr(),
        nullptr,
        0,
        0,
        0,
        0,
        nullptr,
        nullptr,
        nullptr,
        0);
    switch (category) {
    case 2:
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1a1),
            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
            nullptr,
            true,
            nullptr,
            nullptr,
            0,
            0,
            0,
            0,
            nullptr,
            nullptr,
            nullptr,
            0);
        break;
    case 3:
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1a2),
            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
            nullptr,
            true,
            nullptr,
            nullptr,
            0,
            0,
            0,
            0,
            nullptr,
            nullptr,
            nullptr,
            0);
        break;
    case 7:
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1a3),
            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
            nullptr,
            true,
            nullptr,
            nullptr,
            0,
            0,
            0,
            0,
            nullptr,
            nullptr,
            nullptr,
            0);
        break;
    case 8:
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1b9),
            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
            nullptr,
            true,
            nullptr,
            nullptr,
            0,
            0,
            0,
            0,
            nullptr,
            nullptr,
            nullptr,
            0);
        break;
    case 9:
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1ba),
            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
            nullptr,
            true,
            nullptr,
            nullptr,
            0,
            0,
            0,
            0,
            nullptr,
            nullptr,
            nullptr,
            0);
        break;
    default:
        break;
    }
}

const MtDTI& uGUIGPShop::getDTI() const {
    return uGUIGPShop::DTI;
}

const MtDTI& uGUIGPShop::cScrollShopItemList::getDTI() const {
    return uGUIGPShop::cScrollShopItemList::DTI;
}

const MtDTI& uGUIGPShop::cScrollHistoryItemList::getDTI() const {
    return uGUIGPShop::cScrollHistoryItemList::DTI;
}

const MtDTI& uGUIGPShop::cScrollStatusItemList::getDTI() const {
    return uGUIGPShop::cScrollStatusItemList::DTI;
}

void uGUIGPShop::cScrollStatusItemList::addMouseTouchList(cControl* pCtrl, s32 Pos) {
    if (pCtrl == nullptr) {
        return;
    }
    if (mpItem == nullptr) {
        return;
    }
    pCtrl->addMouseTouchListLight(mpItem->mpInstMouseCollision, mpItem->mpObjMouseCollision, Pos, 0);
    pCtrl->addMouseTouchListLight(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpItem) + 216)), reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpItem) + 224)), Pos, 1);
}

const MtDTI& uGUIGPShop::cScrollTicketItemList::getDTI() const {
    return uGUIGPShop::cScrollTicketItemList::DTI;
}

const MtDTI& uGUIGPShop::cScrollChargeItemList::getDTI() const {
    return uGUIGPShop::cScrollChargeItemList::DTI;
}

const MtDTI& uGUIGPShop::cScrollCOGDispList::getDTI() const {
    return uGUIGPShop::cScrollCOGDispList::DTI;
}

const MtDTI& uGUIGPShop::cScrollCOGItemList::getDTI() const {
    return uGUIGPShop::cScrollCOGItemList::DTI;
}

const MtDTI& uGUIGPShop::cScrollHistoryDispList::getDTI() const {
    return uGUIGPShop::cScrollHistoryDispList::DTI;
}

const MtDTI& uGUIGPShop::cScrollStatusDispList::getDTI() const {
    return uGUIGPShop::cScrollStatusDispList::DTI;
}

const MtDTI& uGUIGPShop::cScrollTicketDispList::getDTI() const {
    return uGUIGPShop::cScrollTicketDispList::DTI;
}

const MtDTI& uGUIGPShop::cScrollChargeDispList::getDTI() const {
    return uGUIGPShop::cScrollChargeDispList::DTI;
}

const MtDTI& uGUIGPShop::cScrollShopDispList::getDTI() const {
    return uGUIGPShop::cScrollShopDispList::DTI;
}

inline uGUIGPShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::MyDTI uGUIGPShop::DTI("uGUIGPShop", &::uGUIBase::DTI, 26368ul, 0u, 0u);

inline uGUIGPShop::cScrollShopItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollShopItemList::MyDTI uGUIGPShop::cScrollShopItemList::DTI("uGUIGPShop::cScrollShopItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollShopDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollShopDispList::MyDTI uGUIGPShop::cScrollShopDispList::DTI("uGUIGPShop::cScrollShopDispList", &::uGUIBase::cScrollListItemBase::DTI, 216ul, 0u, 0u);

inline uGUIGPShop::cScrollChargeItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollChargeItemList::MyDTI uGUIGPShop::cScrollChargeItemList::DTI("uGUIGPShop::cScrollChargeItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollChargeDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollChargeDispList::MyDTI uGUIGPShop::cScrollChargeDispList::DTI("uGUIGPShop::cScrollChargeDispList", &::uGUIBase::cScrollListItemBase::DTI, 216ul, 0u, 0u);

inline uGUIGPShop::cScrollStatusDispBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollStatusDispBase::MyDTI uGUIGPShop::cScrollStatusDispBase::DTI("uGUIGPShop::cScrollStatusDispBase", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 1u);

inline uGUIGPShop::cScrollTicketItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollTicketItemList::MyDTI uGUIGPShop::cScrollTicketItemList::DTI("uGUIGPShop::cScrollTicketItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollTicketDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollTicketDispList::MyDTI uGUIGPShop::cScrollTicketDispList::DTI("uGUIGPShop::cScrollTicketDispList", &::uGUIGPShop::cScrollStatusDispBase::DTI, 120ul, 0u, 0u);

inline uGUIGPShop::cScrollStatusItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollStatusItemList::MyDTI uGUIGPShop::cScrollStatusItemList::DTI("uGUIGPShop::cScrollStatusItemList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIGPShop::cScrollStatusDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollStatusDispList::MyDTI uGUIGPShop::cScrollStatusDispList::DTI("uGUIGPShop::cScrollStatusDispList", &::uGUIGPShop::cScrollStatusDispBase::DTI, 232ul, 0u, 0u);

inline uGUIGPShop::cScrollHistoryItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollHistoryItemList::MyDTI uGUIGPShop::cScrollHistoryItemList::DTI("uGUIGPShop::cScrollHistoryItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollHistoryDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollHistoryDispList::MyDTI uGUIGPShop::cScrollHistoryDispList::DTI("uGUIGPShop::cScrollHistoryDispList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline uGUIGPShop::cScrollCOGItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollCOGItemList::MyDTI uGUIGPShop::cScrollCOGItemList::DTI("uGUIGPShop::cScrollCOGItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIGPShop::cScrollCOGDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShop::cScrollCOGDispList::MyDTI uGUIGPShop::cScrollCOGDispList::DTI("uGUIGPShop::cScrollCOGDispList", &::uGUIBase::cScrollListItemBase::DTI, 520ul, 0u, 0u);

