// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBoxGachaInfo.h"
#include "Protocol/PacketData/BoxGacha.h"
#include "Protocol/PacketData/Gacha.h"
#include "Protocol/PacketData/Item.h"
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
#include "cGUIObjTextureRef.h"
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
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGPShop.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const u32 ratio_grade_msg[5] = {
    16,
    17,
    18,
    19,
    20,
};
}

namespace {
static const u32 GACHA_INFO_FLOW[4] = {
    3,
    6,
    8,
    9,
};
}

MtObject* uGUIBoxGachaInfo::MyDTI::newInstance() const {
    return new (16u) uGUIBoxGachaInfo;
}

void* uGUIBoxGachaInfo::operator new(size_t sz, u32 align) {
    return uGUIBoxGachaInfo::getAllocator()->memAlloc(sz, align, uGUIBoxGachaInfo::DTI.getID());
}

MtObject* uGUIBoxGachaInfo::cItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIBoxGachaInfo::cItemInfo;
}

MtObject* uGUIBoxGachaInfo::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIBoxGachaInfo::cListItem;
}

MtObject* uGUIBoxGachaInfo::cLotList::MyDTI::newInstance() const {
    return new (16u) uGUIBoxGachaInfo::cLotList;
}

MtObject* uGUIBoxGachaInfo::cListInfo::MyDTI::newInstance() const {
    uGUIBoxGachaInfo::cListInfo* t1 = static_cast<uGUIBoxGachaInfo::cListInfo*>(MtMemoryAllocator::getAllocator(uGUIBoxGachaInfo::cListInfo::DTI)->memAlloc(sizeof(uGUIBoxGachaInfo::cListInfo), 16u, uGUIBoxGachaInfo::cListInfo::DTI.getID()));
    t1->mIsMouseCheck = false;
    t1->mItemType = 0;
    t1->mIsVisible = false;
    t1->mMouseTopPos = 0.0f;
    t1->mMouseBottomPos = 0.0f;
    t1->mTopPos = 0.0f;
    t1->mBottomPos = 0.0f;
    t1->mpItem = nullptr;
    t1->mIsCheckScroll = true;
    t1->mIsDisable = false;
    // workaround
    new (t1) uGUIBoxGachaInfo::cListInfo(*t1);
    new (&t1->mItemInfo) uGUIBoxGachaInfo::cItemInfo();
    return t1;
}

MtObject* uGUIBoxGachaInfo::cLotInfo::MyDTI::newInstance() const {
    return new (16u) uGUIBoxGachaInfo::cLotInfo;
}

MtObject* uGUIBoxGachaInfo::cSumList::MyDTI::newInstance() const {
    return new (16u) uGUIBoxGachaInfo::cSumList;
}

uGUIBoxGachaInfo::stList::stList() : mpObjPolyMaskTop(nullptr), mpObjPolyMaskCenter(nullptr), mpObjPolyMaskBottom(nullptr), mpInstBar(nullptr), mListTop(0.0f), mListOffset(0.0f), mCursorOffset(MtVector2::Zero) {
}

uGUIBoxGachaInfo::~uGUIBoxGachaInfo() {
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpGPShop != nullptr) {
        mpGPShop->kill();
        mpGPShop = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearBoxGachaListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearBoxGachaBuyPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearBoxGachaResetPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearBoxGachaDrawInfoPacket();
}

bool uGUIBoxGachaInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BOX_GACHA_INFO_GUI"), 129u, 1472555712l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_GACHA_GMD", 0u);
}

__attribute__((weak)) void uGUIBoxGachaInfo::setup() {
    DDON_STUB("uGUIBoxGachaInfo::setup")
    /* stub */
}

u32 uGUIBoxGachaInfo::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUIBoxGachaInfo::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    setupListItem(static_cast<cListItem*>(pItemBase), static_cast<cListInfo*>(pInfoBase), index, false);
}

void uGUIBoxGachaInfo::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cGUIUtility::setVisible(pItem->mpInstItemlistNull, false);
    pItem->mpInstItemlistNull->setExecute(false);
}

void uGUIBoxGachaInfo::setupListLot(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    setupListLot(static_cast<cLotList*>(pItemBase), static_cast<cLotInfo*>(pInfoBase), index, false);
}

void uGUIBoxGachaInfo::hideListLot(uGUIBase::cScrollListItemBase* pLotBase) {
    if (pLotBase == nullptr) {
        return;
    }
    cLotList* pLot = static_cast<cLotList*>(pLotBase);
    if (pLot->mpInstNullLotlist == nullptr) {
        return;
    }
    pLot->mpInstNullLotlist->setVisible(false);
}

u32 uGUIBoxGachaInfo::evCtrlDecide(cControl::Message* msg) {
    if (mIsNowRequestBoughtItemNum) {
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
    } else {
        if (mCtrlType != 0) {
            if (mFlowId <= 9u) {
                if (((840u >> (mFlowId & 31u)) & 1u) != 0) {
                    setInputEvent(66u);
                }
            }
        } else {
            setInputEvent(66u);
        }
    }
    return 0;
}

u32 uGUIBoxGachaInfo::evCtrlUp(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

u32 uGUIBoxGachaInfo::evCtrlDown(cControl::Message* msg) {
    setInputEvent(72u);
    return 0;
}

u32 uGUIBoxGachaInfo::evCtrlStart(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIBoxGachaInfo::evCtrlAdjustCursorH(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIBoxGachaInfo::evCtrlBtnClick(cControl::Message* msg) {
    if (msg->mouse_hit_id == 1) {
        mGPBtn.uGUIBase::cReferenceUIButton::setFocus(true);
        mResetBtn.uGUIBase::cReferenceUIButton::setFocus(true);
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(msg->mouse_hit_id, false);
        }
        setWindowActive(true);
        mBtnCtrl = true;
        if (mIsNowRequestBoughtItemNum) {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
        } else {
            if (mCtrlType != 0) {
                if (mFlowId <= 9u) {
                    if (((840u >> (mFlowId & 31u)) & 1u) != 0) {
                        setInputEvent(66u);
                    }
                }
            } else {
                setInputEvent(66u);
            }
        }
    } else {
        if (msg->mouse_hit_id == 0) {
            mGPBtn.uGUIBase::cReferenceUIButton::setFocus(true);
            mResetBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(msg->mouse_hit_id, false);
            }
            setWindowActive(true);
            mBtnCtrl = true;
            if (mIsNowRequestBoughtItemNum) {
                if (msg != nullptr) {
                    msg->changeSE = 0;
                }
            } else {
                if (mCtrlType != 0) {
                    if (mFlowId <= 9u) {
                        if (((840u >> (mFlowId & 31u)) & 1u) != 0) {
                            setInputEvent(66u);
                        }
                    }
                } else {
                    setInputEvent(66u);
                }
            }
        }
    }
    return 0;
}

u32 uGUIBoxGachaInfo::evCtrlTabLRMove(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

void uGUIBoxGachaInfo::kill() {
    this->uGUIBase::kill();
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpGPShop != nullptr) {
        mpGPShop->kill();
        mpGPShop = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIBoxGachaInfo::updatePtr() {
    if (mpDetail != nullptr) {
        if (!mpDetail->isEnable()) {
            mpDetail = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGPShop == nullptr) {
        return;
    }
    if (mpGPShop->isEnable()) {
        return;
    }
    mpGPShop = nullptr;
}

void uGUIBoxGachaInfo::updateInit() {
    if (mIsBoughtBoxItemReqNow) {
        mIsBoughtBoxItemReqReserv = true;
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIBoxGachaInfo::getBoughtBoxListRequestServer);
            mServerCommandStatusRsv = 501;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIBoxGachaInfo::getBoughtBoxListCallBack);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIBoxGachaInfo::getBoughtBoxListRequestServer);
            mServerCommandStatus = 501;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIBoxGachaInfo::getBoughtBoxListCallBack);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
    init();
    updateWait();
    adjustTabCursor(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoxGachaInfo::updateWait);
}

void uGUIBoxGachaInfo::init() {
    setObjectMessage(mSummary.mpObjImgMsg, getGMDMsg(39, 0), 0, false);
    cGUIUtility::setVisible(mSummary.mpObjImgMsg, false);
    for (u32 i = 0; i < 20; ++i) {
        mList.mListCtrl.addItem(&mList.mList[i]);
    }
    for (u32 i = 0; i < 20; ++i) {
        mResult.mListCtrl.addItem(&mResult.mList[i]);
    }
    for (u32 i = 0; i < 15; ++i) {
        mLotList.mListCtrl.addItem(&mLotList.mList[i]);
    }
    createLotList();
    adjustTabCursor(false);
}

void uGUIBoxGachaInfo::updateWait() {
    if (mpGPShop == nullptr) {
        if (isWindowActive()) {
            listLotUpdate();
            mLotList.mListCtrl.update(getDeltaTime());
        }
        mInfoIndex = getCtrlPos(mLotList.mListCtrl.getCtrl());
        refreshInfo();
        updatePriceInfo();
        mCommon.mClose.update();
        if (isWindowActive()) {
            const INFO_GROUP gp = static_cast<INFO_GROUP>(mpTabCtrl->getCurrentPos());
            switch (gp) {
            case INFO_GROUP_SUMMARY:
                mCommon.mScrollCtrl.update(getDeltaTime());
                break;
            case INFO_GROUP_ITEMLIST:
            case INFO_GROUP_RESULT:
                updateDetail();
                updateItem();
                break;
            default:
                break;
            }
        }
        updateBtnGuide();
        updateJpegLoader();
        if (updateDialog()) {
            mIsOpenDialog = true;
        } else {
            mIsOpenDialog = false;
            if (!mIsValidCtrl) {
                setItemDetailEnable(false);
                setWindowActive(false);
            }
        }
    }
}

void uGUIBoxGachaInfo::adjustTabCursor(bool isFocus) {
    const u32 tCtrl = getCtrlPos(mpTabCtrl);
    
    for (u32 i = 0; i < 4; ++i) {
        mCommon.mTab.setFocus(i, i == tCtrl, true);
    }
    selectFlow(GACHA_INFO_FLOW[tCtrl]);
    
    if (mCtrlType != 0) {
        adjustCursor(isFocus);
    }
}

void uGUIBoxGachaInfo::refreshInfo() {
    mIsRefresh = false;
    if (mInfoIndex == mInfoIndexOld && !mIsForceRefresh) {
        return;
    }
    mIsForceRefresh = false;
    mIsRefresh = true;
    s32 num = 0;
    if (mBox) {
        num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaListPacket()->m_BoxGachaList.size();
    } else {
        num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaListPacket()->m_GachaList.size();
    }
    if (mInfoIndex < 0 || mInfoIndex >= num) {
        return;
    }
    mInfoIndexOld = mInfoIndex;
    MtString imageAddr;
    MT_CTSTR detail;
    if (mBox) {
        const CDataBoxGachaInfo* pGachaInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaListPacket()->m_BoxGachaList[mInfoIndex];
        imageAddr = pGachaInfo->m_wstrImageAddr;
        detail = pGachaInfo->m_wstrDetail.ptr();
    } else {
        const CDataGachaInfo* pGachaInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaListPacket()->m_GachaList[mInfoIndex];
        imageAddr = pGachaInfo->m_wstrImageAddr;
        detail = pGachaInfo->m_wstrDetail.ptr();
    }
    createList();
    createResultList();
    setObjectMessage(mSummary.mpObjImgMsg, getGMDMsg(39, 0), 0, false);
    mSummary.mRefImageLoader.request(imageAddr);
    cGUIUtility::setVisible(mSummary.mpObjImgMsg, false);
    updatePriceInfo();
    createListSummary();
    setObjectMessage(mDetail.mpObjDetailMsg, detail, 0, false);
    if (mFlowId != 6) {
        for (u32 i = 0; i < 20; ++i) {
            mList.mList[i].mpInstItemlistNull->setVisible(false);
        }
    }
    if (mFlowId != 3) {
        for (u32 i = 0; i < 8; ++i) {
            mSummary.mSumList[i].mpInstNull->setVisible(false);
        }
    }
    if (mFlowId != 9) {
        for (u32 i = 0; i < 20; ++i) {
            mResult.mList[i].mpInstItemlistNull->setVisible(false);
        }
    }
    if (mFlowId == 3 || mFlowId == 8 || mFlowId == 9) {
        mCommon.mScrollBar.setVisible(false);
    }
    selectFlow(mFlowId);
}

void uGUIBoxGachaInfo::updatePriceInfo() {
    if (mInfoIndex < 0) {
        return;
    }
    s32 size = 0;
    if (mBox) {
        size = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaListPacket()->m_BoxGachaList.size();
    } else {
        size = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaListPacket()->m_GachaList.size();
    }
    if (mInfoIndex >= size) {
        return;
    }
    mBtnFlag = GACHA_BTN_NONE;
    if (mBoughtItemNum >= 400) {
        setBtnFlag(GACHA_BTN_BOUGHT_BOX_MAX);
    }
    if (mBox) {
        u32 num = 0;
        for (u32 i = 0; i < 5; ++i) {
            num += mItemDraw[i];
        }
        if (num == 0) {
            mResetBtn.setEnable(false);
        } else {
            mResetBtn.setEnable(true);
        }
    }
    if (isBtnFlag(GACHA_BTN_BOUGHT_BOX_MAX)) {
        mGPBtn.setEnable(false);
    }
}

void uGUIBoxGachaInfo::updateDetail() {
    if (mpDetail == nullptr) {
        return;
    }
    if (mBtnCtrl != true && mCtrlType == 1) {
        if (mFlowId == 6) {
            if (mList.mListCtrl.length() != 0) {
                u32 pos = mList.mListCtrl.getDetailPos();
                cListInfo* info = static_cast<cListInfo*>(mList.mListCtrl.getInfo(pos));
                if (info != nullptr) {
                    u32 id = info->mItemInfo.mItemId;
                    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(id);
                    if (pParam != nullptr) {
                        mpDetail->setItemParam(nullptr, pParam, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (static_cast<s32>(mpDetail->mRefPageDot.getDispPageNum()) >= 2 && mpDetail->isVisible()) {
                            mIsDetailMulti = true;
                        }
                        setItemDetailEnable(true);
                        return;
                    }
                }
            }
        } else if (mFlowId == 9) {
            if (mResult.mListCtrl.length() != 0) {
                u32 pos = mResult.mListCtrl.getDetailPos();
                cListInfo* info = static_cast<cListInfo*>(mResult.mListCtrl.getInfo(pos));
                if (info != nullptr) {
                    u32 id = info->mItemInfo.mItemId;
                    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(id);
                    if (pParam != nullptr) {
                        mpDetail->setItemParam(nullptr, pParam, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (static_cast<s32>(mpDetail->mRefPageDot.getDispPageNum()) >= 2 && mpDetail->isVisible()) {
                            mIsDetailMulti = true;
                        }
                        setItemDetailEnable(true);
                        return;
                    }
                }
            }
        }
    }
    setItemDetailEnable(false);
}

void uGUIBoxGachaInfo::updateItem() {
    if (isWindowActive() && mCtrlType != 0) {
        if (mFlowId == 6) {
            mList.mListCtrl.update(getDeltaTime());
        }
        if (mFlowId == 9) {
            mResult.mListCtrl.update(getDeltaTime());
        }
    } else {
        mList.mListCtrl.clearCursorFocus();
        mResult.mListCtrl.clearCursorFocus();
    }
    for (u32 i = 0; i < 20; i++) {
        mList.mList[i].mIcon.update();
        mResult.mList[i].mIcon.update();
    }
}

void uGUIBoxGachaInfo::updateJpegLoader() {
    mSummary.mRefImageLoader.update(getDeltaTime());
    if (mSummary.mRefImageLoader.isReplaceTex()) {
        if (mSummary.mRefImageLoader.isHaveTicket()) {
            if (mSummary.mRefImageLoader.isFail()) {
                if (mSummary.mpInstImgLoadAnm != nullptr) {
                    mSummary.mpInstImgLoadAnm->setVisible(false);
                }
                if (mSummary.mpObjImgMsg != nullptr) {
                    mSummary.mpObjImgMsg->setVisible(true);
                }
            } else {
                if (mSummary.mpInstImgLoadAnm != nullptr) {
                    mSummary.mpInstImgLoadAnm->setVisible(true);
                }
                if (mSummary.mpObjImgMsg != nullptr) {
                    mSummary.mpObjImgMsg->setVisible(false);
                }
            }
        } else {
            if (mSummary.mpInstImgLoadAnm != nullptr) {
                mSummary.mpInstImgLoadAnm->setVisible(false);
            }
            if (mSummary.mpObjImgMsg != nullptr) {
                mSummary.mpObjImgMsg->setVisible(false);
            }
        }
    } else {
        if (mSummary.mRefImageLoader.isFail()) {
            if (mSummary.mpInstImgLoadAnm != nullptr) {
                mSummary.mpInstImgLoadAnm->setVisible(false);
            }
            if (mSummary.mpObjImgMsg != nullptr) {
                mSummary.mpObjImgMsg->setVisible(true);
            }
        } else {
            if (mSummary.mpInstImgLoadAnm != nullptr) {
                mSummary.mpInstImgLoadAnm->setVisible(true);
            }
            if (mSummary.mpObjImgMsg != nullptr) {
                mSummary.mpObjImgMsg->setVisible(false);
            }
        }
    }
}

bool uGUIBoxGachaInfo::updateDialog() {
    if (mpGUISystemMsg == nullptr || mIsDrawGacha) {
        return false;
    }
    if (mpGUISystemMsg->mResult == RESULT_EXIT) {
        switch (mpGUISystemMsg->getSerialNo()) {
        case 0:
            if (mpGUISystemMsg->getChoicePos(-1) == 0) {
                mIsDrawGacha = true;
                mpTabCtrl->setCurrentPos(3, false);
                evAdjustTab();
            }
            break;
        case 1: {
            const cLotInfo* info = getLotInfo(mInfoIndex);
            s32 pos = mpGUISystemMsg->getChoicePos(-1);
            if (pos >= 0 && pos < static_cast<s32>(mChoice)) {
                mPlay = pos;
                setupDialogSettlement();
                return true;
            }
            break;
        }
        case 5: {
            const cLotInfo* info = getLotInfo(mInfoIndex);
            s32 pos = mpGUISystemMsg->getChoicePos(-1);
            if (pos >= 0 && pos < static_cast<s32>(mChoice)) {
                u32 play;
                u32 price = 0;
                s32 drawid = -1;
                s32 draw = -1;
                if (mChoiceSettlement[pos] >= PRICE_MAX) {
                    mSettlement = CT_SETTLEMENT;
                    play = info->mPlay[mPlay].mType;
                    price = info->mPlay[mPlay].mPriceCT[mChoiceSettlement[pos] - PRICE_MAX];
                    drawid = info->mPlay[mPlay].mDrawIdCT[mChoiceSettlement[pos] - PRICE_MAX];
                    draw = info->mPlay[mPlay].mDrawCT[mChoiceSettlement[pos] - PRICE_MAX];
                } else {
                    mSettlement = GP_SETTLEMENT;
                    play = info->mPlay[mPlay].mType;
                    price = info->mPlay[mPlay].mPriceGP[mChoiceSettlement[pos]];
                    drawid = info->mPlay[mPlay].mDrawIdGP[mChoiceSettlement[pos]];
                    draw = info->mPlay[mPlay].mDrawGP[mChoiceSettlement[pos]];
                }
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->exitGUI();
                }
                mpGUISystemMsg = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
                checkPriceInfo(mSettlement, price, play, draw);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setGachaBuy(info->mId, mSettlement, price, play, drawid);
                if (!dispError()) {
                    if (mBox) {
                        u32 num = 0;
                        for (u32 i = 0; i < 5; i++) {
                            num += mItemNum[i] - mItemDraw[i];
                        }
                        if (play > num) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(82, 0), 1, nullptr, nullptr, num, 0, true);
                            return true;
                        }
                    }
                    setupDialog();
                }
                return true;
            }
            break;
        }
        case 2:
            if (mpGUISystemMsg->getChoicePos(-1) == 0) {
                mIsResetGacha = true;
            }
            break;
        case 4:
            if (mpGUISystemMsg->getChoicePos(-1) == 0) {
                mIsGPShop = true;
            }
            break;
        }
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->exitGUI();
        }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        setWindowActive(true);
        mIsValidCtrl = true;
    }
    return true;
}

void uGUIBoxGachaInfo::updateExit() {
    end();
}

void uGUIBoxGachaInfo::moveInput() {
    if (mIsOpenDialog) {
        return;
    }
    uGUIGPShop* v1_1 = mpGPShop;
    if (v1_1 != nullptr) {
        if (v1_1->mResult != RESULT_EXIT) {
            return;
        } else {
            v1_1->kill();
            mpGPShop = nullptr;
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 16384u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            setWindowActive(true);
            mIsGPShop = false;
        }
    }
    if (!isWindowActive()) {
        return;
    }
    mCommon.mClose.execute();
    if (mIsValidCtrl) {
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mCtrlType != 0) {
            u32 v6_0;
            if (mLotList.mListCtrl.mpOwner == nullptr) {
                v6_0 = 10;
            } else {
                v6_0 = mLotList.mListCtrl.mpOwner->getBasePointerPriority();
            }
            mLotList.mListCtrl.mIsAutoDispPointer = false;
            mLotList.mListCtrl.mPointerPrio = v6_0;
            u32 v15_0;
            if (mBtnCtrl) {
                if (mpHCtrl != nullptr) {
                    mpHCtrl->mCtrlF = mpHCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                if (mpButtonCtrl != nullptr) {
                    mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                mList.mListCtrl.setEnableKey(false);
                mResult.mListCtrl.setEnableKey(false);
                mList.mListCtrl.clearCursorFocus();
                mResult.mListCtrl.clearCursorFocus();
                u32 v9_0;
                if (mList.mListCtrl.mpOwner == nullptr) {
                    v9_0 = 10;
                } else {
                    v9_0 = mList.mListCtrl.mpOwner->getBasePointerPriority();
                }
                mList.mListCtrl.mIsAutoDispPointer = false;
                mList.mListCtrl.mPointerPrio = v9_0;
                u32 v10_0;
                if (mResult.mListCtrl.mpOwner == nullptr) {
                    v10_0 = 10;
                } else {
                    v10_0 = mResult.mListCtrl.mpOwner->getBasePointerPriority();
                }
                mResult.mListCtrl.mIsAutoDispPointer = false;
                v15_0 = v10_0;
            } else {
                if (mpHCtrl != nullptr) {
                    mpHCtrl->mCtrlF = mpHCtrl->mCtrlF | 8u;
                }
                if (mpButtonCtrl != nullptr) {
                    mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
                }
                mList.mListCtrl.setEnableKey(true);
                mResult.mListCtrl.setEnableKey(true);
                u32 v13_0;
                if (mList.mListCtrl.mpOwner == nullptr) {
                    v13_0 = 10;
                } else {
                    v13_0 = mList.mListCtrl.mpOwner->getBasePointerPriority();
                }
                mList.mListCtrl.mIsAutoDispPointer = true;
                mList.mListCtrl.mPointerPrio = v13_0;
                u32 v14_0;
                if (mResult.mListCtrl.mpOwner == nullptr) {
                    v14_0 = 10;
                } else {
                    v14_0 = mResult.mListCtrl.mpOwner->getBasePointerPriority();
                }
                mResult.mListCtrl.mIsAutoDispPointer = true;
                v15_0 = v14_0;
            }
            mResult.mListCtrl.mPointerPrio = v15_0;
        } else {
            if (mpHCtrl != nullptr) {
                mpHCtrl->mCtrlF = mpHCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpButtonCtrl != nullptr) {
                mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            mList.mListCtrl.setEnableKey(false);
            mResult.mListCtrl.setEnableKey(false);
            u32 v18_0;
            if (mLotList.mListCtrl.mpOwner == nullptr) {
                v18_0 = 10;
            } else {
                v18_0 = mLotList.mListCtrl.mpOwner->getBasePointerPriority();
            }
            mLotList.mListCtrl.mIsAutoDispPointer = true;
            mLotList.mListCtrl.mPointerPrio = v18_0;
        }
    } else {
        if (mIsRefresh) {
            if (mFlowId == 6) {
                if (mIsValidGrdageList[0]) {
                    mGradeList[0].mpInstGradeNull->setVisible(true);
                }
                if (mIsValidGrdageList[1]) {
                    mGradeList[1].mpInstGradeNull->setVisible(true);
                }
                if (mIsValidGrdageList[2]) {
                    mGradeList[2].mpInstGradeNull->setVisible(true);
                }
                if (mIsValidGrdageList[3]) {
                    mGradeList[3].mpInstGradeNull->setVisible(true);
                }
                if (mIsValidGrdageList[4]) {
                    mGradeList[4].mpInstGradeNull->setVisible(true);
                }
                if (mCommon.mpInstScrNull != nullptr) {
                    mCommon.mpInstScrNull->setPositionY(0.0f);
                }
                if (mCommon.mScrollBar.mpInstance != nullptr) {
                    mCommon.mScrollBar.mpInstance->setVisible(true);
                }
            }
        }
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF | 8u;
        }
        if (mpHCtrl != nullptr) {
            mpHCtrl->mCtrlF = mpHCtrl->mCtrlF | 8u;
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
        }
        mList.mListCtrl.setEnableKey(false);
        mResult.mListCtrl.setEnableKey(false);
    }
    if (mCtrlType != 0) {
        mLotList.mListCtrl.setEnableKey(false);
    } else {
        mLotList.mListCtrl.setEnableKey(true);
        if ((mFlowId - 1u) > 1u) {
            mList.mListCtrl.setEnableKey(false);
            mResult.mListCtrl.setEnableKey(false);
            mList.mListCtrl.clearCursorFocus();
            mResult.mListCtrl.clearCursorFocus();
        }
    }
    mLotList.mListCtrl.executeCtrl();
    (&mGPBtn)->update();
    (&mResetBtn)->update();
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    if (mpHCtrl != nullptr) {
        mpHCtrl->execute();
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->execute();
    }
    cScrollList* v35_3;
    if (mFlowId != 9) {
        if (mFlowId != 6) {
            return;
        } else {
            v35_3 = &mList.mListCtrl;
        }
    } else {
        v35_3 = &mResult.mListCtrl;
    }
    v35_3->executeCtrl();
}

void uGUIBoxGachaInfo::setupDialog() {
    s32 num = 0;
    if (mBox) {
        num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaListPacket()->m_BoxGachaList.size();
    } else {
        num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaListPacket()->m_GachaList.size();
    }
    if (mInfoIndex >= 0 && mInfoIndex < num) {
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->exitGUI();
        }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->setSerialNo(0);
            cLotInfo* info = getLotInfo(mInfoIndex);
            u32 price = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaPrice();
            u32 draw_num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaDrawNum();
            mpGUISystemMsg->setMsgAnalyzeWorkText(0, info->mGachaName.ptr(), -1);
            MtStringEx<128> str("");
            str.format(getGMDMsg(76, 0), draw_num);
            mpGUISystemMsg->setMsgAnalyzeWorkText(1, str, -1);
            if (price == 0) {
                str.format(getGMDMsg(63, 0));
            } else if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaSettlementId() == 1) {
                str.format(getGMDMsg(78, 0), price);
            } else {
                str.format(getGMDMsg(79, 0), price);
            }
            mpGUISystemMsg->setMsgAnalyzeWorkText(2, str, -1);
            mpGUISystemMsg->setText(getGMDMsg(75, 0), -1);
            mpGUISystemMsg->setMode(2);
            mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 9), 0, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4), 0, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            mpGUISystemMsg->setPointerPosPrio(8);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
            mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
            mIsOpenDialog = true;
        }
    }
}

void uGUIBoxGachaInfo::setupDialogReset() {
    nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaListPacket();
    if (mInfoIndex > -1) {
        if (mInfoIndex < static_cast<int>(t0->m_BoxGachaList.mLength)) {
            nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaListPacket();
            if (static_cast<CDataBoxGachaInfo*>(t1->m_BoxGachaList.getBuffer()[mInfoIndex])->m_SettlementList.mLength != 0) {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->mEndType = 0;
                    mpGUISystemMsg->end();
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
                    if ((mpGUISystemMsg = t2) != nullptr) {
                        t2->mSerialNo = 2;
                        t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 87u), -1);
                        uGUISystemMsg* t3 = mpGUISystemMsg;
                        t3->mMode = 2;
                        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 9u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        uGUISystemMsg* t4 = mpGUISystemMsg;
                        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpGUISystemMsg->setDefaultChoicePos(1, -1);
                        mpGUISystemMsg->setCancelChoicePos(1, -1);
                        mpGUISystemMsg->mPointerPosPrio = 8;
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                        mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                        mIsOpenDialog = true;
                    }
                } else {
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
                    if ((mpGUISystemMsg = t2) != nullptr) {
                        t2->mSerialNo = 2;
                        t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 87u), -1);
                        uGUISystemMsg* t3 = mpGUISystemMsg;
                        t3->mMode = 2;
                        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 9u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        uGUISystemMsg* t4 = mpGUISystemMsg;
                        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpGUISystemMsg->setDefaultChoicePos(1, -1);
                        mpGUISystemMsg->setCancelChoicePos(1, -1);
                        mpGUISystemMsg->mPointerPosPrio = 8;
                        sUnit* t5 = sUnit::getInstance();
                        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                        mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                        mIsOpenDialog = true;
                    }
                }
            }
        }
    }
}

void uGUIBoxGachaInfo::setupDialogResetMes() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = ENDTYPE_KILL;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
    if (mpGUISystemMsg != nullptr) {
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(mpGUISystemMsg) + 0x1d60) = DIALOG_RESETMES;
        mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 88u), -1);
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(mpGUISystemMsg) + 0x1d64) = uGUISystemMsg::MODE_DEFAULT;
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
        uGUISystemMsg* t1 = mpGUISystemMsg;
        t1->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        mIsOpenDialog = true;
    }
}

void uGUIBoxGachaInfo::setupDialogGPShop() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mSerialNo = 4;
            t0->mMode = 1;
            u32 price = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaPrice();
            u32 stone = sItemManager::getInstance()->getGp();
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->setText(getGMDMsgValNum(85u, 0u, static_cast<s32>(price), static_cast<s32>(stone), -1), -1);
            mpGUISystemMsg->setMsgAnalyzeWorkText(0u, static_cast<s32>(price), -1);
            mpGUISystemMsg->setMsgAnalyzeWorkText(1u, static_cast<s32>(stone), -1);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 86u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpGUISystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            mpGUISystemMsg->mPointerPosPrio = 8;
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            mIsOpenDialog = true;
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mSerialNo = 4;
            t0->mMode = 1;
            u32 price = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaPrice();
            u32 stone = sItemManager::getInstance()->getGp();
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->setText(getGMDMsgValNum(85u, 0u, static_cast<s32>(price), static_cast<s32>(stone), -1), -1);
            mpGUISystemMsg->setMsgAnalyzeWorkText(0u, static_cast<s32>(price), -1);
            mpGUISystemMsg->setMsgAnalyzeWorkText(1u, static_cast<s32>(stone), -1);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 86u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpGUISystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            mpGUISystemMsg->mPointerPosPrio = 8;
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            mIsOpenDialog = true;
        }
    }
}

void uGUIBoxGachaInfo::setupPlayDialog() {
    if (static_cast<unsigned int>(mInfoIndex) < mLotList.mListCtrl.mInfoArray.mLength) {
        MtObject* t0 = mLotList.mListCtrl.mInfoArray.getBuffer()[mInfoIndex];
        if (t0 != nullptr) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->mEndType = 0;
                mpGUISystemMsg->end();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            uGUISystemMsg* t1 = new (16u) uGUISystemMsg(0u, 0u, false);
            if ((mpGUISystemMsg = t1) != nullptr) {
                t1->mSerialNo = 1;
                t1->mMode = 1;
                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 74u), -1);
                cLotInfo* info = static_cast<cLotInfo*>(t0);
                if (info->mPlay[0].mType != -1) {
                    uGUISystemMsg* t2 = mpGUISystemMsg;
                    if (info->mPlay[0].mType != 0) {
                        t2->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[0].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[0].mType, 0, -1);
                    } else {
                        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    }
                    if (info->mPlay[1].mType != -1) {
                        uGUISystemMsg* t3 = mpGUISystemMsg;
                        if (info->mPlay[1].mType != 0) {
                            t3->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[1].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[1].mType, 1, -1);
                        } else {
                            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        }
                        if (info->mPlay[2].mType != -1) {
                            uGUISystemMsg* t4 = mpGUISystemMsg;
                            if (info->mPlay[2].mType != 0) {
                                t4->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[2].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[2].mType, 2, -1);
                            } else {
                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            }
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(3, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 3;
                        } else {
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(2, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 2;
                        }
                    } else {
                        if (info->mPlay[2].mType != -1) {
                            uGUISystemMsg* t4 = mpGUISystemMsg;
                            if (info->mPlay[2].mType != 0) {
                                t4->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[2].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[2].mType, 1, -1);
                            } else {
                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            }
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(2, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 2;
                        } else {
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(1, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 1;
                        }
                    }
                } else {
                    if (info->mPlay[1].mType != -1) {
                        uGUISystemMsg* t3 = mpGUISystemMsg;
                        if (info->mPlay[1].mType != 0) {
                            t3->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[1].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[1].mType, 0, -1);
                        } else {
                            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        }
                        if (info->mPlay[2].mType != -1) {
                            uGUISystemMsg* t4 = mpGUISystemMsg;
                            if (info->mPlay[2].mType != 0) {
                                t4->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[2].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[2].mType, 1, -1);
                            } else {
                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            }
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(2, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 2;
                        } else {
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(1, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 1;
                        }
                    } else {
                        if (info->mPlay[2].mType != -1) {
                            uGUISystemMsg* t4 = mpGUISystemMsg;
                            if (info->mPlay[2].mType != 0) {
                                t4->addChoiceInfo(getGMDMsgValNum(38u, 0u, info->mPlay[2].mType, -1, -1), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpGUISystemMsg->setMsgAnalyzeWorkChoiceMsg(0u, info->mPlay[2].mType, 0, -1);
                            } else {
                                t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 61u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            }
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(1, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 1;
                        } else {
                            uGUISystemMsg* t5 = mpGUISystemMsg;
                            t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpGUISystemMsg->setDefaultChoicePos(0, -1);
                            mpGUISystemMsg->setCancelChoicePos(0, -1);
                            mpGUISystemMsg->mPointerPosPrio = 8;
                            sUnit* t6 = sUnit::getInstance();
                            t6->addBottom(static_cast<MOVE_LINE>(t6->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mIsOpenDialog = true;
                            mChoice = 0;
                        }
                    }
                }
            }
        }
    }
}

void uGUIBoxGachaInfo::setupDialogSettlement() {
    cLotInfo* info = getLotInfo(mInfoIndex);
    if (info != nullptr) {
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->exitGUI();
        }
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        mpGUISystemMsg = new (16u) uGUISystemMsg(0, 0, false);
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->setSerialNo(5);
            mpGUISystemMsg->setMode(uGUISystemMsg::MODE_LIST);
            mpGUISystemMsg->setText(getGMDMsg(92, 0), -1);
            u32 cancel = 0;
            for (u32 i = 0; i < PRICE_MAX; i++) {
                if (info->mPlay[mPlay].mPriceGP[i] >= 0) {
                    if (info->mPlay[mPlay].mPriceGP[i] == 0) {
                        mpGUISystemMsg->addChoiceInfo(getGMDMsg(63, 0), 0, nHuman::JOB_ID_NONE, -1, true);
                    } else {
                        MtStringEx<128> str("");
                        str.format(getGMDMsg(78, 0), info->mPlay[mPlay].mPriceGP[i]);
                        mpGUISystemMsg->addChoiceInfo(str, 0, nHuman::JOB_ID_NONE, -1, true);
                    }
                    mChoiceSettlement[cancel] = i;
                    cancel++;
                    if (info->mPlay[mPlay].mSaleGP[i]) {
                        break;
                    }
                }
            }
            for (u32 i = 0; i < PRICE_MAX; i++) {
                if (info->mPlay[mPlay].mPriceCT[i] >= 0) {
                    if (info->mPlay[mPlay].mPriceCT[i] == 0) {
                        mpGUISystemMsg->addChoiceInfo(getGMDMsg(63, 0), 0, nHuman::JOB_ID_NONE, -1, true);
                    } else {
                        MtStringEx<128> str("");
                        str.format(getGMDMsg(79, 0), info->mPlay[mPlay].mPriceCT[i]);
                        mpGUISystemMsg->addChoiceInfo(str, 0, nHuman::JOB_ID_NONE, -1, true);
                    }
                    mChoiceSettlement[cancel] = i + PRICE_MAX;
                    cancel++;
                    if (info->mPlay[mPlay].mSaleCT[i]) {
                        break;
                    }
                }
            }
            mpGUISystemMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4), 0, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(0, -1);
            mpGUISystemMsg->setCancelChoicePos(cancel, -1);
            mpGUISystemMsg->setPointerPosPrio(8);
            sUnit* pUnit = sUnit::getInstance();
            pUnit->addBottom(static_cast<MOVE_LINE>(pUnit->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
            mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
            mIsOpenDialog = true;
            mChoice = cancel;
        }
    }
}

void uGUIBoxGachaInfo::evAdjustTab() {
    adjustTabCursor(true);
    setWindowActive(true);
    mIsForceRefresh = true;
    mIsValidCtrl = true;
    mBtnCtrl = true;
    mList.mListCtrl.setEnableKey(false);
    mResult.mListCtrl.setEnableKey(false);
    mList.mListCtrl.clearCursorFocus();
    mResult.mListCtrl.clearCursorFocus();
    mList.mListCtrl.setAutoDispPointer(false);
    mResult.mListCtrl.setAutoDispPointer(false);
    adjustCursor(true);
}

bool uGUIBoxGachaInfo::dispError() {
    if (isBtnFlag(GACHA_BTN_BOUGHT_BOX_MAX)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(46, 0), 1, nullptr, nullptr, 0, 0, true);
        return true;
    }
    if (isBtnFlag(GACHA_BTN_DRAW_FAIL)) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(93, 0), 1, nullptr, nullptr, 0, 0, true);
        setInputEvent(INPUTEVENT_NOT_SELECT);
        return true;
    }
    if (isBtnFlag(GACHA_BTN_GP_NOT_ENOUGH) && mSettlement == GP_SETTLEMENT) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(47, 0), 1, nullptr, nullptr, 0, 0, true);
        setInputEvent(INPUTEVENT_NOT_SELECT);
        setupDialogGPShop();
        return true;
    }
    if (isBtnFlag(GACHA_BTN_CT_NOT_ENOUGH) && mSettlement == CT_SETTLEMENT) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(48, 0), 1, nullptr, nullptr, 0, 0, true);
        setInputEvent(INPUTEVENT_NOT_SELECT);
        return true;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setGachaPrePrice(sItemManager::getInstance()->getGp(), sItemManager::getInstance()->getTicket());
    return false;
}

__attribute__((weak)) void uGUIBoxGachaInfo::moveEvent() {
    DDON_STUB("uGUIBoxGachaInfo::moveEvent")
    /* stub */
}

void uGUIBoxGachaInfo::evDecide() {
    if (mCtrlType == CTRL_TYPE_LIST) {
        mCtrlType = CTRL_TYPE_INFO;
        mBtnCtrl = true;
        resetItemNum(mpHCtrl, mBox ? 2 : 1, 0);
        adjustCursor(true);
        return;
    }
    if (mBtnCtrl != true) {
        return;
    }
    const u32 hCtrl = getCtrlPos(mpHCtrl);
    setWindowActive(true);
    switch (mFlowId) {
        case 3:
        case 6:
        case 8:
        case 9:
            if (hCtrl == BUY_BUTTON) {
                setupPlayDialog();
            } else if (mResetBtn.isEnable()) {
                setupDialogReset();
            }
            mSelectResult = SELECT_DECIDE;
            break;
        default:
            break;
    }
}

void uGUIBoxGachaInfo::evCancel() {
    if (mCtrlType != 0) {
        mCtrlType = 0;
        mGPBtn.uGUIBase::cReferenceUIButton::setFocus(false);
        mResetBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    } else {
        if (mLotList.mListCtrl.getCtrl() != nullptr) {
            mLotList.mListCtrl.getCtrl()->setCurrentPos(0, false);
            mLotList.mListCtrl.setListPos(false);
        }
        mpTabCtrl->setCurrentPos(0, false);
        selectFlow(3u);
        adjustTabCursor(true);
        mSelectResult = 2;
    }
}

__attribute__((weak)) void uGUIBoxGachaInfo::createLotList() {
    DDON_STUB("uGUIBoxGachaInfo::createLotList")
    /* stub */
}

void uGUIBoxGachaInfo::createFree(cGUIInstAnimation* pCaption, cGUIObjMessage* pText) {
    bool t0 = mBox;
    sNetwork* t1 = sNetwork::getInstance();
    cNetGameServer* t2 = static_cast<sNetworkExt*>(t1)->getGameServer();
    if (t0) {
        nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES* t3 = t2->getBoxGachaListPacket();
        s32 t5 = mInfoIndex;
        MtObject* * t6 = t3->m_BoxGachaList.getBuffer();
        MtObject* t7 = t6[t5];
        const CDataBoxGachaInfo* pGachaInfo = static_cast<const CDataBoxGachaInfo*>(t7);
        MtString::STRING* t8 = pGachaInfo->m_wstrFreeSpaceText.value;
        setObjectMessage(static_cast<cGUIObject*>(pText), static_cast<CDataBoxGachaInfo*>(t7)->m_wstrFreeSpaceText.ptr(), 0u, false);
    } else {
        nUserSession::CPacket_S2C_GACHA_LIST_RES* t9 = t2->getGachaListPacket();
        s32 t11 = mInfoIndex;
        MtObject* * t12 = t9->m_GachaList.getBuffer();
        MtObject* t13 = t12[t11];
        cGUIObject* t14 = getObjectFromId(static_cast<cGUIInstance*>(pCaption), 2u);
        const CDataGachaInfo* pGachaInfo = static_cast<const CDataGachaInfo*>(t13);
        MtString::STRING* t16 = pGachaInfo->m_wstrWeightDispTitle.value;
        setObjectMessage(t14, static_cast<CDataGachaInfo*>(t13)->m_wstrWeightDispTitle.ptr(), 0u, false);
        MtString::STRING* t18 = pGachaInfo->m_wstrWeightDispText.value;
        setObjectMessage(static_cast<cGUIObject*>(pText), static_cast<CDataGachaInfo*>(t13)->m_wstrWeightDispText.ptr(), 0u, false);
    }
}

__attribute__((weak)) void uGUIBoxGachaInfo::createList() {
    DDON_STUB("uGUIBoxGachaInfo::createList")
    /* stub */
}

__attribute__((weak)) void uGUIBoxGachaInfo::createListBox() {
    DDON_STUB("uGUIBoxGachaInfo::createListBox")
    /* stub */
}

void uGUIBoxGachaInfo::setupListItem(uGUIBoxGachaInfo::cListItem* pItem, uGUIBoxGachaInfo::cListInfo* pInfo, u32 index, bool select) {
    if (pItem != nullptr && pInfo != nullptr) {
        pItem->mpInstItemlistNull->setVisible(true);
        pItem->mpInstItemlistNull->setExecute(true);
        pItem->mpInstItemlistNull->setPositionY(mList.mListTop + pInfo->mMouseTopPos);
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pInfo->mItemInfo.mItemId);
        if (pParam != nullptr) {
            nCharacter::E_WALLET_POINT_TYPE walletType = sItemManager::getInstance()->isCurrency(pInfo->mItemInfo.mItemId);
            MtStringEx<128> str;
            if (walletType != nCharacter::WALLET_POINT_TYPE_INVALID) {
                s32 point = sItemManager::getInstance()->getWalletItemToPoint(pInfo->mItemInfo.mItemId, pInfo->mItemInfo.mItemDrawOne, walletType);
                MtString name;
                cGUIUtility::makePointString(point, walletType, name, false);
                setObjectMessage(pItem->mpObjItemlistMsg, name, 0, false);
            } else {
                setObjectMessage(pItem->mpObjItemlistMsg, pParam->getItemName(), 0, false);
            }
            if (mBox) {
                str.format("%d", pInfo->mItemInfo.mItemNum);
                setObjectMessage(pItem->mpObjItemNumMsg, str, 0, false);
                cGUIUtility::setCurrentFrameTree(pItem->mpInstItemlistAnm, 1.0f, true);
            } else {
                cGUIUtility::setCurrentFrameTree(pItem->mpInstItemlistAnm, 0.0f, true);
            }
            if (walletType != nCharacter::WALLET_POINT_TYPE_INVALID) {
                setObjectMessage(pItem->mpObjItemNumMsg2, "", 0, false);
            } else {
                str.format("%d", pInfo->mItemInfo.mItemDrawOne);
                setObjectMessage(pItem->mpObjItemNumMsg2, str, 0, false);
            }
            pItem->mIcon.setIconFromParam(pParam);
        } else {
            setObjectMessage(pItem->mpObjItemlistMsg, "", 0, false);
            setObjectMessage(pItem->mpObjItemNumMsg, "", 0, false);
            pItem->mIcon.setEmpty();
        }
    }
}

__attribute__((weak)) void uGUIBoxGachaInfo::createResultList() {
    DDON_STUB("uGUIBoxGachaInfo::createResultList")
    /* stub */
}

__attribute__((weak)) void uGUIBoxGachaInfo::createListSummary() {
    DDON_STUB("uGUIBoxGachaInfo::createListSummary")
    /* stub */
}

void uGUIBoxGachaInfo::selectFlow(u32 flowID) {
    mFlowId = flowID;
    setPlayingFlow(getFlow(flowID), true);
    for (u32 i = 0; i < 20; i++) {
        cGUIUtility::setVisible(mList.mList[i].mpInstItemlistNull, false);
    }
    for (u32 i = 0; i < 20; i++) {
        cGUIUtility::setVisible(mResult.mList[i].mpInstItemlistNull, false);
    }
    for (u32 i = 0; i < 8; i++) {
        mSummary.mSumList[i].mpInstNull->setVisible(false);
    }
    for (u32 i = 0; i < 5; i++) {
        cGUIUtility::setVisible(mGradeList[i].mpInstGradeNull, false);
        cGUIUtility::setVisible(mItemlistRatio.mpInstRatio_Anm[i], false);
    }
    cGUIUtility::setVisible(mItemlistRatio.mpInstRatioNull, false);
    cGUIUtility::setVisible(mResultlistRatio.mpInstRatioNull, false);
    cGUIUtility::setVisible(mCommon.mpInstAnmHeader, false);
    if (mFlowId != 6) {
        cGUIUtility::setVisible(mList.mpInstBar, false);
    }
    if (mFlowId != 9) {
        cGUIUtility::setVisible(mResult.mpInstBar, false);
    }
    cGUIUtility::setVisible(mSummary.mpInstBar, false);
    if (mFlowId != 3) {
        mCommon.mScrollCtrl.getBar().setVisible(false);
    }
    switch (mFlowId) {
    case 3: {
        mCommon.mScrollBar.setVisible(false);
        setItemDetailEnable(false);
        uGUIBase::cVerticalList* pCtrl = mList.mListCtrl.getCtrl();
        if (pCtrl != nullptr) {
            pCtrl->setCurrentPos(0, false);
            mList.mListCtrl.setListPos(false);
        }
        pCtrl = mResult.mListCtrl.getCtrl();
        if (pCtrl != nullptr) {
            pCtrl->setCurrentPos(0, false);
            mResult.mListCtrl.setListPos(false);
        }
        for (u32 i = 0; i < 8; i++) {
            mSummary.mSumList[i].mpInstNull->setVisible(mSummary.mDraw[i]);
        }
        break;
    }
    case 6:
        for (u32 i = 0; i < 5; i++) {
            if (mIsValidGrdageList[i]) {
                cGUIUtility::setVisible(mGradeList[i].mpInstGradeNull, true);
                if (mIsFreeWord != true) {
                    cGUIUtility::setVisible(mItemlistRatio.mpInstRatio_Anm[i], true);
                }
            }
        }
        for (u32 i = 0; i < 20; i++) {
            if (i < mList.mListCtrl.length()) {
                cGUIUtility::setVisible(mList.mList[i].mpInstItemlistNull, true);
            }
        }
        cGUIUtility::setVisible(mItemlistRatio.mpInstRatioNull, true);
        break;
    case 8: {
        uGUIBase::cVerticalList* pCtrl = mList.mListCtrl.getCtrl();
        if (pCtrl != nullptr) {
            pCtrl->setCurrentPos(0, false);
            mList.mListCtrl.setListPos(false);
        }
        pCtrl = mResult.mListCtrl.getCtrl();
        if (pCtrl != nullptr) {
            pCtrl->setCurrentPos(0, false);
            mResult.mListCtrl.setListPos(false);
        }
        mCommon.mScrollBar.setVisible(false);
        setItemDetailEnable(false);
        break;
    }
    case 9:
        for (u32 i = 0; i < 20; i++) {
            cGUIUtility::setVisible(mResult.mList[i].mpInstItemlistNull, true);
        }
        if (mResultDisp) {
            cGUIUtility::setVisible(mResultlistRatio.mpInstRatioNull, true);
            cGUIUtility::setVisible(mCommon.mpInstAnmHeader, true);
        }
        break;
    }
}

void uGUIBoxGachaInfo::adjustCursor(bool isFocus) {
    if (mCtrlType == 0) {
        return;
    }
    if (!mBtnCtrl) {
        mGPBtn.setFocus(false);
        mResetBtn.setFocus(false);
        return;
    }
    s32 t0;
    if (mpHCtrl != nullptr) {
        t0 = mpHCtrl->mCurrentPos;
    } else {
        t0 = 0;
    }
    mSummary.mbFocus[0] = t0 == 0;
    mSummary.mbFocus[1] = t0 == 1;
    if (isFocus) {
        if (t0 != 0) {
            mGPBtn.setFocus(false);
            mResetBtn.setFocus(true);
        } else {
            mGPBtn.setFocus(true);
            mResetBtn.setFocus(false);
        }
    }
}

void uGUIBoxGachaInfo::dlAbort() {
    mSummary.mRefImageLoader.abort();
}

void uGUIBoxGachaInfo::setupListLot(uGUIBoxGachaInfo::cLotList* pLot, uGUIBoxGachaInfo::cLotInfo* pInfo, u32 index, bool select) {
    if (pLot != nullptr && pInfo != nullptr) {
        cGUIUtility::setVisible(pLot->mpInstNullLotlist, true);
        pLot->mpInstNullLotlist->setExecute(true);
        pLot->mpInstNullLotlist->setPositionY(mLotList.mListTop + pInfo->mMouseTopPos);
        cGUIUtility::setVisible(pLot->mpObjNullIcon, true);
        cGUIUtility::setVisible(pLot->mpObjMsgName, true);
        cGUIUtility::setVisible(pLot->mpObjMsgComment, true);
        cGUIUtility::setVisible(pLot->mpInstImgLoadAnm, false);
        setObjectMessage(pLot->mpObjMsgName, pInfo->mGachaName.ptr(), 0, false);
        setObjectMessage(pLot->mpObjMsgComment, pInfo->mGachaCaption.ptr(), 0, false);
        pLot->mRefJpegDL.request(pInfo->mListAddr);
    }
}

void uGUIBoxGachaInfo::listLotUpdate(uGUIBoxGachaInfo::cLotList* pLot, uGUIBoxGachaInfo::cLotInfo* pInfo) {
    if (pLot == nullptr) {
        return;
    }
    if (pInfo == nullptr) {
        return;
    }
    if ((pLot->mpInstNullLotlist->mAttr & 1u) == 0) {
        return;
    }
    pLot->mRefJpegDL.update(getDeltaTime());
    if (pLot->mRefJpegDL.isReplaceTex()) {
        if (pLot->mRefJpegDL.isHaveTicket()) {
            if (pLot->mRefJpegDL.isFail()) {
                if (pLot->mpObjTexRefIcon != nullptr) {
                    pLot->mpObjTexRefIcon->setVisible(false);
                }
                if (pLot->mpInstImgLoadAnm != nullptr) {
                    pLot->mpInstImgLoadAnm->setVisible(false);
                }
            } else {
                if (pLot->mpInstImgLoadAnm != nullptr) {
                    pLot->mpInstImgLoadAnm->setVisible(true);
                }
                if (pLot->mpObjTexRefIcon != nullptr) {
                    pLot->mpObjTexRefIcon->setVisible(false);
                }
            }
        } else {
            if (pLot->mpObjTexRefIcon != nullptr) {
                pLot->mpObjTexRefIcon->setVisible(true);
            }
            if (pLot->mpInstImgLoadAnm != nullptr) {
                pLot->mpInstImgLoadAnm->setVisible(false);
            }
        }
    } else {
        if (pLot->mRefJpegDL.isFail()) {
            if (pLot->mpObjTexRefIcon != nullptr) {
                pLot->mpObjTexRefIcon->setVisible(false);
            }
            if (pLot->mpInstImgLoadAnm != nullptr) {
                pLot->mpInstImgLoadAnm->setVisible(false);
            }
        } else {
            if (pLot->mpInstImgLoadAnm != nullptr) {
                pLot->mpInstImgLoadAnm->setVisible(true);
            }
            if (pLot->mpObjTexRefIcon != nullptr) {
                pLot->mpObjTexRefIcon->setVisible(false);
            }
        }
    }
}

void uGUIBoxGachaInfo::gachaReset() {
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES* t2 = t1->getBoxGachaListPacket();
    s32 t4 = mInfoIndex;
    MtObject* * t5 = t2->m_BoxGachaList.getBuffer();
    MtObject* t6 = t5[t4];
    sNetwork* t7 = sNetwork::getInstance();
    cNetGameServer* t8 = static_cast<sNetworkExt*>(t7)->getGameServer();
    const CDataBoxGachaInfo* pGachaInfo = static_cast<const CDataBoxGachaInfo*>(t6);
    const u32 t9 = pGachaInfo->m_unId;
    t8->getBoxGachaReset(t9);
}

void uGUIBoxGachaInfo::setBoxFlag(bool flag) {
    bool t0 = mBox;
    mBox = flag;
    if (t0 != flag) {
        mInfoIndex = 0;
    }
    createLotList();
    if (mpHCtrl != nullptr) {
        if (!mBox) {
            mpHCtrl->resetItemNum(1, static_cast<const u32*>(nullptr), 0);
        } else {
            mpHCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
        }
    }
    if (mResetBtn.mpInstance != nullptr) {
        mResetBtn.mpInstance->setVisible(mBox);
    }
    if (mBox) {
        MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 54u);
        cGUIObject* t2 = getObjectFromId(6u, 2u);
        mCommon.mpObjMsgHeader = static_cast<cGUIObjMessage*>(t2);
        setObjectMessage(t2, t1, 0u, false);
        MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 55u);
        cGUIObject* t6 = getObjectFromId(6u, 10u);
        mCommon.mpObjMsgHeaderSub = static_cast<cGUIObjMessage*>(t6);
        setObjectMessage(t6, t5, 0u, false);
    } else {
        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 37u);
        cGUIObject* t4 = getObjectFromId(6u, 2u);
        mCommon.mpObjMsgHeader = static_cast<cGUIObjMessage*>(t4);
        setObjectMessage(t4, t3, 0u, false);
        MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 36u);
        cGUIObject* t6 = getObjectFromId(6u, 10u);
        mCommon.mpObjMsgHeaderSub = static_cast<cGUIObjMessage*>(t6);
        setObjectMessage(t6, t5, 0u, false);
    }
    setMessageHorizontalInterval(static_cast<cGUIObj2D*>(mCommon.mpObjMsgHeader), static_cast<cGUIObj2D*>(mCommon.mpObjMsgHeaderSub), 8.0f, true);
}

void uGUIBoxGachaInfo::restartFromBoughtBox() {
    if (mIsBoughtBoxItemReqNow) {
        mIsBoughtBoxItemReqReserv = true;
    } else {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIBoxGachaInfo::getBoughtBoxListRequestServer);
            mServerCommandStatusRsv = 501;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIBoxGachaInfo::getBoughtBoxListCallBack);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIBoxGachaInfo::getBoughtBoxListRequestServer);
            mServerCommandStatus = 501;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIBoxGachaInfo::getBoughtBoxListCallBack);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    }
    mGetItemNum = 0;
}

bool uGUIBoxGachaInfo::getBoughtBoxListRequestServer() {
    mIsBoughtBoxItemReqNow = true;
    MtTypedArray<CDataGameItemStorage> storageArray;
    storageArray.setAutoDelete(true);
    CGameItemStorage* pStorage = new (16u) CDataGameItemStorage(15);
    storageArray.add(pStorage);
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getItemStorageInfo(storageArray);
}

void uGUIBoxGachaInfo::getBoughtBoxListCallBack() {
    bool isGet = false;
    nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES* pRes = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getItemStorageInfoPacket();
    u32 maxNum = 0;
    if (pRes != nullptr) {
        for (u32 i = 0; i < pRes->m_GameItemStorageInfoList.length(); i++) {
            CDataGameItemStorageInfo* pInfo = pRes->m_GameItemStorageInfoList.at(i);
            if (pInfo->m_GameItemStorage.m_ucStorageType == nItem::STORAGE_TYPE_POST) {
                mBoughtItemNum = pInfo->m_usUsedSlotNum;
                isGet = true;
            }
        }
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearItemStorageInfo();
    if (!isGet) {
        setNextFunc(&uGUIBoxGachaInfo::updateExit);
    }
    mIsBoughtBoxItemReqNow = false;
    if (mIsBoughtBoxItemReqReserv) {
        mIsBoughtBoxItemReqReserv = false;
        requestBoughtBoxList();
    }
}

const MtDTI& uGUIBoxGachaInfo::getDTI() const {
    return uGUIBoxGachaInfo::DTI;
}

const MtDTI& uGUIBoxGachaInfo::cLotList::getDTI() const {
    return uGUIBoxGachaInfo::cLotList::DTI;
}

const MtDTI& uGUIBoxGachaInfo::cListItem::getDTI() const {
    return uGUIBoxGachaInfo::cListItem::DTI;
}

const MtDTI& uGUIBoxGachaInfo::cSumList::getDTI() const {
    return uGUIBoxGachaInfo::cSumList::DTI;
}

const MtDTI& uGUIBoxGachaInfo::cLotInfo::getDTI() const {
    return uGUIBoxGachaInfo::cLotInfo::DTI;
}

const MtDTI& uGUIBoxGachaInfo::cListInfo::getDTI() const {
    return uGUIBoxGachaInfo::cListInfo::DTI;
}

const MtDTI& uGUIBoxGachaInfo::cItemInfo::getDTI() const {
    return uGUIBoxGachaInfo::cItemInfo::DTI;
}

inline uGUIBoxGachaInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::MyDTI uGUIBoxGachaInfo::DTI("uGUIBoxGachaInfo", &::uGUIsMenuBase::DTI, 44688ul, 0u, 0u);

inline uGUIBoxGachaInfo::cItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::cItemInfo::MyDTI uGUIBoxGachaInfo::cItemInfo::DTI("uGUIBoxGachaInfo::cItemInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline uGUIBoxGachaInfo::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::cListItem::MyDTI uGUIBoxGachaInfo::cListItem::DTI("uGUIBoxGachaInfo::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 560ul, 0u, 0u);

inline uGUIBoxGachaInfo::cLotList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::cLotList::MyDTI uGUIBoxGachaInfo::cLotList::DTI("uGUIBoxGachaInfo::cLotList", &::uGUIBase::cScrollListItemBase::DTI, 736ul, 0u, 0u);

inline uGUIBoxGachaInfo::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::cListInfo::MyDTI uGUIBoxGachaInfo::cListInfo::DTI("uGUIBoxGachaInfo::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUIBoxGachaInfo::cLotInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::cLotInfo::MyDTI uGUIBoxGachaInfo::cLotInfo::DTI("uGUIBoxGachaInfo::cLotInfo", &::uGUIBase::cScrollListInfoBase::DTI, 328ul, 0u, 0u);

inline uGUIBoxGachaInfo::cSumList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoxGachaInfo::cSumList::MyDTI uGUIBoxGachaInfo::cSumList::DTI("uGUIBoxGachaInfo::cSumList", &::uGUIBase::cScrollListItemBase::DTI, 288ul, 0u, 0u);

