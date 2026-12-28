// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIClanShop.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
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
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIClanShop::MyDTI::newInstance() const {
    return new (16u) uGUIClanShop;
}

void* uGUIClanShop::operator new(size_t sz, u32 align) {
    return uGUIClanShop::getAllocator()->memAlloc(sz, align, uGUIClanShop::DTI.getID());
}

MtObject* uGUIClanShop::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIClanShop::cListInfo;
}

MtObject* uGUIClanShop::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIClanShop::cListItem;
}

uGUIClanShop::uGUIClanShop() : uGUIBase(0u, false), mpGUIRes(nullptr), mMode(MODE_FUNCTION), mFlowId(FLOW_NONE), mNextFlowId(FLOW_NONE), mRequestFlag(0u), mIsChangeConcierge(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpGUISystemMsg(nullptr) {
    setEndType(ENDTYPE_EXIT);
    orBaseF(BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUIClanShop"), 0, false);
    setOpenSE(31);
}

uGUIClanShop::~uGUIClanShop() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIClanShop::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIClanShop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CLANSHOP_GUI"), 129u, 1474864750l))) == nullptr)) {
        return false;
    }
    loadGMD("RES_ID_CLAN_KYOTEN_GMD", 0u);
    loadGMD("RES_ID_CLAN_SHOP_LINEUPS_GMD", 1u);
    return true;
}

void uGUIClanShop::kill() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    this->uGUIBase::kill();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanConciergeGetListPacket();
}

void uGUIClanShop::move() {
    this->uGUIBase::move();
}

void uGUIClanShop::updatePtr() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

__attribute__((weak)) void uGUIClanShop::setup() {
    DDON_STUB("uGUIClanShop::setup")
    /* stub */
}

u32 uGUIClanShop::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

void uGUIClanShop::setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    if (pItem == nullptr || pInfo == nullptr) {
        return;
    }
    cListItem* pListItem = static_cast<cListItem*>(pItem);
    cListInfo* pListInfo = static_cast<cListInfo*>(pInfo);
    cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
    cGUIUtility::setCurrentFrame(pListItem->mpInstAnimIcon, getIconFrame(pListInfo), true);
    cGUIUtility::setVisible(pListItem->mpInstAnimIcon, true);
    setObjectMessage(pListItem->mpObjMsgName, pListInfo->mpName, 0, false);
    f32 frame = 0.0f;
    switch (mMode) {
    case MODE_FUNCTION:
        frame = 0.0f;
        break;
    case MODE_BUFF:
        frame = 1.0f;
        break;
    case MODE_CHANGE_MANAGER:
        frame = 2.0f;
        break;
    }
    cGUIUtility::setCurrentFrame(pItem->mpInstFocus, frame, true);
    if (pListInfo->mIsBought) {
        u32 msg_index = 4;
        switch (mMode) {
        case MODE_FUNCTION:
            msg_index = 4;
            break;
        case MODE_BUFF:
            msg_index = 13;
            break;
        case MODE_CHANGE_MANAGER:
            msg_index = 31;
            break;
        }
        setObjectMessage(pListItem->mpObjMsgCaution, getGMDMsg(msg_index, 0), 0, false);
    }
    mTempStr.format("%d", pListInfo->mPrice);
    setObjectMessage(pListItem->mpObjMsgCpVal, mTempStr.ptr(), 0, false);
    setObjectMessage(pListItem->mpObjMsgCpUnit, "<UNIT CP>", 0, false);
}

void uGUIClanShop::hideListItem(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem == nullptr) {
        return;
    }
    cListItem* pListItem = static_cast<cListItem*>(pItem);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgCaution), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgCpVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgCpUnit), "", 0u, false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), false);
}

u32 uGUIClanShop::evCtrlDecide(cControl::Message* msg) {
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr && (pInfo->mIsBought || !pInfo->mIsPermission || !pInfo->mIsEnoughCondition || !pInfo->mIsEnoughCP)) {
        if (pInfo->mIsBought) {
            if (mMode == MODE_FUNCTION) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(16, 0), 1, nullptr, nullptr, 0, 0, true);
            } else if (mMode == MODE_BUFF) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(20, 0), 1, nullptr, nullptr, 0, 0, true);
            } else if (mMode == MODE_CHANGE_MANAGER) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(27, 0), 1, nullptr, nullptr, 0, 0, true);
            }
        } else if (!pInfo->mIsPermission) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(mMode == MODE_CHANGE_MANAGER ? 26 : 17, 0), 1, nullptr, nullptr, 0, 0, true);
        } else if (!pInfo->mIsEnoughCondition) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(18, 0), 1, nullptr, nullptr, 0, 0, true);
        } else if (!pInfo->mIsEnoughCP) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(19, 0), 1, nullptr, nullptr, 0, 0, true);
        }
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
        setInputEvent(INPUTEVENT_NOT_SELECT);
        return false;
    }
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(INPUTEVENT_DECIDE);
    return true;
}

u32 uGUIClanShop::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUIClanShop::updateMove() {
    mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
    mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
    mDetail.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    if (mFlowId != 4) {
        if (mFlowId == 3) {
            updateConfirm();
        } else {
            if (mFlowId == 2) {
                updateDetail();
            }
        }
    } else {
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                mpGUISystemMsg->mEndType = 0;
                mpGUISystemMsg->end();
                mpGUISystemMsg = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                if (mMode != 2) {
                    if (mMode <= 1u) {
                        setFlowId(2u, true);
                    }
                } else {
                    setFlowId(5u, true);
                }
            }
        } else {
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            if (mMode != 2) {
                if (mMode <= 1u) {
                    setFlowId(2u, true);
                }
            } else {
                setFlowId(5u, true);
            }
        }
    }
}

void uGUIClanShop::updateExit() {
    end();
}

__attribute__((weak)) void uGUIClanShop::updateDetail() {
    DDON_STUB("uGUIClanShop::updateDetail")
    /* stub */
}

void uGUIClanShop::updateConfirm() {
    if (mpGUISystemMsg && mpGUISystemMsg->getResult() != RESULT_EXIT) {
        return;
    }
    const s32 select = mpGUISystemMsg ? mpGUISystemMsg->getChoicePos(-1) : -1;
    if (mpGUISystemMsg) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    if (select == 0) {
        if (mMode == 0) {
            setRequest(2);
        } else if (mMode == 1) {
            setRequest(3);
        } else if (mMode == 2) {
            setRequest(5);
        }
        requestServer(4);
    } else {
        setFlowId(2, false);
    }
}

void uGUIClanShop::setFlowId(u32 flow_id, bool is_init) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    mList.mListCtrl.setAutoDispPointer(false);
    switch (mFlowId) {
    case FLOW_LIST:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setEnableKey(true);
        mList.mListCtrl.setAutoDispPointer(true);
        if (is_init) {
            setupList();
        }
        adjustListCursor(is_init);
        break;
    case FLOW_CONFIRM:
        setupConfirm();
        break;
    case FLOW_NOTICE:
        setupNotice();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUIClanShop::updateExit);
        break;
    }
}

__attribute__((weak)) void uGUIClanShop::setupList() {
    DDON_STUB("uGUIClanShop::setupList")
    /* stub */
}

void uGUIClanShop::setupConfirm() {
    cListInfo* pInfo = getListInfo();
    mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    mpGUISystemMsg->setMode(uGUISystemMsg::MODE_YON);
    mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1), 0, nHuman::JOB_ID_NONE, -1, true);
    mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), 0, nHuman::JOB_ID_NONE, -1, true);
    mpGUISystemMsg->setDefaultChoicePos(uGUISystemMsg::INSTYON_NO, -1);
    mpGUISystemMsg->setCancelChoicePos(uGUISystemMsg::INSTYON_NO, -1);
    mpGUISystemMsg->setMsgAnalyzerAutoClear(false);
    mpGUISystemMsg->setMsgAnalyzerWork(0, pInfo->mpName);
    mpGUISystemMsg->setMsgAnalyzerWork(1, static_cast<s32>(pInfo->mPrice));
    switch (pInfo != nullptr ? getIconFrame(pInfo) : 0) {
    case 0:
    case 20:
        mpGUISystemMsg->setText(getGMDMsg(10, 0), -1);
        break;
    case 40:
        mpGUISystemMsg->setText(getGMDMsg(14, 0), -1);
        break;
    case 1:
        mpGUISystemMsg->setText(getGMDMsg(32, 0), -1);
        break;
    }
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
    mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUIClanShop::setupNotice() {
    cListInfo* pInfo = getListInfo();
    mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    mpGUISystemMsg->setMsgAnalyzerAutoClear(false);
    mpGUISystemMsg->setMsgAnalyzerWork(0, pInfo->mpName);
    switch (pInfo ? getIconFrame(pInfo) : 0) {
    case 0:
        mpGUISystemMsg->setText(getGMDMsg(8, 0), -1);
        break;
    case 20:
        mpGUISystemMsg->setText(getGMDMsg(9, 0), -1);
        break;
    case 40:
        mpGUISystemMsg->setText(getGMDMsg(15, 0), -1);
        break;
    case 1:
        mpGUISystemMsg->setText(getGMDMsg(33, 0), -1);
        break;
    }
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
    mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUIClanShop::moveInput() {
    if (mFlowId != 2) {
        return;
    }
    mMain.mClose.execute();
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    mList.mListCtrl.executeCtrl();
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->execute();
}

void uGUIClanShop::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        adjustListCursor(false);
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        eventDecide();
        break;
    case INPUTEVENT_CANCEL:
        eventCancel();
        break;
    case INPUTEVENT_CLOSE:
        eventClose();
        break;
    case INPUTEVENT_ADJUST_CURSOR:
        eventAdjustCursor();
        break;
    }
}

bool uGUIClanShop::evCtrlScrl(cControl::Message* msg) {
    if (msg == nullptr || msg->reason != nGUIExt::MOUSE_DECIDE) {
        return true;
    }
    adjustListCursor(false);
    evCtrlDecide(msg);
    return false;
}

bool uGUIClanShop::isEnoughCondition(const uGUIClanShop::cListInfo* pInfo) {
    if (!pInfo) {
        return true;
    }
    if (getClanLevel() < pInfo->mNeedLevel) {
        return false;
    }
    const CommonU32Vec* pRequireLineupId = pInfo->mpRequireLineupId;
    if (pRequireLineupId) {
        for (u32 i = 0; i < pRequireLineupId->length(); i++) {
            const CDataCommonU32* pLineupId = pRequireLineupId->at(i);
            if (pLineupId && !isHaveLineup(pLineupId->m_unvalue)) {
                return false;
            }
        }
    }
    return true;
}

void uGUIClanShop::requestNext() {
    if (isRequest(REQ_FLAG_GET_FUNCTION_ITEM_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIClanShop::requestGetFunctionItemList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_CLAN_SHOP_FUNCTION_ITEM_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackGetFunctionItemList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIClanShop::requestGetFunctionItemList);
            mServerCommandStatus = cNetGameServer::COM_GET_CLAN_SHOP_FUNCTION_ITEM_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackGetFunctionItemList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_BUFF_ITEM_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIClanShop::requestGetBuffItemList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_CLAN_SHOP_BUFF_ITEM_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackGetBuffItemList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIClanShop::requestGetBuffItemList);
            mServerCommandStatus = cNetGameServer::COM_GET_CLAN_SHOP_BUFF_ITEM_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackGetBuffItemList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_BUY_FUNCTION_ITEM)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIClanShop::requestBuyFunctionItem);
            mServerCommandStatusRsv = cNetGameServer::COM_BUY_CLAN_SHOP_FUNCTION_ITEM;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackBuyFunctionItem);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIClanShop::requestBuyFunctionItem);
            mServerCommandStatus = cNetGameServer::COM_BUY_CLAN_SHOP_FUNCTION_ITEM;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackBuyFunctionItem);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_BUY_BUFF_ITEM)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIClanShop::requestBuyBuffItem);
            mServerCommandStatusRsv = cNetGameServer::COM_BUY_CLAN_SHOP_BUFF_ITEM;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackBuyBuffItem);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIClanShop::requestBuyBuffItem);
            mServerCommandStatus = cNetGameServer::COM_BUY_CLAN_SHOP_BUFF_ITEM;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackBuyBuffItem);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_CONCIERGE_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIClanShop::requestGetConciergeList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_CLAN_CONCIERGE_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackGetConciergeList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIClanShop::requestGetConciergeList);
            mServerCommandStatus = cNetGameServer::COM_GET_CLAN_CONCIERGE_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackGetConciergeList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_CHANGE_CONCIERGE)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIClanShop::requestChangeConcierge);
            mServerCommandStatusRsv = cNetGameServer::COM_CLAN_CONCIERGE_UPDATE;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackChangeConcierge);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIClanShop::requestChangeConcierge);
            mServerCommandStatus = cNetGameServer::COM_CLAN_CONCIERGE_UPDATE;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIClanShop::callbackChangeConcierge);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

bool uGUIClanShop::requestGetFunctionItemList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanShopFunctionItemList();
}

void uGUIClanShop::callbackGetFunctionItemList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestNext();
}

bool uGUIClanShop::requestGetBuffItemList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanShopBuffItemList();
}

void uGUIClanShop::callbackGetBuffItemList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestNext();
}

bool uGUIClanShop::requestBuyFunctionItem() {
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->buyClanShopFunctionItem(pInfo->mLineupId);
}

void uGUIClanShop::callbackBuyFunctionItem() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestNext();
}

bool uGUIClanShop::requestBuyBuffItem() {
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->buyClanShopBuffItem(pInfo->mLineupId);
}

void uGUIClanShop::callbackBuyBuffItem() {
    mRequestFlag = mRequestFlag & 0xFFFFFFF7u;
    requestNext();
}

bool uGUIClanShop::requestGetConciergeList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanConciergeList();
}

void uGUIClanShop::callbackGetConciergeList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFEFu;
    requestNext();
}

bool uGUIClanShop::requestChangeConcierge() {
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateClanConcierge(pInfo->mLineupId, pInfo->mPrice);
}

void uGUIClanShop::callbackChangeConcierge() {
    mIsChangeConcierge = true;
    mRequestFlag = mRequestFlag & 0xFFFFFFDFu;
    requestNext();
}

const MtDTI& uGUIClanShop::getDTI() const {
    return uGUIClanShop::DTI;
}

const MtDTI& uGUIClanShop::cListItem::getDTI() const {
    return uGUIClanShop::cListItem::DTI;
}

const MtDTI& uGUIClanShop::cListInfo::getDTI() const {
    return uGUIClanShop::cListInfo::DTI;
}

inline uGUIClanShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanShop::MyDTI uGUIClanShop::DTI("uGUIClanShop", &::uGUIBase::DTI, 5856ul, 0u, 0u);

inline uGUIClanShop::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanShop::cListInfo::MyDTI uGUIClanShop::cListInfo::DTI("uGUIClanShop::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

inline uGUIClanShop::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanShop::cListItem::MyDTI uGUIClanShop::cListItem::DTI("uGUIClanShop::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

inline void uGUIClanShop::eventCancel() {
    setFlowId(FLOW_END, true);
}

inline void uGUIClanShop::eventClose() {
    setFlowId(FLOW_END, true);
}

