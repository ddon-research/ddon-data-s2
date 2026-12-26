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

const MtDTI& uGUIPPShop::getDTI() const {
    return uGUIPPShop::DTI;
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

void uGUIPPShop::kill() {
    this->uGUIBase::kill();
}

__attribute__((weak)) void uGUIPPShop::adjustScale() {
    DDON_STUB("uGUIPPShop::adjustScale")
    /* stub */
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

void uGUIPPShop::moveInput() {
    if (static_cast<unsigned int>(mFocus - 1) <= 1) {
        mClose.execute();
        mJobScrollbar.executeCtrl();
        mItemScrollbar.executeCtrl();
    }
}

__attribute__((weak)) void uGUIPPShop::moveEvent() {
    DDON_STUB("uGUIPPShop::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::initPPShop() {
    DDON_STUB("uGUIPPShop::initPPShop")
    /* stub */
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

__attribute__((weak)) void uGUIPPShop::setupJobList(u8 idx) {
    DDON_STUB("uGUIPPShop::setupJobList")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::setupItemList(u8 idx) {
    DDON_STUB("uGUIPPShop::setupItemList")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::setupContextJobInfo() {
    DDON_STUB("uGUIPPShop::setupContextJobInfo")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::reloadJobPlayPointInst() {
    DDON_STUB("uGUIPPShop::reloadJobPlayPointInst")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::setupShopLineup(u8 idx) {
    DDON_STUB("uGUIPPShop::setupShopLineup")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::setupScrollItemDisp(uGUIPPShop::cScrollItemDispList* pDisp, uGUIPPShop::cScrollItemInfoList* pInfo) {
    DDON_STUB("uGUIPPShop::setupScrollItemDisp")
    /* stub */
}

void uGUIPPShop::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
}

__attribute__((weak)) void uGUIPPShop::updateMove() {
    DDON_STUB("uGUIPPShop::updateMove")
    /* stub */
}

void uGUIPPShop::updateEnd() {
    end();
}

__attribute__((weak)) void uGUIPPShop::shiftJobList() {
    DDON_STUB("uGUIPPShop::shiftJobList")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::shiftItemList() {
    DDON_STUB("uGUIPPShop::shiftItemList")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::shiftBuyDialog() {
    DDON_STUB("uGUIPPShop::shiftBuyDialog")
    /* stub */
}

bool uGUIPPShop::requestPlayPoint() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPlayPointList();
}

__attribute__((weak)) void uGUIPPShop::callbackPlayPoint() {
    DDON_STUB("uGUIPPShop::callbackPlayPoint")
    /* stub */
}

bool uGUIPPShop::requestShopLineup() {
    if ((mRequestJobId - 1u) > 9u) {
        return false;
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPlayPointShopLineup(static_cast<unsigned char>(mRequestJobId), static_cast<u8>(0));
    }
}

__attribute__((weak)) void uGUIPPShop::callbackShopLineup() {
    DDON_STUB("uGUIPPShop::callbackShopLineup")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::addBuyRequest(uGUIPPShop::cJobInfo* pJob, uGUIPPShop::cItemInfo* pItem, u8 num, u8 storageType) {
    DDON_STUB("uGUIPPShop::addBuyRequest")
    /* stub */
}

__attribute__((weak)) bool uGUIPPShop::requestShopBuy() {
    DDON_STUB("uGUIPPShop::requestShopBuy")
    return {};
}

__attribute__((weak)) void uGUIPPShop::callbackShopBuy() {
    DDON_STUB("uGUIPPShop::callbackShopBuy")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::updateScrollJobListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIPPShop::updateScrollJobListDisp")
    /* stub */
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

__attribute__((weak)) void uGUIPPShop::updateDialog() {
    DDON_STUB("uGUIPPShop::updateDialog")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::updateItemDetail() {
    DDON_STUB("uGUIPPShop::updateItemDetail")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::clearItemListSync() {
    DDON_STUB("uGUIPPShop::clearItemListSync")
    /* stub */
}

__attribute__((weak)) void uGUIPPShop::eraseItemListSync(u8 idx) {
    DDON_STUB("uGUIPPShop::eraseItemListSync")
    /* stub */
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

__attribute__((weak)) void uGUIPPShop::reqNoBuyAnnounce() {
    DDON_STUB("uGUIPPShop::reqNoBuyAnnounce")
    /* stub */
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

u32 uGUIPPShop::evCtrlClose(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIPPShop::evCtrlJobDecide(cControl::Message* pMsg) {
    // Approximate from the ELF
    cControl* t0 = mpJobControl;
    MtObject* * v0_1;
    unsigned int i0_2;
    unsigned char v0_4;
    u32 t2;
    if (t0 != nullptr) {
        unsigned char t1 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 3096);
        t2 = mItemSyncList.mLength;
        if (t2 != 0) {
            v0_1 = mItemSyncList.getBuffer();
            i0_2 = 0;
            v0_4 = t1;
        } else {
            setInputEvent(68u);
            if (pMsg != nullptr) {
                pMsg->changeSE = 20;
            }
            return 0;
        }
    } else {
        t2 = mItemSyncList.mLength;
        if (t2 != 0) {
            v0_1 = mItemSyncList.getBuffer();
            i0_2 = 0;
            v0_4 = 0;
        } else {
            setInputEvent(68u);
            if (pMsg != nullptr) {
                pMsg->changeSE = 20;
            }
            return 0;
        }
    }
    for (;;) {
        MtObject* t3 = v0_1[static_cast<int>(i0_2)];
        unsigned char t4 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t3) + 8);
        if (t4 == v0_4) {
            unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t3) + 16);
            unsigned int t6 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t5) + 8);
            if (t6 != 0) {
                setInputEvent(67u);
                return 0;
            } else {
                break;
            }
        } else {
            if ((i0_2 + 1u) < t2) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    setInputEvent(68u);
    if (pMsg != nullptr) {
        pMsg->changeSE = 20;
    }
    return 0;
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

__attribute__((weak)) u32 uGUIPPShop::evCtrlItemDecide(cControl::Message* pMsg) {
    DDON_STUB("uGUIPPShop::evCtrlItemDecide")
    return {};
}

u32 uGUIPPShop::evCtrlItemCancel(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 1;
}

__attribute__((weak)) u32 uGUIPPShop::evCtrlItemLClick(cControl::Message* pMsg) {
    DDON_STUB("uGUIPPShop::evCtrlItemLClick")
    return {};
}

MtObject* uGUIPPShop::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop;
}

const MtDTI& uGUIPPShop::cScrollJobDispList::getDTI() const {
    return uGUIPPShop::cScrollJobDispList::DTI;
}

MtObject* uGUIPPShop::cScrollJobDispList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollJobDispList;
}

const MtDTI& uGUIPPShop::cScrollItemDispList::getDTI() const {
    return uGUIPPShop::cScrollItemDispList::DTI;
}

MtObject* uGUIPPShop::cScrollItemDispList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollItemDispList;
}

const MtDTI& uGUIPPShop::cJobInfo::getDTI() const {
    return uGUIPPShop::cJobInfo::DTI;
}

MtObject* uGUIPPShop::cJobInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cJobInfo;
}

const MtDTI& uGUIPPShop::cItemInfo::getDTI() const {
    return uGUIPPShop::cItemInfo::DTI;
}

MtObject* uGUIPPShop::cItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cItemInfo;
}

const MtDTI& uGUIPPShop::cItemListSync::getDTI() const {
    return uGUIPPShop::cItemListSync::DTI;
}

MtObject* uGUIPPShop::cItemListSync::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cItemListSync;
}

const MtDTI& uGUIPPShop::cBuyInfo::getDTI() const {
    return uGUIPPShop::cBuyInfo::DTI;
}

MtObject* uGUIPPShop::cBuyInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cBuyInfo;
}

const MtDTI& uGUIPPShop::cScrollItemInfoList::getDTI() const {
    return uGUIPPShop::cScrollItemInfoList::DTI;
}

MtObject* uGUIPPShop::cScrollItemInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollItemInfoList;
}

const MtDTI& uGUIPPShop::cScrollJobInfoList::getDTI() const {
    return uGUIPPShop::cScrollJobInfoList::DTI;
}

MtObject* uGUIPPShop::cScrollJobInfoList::MyDTI::newInstance() const {
    return new (16u) uGUIPPShop::cScrollJobInfoList;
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

template MtTypedArray<uGUIPPShop::cItemInfo>::~MtTypedArray();

template MtTypedArray<uGUIPPShop::cItemListSync>::~MtTypedArray();

template MtTypedArray<uGUIPPShop::cJobInfo>::~MtTypedArray();

