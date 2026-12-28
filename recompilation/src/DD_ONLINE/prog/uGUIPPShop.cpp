// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPPShop.h"
#include "Protocol/PacketData/CharacterParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cPlayPointInfo.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rArchive.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPPShopBuy.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIPPShop::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop;
}

MtObject* uGUIPPShop::cJobInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cJobInfo;
}

MtObject* uGUIPPShop::cItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cItemInfo;
}

MtObject* uGUIPPShop::cBuyInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cBuyInfo;
}

MtObject* uGUIPPShop::cItemListSync::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cItemListSync;
}

MtObject* uGUIPPShop::cScrollJobInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollJobInfoList;
}

MtObject* uGUIPPShop::cScrollJobDispList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollJobDispList;
}

MtObject* uGUIPPShop::cScrollItemInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollItemInfoList;
}

MtObject* uGUIPPShop::cScrollItemDispList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollItemDispList;
}

uGUIPPShop::uGUIPPShop() : uGUIBase(0u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpShopBuyRes(nullptr), mpItem01Res(nullptr), mpJobControl(nullptr), mpItemControl(nullptr), mpBuyDialog(nullptr), mpConfirmDialog(nullptr), mpEndDialog(nullptr), mpPopDetail(nullptr), mpJobScroll(nullptr), mpItemScroll(nullptr), mpDialogNull(nullptr), mpDetailNull(nullptr), mpJobListCollision(nullptr), mpItemListCollision(nullptr), mpCurrentSync(nullptr), mRequestJobId(0u), mFocus(UI_FOCUS_NONE), mJobIdx(0u), mJobListNum(0u), mItemListNum(0u), mJobListBaseY(0.0f), mItemListBaseY(0.0f), mJobLevelCap(0u) {
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPPShop"), 0u, false);
    setupContextJobInfo();
}

void uGUIPPShop::setupContextJobInfo() {
    const cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(const_cast<cContextInstHm*>(pContext));
    u8 idx = 0;
    mJobInfo.setAutoDelete(true);
    for (u8 i = 0; i < nHuman::JOB_ID_NUM; i++) {
        const nGUIExt::JobParam* pParam = cGUIUtility::GetJobParam(i);
        if (pParam != nullptr) {
            const nJobParam::cJobInfo& JobInfo = pPlInfo->getJobInfo(pParam->mJobId);
            cJobInfo* pJob = new (16u) cJobInfo(pParam->mJobId, idx, 0, JobInfo.getLv());
            mJobInfo.add(pJob);
            idx++;
        }
    }
    mpCurrentJob = getJobInfo(cContextInterface::getJob(pContext));
}

uGUIPPShop::~uGUIPPShop() {
    if (mpCurrentSync != nullptr) {
        delete mpCurrentSync;
        mpCurrentSync = nullptr;
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpBuyDialog != nullptr) {
        mpBuyDialog->mEndType = 0;
        mpBuyDialog->end();
    }
    mpBuyDialog = nullptr;
    if (mpConfirmDialog != nullptr) {
        mpConfirmDialog->mEndType = 0;
        mpConfirmDialog->end();
    }
    mpConfirmDialog = nullptr;
    if (mpEndDialog != nullptr) {
        mpEndDialog->mEndType = 0;
        mpEndDialog->end();
    }
    mpEndDialog = nullptr;
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpShopBuyRes != nullptr) {
        mpShopBuyRes->release();
        mpShopBuyRes = nullptr;
    }
    if (mpItem01Res != nullptr) {
        mpItem01Res->release();
        mpItem01Res = nullptr;
    }
}

void uGUIPPShop::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    initPPShop();
    play(0.0f);
    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPPShop::requestPlayPoint);
        mServerCommandStatusRsv = 536;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPPShop::callbackPlayPoint);
        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPPShop::requestPlayPoint);
        mServerCommandStatus = 536;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPPShop::callbackPlayPoint);
        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
        mServerRno = 0;
        mServerResult = 0;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPPShop::updateWait);
}

void uGUIPPShop::initPPShop() {
    setPlayingFlow(getFlow(6), true);
    play(0.0f);
    
    mVariableList.JobListOfsY = static_cast<f32>(getVariableInitParamS32FromId(14));
    mVariableList.ItemListOfsY = static_cast<f32>(getVariableInitParamS32FromId(3));
    mVariableList.JobCursorX = static_cast<f32>(getVariableInitParamS32FromId(15));
    mVariableList.ItemCursorX = static_cast<f32>(getVariableInitParamS32FromId(5));
    mVariableList.MouseCollisionX = static_cast<f32>(getVariableInitParamS32FromId(12));
    
    setWindowTitle(
        4,
        2,
        6,
        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29),
        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6));
    
    cGUIInstAnimation* pInst = nullptr;
    cGUIObjMessage* pMsg = nullptr;
    getCastInstance(pInst, 249);
    if (pInst != nullptr) {
        getCastObject(pMsg, pInst, 17);
        if (pMsg != nullptr) {
            setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16), 0, false);
        }
        getCastObject(pMsg, pInst, 19);
        if (pMsg != nullptr) {
            setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 37), 0, false);
        }
        getCastObject(pMsg, pInst, 18);
        if (pMsg != nullptr) {
            setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1), 0, false);
        }
    }
    
    getCastInstance(mpJobScroll, 302);
    
    JobInst& jobInstMaster = mJobInst[0].mInst;
    getCastInstance(jobInstMaster.pNull, 299);
    if (jobInstMaster.pNull != nullptr) {
        getCastInstance(jobInstMaster.pInst, 300);
        if (jobInstMaster.pInst != nullptr) {
            getCastObject(pMsg, jobInstMaster.pInst, 2);
            if (pMsg != nullptr) {
                setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
            }
            getCastObject(jobInstMaster.pPP, jobInstMaster.pInst, 5);
            if (jobInstMaster.pPP != nullptr) {
                setObjectMessage(jobInstMaster.pPP, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
            }
            getCastObject(jobInstMaster.pLevelNum, jobInstMaster.pInst, 3);
            getCastObject(jobInstMaster.pPPNum, jobInstMaster.pInst, 4);
        }
        jobInstMaster.mJobIcon.setup(this, getInstance(276, false));
        applyCast(mJobInst[0].mpInstMouseCollision, jobInstMaster.pInst);
        getCastObject(mJobInst[0].mpObjMouseCollision, jobInstMaster.pInst, 6);
        mJobListBaseY = jobInstMaster.pNull->getPositionY();
        jobInstMaster.pNull->setVisible(false);
    }
    
    for (u32 i = 1; i < JOB_LIST_INST_MAX; i++) {
        JobInst& jobInst = mJobInst[i].mInst;
        applyCast(jobInst.pNull, ManageDuplicate(jobInstMaster.pNull, mpJobScroll));
        if (jobInst.pNull != nullptr) {
            applyCast(jobInst.pInst, jobInst.pNull->getDuplicateInstanceFromId(300));
            if (jobInst.pInst != nullptr) {
                getCastObject(pMsg, jobInst.pInst, 2);
                if (pMsg != nullptr) {
                    setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), 0, false);
                }
                getCastObject(jobInst.pPP, jobInst.pInst, 5);
                if (jobInst.pPP != nullptr) {
                    setObjectMessage(jobInst.pPP, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
                }
                getCastObject(jobInst.pLevelNum, jobInst.pInst, 3);
                getCastObject(jobInst.pPPNum, jobInst.pInst, 4);
            }
            cGUIInstance* pJobIcon = jobInst.pNull->getDuplicateInstanceFromId(276);
            jobInst.mJobIcon.setup(this, pJobIcon);
            applyCast(mJobInst[i].mpInstMouseCollision, jobInst.pInst);
            getCastObject(mJobInst[i].mpObjMouseCollision, jobInst.pInst, 6);
            jobInst.pNull->setExecuteTree(true);
        }
    }
    
    getCastInstance(mpItemScroll, 263);
    
    ItemInst& itemInstMaster = mItemInst[0].mInst;
    getCastInstance(itemInstMaster.pNull, 12);
    if (itemInstMaster.pNull != nullptr) {
        getCastInstance(itemInstMaster.pInst, 82);
        if (itemInstMaster.pInst != nullptr) {
            getCastObject(itemInstMaster.pName, itemInstMaster.pInst, 2);
            getCastObject(itemInstMaster.pPrice, itemInstMaster.pInst, 6);
            getCastObject(itemInstMaster.pStock, itemInstMaster.pInst, 9);
            getCastObject(pMsg, itemInstMaster.pInst, 4);
            if (pMsg != nullptr) {
                setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 38), 0, false);
            }
            getCastObject(pMsg, itemInstMaster.pInst, 8);
            if (pMsg != nullptr) {
                setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
            }
            applyCast(mItemInst[0].mpInstMouseCollision, itemInstMaster.pInst);
            getCastObject(mItemInst[0].mpObjMouseCollision, itemInstMaster.pInst, 3);
        }
        itemInstMaster.mItemIcon.setup(this, getInstance(221, false), getInstance(222, false), nullptr);
        mItemListBaseY = itemInstMaster.pNull->getPositionY();
        itemInstMaster.pNull->setVisible(false);
    }
    
    for (u32 i = 1; i < ITEM_LIST_INST_MAX; i++) {
        ItemInst& itemInst = mItemInst[i].mInst;
        applyCast(itemInst.pNull, ManageDuplicate(itemInstMaster.pNull, mpItemScroll));
        if (itemInst.pNull != nullptr) {
            applyCast(itemInst.pInst, itemInst.pNull->getDuplicateInstanceFromId(82));
            if (itemInst.pInst != nullptr) {
                getCastObject(itemInst.pName, itemInst.pInst, 2);
                getCastObject(itemInst.pPrice, itemInst.pInst, 6);
                getCastObject(itemInst.pStock, itemInst.pInst, 9);
                getCastObject(pMsg, itemInst.pInst, 4);
                if (pMsg != nullptr) {
                    setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 38), 0, false);
                }
                getCastObject(pMsg, itemInst.pInst, 8);
                if (pMsg != nullptr) {
                    setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
                }
                applyCast(mItemInst[i].mpInstMouseCollision, itemInst.pInst);
                getCastObject(mItemInst[i].mpObjMouseCollision, itemInst.pInst, 3);
                itemInst.pInst->setExecute(true);
            }
            cGUIInstance* pItemIcon = itemInst.pNull->getDuplicateInstanceFromId(221);
            cGUIInstance* pItemIconBase = itemInst.pNull->getDuplicateInstanceFromId(222);
            itemInst.mItemIcon.setup(this, pItemIcon, pItemIconBase, nullptr);
            itemInst.pNull->setExecute(true);
        }
    }
    
    mClose.setup(this, getInstance(243, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIPPShop::evCtrlClose));
    mGuide.setup(this, getInstance(268, false), 0.0f);
    
    {
        cGUIInstance* pInstScrollBar = getInstance(301, false);
        cGUIInstance* pInstNullScroll = mpJobScroll;
        cGUIObject* pObjWheelArea = getObjectFromId(298, 17);
        mJobScrollbar.mpOwner = this;
        mJobScrollbar.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIPPShop::updateScrollJobListDisp);
        mJobScrollbar.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIPPShop::updateScrollJobListHide);
        mJobScrollbar.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
        if (pInstScrollBar != nullptr) {
            pInstScrollBar->setVisible(false);
        }
    }
    for (u32 i = 0; i < JOB_LIST_INST_MAX; i++) {
        mJobScrollbar.addItem(&mJobInst[i]);
    }
    cGUIInstAnimation* pJobListAnim = nullptr;
    getCastInstance(pJobListAnim, 298);
    if (pJobListAnim != nullptr) {
        getCastObject(mpJobListCollision, pJobListAnim, 17);
    }
    const MtFloat2 jobCursorSize(mVariableList.JobCursorX, mVariableList.JobListOfsY);
    mJobScrollbar.setupCursor(getInstance(303, false), jobCursorSize, jobCursorSize.y);
    mItemScrollbar.setFocusCursor(false);
    uGUIBase::cReferenceUIVlCursor* pJobCursor = mJobScrollbar.getCursor();
    pJobCursor->setPointerPosOfs(MtVector2(0.0f, 20.0f));
    
    {
        cGUIInstance* pInstScrollBar = getInstance(158, false);
        cGUIInstance* pInstNullScroll = mpItemScroll;
        cGUIObject* pObjWheelArea = getObjectFromId(241, 17);
        mItemScrollbar.mpOwner = this;
        mItemScrollbar.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIPPShop::updateScrollItemListDisp);
        mItemScrollbar.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIPPShop::updateScrollItemListHide);
        mItemScrollbar.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
        if (pInstScrollBar != nullptr) {
            pInstScrollBar->setVisible(false);
        }
    }
    for (u32 i = 0; i < ITEM_LIST_INST_MAX; i++) {
        mItemScrollbar.addItem(&mItemInst[i]);
    }
    cGUIInstAnimation* pItemListAnim = nullptr;
    getCastInstance(pItemListAnim, 241);
    if (pItemListAnim != nullptr) {
        getCastObject(mpItemListCollision, pItemListAnim, 17);
    }
    const MtFloat2 itemCursorSize(mVariableList.ItemCursorX, mVariableList.ItemListOfsY);
    mItemScrollbar.setupCursor(getInstance(246, false), itemCursorSize, itemCursorSize.y);
    mItemScrollbar.setFocusCursor(false);
    uGUIBase::cReferenceUIVlCursor* pItemCursor = mItemScrollbar.getCursor();
    pItemCursor->setPositionY(-mItemListBaseY);
    
    getCastInstance(mpDetailNull, 208);
    mpPopDetail = new (16u) uGUIPopDetail01(this, false);
    if (mpPopDetail != nullptr) {
        mpPopDetail->setDraw(false);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopDetail, getUnitGroup());
        mpPopDetail->setBasePointerPriority(getNextBasePointerPriority(), 0);
        if (mpDetailNull != nullptr) {
            const MtVector4 pos = getInstancePositionRoot(mpDetailNull, nullptr);
            mpPopDetail->setPos(MtVector3(pos.x, pos.y, pos.z));
        }
    }
    
    getCastInstance(mpDialogNull, 242);
    mpBuyDialog = new (16u) uGUIPPShopBuy();
    if (mpBuyDialog != nullptr) {
        mpBuyDialog->setDraw(false);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpBuyDialog, getUnitGroup());
        mpBuyDialog->setBasePointerPriority(getNextBasePointerPriority(), 0);
        const MtVector4 pos = getInstancePositionRoot(mpDialogNull, nullptr);
        mpBuyDialog->setPos(MtVector3(pos.x, pos.y, pos.z));
    }
    
    for (u32 i = 0; i < JOB_NUM; i++) {
        mItemInfo[i].reserve(ITEM_LIST_JOB_MAX);
        mItemInfo[i].setAutoDelete(true);
    }
    
    mBuyList.setAutoDelete(true);
    mItemSyncList.setAutoDelete(true);
    
    cPlayPointInfo* pPP = sGame::getInstance()->getPlayPointInfo();
    if (pPP != nullptr) {
        mJobLevelCap = pPP->getPlayPointJobLevel();
    }
}

bool uGUIPPShop::requestPlayPoint() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPlayPointList();
}

void uGUIPPShop::callbackPlayPoint() {
    reloadJobPlayPoint();
    setupPPShop();
}

void uGUIPPShop::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIPPShop::kill() {
    this->uGUIBase::kill();
}

void uGUIPPShop::adjustScale() {
    uGUIBase::adjustScale();
    if (mpBuyDialog != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mpDialogNull, nullptr));
        mpBuyDialog->setPos(pos);
    }
    if (mpPopDetail != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mpDetailNull, nullptr));
        mpPopDetail->setPos(pos);
    }
}

bool uGUIPPShop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PLAYPOINT_GUI"), 129u, 1470203036l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SHOP_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpShopBuyRes == nullptr) && ((mpShopBuyRes = static_cast<rArchive*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_UGUISHOPBUY_ALT"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpItem01Res == nullptr) && ((mpItem01Res = static_cast<rArchive*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_UGUIITEM01_ALT"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPPShop::updatePtr() {
    if (mpBuyDialog != nullptr) {
        if (!mpBuyDialog->isEnable()) {
            mpBuyDialog = nullptr;
        }
    }
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpConfirmDialog != nullptr) {
        if (!mpConfirmDialog->isEnable()) {
            mpConfirmDialog = nullptr;
        }
    }
    if (mpEndDialog != nullptr) {
        if (!mpEndDialog->isEnable()) {
            mpEndDialog = nullptr;
        }
    }
}

void uGUIPPShop::moveInput() {
    if (static_cast<unsigned int>(mFocus - 1) <= 1) {
        mClose.execute();
        mJobScrollbar.executeCtrl();
        mItemScrollbar.executeCtrl();
    }
}

void uGUIPPShop::moveEvent() {
    if (mJobScrollbar.moveEvent()) {
        if (mpJobControl != nullptr) {
            setupItemList(mpJobControl->getCurrentPos());
        }
        if (mFocus != UI_FOCUS_JOB) {
            shiftJobList();
        } else {
            updateJobListCursor(true);
        }
    } else if (mItemScrollbar.moveEvent()) {
        if (mFocus != UI_FOCUS_ITEM) {
            shiftItemList();
        } else {
            updateItemListCursor(true);
        }
    } else {
        s32 pos;
        switch (getInputEvent()) {
        case INPUTEVENT_END:
        case INPUTEVENT_JOB_CANCEL:
            setNextFunc(&uGUIPPShop::updateEnd);
            break;
        case INPUTEVENT_JOB_DECIDE:
            shiftItemList();
            break;
        case INPUTEVENT_JOB_DENY:
            pos = mpJobControl != nullptr ? mpJobControl->getCurrentPos() : 0;
            if (mJobIdx != pos) {
                setupItemList(pos);
            }
            shiftJobList();
            break;
        case INPUTEVENT_JOB_LCLICK:
            pos = mpJobControl != nullptr ? mpJobControl->getCurrentPos() : 0;
            if (mJobIdx != pos) {
                setupItemList(pos);
                shiftJobList();
            } else {
                shiftItemList();
            }
            break;
        case INPUTEVENT_ITEM_DECIDE:
        case INPUTEVENT_ITEM_LCLICK:
            shiftBuyDialog();
            break;
        case INPUTEVENT_ITEM_DENY:
            if (mFocus == UI_FOCUS_JOB) {
                shiftItemList();
            } else {
                updateItemListCursor(true);
            }
            reqNoBuyAnnounce();
            break;
        case INPUTEVENT_ITEM_CANCEL:
            shiftJobList();
            break;
        }
    }
}

void uGUIPPShop::setupItemList(u8 idx) {
    if (idx > 9) {
        return;
    }
    mJobIdx = idx;
    setupShopLineup(idx);
    MtTypedArray<cItemInfo>& info = mItemInfo[idx];
    mItemListNum = info.length();
    mItemScrollbar.clearInfo();
    mpItemControl = nullptr;
    for (u32 i = 0; i < 14; i++) {
        setInstanceVisibleTree(mItemInst[i].mInst.pNull, false);
    }
    if (mItemListNum == 0) {
        return;
    }
    f32 top = 0.0f;
    f32 ofsh = mVariableList.ItemListOfsY;
    for (u32 i = 0; i < mItemListNum; i++) {
        cScrollItemInfoList* plist = new (16u) cScrollItemInfoList(top, top + ofsh);
        plist->mpItemInfo = info[i];
        mItemScrollbar.addInfo(plist);
        top += ofsh;
    }
    f32 size = 100.0f;
    if (mpItemListCollision != nullptr) {
        size = mpItemListCollision->getSize().y;
    }
    mItemScrollbar.setupList(size, size, 0.0f, size, 0, 0.0f, true);
    mpItemControl = mItemScrollbar.getCtrl();
    if (mpItemControl != nullptr) {
        mpItemControl->setMessageEvent(&uGUIPPShop::evCtrlItemDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpItemControl->setMessageEvent(&uGUIPPShop::evCtrlItemCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpItemControl->setMessageEvent(&uGUIPPShop::evCtrlItemLClick, nGUIExt::MOUSE_LCLICK, nullptr);
    }
    if (mpItemControl != nullptr) {
        mpItemControl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
}

void uGUIPPShop::shiftJobList() {
    setupFocus(UI_FOCUS_JOB);
    updateItemListCursor(false);
    updateJobListCursor(true);
}

void uGUIPPShop::shiftItemList() {
    setupFocus(UI_FOCUS_ITEM);
    updateJobListCursor(false);
    updateItemListCursor(true);
}

void uGUIPPShop::updateEnd() {
    end();
}

void uGUIPPShop::shiftBuyDialog() {
    cItemInfo* pInfo = getCurrentItemInfo();
    if (pInfo == nullptr) { return; }
    cJobInfo* pJob = getCurrentJobInfo();
    if (pJob == nullptr) { return; }
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pInfo->mItemId);
    if (pParam == nullptr) { return; }
    if (pInfo->mIsSelectStorage) {
        if (mpBuyDialog != nullptr) {
            mpBuyDialog->beginBuy(pInfo->mItemId, pInfo->mPrice, pJob->mPp, pInfo->mIsCountLimit ? 1 : 99);
        }
    } else {
        mpConfirmDialog = new (16u) uGUISystemMsg(0, 0, false);
        if (mpConfirmDialog == nullptr) { return; }
        mpConfirmDialog->setBasePointerPriority(getNextBasePointerPriority(), 1);
        mpConfirmDialog->setMsgAnalyzeWorkText(0, pParam->getItemName(), -1);
        mpConfirmDialog->setMsgAnalyzeWorkText(1, pInfo->mPrice, -1);
        mpConfirmDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 40), -1);
        mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 182, nullptr);
        mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5, nullptr);
        mpConfirmDialog->setMode(2);
        mpConfirmDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3), 0, nHuman::JOB_ID_NONE, -1, true);
        mpConfirmDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4), 0, nHuman::JOB_ID_NONE, -1, true);
        mpConfirmDialog->setDefaultChoicePos(0, -1);
        mpConfirmDialog->setCancelChoicePos(1, -1);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpConfirmDialog, getUnitGroup());
        mpConfirmDialog->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
    updateItemListCursor(false);
    uGUIBase::cReferenceUIVlCursor* pCur = mItemScrollbar.getCursor();
    pCur->setVisible(true);
    if (mFocus == UI_FOCUS_JOB) {
        pCur->setCtrlPos(mpItemControl != nullptr ? mpItemControl->getCurrentPos() : 0, true);
    } else {
        pCur->setCtrlPos(mpItemControl != nullptr ? mpItemControl->getCurrentPos() : 0, false);
    }
    setupFocus(UI_FOCUS_DIALOG);
}

void uGUIPPShop::reqNoBuyAnnounce() {
    cItemInfo* pItem = getCurrentItemInfo();
    if (pItem == nullptr) {
        return;
    }
    cJobInfo* pJob = getCurrentJobInfo();
    if (pJob == nullptr) {
        return;
    }
    if (pJob->mLevel < mJobLevelCap) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 41), 1, nullptr, nullptr, 0, 0, true);
        return;
    }
    if (pItem->mUnableReason != 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 42), 1, nullptr, nullptr, 0, 0, true);
        return;
    }
    if (pJob->mPp < pItem->mPrice) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 43), 1, nullptr, nullptr, 0, 0, true);
    }
}

u32 uGUIPPShop::evCtrlClose(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

void uGUIPPShop::updateScrollJobListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    cScrollJobDispList* pdisp = static_cast<cScrollJobDispList*>(pDispItem);
    cScrollJobInfoList* pinfo = static_cast<cScrollJobInfoList*>(pListItem);
    if (pdisp == nullptr || pinfo == nullptr) {
        return;
    }
    pdisp->mIndex = Index;
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(pdisp->mInst.pNull, true);
    pdisp->mInst.pNull->setPositionY(mJobListBaseY + Index * mVariableList.JobListOfsY);
    cJobInfo* pJob = pinfo->mpJobInfo;
    if (pJob == nullptr) {
        return;
    }
    pdisp->mInst.mJobIcon.setWithSecret(pJob->mId);
    if (pdisp->mInst.pLevelNum != nullptr) {
        if (pJob->mLevel == 0) {
            setObjectMessage(pdisp->mInst.pLevelNum, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41), 0, false);
        } else {
            MtString str;
            str.format("%d", pJob->mLevel);
            setObjectMessage(pdisp->mInst.pLevelNum, str, 0, false);
        }
    }
    if (pdisp->mInst.pPP != nullptr) {
        pdisp->mInst.pPP->setVisible(pJob->mLevel != 0);
    }
    if (pdisp->mInst.pPPNum != nullptr) {
        pdisp->mInst.pPPNum->setVisible(pJob->mLevel != 0);
        MtString str;
        str.format("%d", pJob->mPp);
        setObjectMessage(pdisp->mInst.pPPNum, str, 0, false);
    }
}

void uGUIPPShop::updateScrollJobListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollJobDispList* pdisp = static_cast<cScrollJobDispList*>(pDispItem);
    pdisp->mIndex = -1;
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
}

void uGUIPPShop::updateScrollItemListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pListItem == nullptr) {
        return;
    }
    cScrollItemDispList* pdisp = static_cast<cScrollItemDispList*>(pDispItem);
    pdisp->mIndex = static_cast<s32>(Index);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), true);
    pdisp->mInst.pNull->setPositionY(mItemListBaseY + (mVariableList.ItemListOfsY * static_cast<float>(Index)));
    setupScrollItemDisp(pdisp, static_cast<cScrollItemInfoList*>(pListItem));
}

void uGUIPPShop::updateScrollItemListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollItemDispList* pdisp = static_cast<cScrollItemDispList*>(pDispItem);
    pdisp->mIndex = -1;
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
}

void uGUIPPShop::setupPPShop() {
    mFocus = 1;
    cControl* v0_1 = mpJobControl;
    if (v0_1 != nullptr) {
        v0_1->mCtrlF = v0_1->mCtrlF & 0xFFFFFFF7u;
    }
    cControl* v1_0 = mpItemControl;
    if (v1_0 != nullptr) {
        v1_0->mCtrlF = v1_0->mCtrlF | 8u;
    }
    cControl* v2_0;
    if (v0_1 == nullptr) {
        v2_0 = v1_0;
    } else {
        v0_1->setFocus(true);
        v2_0 = mpItemControl;
    }
    if (v2_0 != nullptr) {
        v2_0->setFocus(true);
    }
    clearItemListSync();
    mJobIdx = 0;
    cJobInfo* t0 = mpCurrentJob;
    u8 v4_0;
    if (t0 != nullptr) {
        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sGUI::getInstance()) + 38280)) >> (t0->mId & 31)) & 1u) != 0) {
            u8 t1 = t0->mIdx;
            mJobIdx = t1;
            v4_0 = t1;
        } else {
            v4_0 = 0;
        }
    } else {
        v4_0 = 0;
    }
    setupJobList(v4_0);
    setupItemList(mJobIdx);
    sQuestManagerExt::getInstance()->notifyOpenPPShop();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPPShop::updateMove);
}

void uGUIPPShop::clearItemListSync() {
    mpCurrentSync = nullptr;
    for (u32 i = 0; i < mItemSyncList.length(); i++) {
        mItemSyncList[i]->mIdx = 0;
        mItemSyncList[i]->mpList->erase();
    }
    mItemSyncList.erase();
}

void uGUIPPShop::setupJobList(u8 idx) {
    mJobScrollbar.clearInfo();
    f32 top = 0.0f;
    f32 ofsh = mVariableList.JobListOfsY;
    for (u32 i = 0; i < mJobInfo.length(); i++) {
        cScrollJobInfoList* plist = new (16u) cScrollJobInfoList(top, top + ofsh);
        plist->mpJobInfo = mJobInfo[i];
        mJobScrollbar.addInfo(plist);
        top += ofsh;
    }
    f32 size = 100.0f;
    if (mpJobListCollision != nullptr) {
        size = mpJobListCollision->getSize().y;
    }
    mJobScrollbar.setupList(size, ofsh * 10.0f, 0.0f, size, 0, 0.0f, true);
    mpJobControl = mJobScrollbar.getCtrl();
    if (mpJobControl != nullptr) {
        mpJobControl->setMessageEvent(&uGUIPPShop::evCtrlJobDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpJobControl->setMessageEvent(&uGUIPPShop::evCtrlJobCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpJobControl->setMessageEvent(&uGUIPPShop::evCtrlJobLClick, nGUIExt::MOUSE_LCLICK, nullptr);
    }
    uGUIBase::cReferenceUIVlCursor* pCursor = mJobScrollbar.getCursor();
    mJobScrollbar.setCurrentPos(idx);
    mJobScrollbar.setListPos(static_cast<u32>(idx), true);
    pCursor->setCtrlPos(idx, true);
}

void uGUIPPShop::updateMove() {
    for (u32 i = 0; i < 14; ++i) {
        mItemInst[i].mInst.mItemIcon.update();
    }
    mClose.update();
    switch (mFocus) {
    case UI_FOCUS_JOB:
        updateJobList();
        break;
    case UI_FOCUS_ITEM:
        updateItemList();
        break;
    case UI_FOCUS_DIALOG:
        updateDialog();
        break;
    }
    mJobScrollbar.update(getDeltaTime());
    mItemScrollbar.update(getDeltaTime());
    updateItemDetail();
    updateGuide();
    updateIndicator();
}

u32 uGUIPPShop::evCtrlJobDecide(cControl::Message* pMsg) {
    s32 pos = mpJobControl != nullptr ? mpJobControl->getCurrentPos() : 0;
    if (getItemListSyncNum(pos) != 0) {
        setInputEvent(INPUTEVENT_JOB_DECIDE);
    } else {
        setInputEvent(INPUTEVENT_JOB_DENY);
        if (pMsg != nullptr) {
            pMsg->changeSE = 20;
        }
    }
    return cControl::RET_CONTINUE;
}

u32 uGUIPPShop::evCtrlJobCancel(cControl::Message* pMsg) {
    setInputEvent(69u);
    return 1;
}

u32 uGUIPPShop::evCtrlJobLClick(cControl::Message* pMsg) {
    u32 v0_0;
    MtObject* * v0_1;
    unsigned int i0_2;
    unsigned char v0_4;
    s32 pos;
    if (mpJobControl != nullptr) {
        v0_0 = mItemSyncList.mLength;
        if (v0_0 == 0) {
            pos = mpJobControl->getCurrentPos();
            setInputEvent(68u);
            if (static_cast<unsigned int>(mJobIdx) == static_cast<unsigned int>(pos)) {
                if (pMsg != nullptr) {
                    pMsg->changeSE = 20;
                }
            }
            return 1;
        } else {
            v0_1 = mItemSyncList.getBuffer();
            i0_2 = 0;
            v0_4 = static_cast<unsigned char>(mpJobControl->getCurrentPos());
            pos = mpJobControl->getCurrentPos();
        }
    } else {
        v0_0 = mItemSyncList.mLength;
        if (v0_0 == 0) {
            pos = 0;
            setInputEvent(68u);
            if (static_cast<unsigned int>(mJobIdx) == static_cast<unsigned int>(pos)) {
                if (pMsg != nullptr) {
                    pMsg->changeSE = 20;
                }
            }
            return 1;
        } else {
            v0_1 = mItemSyncList.getBuffer();
            i0_2 = 0;
            v0_4 = 0;
            pos = 0;
        }
    }
    for (;;) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8)) == v0_4) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 16)) + 8)) != 0) {
                setInputEvent(70u);
                return 1;
            } else {
                break;
            }
        } else {
            if ((i0_2 + 1u) < v0_0) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    setInputEvent(68u);
    if (static_cast<unsigned int>(mJobIdx) == static_cast<unsigned int>(pos)) {
        if (pMsg != nullptr) {
            pMsg->changeSE = 20;
        }
    }
    return 1;
}

void uGUIPPShop::setupShopLineup(u8 idx) {
    if (mpCurrentSync != nullptr) {
        return;
    }
    if (isItemListSync(idx)) {
        return;
    }
    if (idx >= ITEM_LIST_SYNC_MAX) {
        return;
    }
    if (mItemSyncList.length() >= ITEM_LIST_SYNC_MAX) {
        eraseItemListSync(0);
    }
    if (mpCurrentSync != nullptr) {
        delete mpCurrentSync;
        mpCurrentSync = nullptr;
    }
    mpCurrentSync = new (16u) cItemListSync(idx, &mItemInfo[idx]);
    mRequestJobId = mJobInfo[idx]->mId;
    if (isRequestServerMove()) {
        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIPPShop::requestShopLineup);
        mServerCommandStatusRsv = cNetGameServer::COM_GET_PLAY_POINT_SHOP_LINEUP;
        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIPPShop::callbackShopLineup);
        mpServerFailedFuncRsv = nullptr;
    } else {
        mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIPPShop::requestShopLineup);
        mServerCommandStatus = cNetGameServer::COM_GET_PLAY_POINT_SHOP_LINEUP;
        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIPPShop::callbackShopLineup);
        mpServerFailedFunc = nullptr;
        mServerRno = 0;
        mServerResult = 0;
    }
}

u32 uGUIPPShop::evCtrlItemDecide(cControl::Message* pMsg) {
    if (isBuyCheck()) {
        setInputEvent(INPUTEVENT_ITEM_DECIDE);
    } else {
        setInputEvent(INPUTEVENT_ITEM_DENY);
        if (pMsg != nullptr) {
            pMsg->changeSE = 20;
        }
    }
    return cControl::RET_CONTINUE;
}

u32 uGUIPPShop::evCtrlItemCancel(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 1;
}

u32 uGUIPPShop::evCtrlItemLClick(cControl::Message* pMsg) {
    if (isBuyCheck()) {
        setInputEvent(INPUTEVENT_ITEM_LCLICK);
    } else {
        setInputEvent(INPUTEVENT_ITEM_DENY);
        if (pMsg != nullptr) {
            pMsg->changeSE = 20;
        }
    }
    return cControl::RET_SKIP;
}

void uGUIPPShop::reloadJobPlayPointInst() {
    for (u32 i = 0; i < JOB_LIST_INST_MAX; i++) {
        cScrollJobDispList* pdisp = &mJobInst[i];
        if (pdisp->mInst.pPPNum == nullptr) {
            continue;
        }
        cScrollJobInfoList* pinfo = static_cast<cScrollJobInfoList*>(mJobScrollbar.getInfo(pdisp->mIndex));
        if (pinfo != nullptr && pinfo->mpJobInfo != nullptr) {
            MtString str;
            str.format("%d", pinfo->mpJobInfo->mPp);
            setObjectMessage(pdisp->mInst.pPPNum, str, 0, false);
        }
    }
}

void uGUIPPShop::eraseItemListSync(u8 idx) {
    mItemSyncList[0]->mIdx = 0;
    mItemSyncList[0]->mpList->erase();
    mItemSyncList.erase(0);
}

bool uGUIPPShop::requestShopLineup() {
    if ((mRequestJobId - 1u) > 9u) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPlayPointShopLineup(static_cast<unsigned char>(mRequestJobId), static_cast<u8>(0));
    }
}

void uGUIPPShop::callbackShopLineup() {
    nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES* pLineup = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPlayPointShopLineup();
    if (pLineup != nullptr) {
        cJobInfo* pJob = getJobInfo(pLineup->m_ucJobId);
        if (pJob != nullptr) {
            const MtTypedArray<CDataJobValueShopItem>& list = pLineup->m_JobValueShopItemList;
            for (u32 i = 0; i < list.length() && i < 50; i++) {
                mItemInfo[pJob->mIdx].add(new (16u) cItemInfo(list[i]->m_unLineupId, list[i]->m_unItemId, list[i]->m_unPrice, list[i]->m_bIsCountLimit, list[i]->m_bCanSelectStorage, list[i]->m_ucUnableReason));
            }
            mpCurrentSync->mIdx = pJob->mIdx;
            mpCurrentSync->mpList = &mItemInfo[pJob->mIdx];
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearPlayPointShopLineup();
    mItemSyncList.add(mpCurrentSync);
    mpCurrentSync = nullptr;
    setupItemList(mJobIdx);
}

void uGUIPPShop::setupScrollItemDisp(uGUIPPShop::cScrollItemDispList* pDisp, uGUIPPShop::cScrollItemInfoList* pInfo) {
    if (pDisp == nullptr || pInfo == nullptr) {
        return;
    }
    if (pDisp->mInst.pNull == nullptr) {
        return;
    }
    cItemInfo* pItem = pInfo->mpItemInfo;
    if (pItem == nullptr) {
        return;
    }
    cJobInfo* pJob = getCurrentJobInfo();
    if (pJob == nullptr) {
        return;
    }
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pItem->mItemId);
    if (pParam == nullptr) {
        setInstanceVisibleTree(pDisp->mInst.pNull, false);
        return;
    }
    pDisp->mInst.mItemIcon.setIconFromParam(pParam);
    pDisp->mInst.mItemIcon.setSize(static_cast<uGUIBase::cReferenceUIIconItem::SIZE>(38));
    pDisp->mInst.mItemIcon.setVisible(true);
    if (pDisp->mInst.pName != nullptr) {
        setObjectMessage(pDisp->mInst.pName, pParam->getItemName(), 0, false);
    }
    if (pDisp->mInst.pPrice != nullptr) {
        MtString str;
        str.format("%d", pItem->mPrice);
        setObjectMessage(pDisp->mInst.pPrice, str, 0, false);
    }
    if (pDisp->mInst.pInst != nullptr) {
        if (pItem->mUnableReason == 0) {
            if (pItem->mPrice > pJob->mPp || pJob->mLevel < mJobLevelCap) {
                pDisp->mInst.pInst->setSequenceId(1000017);
            } else {
                pDisp->mInst.pInst->setSequenceId(1);
            }
            if (pItem->mIsCountLimit) {
                if (pDisp->mInst.pStock != nullptr) {
                    MtString str;
                    str.format("%d", 1);
                    setObjectMessage(pDisp->mInst.pStock, str, 0, false);
                }
                cGUIUtility::setCurrentFrame(pDisp->mInst.pInst, 0.0f, true);
            } else {
                cGUIUtility::setCurrentFrame(pDisp->mInst.pInst, 1.0f, true);
            }
        } else if (pItem->mUnableReason == 1) {
            pDisp->mInst.pInst->setSequenceId(1000017);
            cGUIUtility::setCurrentFrame(pDisp->mInst.pInst, 2.0f, true);
        }
    }
}

void uGUIPPShop::updateDialog() {
    if (mpBuyDialog->isActiveBuy()) {
        if (mpBuyDialog->isDecide()) {
            mpBuyDialog->endBuy();
            cJobInfo* pJob = getCurrentJobInfo();
            cItemInfo* pItem = getCurrentItemInfo();
            if (mpBuyDialog->getBagNum()) {
                addBuyRequest(pJob, pItem, mpBuyDialog->getBagNum(), 220);
            }
            if (mpBuyDialog->getStorageNum()) {
                addBuyRequest(pJob, pItem, mpBuyDialog->getStorageNum(), 221);
            }
            startBuyRequest();
        } else if (mpBuyDialog->isCancel()) {
            mpBuyDialog->endBuy();
            shiftItemList();
        }
    }
    if (mpConfirmDialog != nullptr && mpConfirmDialog->mResult == RESULT_EXIT) {
        if (mpConfirmDialog->getChoicePos(-1) == 0) {
            addBuyRequest(getCurrentJobInfo(), getCurrentItemInfo(), 0, 0);
            startBuyRequest();
            mItemScrollbar.setFocusCursor(false);
            uGUIBase::cReferenceUIVlCursor* pCur = mItemScrollbar.getCursor();
            pCur->setVisible(true);
        } else {
            shiftItemList();
        }
        if (mpConfirmDialog != nullptr) {
            mpConfirmDialog->exitGUI();
        }
        mpConfirmDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    }
    uGUIBase::cReferenceUIVlCursor* pCur = mItemScrollbar.getCursor();
    if (pCur->getPosition() != pCur->getPosTarget()) {
        pCur->update();
    }
}

void uGUIPPShop::updateItemDetail() {
    if (mpPopDetail == nullptr) {
        return;
    }
    s32 idx = -1;
    if (mpItemControl != nullptr && mpItemControl->isMouseOver()) {
        idx = mpItemControl->getMouseOverPos();
    } else if (mFocus != UI_FOCUS_JOB) {
        idx = mpItemControl != nullptr ? mpItemControl->getCurrentPos() : 0;
    }
    if (idx >= 0 && idx < JOB_NUM) {
        MtTypedArray<cItemInfo>& list = mItemInfo[mJobIdx];
        if (list.length() > idx) {
            u32 itemId = list[idx]->mItemId;
            setupItemDetail(itemId);
        }
    } else {
        mpPopDetail->setDraw(false);
    }
}

void uGUIPPShop::updateGuide() {
    mGuide.clearGuide();
    switch (mFocus) {
    case UI_FOCUS_JOB:
        mGuide.addGuide(cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
        mGuide.addGuide(cReferenceUIBtnGuide::GUIDE_TYPE_CLOSE);
        break;
    case UI_FOCUS_ITEM: {
        mGuide.addGuide(cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
        mGuide.addGuide(cReferenceUIBtnGuide::GUIDE_TYPE_RETURN);
        cItemInfo* pItem = getCurrentItemInfo();
        if (pItem != nullptr) {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pItem->mItemId);
            if (pParam != nullptr && pParam->mCategory == rItemList::CATEGORY_ARMS) {
                mGuide.addGuide(cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
            }
        }
        break;
    }
    }
}

bool uGUIPPShop::requestShopBuy() {
    cBuyInfo* pBuy = mBuyList[0];
    if (pBuy == nullptr) {
        return false;
    }
    bool result = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPlayPointShopBuy(pBuy->mJobId, pBuy->mLineupId, pBuy->mNum, pBuy->mStorageType, pBuy->mPrice);
    mBuyList.erase(0);
    return result;
}

void uGUIPPShop::callbackShopBuy() {
    cItemInfo* pItem = getCurrentItemInfo();
    if (pItem != nullptr) {
        if (pItem->mIsCountLimit) {
            pItem->mUnableReason = 1;
        }
    }
    if (mBuyList.length() != 0) {
        startBuyRequest();
        return;
    }
    nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES* pBuy = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPlayPointShopBuy();
    reloadJobPlayPoint();
    reloadJobPlayPointInst();
    reloadShopLineup();
    mItemScrollbar.setFocusCursor(true);
    shiftItemList();
    if (mpPopDetail != nullptr) {
        mpPopDetail->reqRefresh();
    }
    reqBuyAnnounce();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearPlayPointShopBuy();
}

void uGUIPPShop::addBuyRequest(uGUIPPShop::cJobInfo* pJob, uGUIPPShop::cItemInfo* pItem, u8 num, u8 storageType) {
    if (pJob == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    mBuyList.add(new (16u) cBuyInfo(pJob->mId, pItem->mLineupId, num, storageType, pItem->mPrice * num));
}

void uGUIPPShop::reqBuyAnnounce() {
    cItemInfo* pItem = getCurrentItemInfo();
    if (pItem != nullptr) {
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pItem->mItemId);
        if (pParam != nullptr) {
            sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
            pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(mpGMDRes, 5), 0, pParam->getItemName(), nullptr, 0, 0, true);
        }
    }
}

const MtDTI& uGUIPPShop::getDTI() const {
    return uGUIPPShop::DTI;
}

const MtDTI& uGUIPPShop::cBuyInfo::getDTI() const {
    return uGUIPPShop::cBuyInfo::DTI;
}

const MtDTI& uGUIPPShop::cItemInfo::getDTI() const {
    return uGUIPPShop::cItemInfo::DTI;
}

const MtDTI& uGUIPPShop::cItemListSync::getDTI() const {
    return uGUIPPShop::cItemListSync::DTI;
}

const MtDTI& uGUIPPShop::cJobInfo::getDTI() const {
    return uGUIPPShop::cJobInfo::DTI;
}

const MtDTI& uGUIPPShop::cScrollItemInfoList::getDTI() const {
    return uGUIPPShop::cScrollItemInfoList::DTI;
}

const MtDTI& uGUIPPShop::cScrollJobInfoList::getDTI() const {
    return uGUIPPShop::cScrollJobInfoList::DTI;
}

const MtDTI& uGUIPPShop::cScrollItemDispList::getDTI() const {
    return uGUIPPShop::cScrollItemDispList::DTI;
}

const MtDTI& uGUIPPShop::cScrollJobDispList::getDTI() const {
    return uGUIPPShop::cScrollJobDispList::DTI;
}

inline uGUIPPShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::MyDTI uGUIPPShop::DTI("uGUIPPShop", &::uGUIBase::DTI, 14592ul, 0u, 0u);

inline uGUIPPShop::cJobInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cJobInfo::MyDTI uGUIPPShop::cJobInfo::DTI("uGUIPPShop::cJobInfo", &::cUIObject::DTI, 24ul, 0u, 0u);

inline uGUIPPShop::cItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cItemInfo::MyDTI uGUIPPShop::cItemInfo::DTI("uGUIPPShop::cItemInfo", &::cUIObject::DTI, 32ul, 0u, 0u);

inline uGUIPPShop::cBuyInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cBuyInfo::MyDTI uGUIPPShop::cBuyInfo::DTI("uGUIPPShop::cBuyInfo", &::cUIObject::DTI, 24ul, 0u, 0u);

inline uGUIPPShop::cItemListSync::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cItemListSync::MyDTI uGUIPPShop::cItemListSync::DTI("uGUIPPShop::cItemListSync", &::cUIObject::DTI, 24ul, 0u, 0u);

inline uGUIPPShop::cScrollJobInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cScrollJobInfoList::MyDTI uGUIPPShop::cScrollJobInfoList::DTI("uGUIPPShop::cScrollJobInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIPPShop::cScrollJobDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cScrollJobDispList::MyDTI uGUIPPShop::cScrollJobDispList::DTI("uGUIPPShop::cScrollJobDispList", &::uGUIBase::cScrollListItemBase::DTI, 224ul, 0u, 0u);

inline uGUIPPShop::cScrollItemInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cScrollItemInfoList::MyDTI uGUIPPShop::cScrollItemInfoList::DTI("uGUIPPShop::cScrollItemInfoList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIPPShop::cScrollItemDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShop::cScrollItemDispList::MyDTI uGUIPPShop::cScrollItemDispList::DTI("uGUIPPShop::cScrollItemDispList", &::uGUIBase::cScrollListItemBase::DTI, 528ul, 0u, 0u);

template MtTypedArray<uGUIPPShop::cBuyInfo>::~MtTypedArray();

template MtTypedArray<uGUIPPShop::cItemListSync>::~MtTypedArray();

template MtTypedArray<uGUIPPShop::cItemInfo>::~MtTypedArray();

template MtTypedArray<uGUIPPShop::cJobInfo>::~MtTypedArray();

