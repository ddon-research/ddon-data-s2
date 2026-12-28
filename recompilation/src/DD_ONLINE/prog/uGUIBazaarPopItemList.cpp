// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBazaarPopItemList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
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
#include "rItemList.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIAnnounce.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBazaarPopItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopItemList::MyDTI uGUIBazaarPopItemList::DTI("uGUIBazaarPopItemList", &::uGUIBase::DTI, 4128ul, 0u, 0u);

inline uGUIBazaarPopItemList::cItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopItemList::cItemData::MyDTI uGUIBazaarPopItemList::cItemData::DTI("uGUIBazaarPopItemList::cItemData", &::MtObject::DTI, 432ul, 0u, 0u);

inline uGUIBazaarPopItemList::cItemPrice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopItemList::cItemPrice::MyDTI uGUIBazaarPopItemList::cItemPrice::DTI("uGUIBazaarPopItemList::cItemPrice", &::MtObject::DTI, 72ul, 0u, 0u);

MtObject* uGUIBazaarPopItemList::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopItemList;
}

void* uGUIBazaarPopItemList::operator new(size_t sz, u32 align) {
    return uGUIBazaarPopItemList::getAllocator()->memAlloc(sz, align, uGUIBazaarPopItemList::DTI.getID());
}

MtObject* uGUIBazaarPopItemList::cItemData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopItemList::cItemData;
}

MtObject* uGUIBazaarPopItemList::cItemPrice::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopItemList::cItemPrice;
}

uGUIBazaarPopItemList::uGUIBazaarPopItemList() : uGUIBase(5u, false) {
    orBaseF(BASEF_WINDOW);
    mpGMDRes = nullptr;
    mpGUIRes = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
    mFocus = false;
    mStay = false;
    mpObjMsgNoList = nullptr;
    mpObjMsgResultNum = nullptr;
    mpObjMsgResultTxt = nullptr;
    mpObjMsgHeader02 = nullptr;
    mpObjMsgHeader01 = nullptr;
    mpObjMsgHeader00 = nullptr;
    mpPageCtrl = nullptr;
    mpPriceListCtrl = nullptr;
    mpAnnounce = nullptr;
    mAnnouncePos = MtVector3::Zero;
    mListTopOld = 0;
    mItemIdOld = 0u;
    mIsDecide = false;
    mIsCancel = false;
    mItemId = 0u;
}

uGUIBazaarPopItemList::~uGUIBazaarPopItemList() {
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIBazaarPopItemList::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarPopItemList::hide), 0u);
}

void uGUIBazaarPopItemList::hide() {
    setWindowActive(false);
    mFocus = false;
    mpPriceListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    (&mNumPageBtn)->setFocus(false);
    (&mCloseButton)->setFocus(false);
    mCloseButton.mEnable = false;
    mStay = false;
    mIsBegin = false;
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopItemList::updateWait);
}

bool uGUIBazaarPopItemList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_ITEMLIST_GUI"), 129u, 1430185370l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarPopItemList::move() {
    mIsCancel = false;
    mIsDecide = false;
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIBazaarPopItemList::setup() {
    DDON_STUB("uGUIBazaarPopItemList::setup")
    /* stub */
}

u32 uGUIBazaarPopItemList::evCtrlCancelList(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarPopItemList::evCtrlSelectList(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIBazaarPopItemList::evCtrlDecideList(cControl::Message* msg) {
    if (sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.mLength != 0) {
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUIBazaarPopItemList::evCtrlSelectPage(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

void uGUIBazaarPopItemList::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(6), true);
        play(0.0f);
        initialize();
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIBazaarPopItemList::updateMove);
    }
    mItemSelCursor.update();
    mNumPageBtn.update();
    mCloseButton.update();
}

void uGUIBazaarPopItemList::kill() {
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIBazaarPopItemList::moveInput() {
    if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
        if (mpPriceListCtrl != nullptr) {
            if (mpPriceListCtrl->getFocus()) {
                mpPriceListCtrl->execute();
            }
        }
        if (mpPageCtrl != nullptr) {
            if (mpPageCtrl->getFocus()) {
                mNumPageBtn.execute();
                mpPageCtrl->execute();
            }
        }
        mCloseButton.execute();
    }
}

void uGUIBazaarPopItemList::moveEvent() {
    switch (static_cast<s32>(getInputEvent())) {
    case 52:
    case 53:
        evSelectPage();
        break;
    case 66: {
        mItemSelCursor.setCtrlPos(mpPriceListCtrl->getCurrentPos(), false);
        sBazaarManager::getInstance()->mItemInfoCtrl.setSelectNo(mListTopOld + mpPriceListCtrl->getCurrentPos());
        u32 listPos = sBazaarManager::getInstance()->mItemInfoCtrl.getSelectNo();
        sBazaarManager::cBazaarItemInfoData* pData = nullptr;
        if (sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.length() > listPos) {
            pData = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.at(listPos);
        }
        if (pData != nullptr) {
            bool isBuy = isAddBagNum(pData->getItemId(), pData->mNum);
            if (!isBuy) {
                createAnnounce();
                setFocus(false);
                setNextFunc(&uGUIBazaarPopItemList::updateAnnounce);
            } else {
                u32 totalPrice = pData->mNum * pData->getPrice();
                if (sItemManager::getInstance()->mPoint[1] >= totalPrice) {
                    mIsDecide = true;
                    u32 reqSe = 4;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
                } else {
                    u32 reqSe = 20;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
                }
            }
        }
        if (!mIsDecide) {
            u32 reqSe = 20;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        }
        break;
    }
    case 67: {
        mIsCancel = true;
        u32 reqSe = 5;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        break;
    }
    case 68:
        evSelectPage();
        break;
    case 69:
        mItemSelCursor.setCtrlPos(mpPriceListCtrl->getCurrentPos(), false);
        break;
    }
}

bool uGUIBazaarPopItemList::isAddBagNum(u32 itemNo, u32 num) {
    const nCharacterData::ITEM_BAG_TYPE bagType[3] = {
        nCharacterData::ITEM_BAG_TYPE_EX_STORAGE,
        nCharacterData::ITEM_BAG_TYPE_STORAGE,
        nCharacterData::ITEM_BAG_TYPE_PL
    };
    u32 totalNum = 0;
    s32 bagNum = 0;
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bagType[0]);
        bagNum = 0;
        if (pBag != nullptr) {
            bagNum = pBag->getItemAddMaxNum(itemNo);
        }
    }
    totalNum += bagNum;
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bagType[1]);
    bagNum = 0;
    if (pBag != nullptr) {
        bagNum = pBag->getItemAddMaxNum(itemNo);
    }
    totalNum += bagNum;
    pBag = sItemManager::getInstance()->setLinkItem(bagType[2]);
    bagNum = pBag != nullptr ? pBag->getItemAddMaxNum(itemNo) : 0;
    return static_cast<u32>(bagNum) + totalNum >= num;
}

void uGUIBazaarPopItemList::createAnnounce() {
    mpAnnounce = new (16u) uGUIAnnounce;
    if (mpAnnounce != nullptr) {
        MT_CTSTR pStr = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 87);
        u8 color = 1;
        mpAnnounce->setType(0);
        mpAnnounce->start(pStr, color, true, 90);
        mpAnnounce->setMsgAnalyzerAutoClear(false);
        mpAnnounce->setPos(mAnnouncePos);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpAnnounce, getUnitGroup() + 1);
    }
}

void uGUIBazaarPopItemList::updateAnnounce() {
    if (mpAnnounce == nullptr) {
        mFocus = true;
        mpPriceListCtrl->setFocus(true);
        mpPageCtrl->setFocus(true);
        (&mNumPageBtn)->setFocus(true);
        (&mCloseButton)->setFocus(true);
        mCloseButton.mEnable = true;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopItemList::updateMove);
    }
    mItemSelCursor.uGUIBase::cReferenceUIVlCursor::update();
    mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIBazaarPopItemList::evSelectPage() {
    u32 listNum = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.length();
    listNum -= mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() * PRICE_LIST_NUM : 0;
    if (listNum >= PRICE_LIST_NUM) {
        resetItemListNum(PRICE_LIST_NUM, mpPriceListCtrl->getCurrentPos());
        mItemSelCursor.setCtrlPos(mpPriceListCtrl->getCurrentPos(), false);
    } else {
        s32 currentPos = mpPriceListCtrl->getCurrentPos();
        if (currentPos >= static_cast<s32>(listNum)) {
            currentPos = listNum - 1;
            if (currentPos < 0) {
                currentPos = 0;
            }
        }
        resetItemListNum(listNum, currentPos);
        mItemSelCursor.setCtrlPos(mpPriceListCtrl->getCurrentPos(), false);
    }
}

void uGUIBazaarPopItemList::updatePtr() {
    if (mpAnnounce == nullptr) {
        return;
    }
    if (mpAnnounce->isEnable()) {
        return;
    }
    mpAnnounce = nullptr;
}

void uGUIBazaarPopItemList::initialize() {
    rGUIMessage* t0 = mpGMDRes;
    cGUIObjMessage* t1 = mpObjMsgHeader00;
    sGUI* t2 = sGUI::getInstance();
    MT_CTSTR t3 = static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(t0, 41u);
    setObjectMessage(static_cast<cGUIObject*>(t1), t3, 0u, false);
    rGUIMessage* t6 = mpGMDRes;
    cGUIObjMessage* t7 = mpObjMsgHeader01;
    sGUI* t8 = sGUI::getInstance();
    MT_CTSTR t9 = static_cast<sGUIExt*>(t8)->getMsgFromIdxInfo(t6, 54u);
    setObjectMessage(static_cast<cGUIObject*>(t7), t9, 0u, false);
    rGUIMessage* t12 = mpGMDRes;
    cGUIObjMessage* t13 = mpObjMsgHeader02;
    sGUI* t14 = sGUI::getInstance();
    MT_CTSTR t15 = static_cast<sGUIExt*>(t14)->getMsgFromIdxInfo(t12, 42u);
    setObjectMessage(static_cast<cGUIObject*>(t13), t15, 0u, false);
    rGUIMessage* t18 = mpGMDRes;
    cGUIObjMessage* t19 = mpObjMsgResultTxt;
    sGUI* t20 = sGUI::getInstance();
    MT_CTSTR t21 = static_cast<sGUIExt*>(t20)->getMsgFromIdxInfo(t18, 12u);
    setObjectMessage(static_cast<cGUIObject*>(t19), t21, 0u, false);
    cGUIObjMessage* t24 = mpObjMsgResultNum;
    setObjectMessage(static_cast<cGUIObject*>(t24), "0", 0u, false);
    rGUIMessage* t26 = mpGMDRes;
    cGUIObjMessage* t27 = mpObjMsgNoList;
    sGUI* t28 = sGUI::getInstance();
    MT_CTSTR t29 = static_cast<sGUIExt*>(t28)->getMsgFromIdxInfo(t26, 91u);
    setObjectMessage(static_cast<cGUIObject*>(t27), t29, 0u, false);
    sBazaarManager* t32 = sBazaarManager::getInstance();
    u32 t33 = t32->mItemInfoCtrl.mItemInfo.mLength;
    cGUIInstAnimation* t34 = mNumPageBtn.mpInstance;
    if (t34 != nullptr) {
        t34->setVisible(true);
    }
    u32 v0_3 = (t33 / 10u) + (t33 != ((t33 / 10u) * 10u));
    cHorizontalList* t36 = mpPageCtrl;
    t36->resetItemNum(static_cast<s32>(v0_3), static_cast<const u32*>(nullptr), 0);
    cHorizontalList* t38 = mpPageCtrl;
    mNumPageBtn.setOwnerCtrl(static_cast<cControl*>(t38));
    if (v0_3 > 1u) {
        cHorizontalList* t40 = mpPageCtrl;
        t40->setFocus(true);
    }
    cVerticalList* t42 = mpPriceListCtrl;
    if (t42 != nullptr) {
        bool t43 = mStay;
        cVerticalList* v2_5;
        if (t43) {
            v2_5 = t42;
        } else {
            t42->setCurrentPos(0, false);
            cVerticalList* t45 = mpPriceListCtrl;
            v2_5 = t45;
        }
        s32 t46 = v2_5->getCurrentPos();
        if (t33 > 10u) {
            if (v2_5 != nullptr) {
                v2_5->resetItemNum(10, static_cast<const u32*>(nullptr), t46);
                for (unsigned int i3_10 = 0; i3_10 != 10; i3_10 = i3_10 + 1u) {
                    cVerticalList* t47 = mpPriceListCtrl;
                    cGUIInstAnimation* t48 = mItemPrice[i3_10].mpInstAnimMsgList;
                    cGUIObjPolygon* t49 = mItemPrice[i3_10].mpObjMouseOver;
                    t47->addMouseTouchList(static_cast<cGUIInstance*>(t48), static_cast<cGUIObject*>(t49), static_cast<s32>(i3_10), static_cast<cGUIObject*>(nullptr), 1u, 1u, -1);
                }
            }
        } else {
            if (v2_5 != nullptr) {
                if (t33 != 0) {
                    v2_5->resetItemNum(static_cast<s32>(t33), static_cast<const u32*>(nullptr), t46);
                    if (static_cast<int>(t33) > 0) {
                        for (unsigned int i5_10 = 0;;) {
                            cVerticalList* t50 = mpPriceListCtrl;
                            cGUIInstAnimation* t51 = mItemPrice[i5_10].mpInstAnimMsgList;
                            cGUIObjPolygon* t52 = mItemPrice[i5_10].mpObjMouseOver;
                            t50->addMouseTouchList(static_cast<cGUIInstance*>(t51), static_cast<cGUIObject*>(t52), static_cast<s32>(i5_10), static_cast<cGUIObject*>(nullptr), 1u, 1u, -1);
                            if (t33 != (i5_10 + 1u)) {
                                i5_10 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                } else {
                    v2_5->resetItemNum(1, static_cast<const u32*>(nullptr), t46);
                }
            }
        }
        cVerticalList* t53 = mpPriceListCtrl;
        t53->setFocus(true);
        if (t33 != 0) {
            cGUIInstAnimation* t55 = mItemSelCursor.mpInstance;
            if (t55 != nullptr) {
                t55->setVisible(true);
            }
            cGUIObjMessage* t57 = mpObjMsgNoList;
            if (t57 != nullptr) {
                t57->setVisible(false);
            }
        } else {
            cGUIObjMessage* t59 = mpObjMsgNoList;
            if (t59 != nullptr) {
                t59->setVisible(true);
            }
            cGUIInstAnimation* t61 = mItemSelCursor.mpInstance;
            if (t61 != nullptr) {
                t61->setVisible(false);
            }
        }
        bool t63 = mStay;
        if (!t63) {
            cVerticalList* t64 = mpPriceListCtrl;
            s32 t65 = t64->getCurrentPos();
            mItemSelCursor.setCtrlPos(t65, false);
            mItemSelCursor.mPosTarget = mItemSelCursor.mPosInit;
            cGUIInstAnimation* t67 = mItemSelCursor.mpInstance;
            if (t67 != nullptr) {
                t67->setPosition(mItemSelCursor.mPosInit);
            }
            mItemSelCursor.mFrmMove = 0.0f;
        }
    }
    mStay = false;
    mListTopOld = -1;
    mItemIdOld = 0;
    updateItemList();
}

void uGUIBazaarPopItemList::updateMove() {
    mItemSelCursor.uGUIBase::cReferenceUIVlCursor::update();
    mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    updateItemList();
}

void uGUIBazaarPopItemList::updateItemList() {
    s32 listTop = mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() : 0;
    if (listTop > 0) {
        listTop *= 10;
    }
    s32 currentPos = 0;
    s32 oldPos = 0;
    if (mpPriceListCtrl != nullptr) {
        currentPos = mpPriceListCtrl->getCurrentPos();
        oldPos = mpPriceListCtrl->getOldPos();
    }
    if (mListTopOld == listTop && currentPos == oldPos) {
        return;
    }
    updateItemIcon();
    mListTopOld = listTop;
    u32 listMax = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.length();
    for (u32 i = 0; i < 10; i++) {
        sBazaarManager::cBazaarItemInfoData* pData = nullptr;
        if (listTop + i < listMax) {
            pData = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.at(listTop + i);
        }
        if (pData == nullptr) {
            setInstanceVisibleTree(mItemPrice[i].mpInstItemPrice, false);
            setInstanceExecuteTree(mItemPrice[i].mpInstItemPrice, false);
            continue;
        }
        setInstanceVisibleTree(mItemPrice[i].mpInstItemPrice, true);
        setInstanceExecuteTree(mItemPrice[i].mpInstItemPrice, true);
        MtString strPrice;
        MtString strNum;
        MtString strTotal;
        u32 price = pData->getPrice();
        u16 num = pData->mNum;
        u32 totalPrice = price * num;
        cGUIUtility::makeNumberString(strPrice, price, false);
        strNum.format("%d", num);
        cGUIUtility::makeNumberString(strTotal, totalPrice, false);
        setObjectMessage(mItemPrice[i].mpObjMsgPrice, strPrice.ptr(), 0, false);
        setObjectMessage(mItemPrice[i].mpObjMsgPriceG, getCmnMsg(10), 0, false);
        setObjectMessage(mItemPrice[i].mpObjMsgNum, strNum.ptr(), 0, false);
        setObjectMessage(mItemPrice[i].mpObjMsgTotalPrice, strTotal.ptr(), 0, false);
        setObjectMessage(mItemPrice[i].mpObjMsgTotalPriceG, getCmnMsg(10), 0, false);
        if (sItemManager::getInstance()->mPoint[1] < totalPrice) {
            mItemPrice[i].mpInstAnimMsgList->setSequenceId(7);
        } else if (currentPos == i) {
            if (mStay) {
                mItemPrice[i].mpInstAnimMsgList->setSequenceId(5);
            } else {
                mItemPrice[i].mpInstAnimMsgList->setSequenceId(4);
            }
        } else {
            mItemPrice[i].mpInstAnimMsgList->setSequenceId(1);
        }
    }
    MtString strNum;
    strNum.format("%d", listMax);
    setObjectMessage(mpObjMsgResultNum, strNum.ptr(), 0, false);
}

void uGUIBazaarPopItemList::updateWait() {
    mItemSelCursor.uGUIBase::cReferenceUIVlCursor::update();
}

void uGUIBazaarPopItemList::begin(u32 itemId) {
    replacePriority(11u);
    mFocus = true;
    mpPriceListCtrl->setFocus(true);
    mpPageCtrl->setFocus(true);
    (&mNumPageBtn)->setFocus(true);
    (&mCloseButton)->setFocus(true);
    mCloseButton.mEnable = true;
    mIsBegin = true;
    mItemId = itemId;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopItemList::updateInit);
}

void uGUIBazaarPopItemList::stay() {
    setWindowActive(false);
    mFocus = false;
    mpPriceListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    (&mNumPageBtn)->setFocus(false);
    (&mCloseButton)->setFocus(false);
    mCloseButton.mEnable = false;
    mStay = true;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopItemList::updateWait);
}

void uGUIBazaarPopItemList::updateItemIcon() {
    bool isVisible = false;
    rItemList::rItemParam* prItemParam = sItemManager::getInstance()->getItemParam(mItemId);
    if (prItemParam != nullptr) {
        if (mItemIdOld == mItemId) {
            return;
        }
        mItemIdOld = mItemId;
        setObjectMessage(mItemData.mpObjMsgItemName, prItemParam->getItemName(), 0, false);
        MtString strRank;
        strRank.format("%d", prItemParam->getRank());
        setObjectMessage(mItemData.mpObjMsgItemRank, strRank.ptr(), 0, false);
        mItemData.mItemIcon.setIconFromParam(prItemParam);
        mItemData.mItemIcon.setVisible(true);
        isVisible = true;
    }
    setInstanceVisible(mItemData.mpInstItemData, isVisible);
    setInstanceExecute(mItemData.mpInstItemData, isVisible);
}

const MtDTI& uGUIBazaarPopItemList::getDTI() const {
    return uGUIBazaarPopItemList::DTI;
}

const MtDTI& uGUIBazaarPopItemList::cItemData::getDTI() const {
    return uGUIBazaarPopItemList::cItemData::DTI;
}

const MtDTI& uGUIBazaarPopItemList::cItemPrice::getDTI() const {
    return uGUIBazaarPopItemList::cItemPrice::DTI;
}

