// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPawnExpedition.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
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
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIAreaMaster.h"
#include "uGUIBase.h"
#include "uGUIPopBuffBonus.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPawnExpedition::getDTI() const {
    return uGUIPawnExpedition::DTI;
}

uGUIPawnExpedition::uGUIPawnExpedition() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mNextFlowId(FLOW_NONE), mRequestFlag(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpGUIAreaMaster(nullptr), mpGUIPopBuffBonus(nullptr), mIsSally(false), mIsGetSallyInfo(false) {
    setEndType(ENDTYPE_EXIT);
    orBaseF(BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUIPawnExpedition"), 0u, false);
    setArcTag(rArchiveListArray::convTagId("uGUIAreaMaster"), 1u, false);
    setArcTag(rArchiveListArray::convTagId("uGUIPopBuffBonus"), 2u, false);
    setOpenSE(31u);
}

uGUIPawnExpedition::~uGUIPawnExpedition() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPawnExpedition::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPawnExpedition::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PAWN_EXPEDITION_GUI"), 129u, 1475462065l))) == nullptr)) {
        return false;
    }
    loadGMD("RES_ID_PAWN_EXPEDITION_GMD", 0u);
    return true;
}

__attribute__((weak)) void uGUIPawnExpedition::setup() {
    DDON_STUB("uGUIPawnExpedition::setup")
    /* stub */
}

void uGUIPawnExpedition::kill() {
    if (mpGUIPopBuffBonus != nullptr) {
        mpGUIPopBuffBonus->kill();
        mpGUIPopBuffBonus = nullptr;
    }
    if (mpGUIAreaMaster != nullptr) {
        mpGUIAreaMaster->kill();
        mpGUIAreaMaster = nullptr;
    }
    this->uGUIBase::kill();
    if (!mIsGetSallyInfo) {
        return;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearPawnExpeditionSallyInfoPacket();
}

void uGUIPawnExpedition::updatePtr() {
    if (mpGUIAreaMaster != nullptr) {
        if (!mpGUIAreaMaster->isEnable()) {
            mpGUIAreaMaster = nullptr;
        }
    }
    if (mpGUIPopBuffBonus == nullptr) {
        return;
    }
    if (mpGUIPopBuffBonus->isEnable()) {
        return;
    }
    mpGUIPopBuffBonus = nullptr;
}

void uGUIPawnExpedition::adjustScale() {
    this->uGUIBase::adjustScale();
    float t0 = 1.0f;
    const f32 fScaleRate = getScaleForDefaultResolution(t0);
    uGUIPopBuffBonus* t1 = mpGUIPopBuffBonus;
    if (t1 == nullptr) {
        return;
    }
    cGUIInstNull* t2 = mMain.mpInstNullPop;
    MtVector2 frame40(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t2), mPos));
    uGUIPopBuffBonus* t3 = mpGUIPopBuffBonus;
    f32 t4 = frame40.x;
    f32 t5 = frame40.y;
    t3->mPos.x = t4;
    t3->mPos.y = t5;
    t3->mPos.z = 0.0f;
    t3->mPos.pad_ = 0.0f;
}

__attribute__((weak)) void uGUIPawnExpedition::setFlowId(u32 flow_id, bool is_init) {
    DDON_STUB("uGUIPawnExpedition::setFlowId")
    /* stub */
}

void uGUIPawnExpedition::moveInput() {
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

__attribute__((weak)) void uGUIPawnExpedition::moveEvent() {
    DDON_STUB("uGUIPawnExpedition::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIPawnExpedition::updateMove() {
    DDON_STUB("uGUIPawnExpedition::updateMove")
    /* stub */
}

void uGUIPawnExpedition::updateExit() {
    end();
}

__attribute__((weak)) void uGUIPawnExpedition::setupList() {
    DDON_STUB("uGUIPawnExpedition::setupList")
    /* stub */
}

void uGUIPawnExpedition::setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    if (pItem == nullptr) {
        return;
    }
    if (pInfo == nullptr) {
        return;
    }
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), true);
    if (pItem->mpInstBase != nullptr) {
        pItem->mpInstBase->setPositionY(pInfo->mBottomPos - static_cast<float>(mVar.mParam_list_y));
    }
    if (pItem->mItemType == 1) {
        cListItem* pListItem = static_cast<cListItem*>(pItem);
        if (pListItem->mpInstAnimIcon != nullptr) {
            cListInfo* pListInfo = static_cast<cListInfo*>(pInfo);
            pListItem->mpInstAnimIcon->setVisible(pListInfo->mIsHotSpotArea);
            cGUIObjMessage* t0 = pListItem->mpObjMsgName;
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(pListInfo->mAreaId), 0u, false);
            mTempStr.format("%d", pListInfo->mSallyNum);
            setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNum), &mTempStr.mStr[0], 0u, false);
        } else {
            cGUIObjMessage* t0 = pListItem->mpObjMsgName;
            cListInfo* pListInfo = static_cast<cListInfo*>(pInfo);
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(pListInfo->mAreaId), 0u, false);
            mTempStr.format("%d", pListInfo->mSallyNum);
            setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNum), &mTempStr.mStr[0], 0u, false);
        }
    } else {
        if (pItem->mItemType == 0) {
            cHeaderItem* pHeaderItem = static_cast<cHeaderItem*>(pItem);
            cGUIObjMessage* t2 = pHeaderItem->mpObjMsgName;
            cHeaderInfo* pHeaderInfo = static_cast<cHeaderInfo*>(pInfo);
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getLandNameFromId(pHeaderInfo->mLandId), 0u, false);
        }
    }
}

void uGUIPawnExpedition::hideListItem(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem == nullptr) {
        return;
    }
    if (pItem->mItemType == 1) {
        cListItem* pListItem = static_cast<cListItem*>(pItem);
        if (pListItem->mpInstAnimIcon != nullptr) {
            pListItem->mpInstAnimIcon->setVisible(false);
        }
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgName), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNum), "", 0u, false);
    } else {
        if (pItem->mItemType == 0) {
            cHeaderItem* pHeaderItem = static_cast<cHeaderItem*>(pItem);
            setObjectMessage(static_cast<cGUIObject*>(pHeaderItem->mpObjMsgName), "", 0u, false);
        }
    }
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), false);
}

void uGUIPawnExpedition::setupSelectSpot() {
    s32 v0_0;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    if (static_cast<unsigned int>(v0_0) < mList.mListCtrl.mInfoArray.mLength) {
        MtObject* v1_7 = mList.mListCtrl.mInfoArray.getBuffer()[v0_0];
        if (v1_7 != nullptr) {
            if (mpGUIAreaMaster != nullptr) {
                mpGUIAreaMaster->kill();
                mpGUIAreaMaster = nullptr;
            }
            uGUIAreaMaster* t0 = new (16u) uGUIAreaMaster;
            mpGUIAreaMaster = t0;
            cListInfo* pInfo = static_cast<cListInfo*>(v1_7);
            t0->setMenuMode(pInfo->mAreaId, 4u);
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIAreaMaster), getUnitGroup());
            mpGUIAreaMaster->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

bool uGUIPawnExpedition::requestGetSallyInfo() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionGetSallyInfo();
}

void uGUIPawnExpedition::callbackGetSallyInfo() {
    mIsGetSallyInfo = true;
    u32 t0 = mRequestFlag;
    mRequestFlag = t0 & 0xFFFFFFFEu;
    if ((mRequestFlag & 2u) != 0) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPawnExpedition::requestGetBuffItemList);
            mServerCommandStatusRsv = 547;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPawnExpedition::callbackGetBuffItemList);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPawnExpedition::requestGetBuffItemList);
            mServerCommandStatus = 547;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPawnExpedition::callbackGetBuffItemList);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

bool uGUIPawnExpedition::requestGetBuffItemList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanShopBuffItemList();
}

void uGUIPawnExpedition::callbackGetBuffItemList() {
    u32 t0 = mRequestFlag;
    mRequestFlag = t0 & 0xFFFFFFFDu;
    if ((mRequestFlag & 1u) != 0) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIPawnExpedition::requestGetSallyInfo);
            mServerCommandStatusRsv = 555;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIPawnExpedition::callbackGetSallyInfo);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIPawnExpedition::requestGetSallyInfo);
            mServerCommandStatus = 555;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIPawnExpedition::callbackGetSallyInfo);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

u32 uGUIPawnExpedition::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIPawnExpedition::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPawnExpedition::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) bool uGUIPawnExpedition::evCtrlScrl(cControl::Message* msg) {
    DDON_STUB("uGUIPawnExpedition::evCtrlScrl")
    return {};
}

MtObject* uGUIPawnExpedition::MyDTI::newInstance() const {
    return new (16u) uGUIPawnExpedition;
}

const MtDTI& uGUIPawnExpedition::cListItem::getDTI() const {
    return uGUIPawnExpedition::cListItem::DTI;
}

MtObject* uGUIPawnExpedition::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPawnExpedition::cListItem;
}

const MtDTI& uGUIPawnExpedition::cHeaderItem::getDTI() const {
    return uGUIPawnExpedition::cHeaderItem::DTI;
}

MtObject* uGUIPawnExpedition::cHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIPawnExpedition::cHeaderItem;
}

const MtDTI& uGUIPawnExpedition::cListInfo::getDTI() const {
    return uGUIPawnExpedition::cListInfo::DTI;
}

MtObject* uGUIPawnExpedition::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPawnExpedition::cListInfo;
}

const MtDTI& uGUIPawnExpedition::cHeaderInfo::getDTI() const {
    return uGUIPawnExpedition::cHeaderInfo::DTI;
}

MtObject* uGUIPawnExpedition::cHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPawnExpedition::cHeaderInfo;
}

inline uGUIPawnExpedition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnExpedition::MyDTI uGUIPawnExpedition::DTI("uGUIPawnExpedition", &::uGUIBase::DTI, 6960ul, 0u, 0u);

inline uGUIPawnExpedition::cHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnExpedition::cHeaderInfo::MyDTI uGUIPawnExpedition::cHeaderInfo::DTI("uGUIPawnExpedition::cHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIPawnExpedition::cHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnExpedition::cHeaderItem::MyDTI uGUIPawnExpedition::cHeaderItem::DTI("uGUIPawnExpedition::cHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIPawnExpedition::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnExpedition::cListInfo::MyDTI uGUIPawnExpedition::cListInfo::DTI("uGUIPawnExpedition::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUIPawnExpedition::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnExpedition::cListItem::MyDTI uGUIPawnExpedition::cListItem::DTI("uGUIPawnExpedition::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

template MtTypedArray<uGUIPawnExpedition::cListInfo>::~MtTypedArray();

