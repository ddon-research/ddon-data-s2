// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIRimWarp.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Warp.h"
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
#include "rWarpLocation.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const MtVector2 home_pos(207.0f, 197.0f);

MtObject* uGUIRimWarp::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp;
}

void* uGUIRimWarp::operator new(size_t sz, u32 align) {
    return uGUIRimWarp::getAllocator()->memAlloc(sz, align, uGUIRimWarp::DTI.getID());
}

MtObject* uGUIRimWarp::cHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cHeaderItem;
}

MtObject* uGUIRimWarp::cHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cHeaderInfo;
}

MtObject* uGUIRimWarp::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cListItem;
}

MtObject* uGUIRimWarp::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cListInfo;
}

uGUIRimWarp::uGUIRimWarp() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpWarpLoc(nullptr), mpLobbyWarpLoc(nullptr), mpInstNull(nullptr), mMenuType(MENU_TYPE_GAMEMENU), mFlowId(FLOW_NONE), mNextFlowId(FLOW_NONE), mWarpResult(WARP_RESULT_CANCEL), mNowPlaceIndex(0u), mWarpPlaceId(0u), mWarpPrice(0u), mNowPlaceId(0u), mFavoriteSlot(0u), mRequestFlag(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpDialogCtrl(nullptr), mpTabCtrl(nullptr), mpSystemMsg(nullptr), mPartyWarpSec(0u), mPartyWarpId(0u), mIsPartyWarp(false), mIsFavoriteFree(false), mIsPaid(false), mIsCallOpenSE(true) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIRimWarp"), 0, false);
}

uGUIRimWarp::~uGUIRimWarp() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpWarpLoc != nullptr) {
        mpWarpLoc->release();
        mpWarpLoc = nullptr;
    }
    if (mpLobbyWarpLoc == nullptr) {
        return;
    }
    mpLobbyWarpLoc->release();
    mpLobbyWarpLoc = nullptr;
}

void uGUIRimWarp::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMenuType", &mMenuType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlowId", &mFlowId, 0u, 0u);
}

bool uGUIRimWarp::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_WARP_GUI"), 129u, 1467795096l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpLobbyWarpLoc == nullptr) && ((mpLobbyWarpLoc = static_cast<rWarpLocation*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_LOBBYWARPLOCATIONLIST_WAL"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpWarpLoc == nullptr) && ((mpWarpLoc = static_cast<rWarpLocation*>(uiCreateResource(rArchiveListArray::convTagId("gui_cmn"), rArchiveListArray::convSearchId("RES_ID_WARPLOCATIONLIST_WAL"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIRimWarp::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIRimWarp::updatePtr() {
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

__attribute__((weak)) void uGUIRimWarp::setup() {
    DDON_STUB("uGUIRimWarp::setup")
    /* stub */
}

u32 uGUIRimWarp::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

void uGUIRimWarp::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    switch (pItemBase->mItemType) {
    case ITEMTYPE_HEADER: {
        cHeaderItem* pItem = static_cast<cHeaderItem*>(pItemBase);
        cHeaderInfo* pInfo = static_cast<cHeaderInfo*>(pInfoBase);
        cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
        cGUIUtility::setPosX(pItem->mpInstBase, mList.mListBasePos.x);
        cGUIUtility::setPosY(pItem->mpInstBase, mList.mListBasePos.y + pInfo->mBottomPos - mList.mListOffset);
        setObjectMessage(pItem->mpObjMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getLandNameFromId(pInfo->mLandId), 0, false);
        break;
    }
    case ITEMTYPE_LIST: {
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
        cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
        cGUIUtility::setPosX(pItem->mpInstBase, mList.mListBasePos.x);
        cGUIUtility::setPosY(pItem->mpInstBase, mList.mListBasePos.y + pInfo->mBottomPos - mList.mListOffset);
        const bool isEnable = (pInfo->mPrice <= static_cast<u32>(sItemManager::getInstance()->getRim())) && !pInfo->mIsDisableClanBase;
        const u32 seq_id = pInfo->mIsRegist ? 1000014 : (pInfo->mIsLobby ? 1 : (isEnable ? 1 : 7));
        setSequenceId(pItem->mpInstAnim, seq_id, false);
        cGUIUtility::setCurrentFrame(pItem->mpInstAnimIcon, getIconFrame(pInfo->mIndex, pInfo->mSlot), true);
        setObjectMessage(pItem->mpObjMsgArea, "", 0, false);
        if (pInfo->mIsPartyWarp) {
            setObjectMessage(pItem->mpObjMsgPlace, getMsg(19), 0, false);
        } else {
            setObjectMessage(pItem->mpObjMsgPlace, getPlaceName(pInfo->mIndex), 0, false);
            const u32 area_id = getAreaId(pInfo->mIndex);
            if (area_id != 0) {
                setObjectMessage(pItem->mpObjMsgArea, static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(area_id), 0, false);
            }
        }
        if (pInfo->mIsLobby || pInfo->mIsRegist) {
            setObjectMessage(pItem->mpObjMsgRimVal, "", 0, false);
            setObjectMessage(pItem->mpObjMsgRim, "", 0, false);
        } else {
            MtString str;
            cGUIUtility::makeNumberString(str, pInfo->mPrice, false);
            setObjectMessage(pItem->mpObjMsgRimVal, str.ptr(), 0, false);
            setObjectMessage(pItem->mpObjMsgRim, getCmnMsg(11), 0, false);
        }
        break;
    }
    }
}

void uGUIRimWarp::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == 1) {
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        if (pItem->mpInstAnimIcon != nullptr) {
            pItem->mpInstAnimIcon->cGUIInstAnimation::setCurrentFrame(0.0f, true);
        }
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPlace), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgRim), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgRimVal), "", 0u, false);
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
    } else {
        if (pItemBase->mItemType == 0) {
            cHeaderItem* pItem = static_cast<cHeaderItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
        }
    }
}

u32 uGUIRimWarp::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    bool isDecide = false;
    switch (mFlowId) {
    case FLOW_OUTPOST_TOP:
        if (mpDialogCtrl == nullptr || mpDialogCtrl->getCurrentPos() == 0) {
            if (isAnyEnableWarpPoint()) {
                if (msg != nullptr) {
                    msg->changeSE = 35;
                }
                isDecide = true;
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(17), 1, nullptr, nullptr, 0, 0, true);
            }
        } else if (!isAlreadyRegisted()) {
            isDecide = true;
        }
        break;
    case FLOW_FAVORITE_LIST:
    case FLOW_WARP_LIST: {
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            if (pInfo->mIsDisableClanBase) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 479), 1, nullptr, nullptr, 0, 0, true);
            } else if (pInfo->mPrice <= static_cast<u32>(sItemManager::getInstance()->mPoint[nCharacter::WALLET_POINT_TYPE_RIM])) {
                isDecide = true;
            }
        }
        break;
    }
    case FLOW_REGIST_LIST:
        isDecide = true;
        break;
    default:
        break;
    }
    if (isDecide) {
        setInputEvent(INPUTEVENT_DECIDE);
        return 1;
    }
    if (msg != nullptr) {
        msg->changeSE = 20;
    }
    setInputEvent(2);
    return 0;
}

u32 uGUIRimWarp::evCtrlStart(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(70u);
    return 0;
}

u32 uGUIRimWarp::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUIRimWarp::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mFlowId <= 9u) {
            if (((664u >> (mFlowId & 31u)) & 1u) != 0) {
                if (msg->reason == nGUIExt::MOUSE_MCLICK) {
                    if (msg->pSender != nullptr) {
                        if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                            msg->changeSE = 2;
                            setInputEvent(68u);
                        }
                    }
                    return 0;
                } else {
                    return evCtrlDecide(msg);
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIRimWarp::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(69u);
    return 0;
}

void uGUIRimWarp::updateMove() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(true) && !mIsPaid) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 143), 1, nullptr, nullptr, 0, 0, true);
        } else if (static_cast<sGUIExt*>(sGUI::getInstance())->isBattle()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 142), 1, nullptr, nullptr, 0, 0, true);
        }
        mWarpResult = WARP_RESULT_CANCEL;
        setFlowId(FLOW_END, true);
        return;
    }
    mDialog.mClose.update();
    mDialog.mCursor.update();
    mMain.mClose.update();
    mList.mListCtrl.update(getDeltaTime());
    switch (mFlowId) {
        case FLOW_FAVORITE_WARP_CONFIRM:
        case FLOW_PARTY_WARP_CONFIRM:
        case FLOW_WARP_CONFIRM:
            adjustMapPin(true);
            break;
        case FLOW_FAVORITE_LIST:
        case FLOW_WARP_LIST:
            adjustMapPin(false);
            break;
    }
    switch (mFlowId) {
        case FLOW_FAVORITE_LIST:
            updateFavoriteList();
            break;
        case FLOW_FAVORITE_WARP_CONFIRM:
        case FLOW_PARTY_WARP_CONFIRM:
        case FLOW_WARP_CONFIRM:
        case FLOW_REGIST_CONFIRM:
        case FLOW_OVERWRITE_CONFIRM:
            updateSystemMsg();
            break;
    }
}

void uGUIRimWarp::requestServer(u32 next_flow_id) {
    mNextFlowId = next_flow_id;
    if (mFlowId != FLOW_SERVER_WAIT) {
        setFlowId(FLOW_SERVER_WAIT, true);
    }
    if (isRequest(REQ_FLAG_GET_WARP_POINT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetWarpPointList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_WARP_POINT_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetWarpPointList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetWarpPointList);
            mServerCommandStatus = cNetGameServer::COM_GET_WARP_POINT_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetWarpPointList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_FAVORITE_WARP_POINT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetFavoriteWarpPointList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_FAVORITE_WARP_POINT_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetFavoriteWarpPointList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetFavoriteWarpPointList);
            mServerCommandStatus = cNetGameServer::COM_GET_FAVORITE_WARP_POINT_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetFavoriteWarpPointList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_REGISTER_FAVORITE_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestRegisterFavoriteWarpList);
            mServerCommandStatusRsv = cNetGameServer::COM_REGISTER_FAVORITE_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackRegisterFavoriteWarpList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestRegisterFavoriteWarpList);
            mServerCommandStatus = cNetGameServer::COM_REGISTER_FAVORITE_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackRegisterFavoriteWarpList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestWarp);
            mServerCommandStatusRsv = cNetGameServer::COM_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackWarp);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestWarp);
            mServerCommandStatus = cNetGameServer::COM_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackWarp);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_AREA_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestAreaWarp);
            mServerCommandStatusRsv = cNetGameServer::COM_AREA_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackAreaWarp);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestAreaWarp);
            mServerCommandStatus = cNetGameServer::COM_AREA_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackAreaWarp);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_PARTY_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestPartyWarp);
            mServerCommandStatusRsv = cNetGameServer::COM_PARTY_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackPartyWarp);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestPartyWarp);
            mServerCommandStatus = cNetGameServer::COM_PARTY_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackPartyWarp);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

void uGUIRimWarp::updateExit() {
    end();
}

void uGUIRimWarp::setFlowId(u32 flow_id, bool isInit) {
    mFlowId = flow_id;
    
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpDialogCtrl != nullptr) {
        mpDialogCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    
    mDialog.mCursor.setPosPointerReqAuto(false);
    mList.mListCtrl.setAutoDispCursorPointer(false);
    
    mMain.mGuide.clearGuide();
    
    mMap.mDispIndex = 0xffffffff;
    
    switch (mFlowId) {
    case FLOW_INIT:
        setupInit();
        break;
    
    case FLOW_OUTPOST_TOP:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mDialog.mCursor.setPosPointerReqAuto(true);
    
        if (isInit) {
            setDraw(true);
            setPlayFlow(FLOW_WARP_LIST);
            setupDialog();
        }
        if (mIsCallOpenSE) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 0x16);
            mIsCallOpenSE = false;
        }
        break;
    
    case FLOW_FAVORITE_LIST:
    case FLOW_WARP_LIST:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setEnableKey(true);
        mList.mListCtrl.setAutoDispCursorPointer(true);
    
        if (isInit) {
            setDraw(true);
            setPlayFlow(FLOW_OUTPOST_TOP);
            mMain.mTab.setFocus(mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0, true, true);
            setupList();
            adjustListCursor(true);
        }
        if (mIsCallOpenSE) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 0x23);
            mIsCallOpenSE = false;
        }
        break;
    
    case FLOW_REGIST_LIST:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setEnableKey(true);
        mList.mListCtrl.setAutoDispCursorPointer(true);
    
        if (isInit) {
            setDraw(true);
            setPlayFlow(FLOW_REGIST_LIST);
            setupRegistList();
        }
        if (mIsCallOpenSE) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 0x16);
            mIsCallOpenSE = false;
        }
        break;
    
    case FLOW_FAVORITE_WARP_CONFIRM:
    case FLOW_PARTY_WARP_CONFIRM:
    case FLOW_WARP_CONFIRM:
    case FLOW_REGIST_CONFIRM:
    case FLOW_OVERWRITE_CONFIRM:
        mList.mListCtrl.setAutoDispCursorPointer(true);
        setupSystemMsg();
        break;
    
    case FLOW_WARP:
        setupWarp();
    case FLOW_END:
        setupEnd();
        break;
    }
    
    forceUpdateMatrix();
    
    setupWindowActive();
}

void uGUIRimWarp::adjustMapPin(bool isUseCtrlPos) {
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl == nullptr) {
        return;
    }
    s32 index = pCtrl->getCurrentPos();
    if (!isUseCtrlPos && pCtrl->isMouseOver()) {
        index = pCtrl->getMouseOverPos();
    }
    cListInfo* pInfo = getListInfo(index);
    if (pInfo == nullptr || pInfo->mIndex == mMap.mDispIndex) {
        return;
    }
    if (pInfo->mIsLobby) {
        cGUIUtility::setCurrentFrame(mMap.mpInstAnim, 1.0f, true);
        cGUIUtility::setPosX(mMap.mpInstAnimNowPlace, home_pos.x);
        cGUIUtility::setPosY(mMap.mpInstAnimNowPlace, home_pos.y);
        cGUIUtility::setVisible(mMap.mpInstAnimNowPlace, true);
    } else {
        switch (pInfo->mLandId) {
        case 1:
            cGUIUtility::setCurrentFrame(mMap.mpInstAnim, 0.0f, true);
            break;
        case 2:
            cGUIUtility::setCurrentFrame(mMap.mpInstAnim, 2.0f, true);
            break;
        case 3:
            cGUIUtility::setCurrentFrame(mMap.mpInstAnim, 3.0f, true);
            break;
        }
        cGUIUtility::setVisible(mMap.mpInstAnimNowPlace, false);
        if (pInfo->mLandId == getLandId(mNowPlaceIndex)) {
            const MtVector2 pos = getMapPos(mNowPlaceIndex);
            cGUIUtility::setPosX(mMap.mpInstAnimNowPlace, pos.x);
            cGUIUtility::setPosY(mMap.mpInstAnimNowPlace, pos.y);
            cGUIUtility::setVisible(mMap.mpInstAnimNowPlace, true);
        }
    }
    const MtVector2 map_pos = getMapPos(pInfo->mIndex);
    cGUIUtility::setPosX(mMap.mpInstAnimPin, map_pos.x);
    cGUIUtility::setPosY(mMap.mpInstAnimPin, map_pos.y);
    mMap.mDispIndex = pInfo->mIndex;
}

void uGUIRimWarp::updateFavoriteList() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (mPartyWarpSec != 0) {
            setFlowId(4u, true);
        }
    } else {
        const u32 id = sGame::getInstance()->getPartyWarpId();
        const u32 sec = sGame::getInstance()->getPartyWarpLimit();
        if (mPartyWarpSec != 0) {
            if (sec != 0) {
                if (id != mPartyWarpId) {
                    setFlowId(4u, true);
                }
                mPartyWarpId = id;
                mPartyWarpSec = sec;
            } else {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 18u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setFlowId(4u, true);
                mPartyWarpId = id;
                mPartyWarpSec = sec;
            }
        } else {
            if (sec != 0) {
                setFlowId(4u, true);
            }
            mPartyWarpId = id;
            mPartyWarpSec = sec;
        }
    }
}

void uGUIRimWarp::updateSystemMsg() {
    if (mFlowId == FLOW_PARTY_WARP_CONFIRM) {
        if (sGame::getInstance()->getPartyWarpLimit() == 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(18), 1, nullptr, nullptr, 0, 0, true);
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->exitGUI();
            }
            mpSystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            setFlowId(FLOW_FAVORITE_LIST, true);
            return;
        }
    }
    setupSystemMsgEnable();
    if (mpSystemMsg != nullptr && mpSystemMsg->mResult != RESULT_EXIT) {
        return;
    }
    const s32 select = mpSystemMsg != nullptr ? mpSystemMsg->getChoicePos(-1) : -1;
    if (select == 0) {
        switch (mFlowId) {
        case FLOW_FAVORITE_WARP_CONFIRM:
        case FLOW_WARP_CONFIRM: {
            cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->isLobbyWarpRequest(getStageNo())) {
                    mIsPaid = true;
                    setFlowId(FLOW_WARP, true);
                } else {
                    mWarpPlaceId = pInfo->mId;
                    mWarpPrice = pInfo->mPrice;
                    if (mMenuType == MENU_TYPE_GAMEMENU) {
                        setRequest(REQ_FLAG_AREA_WARP);
                    } else {
                        setRequest(REQ_FLAG_WARP);
                    }
                    requestServer(FLOW_WARP);
                }
            }
            break;
        }
        case FLOW_PARTY_WARP_CONFIRM:
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isLobbyWarpRequest(getStageNo())) {
                mIsPartyWarp = true;
                mIsPaid = true;
                setFlowId(FLOW_WARP, true);
            } else {
                setRequest(REQ_FLAG_PARTY_WARP);
                requestServer(FLOW_WARP);
            }
            break;
        case FLOW_REGIST_CONFIRM:
        case FLOW_OVERWRITE_CONFIRM: {
            const u32 num = getRegistNum();
            const u32 max = getRegistMax();
            const bool isNewSlot = num < max;
            if (isNewSlot) {
                mFavoriteSlot = num + 2;
            } else {
                mFavoriteSlot = max + 1;
                cListInfo* pInfo = getListInfo();
                if (pInfo != nullptr) {
                    mFavoriteSlot = pInfo->mSlot;
                }
            }
            setRequest(REQ_FLAG_REGISTER_FAVORITE_WARP);
            requestServer(FLOW_END);
            break;
        }
        default:
            break;
        }
    } else {
        u32 nextFlow = FLOW_END;
        switch (mFlowId) {
        case FLOW_FAVORITE_WARP_CONFIRM:
        case FLOW_PARTY_WARP_CONFIRM:
            nextFlow = FLOW_FAVORITE_LIST;
            break;
        case FLOW_WARP_CONFIRM:
            nextFlow = FLOW_WARP_LIST;
            break;
        case FLOW_REGIST_CONFIRM:
            nextFlow = FLOW_OUTPOST_TOP;
            break;
        case FLOW_OVERWRITE_CONFIRM:
            nextFlow = FLOW_REGIST_LIST;
            break;
        default:
            break;
        }
        if (mMenuType == MENU_TYPE_DUNGEON && nextFlow != FLOW_REGIST_LIST) {
            nextFlow = FLOW_END;
        }
        setFlowId(nextFlow, false);
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
}

void uGUIRimWarp::setupInit() {
    u32 next_flow_id;
    switch (mMenuType) {
    case 0:
        {
        mNowPlaceId = 1;
        setObjectMessage(mMain.mTop.mpObjMsgTitleSub, getMsg(2), 0, false);
        next_flow_id = 4;
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
            mPartyWarpSec = sGame::getInstance()->getPartyWarpLimit();
            next_flow_id = 4;
            if (mPartyWarpSec != 0) {
                const u32 disp_sec = mPartyWarpSec == 1 ? 1 : mPartyWarpSec - 1;
                mTempStr.format("%lu", disp_sec);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(21), 0, mTempStr.ptr(), 0, 0, 0, true);
                next_flow_id = 4;
            }
        }
        }
        break;
    case 1:
        if (mNowPlaceId == 1) {
            mMenuType = 2;
            setObjectMessage(mMain.mTop.mpObjMsgTitleSub, getMsg(1), 0, false);
            next_flow_id = 7;
        } else {
            next_flow_id = 3;
            setObjectMessage(mMain.mTop.mpObjMsgTitleSub, getMsg(3), 0, false);
        }
        break;
    case 3:
        if (isAlreadyRegisted()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(26), 1, 0, 0, 0, 0, true);
            next_flow_id = 13;
        } else {
            next_flow_id = getRegistNum() < getRegistMax() ? 10 : 9;
        }
        break;
    default:
        next_flow_id = 13;
        break;
    }
    mNowPlaceIndex = getIndexFromId(mNowPlaceId);
    setObjectMessage(mMain.mTop.mpObjMsgTitle, getMsg(25), 0, false);
    setMessageHorizontalInterval(mMain.mTop.mpObjMsgTitle, mMain.mTop.mpObjMsgTitleSub, 8.0f, true);
    setFlowId(next_flow_id, true);
}

void uGUIRimWarp::setPlayFlow(u32 flow_id) {
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
    const bool isTabVisible = flow_id == FLOW_OUTPOST_TOP;
    mMain.mTab.setVisible(isTabVisible);
    setMessageHorizontalInterval(mMain.mTop.mpObjMsgTitle, mMain.mTop.mpObjMsgTitleSub, 8.0f, true);
    setObjectMessage(mList.mpObjMsgNotice, "", 0, false);
    uGUIBase::cReferenceUIVlCursor* pCursor = mList.mListCtrl.getCursor();
    pCursor->setPosInit(cGUIUtility::getPos(pCursor->getInstance()));
    mList.mCursorOffset = cGUIUtility::getPosY(pCursor->getInstance());
    mDialog.mCursor.setPosInit(cGUIUtility::getPos(mDialog.mCursor.getInstance()));
    mList.mListBasePos.x = cGUIUtility::getPosX(mList.mListItem[0].mpInstBase);
    mList.mListBasePos.y = cGUIUtility::getPosY(mList.mListItem[0].mpInstBase);
}

__attribute__((weak)) void uGUIRimWarp::setupDialog() {
    DDON_STUB("uGUIRimWarp::setupDialog")
    /* stub */
}

void uGUIRimWarp::setupList() {
    cGUIUtility::setSequenceId(mMain.mTop.mpInstAnim, 1, false);
    cGUIUtility::setSequenceId(mMain.mPlace.mpInstAnim, 1, false);
    mMain.mGuide.setVisible(false);
    mPartyWarpSec = 0;
    mPartyWarpId = 0;
    const bool isLobbyWarp = mpTabCtrl != nullptr && mpTabCtrl->getCurrentPos() == TAB_LOBBY;
    mList.mListCtrl.clearInfo();
    MtTypedArray<cListInfo> sort_list;
    sort_list.setAutoDelete(false);
    if (isLobbyWarp) {
        const u32 data_num = getDataNum();
        const u32 lobby_data_num = getLobbyDataNum();
        for (u32 i = 0; i < lobby_data_num; i++) {
            cListInfo* pInfo = new (16u) cListInfo;
            pInfo->mId = 1;
            pInfo->mIndex = data_num + i;
            pInfo->mSortId = i;
            pInfo->mIsLobby = true;
            sort_list.add(pInfo);
        }
    } else if (mMenuType == MENU_TYPE_GAMEMENU) {
        nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetFavoriteWarpPointListPacket();
        if (pData != nullptr) {
            const MtTypedArray<CDataFavoriteWarpPoint>& list = pData->m_FavoriteWarpPointList;
            for (u32 i = 0; i < list.length(); i++) {
                const CDataFavoriteWarpPoint* pParam = list[i];
                if (pParam != nullptr) {
                    const u32 index = getIndexFromId(pParam->m_ulWarpPointID);
                    if (isWarpPointFilter(index, pParam->m_ulSlotNo)) {
                        cListInfo* pInfo = new (16u) cListInfo;
                        pInfo->mId = pParam->m_ulWarpPointID;
                        pInfo->mIndex = index;
                        pInfo->mLandId = getLandId(index);
                        pInfo->mSortId = getSortNo(pInfo->mIndex);
                        pInfo->mSlot = pParam->m_ulSlotNo;
                        pInfo->mPrice = pParam->m_unPrice;
                        sort_list.add(pInfo);
                    }
                }
            }
        }
        addPartyWarp(sort_list);
    } else {
        nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetWarpPointListPacket();
        if (pData != nullptr) {
            const MtTypedArray<CDataWarpPoint>& list = pData->m_WarpPointList;
            for (u32 i = 0; i < list.length(); i++) {
                const CDataWarpPoint* pParam = list[i];
                if (pParam != nullptr && pParam->m_ulID != mNowPlaceId) {
                    const u32 index = getIndexFromId(pParam->m_ulID);
                    const u32 slot = getFavoriteSlotNo(pParam->m_ulID);
                    if (isWarpPointFilter(index, slot)) {
                        cListInfo* pInfo = new (16u) cListInfo;
                        pInfo->mId = pParam->m_ulID;
                        pInfo->mIndex = index;
                        pInfo->mLandId = getLandId(index);
                        pInfo->mSortId = getSortNo(pInfo->mIndex);
                        pInfo->mPrice = pParam->m_ulRimPrice;
                        pInfo->mSlot = slot;
                        sort_list.add(pInfo);
                    }
                }
            }
        }
    }
    struct stSort {
        static bool sort(const cListInfo* pA, const cListInfo* pB, u32 param) {
            if (pA->mIsPartyWarp) {
                return false;
            }
            if (pB->mIsPartyWarp) {
                return true;
            }
            if (pA->mLandId == pB->mLandId) {
                if (pA->mSortId == pB->mSortId) {
                    return pA->mId > pB->mId;
                }
                return pA->mSortId > pB->mSortId;
            }
            return pA->mLandId > pB->mLandId;
        }
    };
    sort_list.sort(stSort::sort, 0);
    s32 top = 0;
    const s32 offset = mList.mListOffset;
    u32 land_id = 0;
    for (u32 i = 0; i < sort_list.length(); i++) {
        s32 height = offset;
        cListInfo* pInfo = sort_list[i];
        if (!isLobbyWarp) {
            if (pInfo->mLandId != land_id && !pInfo->mIsPartyWarp) {
                cHeaderInfo* pHeader = new (16u) cHeaderInfo;
                pHeader->mTopPos = static_cast<f32>(top);
                pHeader->mBottomPos = static_cast<f32>(top + offset);
                pHeader->mLandId = pInfo->mLandId;
                mList.mListCtrl.addVisualInfo(pHeader);
                land_id = pInfo->mLandId;
                height = offset * 2;
            }
        }
        pInfo->mTopPos = static_cast<f32>(top);
        top += height;
        pInfo->mBottomPos = static_cast<f32>(top);
        pInfo->mMouseBottomPos = pInfo->mBottomPos;
        pInfo->mMouseTopPos = pInfo->mMouseBottomPos - static_cast<f32>(offset);
        if (pInfo->mId == 66) {
            CDataClanServerParam& clan_param = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam;
            if (clan_param.m_unID == 0 || !clan_param.m_bIsClanBaseRelease) {
                pInfo->mIsDisableClanBase = true;
            }
        }
        mList.mListCtrl.addInfo(pInfo);
    }
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUIRimWarp::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
    }
    adjustMapPin(false);
    if (mMenuType != MENU_TYPE_GAMEMENU) {
        setObjectMessage(mMain.mPlace.mpObjMsgPlace, getPlaceName(mNowPlaceIndex), 0, false);
    } else {
        setObjectMessage(mMain.mPlace.mpObjMsgPlace, getMsg(13), 0, false);
    }
    if (mList.mListCtrl.length() == 0) {
        setObjectMessage(mList.mpObjMsgNotice, getMsg(17), 0, false);
    } else {
        setObjectMessage(mList.mpObjMsgNotice, "", 0, false);
    }
    if (isLobbyWarp) {
        setObjectMessage(mMain.mPlace.mpObjMsgRim, "", 0, false);
        setObjectMessage(mMain.mPlace.mpObjMsgRimVal, "", 0, false);
    } else {
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(sItemManager::getInstance()->getRim()), false);
        setObjectMessage(mMain.mPlace.mpObjMsgRim, getCmnMsg(11), 0, false);
        setObjectMessage(mMain.mPlace.mpObjMsgRimVal, str.ptr(), 0, false);
    }
}

void uGUIRimWarp::setupRegistList() {
    mList.mListCtrl.clearInfo();
    nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetFavoriteWarpPointListPacket();
    if (pData != nullptr) {
        const MtTypedArray<CDataFavoriteWarpPoint>& list = pData->m_FavoriteWarpPointList;
        s32 top = 0;
        for (u32 i = 0; i < list.length(); i++) {
            const CFavoriteWarpPoint* pParam = list[i];
            if (pParam == nullptr || pParam->m_ulSlotNo == 0) {
                continue;
            }
            const u32 index = getIndexFromId(pParam->m_ulWarpPointID);
            if (index == 0) {
                continue;
            }
            cListInfo* pInfo = new (16u) cListInfo();
            pInfo->mId = pParam->m_ulWarpPointID;
            pInfo->mIndex = index;
            pInfo->mSlot = pParam->m_ulSlotNo;
            pInfo->mIsRegist = true;
            pInfo->mTopPos = static_cast<f32>(top);
            pInfo->mBottomPos = static_cast<f32>(top + mList.mListOffset);
            mList.mListCtrl.addInfo(pInfo);
            top += mList.mListOffset;
        }
    }
    if (mList.mListCtrl.length() > 0) {
        const s32 add_range = static_cast<s32>(mList.mListCtrl.length() - 1) * mList.mListOffset;
        const f32 window_offset = static_cast<f32>(add_range) * 0.5f;
        cGUIUtility::setSequenceId(mMain.mpInstAnimWindow, 1000014u, true);
        mMain.mWindowSizeCtrl.setDefaultCenterSize(MtSize(mMain.mWindowSizeCtrl.getSize(uGUIBase::cAdjustableWindow::CELL_CC)));
        MtSize size = mMain.mWindowSizeCtrl.getDefaultCenterSize();
        size.h += add_range;
        mMain.mWindowSizeCtrl.setWindowSize(uGUIBase::cAdjustableWindow::CELL_CC, size, MtFloat2::Zero, uGUIBase::cAdjustableWindow::CELL_CC);
        cGUIUtility::setPosY(mMain.mpInstAnimWindow, cGUIUtility::getPosY(mMain.mpInstAnimWindow) + window_offset);
        cGUIUtility::setSequenceId(mList.mpInstAnimMask, 1000014u, true);
        cGUIUtility::setSizeY(mList.mpObjPolyMaskCenter, cGUIUtility::getSize(mList.mpObjPolyMaskCenter).y + static_cast<f32>(add_range));
    }
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 4u, 2u, 3u, 0, 0.0f, true);
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUIRimWarp::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
    }
    setObjectMessage(mMain.mTop.mpObjMsgTitleSub, getMsg(6u), 0u, false);
    setMessageHorizontalInterval(mMain.mTop.mpObjMsgTitle, mMain.mTop.mpObjMsgTitleSub, 8.0f, true);
    setObjectMessage(mMain.mPlace.mpObjMsgPlace, getMsg(13u), 0u, false);
}

void uGUIRimWarp::setupSystemMsg() {
    switch (mFlowId) {
    case FLOW_FAVORITE_WARP_CONFIRM:
    case FLOW_WARP_CONFIRM:
        setup2WayDialog(getMsg(9), getCmnMsg(3), getCmnMsg(4), getDlgMsg(227), 0);
        break;
    case FLOW_PARTY_WARP_CONFIRM:
        setup2WayDialog(getMsg(20), getCmnMsg(3), getCmnMsg(4), getDlgMsg(227), 0);
        break;
    case FLOW_REGIST_CONFIRM:
        mTempStr.format(getMsg(10), getPlaceName(mNowPlaceIndex));
        setup2WayDialog(mTempStr, getCmnMsg(8), getCmnMsg(4), nullptr, 0);
        break;
    case FLOW_OVERWRITE_CONFIRM:
        mTempStr.format(getMsg(11), getPlaceName(mNowPlaceIndex));
        setup2WayDialog(mTempStr, getCmnMsg(8), getCmnMsg(4), nullptr, 0);
        break;
    default:
        break;
    }
}

void uGUIRimWarp::moveInput() {
    switch (mFlowId - 3u) {
        case 0:
        {
            mDialog.mClose.execute();
            if (mpDialogCtrl != nullptr) {
                mpDialogCtrl->execute();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            } else {
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            }
            break;
        }
        case 1:
        {
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            } else {
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            }
            break;
        }
        case 4:
        {
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            } else {
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            }
            break;
        }
        case 6:
        {
            mMain.mClose.execute();
            mList.mListCtrl.executeCtrl();
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            } else {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            }
            break;
        }
        default:
        {
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            } else {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            }
            break;
        }
    }
}

void uGUIRimWarp::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        eventAdjustCursor();
        if (mList.mListCtrl.getInputEvent() == 14) {
            eventDecide();
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                eventAdjustCursor();
                eventDecide();
                break;
            }
            case 1:
            {
                eventCancel();
                break;
            }
            case 2:
            {
                eventAdjustCursor();
                break;
            }
            case 3:
            {
                eventAdjustTab();
                break;
            }
            case 4:
            {
                if ((mFlowId - 2u) <= 2u) {
                    setFlowId(13u, true);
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

void uGUIRimWarp::eventAdjustCursor() {
    switch (mFlowId) {
        case FLOW_OUTPOST_TOP:
            mDialog.mCursor.setCtrlPos(mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0, false);
            break;
        case FLOW_FAVORITE_LIST:
        case FLOW_WARP_LIST:
            mList.mListCtrl.setListPos(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
            adjustListCursor(false);
            break;
        case FLOW_REGIST_LIST:
            mList.mListCtrl.setListPos(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
            break;
    }
}

void uGUIRimWarp::eventDecide() {
    switch (mFlowId) {
        case FLOW_OUTPOST_TOP:
            if ((mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) == stDialog::LIST_UP) {
                const s32 tab_pos = static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge() ? TAB_LOBBY : sGame::getInstance()->mCharData.mCharData.mOption.mDefaultRimWarpTabPos;
                if (mpTabCtrl != nullptr) {
                    mpTabCtrl->setCurrentPos(tab_pos, false);
                }
                setFlowId(FLOW_WARP_LIST, true);
            } else {
                if (getRegistNum() < getRegistMax()) {
                    setFlowId(FLOW_REGIST_CONFIRM, true);
                } else {
                    setFlowId(FLOW_REGIST_LIST, true);
                }
            }
            break;
        case FLOW_FAVORITE_LIST: {
            cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr && pInfo->mIsPartyWarp) {
                setFlowId(FLOW_PARTY_WARP_CONFIRM, true);
            } else {
                setFlowId(FLOW_FAVORITE_WARP_CONFIRM, true);
            }
            break;
        }
        case FLOW_WARP_LIST:
            setFlowId(FLOW_WARP_CONFIRM, true);
            break;
        case FLOW_REGIST_LIST:
            setFlowId(FLOW_OVERWRITE_CONFIRM, true);
            break;
    }
}

void uGUIRimWarp::eventCancel() {
    if (mFlowId != 9) {
        if (mFlowId != 7) {
            if ((mFlowId - 2u) <= 2u) {
                setFlowId(13u, true);
            }
        } else {
            if (mMenuType == 2) {
                setFlowId(13u, true);
            } else {
                setFlowId(3u, true);
            }
        }
    } else {
        if (mMenuType != 3) {
            setFlowId(3u, true);
        } else {
            setFlowId(13u, true);
        }
    }
}

void uGUIRimWarp::eventAdjustTab() {
    if (mFlowId == FLOW_FAVORITE_LIST || mFlowId == FLOW_WARP_LIST) {
        mMain.mTab.setFocus(mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0, true, true);
        setupList();
        adjustListCursor(true);
    }
}

bool uGUIRimWarp::isWarpPointFilter(u32 index, u32 slot) {
    switch (mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : TAB_MAIN) {
    case TAB_MAIN:
        if (getIconType(index) - 1 < 2) {
            return true;
        }
        break;
    case TAB_SUB:
        if (getIconType(index) == 3) {
            return true;
        }
        break;
    case TAB_FAVORITE:
        switch (getIconType(index)) {
        case 2:
        case 3:
            if (slot != 0) {
                return true;
            }
            break;
        }
        break;
    case TAB_ALL:
        return true;
    }
    return false;
}

void uGUIRimWarp::addPartyWarp(MtTypedArray<uGUIRimWarp::cListInfo>& sort_list) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        mPartyWarpSec = sGame::getInstance()->getPartyWarpLimit();
        mPartyWarpId = sGame::getInstance()->getPartyWarpId();
        if (mPartyWarpSec != 0) {
            uGUIRimWarp::cListInfo * pInfo = new (16u) uGUIRimWarp::cListInfo();
            pInfo->mId = mPartyWarpId;
            pInfo->mIndex = getIndexFromId(pInfo->mId);
            pInfo->mLandId = getLandId(pInfo->mIndex);
            pInfo->mIsPartyWarp = true;
            sort_list.add(pInfo);
        }
    }
}

void uGUIRimWarp::setup2WayDialog(MT_CTSTR msg, MT_CTSTR ok, MT_CTSTR cancel, MT_CTSTR error_msg, s32 def_pos) {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpSystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            t0->setText(msg, -1);
            mpSystemMsg->addChoiceInfo(ok, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->addChoiceInfo(cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setChoiceErrorMsg(0u, error_msg, -1);
            mpSystemMsg->setDefaultChoicePos(def_pos, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            mpSystemMsg->mPointerPosPrio = 8;
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            uGUISystemMsg* t2 = mpSystemMsg;
            t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            if (t2 != nullptr) {
                if (t2->mResult != RESULT_EXIT) {
                    if (mFlowId <= 8u) {
                        if (((352u >> (mFlowId & 31u)) & 1u) != 0) {
                            t2->setChoiceEnable(0u, static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(true), -1);
                        }
                    }
                }
            }
        }
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpSystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            t0->setText(msg, -1);
            mpSystemMsg->addChoiceInfo(ok, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->addChoiceInfo(cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setChoiceErrorMsg(0u, error_msg, -1);
            mpSystemMsg->setDefaultChoicePos(def_pos, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            mpSystemMsg->mPointerPosPrio = 8;
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            uGUISystemMsg* t2 = mpSystemMsg;
            t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            if (t2 != nullptr) {
                if (t2->mResult != RESULT_EXIT) {
                    if (mFlowId <= 8u) {
                        if (((352u >> (mFlowId & 31u)) & 1u) != 0) {
                            t2->setChoiceEnable(0u, static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(true), -1);
                        }
                    }
                }
            }
        }
    }
}

s32 uGUIRimWarp::getStageNo() {
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        if (pInfo->mIsPartyWarp) {
            return getStageNo(getIndexFromId(sGame::getInstance()->getPartyWarpId()));
        }
        return getStageNo(pInfo->mIndex);
    }
    return getStageNo(0u);
}

u32 uGUIRimWarp::getPosNo() {
    s32 v0_0;
    if (mList.mListCtrl.mpVCtrl == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.mpVCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v0_0) >= mList.mListCtrl.mInfoArray.mLength) {
        return getPosNo(0u);
    } else {
        MtObject* v5_0 = mList.mListCtrl.mInfoArray.mpArray[v0_0];
        if (v5_0 == nullptr) {
            return getPosNo(0u);
        } else {
            cListInfo* pInfo = static_cast<cListInfo*>(v5_0);
            if (!pInfo->mIsPartyWarp) {
                return getPosNo(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v5_0) + 44));
            } else {
                unsigned int v4_9;
                if (mpWarpLoc == nullptr) {
                    v4_9 = 0;
                    return getPosNo(v4_9);
                } else {
                    u32 v1_10 = sGame::getInstance()->getPartyWarpId();
                    u32 v1_11 = mpWarpLoc->getDataNum();
                    if (v1_11 == 0) {
                        v4_9 = 0;
                        return getPosNo(v4_9);
                    } else {
                        for (unsigned int i1_3 = 0;;) {
                            cWarpLocation* t0 = mpWarpLoc->getData(i1_3);
                            if (t0 != nullptr) {
                                if (t0->mId == v1_10) {
                                    v4_9 = i1_3;
                                    return getPosNo(v4_9);
                                }
                            }
                            if ((i1_3 + 1u) < v1_11) {
                                i1_3 += 1u;
                            } else {
                                break;
                            }
                        }
                        v4_9 = 0;
                        return getPosNo(v4_9);
                    }
                }
            }
        }
    }
}

u32 uGUIRimWarp::getPosNo(u32 index) {
    const u32 data_num = getDataNum();
    const s32 stage_no = getStageNo(index);
    const cWarpLocation* pData = getLocData(index);
    if (pData == nullptr) {
        return 0;
    }
    if (index < data_num) {
        if (stage_no == 200) {
            return static_cast<sAreaExt*>(sArea::getInstance())->getLobbyJumpPosNo();
        }
        return pData->mPosNo;
    }
    index -= data_num;
    if (index < getLobbyDataNum()) {
        if (stage_no != 202) {
            return pData->mPosNo + MtRandom::getInstance().randomU32() % 3;
        }
        return pData->mPosNo;
    }
    return 0;
}

bool uGUIRimWarp::requestGetWarpPointList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getWarpPointList(mNowPlaceId);
}

void uGUIRimWarp::callbackGetWarpPointList() {
    nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetWarpPointListPacket();
    if (pData != nullptr) {
        bool isRelease = false;
        for (u32 i = 0; i < pData->m_WarpPointList.length(); i++) {
            const CDataWarpPoint* pParam = static_cast<const CDataWarpPoint*>(pData->m_WarpPointList.MtArray::operator[](i));
            if (pParam != nullptr) {
                for (u32 j = 0; j < mpWarpLoc->getDataNum(); j++) {
                    const cWarpLocation* t0 = mpWarpLoc->getData(j);
                    if (t0 != nullptr && (pParam->m_ulID == t0->mId || mNowPlaceId == t0->mId) && t0->mIconType == 3) {
                        sQuestManagerExt::getInstance()->notifyReleasePortal();
                        isRelease = true;
                        break;
                    }
                }
            }
            if (isRelease) {
                break;
            }
        }
    }
    clearRequest(REQ_FLAG_GET_WARP_POINT_LIST);
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestGetFavoriteWarpPointList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFavoriteWarpPointList(0u);
}

void uGUIRimWarp::callbackGetFavoriteWarpPointList() {
    mIsFavoriteFree = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_FREE_MY_WARP_POINT);
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestRegisterFavoriteWarpList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->registerFavoriteWarp(mFavoriteSlot, mNowPlaceId);
}

void uGUIRimWarp::callbackRegisterFavoriteWarpList() {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(16), 0, getPlaceName(mNowPlaceIndex), nullptr, 0, 0, true);
    clearRequest(REQ_FLAG_REGISTER_FAVORITE_WARP);
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestWarp() {
    const bool ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->warp(mNowPlaceId, mWarpPlaceId, mWarpPrice);
    if (ret) {
        mIsPaid = true;
    }
    return ret;
}

void uGUIRimWarp::callbackWarp() {
    mRequestFlag = mRequestFlag & 0xFFFFFFF7u;
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestAreaWarp() {
    const bool ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->areaWarp(mWarpPlaceId, mWarpPrice);
    if (ret) {
        mIsPaid = true;
    }
    return ret;
}

void uGUIRimWarp::callbackAreaWarp() {
    mRequestFlag = mRequestFlag & 0xFFFFFFEFu;
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestPartyWarp() {
    const bool ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->partyWarp();
    if (ret) {
        mIsPartyWarp = true;
        mIsPaid = true;
    }
    return ret;
}

void uGUIRimWarp::callbackPartyWarp() {
    mRequestFlag = mRequestFlag & 0xFFFFFFDFu;
    requestServer(mNextFlowId);
}

const MtDTI& uGUIRimWarp::getDTI() const {
    return uGUIRimWarp::DTI;
}

const MtDTI& uGUIRimWarp::cListInfo::getDTI() const {
    return uGUIRimWarp::cListInfo::DTI;
}

const MtDTI& uGUIRimWarp::cListItem::getDTI() const {
    return uGUIRimWarp::cListItem::DTI;
}

const MtDTI& uGUIRimWarp::cHeaderInfo::getDTI() const {
    return uGUIRimWarp::cHeaderInfo::DTI;
}

const MtDTI& uGUIRimWarp::cHeaderItem::getDTI() const {
    return uGUIRimWarp::cHeaderItem::DTI;
}

inline uGUIRimWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::MyDTI uGUIRimWarp::DTI("uGUIRimWarp", &::uGUIBase::DTI, 7232ul, 0u, 0u);

inline uGUIRimWarp::cHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cHeaderItem::MyDTI uGUIRimWarp::cHeaderItem::DTI("uGUIRimWarp::cHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIRimWarp::cHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cHeaderInfo::MyDTI uGUIRimWarp::cHeaderInfo::DTI("uGUIRimWarp::cHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIRimWarp::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cListItem::MyDTI uGUIRimWarp::cListItem::DTI("uGUIRimWarp::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 136ul, 0u, 0u);

inline uGUIRimWarp::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cListInfo::MyDTI uGUIRimWarp::cListInfo::DTI("uGUIRimWarp::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

template MtTypedArray<uGUIRimWarp::cListInfo>::~MtTypedArray();

