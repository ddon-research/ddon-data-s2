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

const MtDTI& uGUIClanShop::getDTI() const {
    return uGUIClanShop::DTI;
}

void* uGUIClanShop::operator new(size_t sz, u32 align) {
    return uGUIClanShop::getAllocator()->memAlloc(sz, align, uGUIClanShop::DTI.getID());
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

__attribute__((weak)) void uGUIClanShop::setup() {
    DDON_STUB("uGUIClanShop::setup")
    /* stub */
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

__attribute__((weak)) void uGUIClanShop::setFlowId(u32 flow_id, bool is_init) {
    DDON_STUB("uGUIClanShop::setFlowId")
    /* stub */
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

__attribute__((weak)) void uGUIClanShop::moveEvent() {
    DDON_STUB("uGUIClanShop::moveEvent")
    /* stub */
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

__attribute__((weak)) void uGUIClanShop::setupList() {
    DDON_STUB("uGUIClanShop::setupList")
    /* stub */
}

__attribute__((weak)) bool uGUIClanShop::isEnoughCondition(const uGUIClanShop::cListInfo* pInfo) {
    DDON_STUB("uGUIClanShop::isEnoughCondition")
    return {};
}

__attribute__((weak)) void uGUIClanShop::updateDetail() {
    DDON_STUB("uGUIClanShop::updateDetail")
    /* stub */
}

__attribute__((weak)) void uGUIClanShop::setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    DDON_STUB("uGUIClanShop::setupListItem")
    /* stub */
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

void uGUIClanShop::setupConfirm() {
    // Approximate from the ELF
    s32 v0_0;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    MtObject* v1_2;
    if (static_cast<unsigned int>(v0_0) >= mList.mListCtrl.mInfoArray.mLength) {
        v1_2 = nullptr;
    } else {
        v1_2 = mList.mListCtrl.mInfoArray.getBuffer()[v0_0];
    }
    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
    mpGUISystemMsg = t0;
    t0->mMode = 2;
    t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
    uGUISystemMsg* t1 = mpGUISystemMsg;
    t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
    mpGUISystemMsg->setDefaultChoicePos(1, -1);
    mpGUISystemMsg->setCancelChoicePos(1, -1);
    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
    mpGUISystemMsg->setMsgAnalyzerWork(0u, reinterpret_cast<MT_CTSTR>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_2) + 48)));
    mpGUISystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_2) + 64)));
    if (v1_2 != nullptr) {
        cListInfo* pInfo = static_cast<cListInfo*>(v1_2);
        if ((pInfo->mIconId - 1u) <= 3u) {
            unsigned int v2_0 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 0; case 1u: return 20; case 2u: return 40; case 3u: return 1; default: return 0; } }(pInfo->mIconId - 1u);
            if (static_cast<int>(v2_0) > 39) {
                if (v2_0 == 40) {
                    uGUISystemMsg* t3 = mpGUISystemMsg;
                    t3->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u), -1);
                }
                sUnit* t5 = sUnit::getInstance();
                t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                return;
            } else {
                if (v2_0 != 0) {
                    if (v2_0 == 1) {
                        uGUISystemMsg* t2 = mpGUISystemMsg;
                        t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 32u), -1);
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                        mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                        return;
                    } else {
                        if (v2_0 != 20) {
                            sUnit* t5 = sUnit::getInstance();
                            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            return;
                        }
                    }
                }
                uGUISystemMsg* t4 = mpGUISystemMsg;
                t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u), -1);
                sUnit* t5 = sUnit::getInstance();
                t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                return;
            }
        } else {
            uGUISystemMsg* t4 = mpGUISystemMsg;
            t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u), -1);
            sUnit* t5 = sUnit::getInstance();
            t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            return;
        }
    } else {
        uGUISystemMsg* t4 = mpGUISystemMsg;
        t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u), -1);
        sUnit* t5 = sUnit::getInstance();
        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
        mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        return;
    }
}

__attribute__((weak)) void uGUIClanShop::updateConfirm() {
    DDON_STUB("uGUIClanShop::updateConfirm")
    /* stub */
}

__attribute__((weak)) void uGUIClanShop::setupNotice() {
    DDON_STUB("uGUIClanShop::setupNotice")
    /* stub */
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

__attribute__((weak)) u32 uGUIClanShop::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIClanShop::evCtrlDecide")
    return {};
}

u32 uGUIClanShop::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIClanShop::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) bool uGUIClanShop::evCtrlScrl(cControl::Message* msg) {
    DDON_STUB("uGUIClanShop::evCtrlScrl")
    return {};
}

MtObject* uGUIClanShop::MyDTI::newInstance() const {
    return new (16u) uGUIClanShop;
}

const MtDTI& uGUIClanShop::cListItem::getDTI() const {
    return uGUIClanShop::cListItem::DTI;
}

MtObject* uGUIClanShop::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIClanShop::cListItem;
}

const MtDTI& uGUIClanShop::cListInfo::getDTI() const {
    return uGUIClanShop::cListInfo::DTI;
}

MtObject* uGUIClanShop::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIClanShop::cListInfo;
}

inline uGUIClanShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanShop::MyDTI uGUIClanShop::DTI("uGUIClanShop", &::uGUIBase::DTI, 5856ul, 0u, 0u);

inline uGUIClanShop::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanShop::cListInfo::MyDTI uGUIClanShop::cListInfo::DTI("uGUIClanShop::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

inline uGUIClanShop::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClanShop::cListItem::MyDTI uGUIClanShop::cListItem::DTI("uGUIClanShop::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

