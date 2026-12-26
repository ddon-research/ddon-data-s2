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

const MtDTI& uGUIBazaarPopItemList::getDTI() const {
    return uGUIBazaarPopItemList::DTI;
}

void* uGUIBazaarPopItemList::operator new(size_t sz, u32 align) {
    return uGUIBazaarPopItemList::getAllocator()->memAlloc(sz, align, uGUIBazaarPopItemList::DTI.getID());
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
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarPopItemList::hide), 10u);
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

void uGUIBazaarPopItemList::updatePtr() {
    if (mpAnnounce == nullptr) {
        return;
    }
    if (mpAnnounce->isEnable()) {
        return;
    }
    mpAnnounce = nullptr;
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
    // Approximate from the ELF
    if (static_cast<int>(getInputEvent()) <= 65) {
        if ((getInputEvent() - 52u) <= 1u) {
            evSelectPage();
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                mItemSelCursor.setCtrlPos(mpPriceListCtrl->getCurrentPos(), false);
                s32 t0 = mpPriceListCtrl->getCurrentPos();
                s32 t1 = mListTopOld;
                sBazaarManager::getInstance()->mItemInfoCtrl.mSelectNo = t0 + t1;
                if (static_cast<unsigned int>(t0 + t1) < sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.mLength) {
                    MtObject* t2 = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.mpArray[static_cast<unsigned int>(t0 + t1)];
                    if (t2 != nullptr) {
                        sBazaarManager::cBazaarItemInfoData* pData = static_cast<sBazaarManager::cBazaarItemInfoData*>(t2);
                        if (isAddBagNum(pData->getItemId(), pData->mNum)) {
                            if (sItemManager::getInstance()->mPoint[1] < (pData->mNum * pData->mPrice)) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                                if (!mIsDecide) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                                }
                            } else {
                                mIsDecide = true;
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                                if (!mIsDecide) {
                                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                                }
                            }
                        } else {
                            createAnnounce();
                            mFocus = false;
                            mpPriceListCtrl->setFocus(false);
                            mpPageCtrl->setFocus(false);
                            (&mNumPageBtn)->setFocus(false);
                            (&mCloseButton)->setFocus(false);
                            mCloseButton.mEnable = false;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopItemList::updateAnnounce);
                            if (!mIsDecide) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                            }
                        }
                    } else {
                        if (!mIsDecide) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                        }
                    }
                } else {
                    if (!mIsDecide) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                    }
                }
                break;
            }
            case 1:
            {
                mIsCancel = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                break;
            }
            case 2:
            {
                evSelectPage();
                break;
            }
            case 3:
            {
                mItemSelCursor.setCtrlPos(mpPriceListCtrl->getCurrentPos(), false);
                break;
            }
            default:
            {
                break;
            }
        }
    }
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

void uGUIBazaarPopItemList::updateMove() {
    mItemSelCursor.uGUIBase::cReferenceUIVlCursor::update();
    mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    updateItemList();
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

void uGUIBazaarPopItemList::updateWait() {
    mItemSelCursor.uGUIBase::cReferenceUIVlCursor::update();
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

u32 uGUIBazaarPopItemList::evCtrlCancelList(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarPopItemList::evCtrlSelectPage(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

void uGUIBazaarPopItemList::evSelectPage() {
    // Approximate from the ELF
    u32 listNum = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.mLength;
    unsigned int v0_0;
    if (mpPageCtrl == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mpPageCtrl->mCurrentPos * 10;
    }
    cVerticalList* v4_3 = mpPriceListCtrl;
    unsigned int v7_3;
    if ((listNum - v0_0) > 9u) {
        s32 v3_1;
        if (v4_3 == nullptr) {
            v3_1 = v4_3->getCurrentPos();
        } else {
            v4_3->resetItemNum(10, static_cast<const u32*>(nullptr), v4_3->getCurrentPos());
            for (unsigned int i1_11 = 0; i1_11 != 10; i1_11 = i1_11 + 1u) {
                mpPriceListCtrl->addMouseTouchList(static_cast<cGUIInstance*>(mItemPrice[i1_11].mpInstAnimMsgList), static_cast<cGUIObject*>(mItemPrice[i1_11].mpObjMouseOver), static_cast<s32>(i1_11), static_cast<cGUIObject*>(nullptr), 1u, 1u, -1);
            }
            v3_1 = mpPriceListCtrl->getCurrentPos();
        }
        v7_3 = v3_1;
    } else {
        s32 v4_1;
        if (v4_3->getCurrentPos() < static_cast<int>(listNum - v0_0)) {
            v4_1 = v4_3->getCurrentPos();
        } else {
            v4_1 = (static_cast<int>((listNum - v0_0) - 1u) <= -1) ? 0u : ((listNum - v0_0) - 1u);
        }
        listNum = listNum - v0_0;
        if (v4_3 != nullptr) {
            if (listNum <= 10u) {
                if (v0_0 == listNum) {
                    v4_3->resetItemNum(1, static_cast<const u32*>(nullptr), v4_1);
                } else {
                    v4_3->resetItemNum(static_cast<s32>(listNum), static_cast<const u32*>(nullptr), v4_1);
                    if (static_cast<int>(listNum) > 0) {
                        unsigned int v5_10 = listNum - v0_0;
                        for (unsigned int i5_11 = 0;;) {
                            mpPriceListCtrl->addMouseTouchList(static_cast<cGUIInstance*>(mItemPrice[i5_11].mpInstAnimMsgList), static_cast<cGUIObject*>(mItemPrice[i5_11].mpObjMouseOver), static_cast<s32>(i5_11), static_cast<cGUIObject*>(nullptr), 1u, 1u, -1);
                            if (v5_10 != (i5_11 + 1u)) {
                                i5_11 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
        v7_3 = mpPriceListCtrl->getCurrentPos();
    }
    mItemSelCursor.setCtrlPos(static_cast<s32>(v7_3), false);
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

__attribute__((weak)) void uGUIBazaarPopItemList::updateItemIcon() {
    DDON_STUB("uGUIBazaarPopItemList::updateItemIcon")
    /* stub */
}

bool uGUIBazaarPopItemList::isAddBagNum(u32 itemNo, u32 num) {
    // Approximate from the ELF
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
        if (pBag != nullptr) {
            u32 t0 = pBag->getItemAddMaxNum(itemNo);
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
            if (t1 != nullptr) {
                u32 t2 = t1->getItemAddMaxNum(itemNo);
                sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
                if (t3 != nullptr) {
                    u32 t4 = t3->getItemAddMaxNum(itemNo);
                    return ((t0 + t2) + t4) >= num;
                } else {
                    return (t0 + t2) >= num;
                }
            } else {
                sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
                if (t3 != nullptr) {
                    u32 t4 = t3->getItemAddMaxNum(itemNo);
                    return (t0 + t4) >= num;
                } else {
                    return t0 >= num;
                }
            }
        } else {
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
            if (t1 != nullptr) {
                u32 t2 = t1->getItemAddMaxNum(itemNo);
                sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
                if (t3 != nullptr) {
                    u32 t4 = t3->getItemAddMaxNum(itemNo);
                    return (t2 + t4) >= num;
                } else {
                    return t2 >= num;
                }
            } else {
                sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
                if (t3 != nullptr) {
                    u32 t4 = t3->getItemAddMaxNum(itemNo);
                    return t4 >= num;
                } else {
                    return num <= 0u;
                }
            }
        }
    } else {
        sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        if (t1 != nullptr) {
            u32 t2 = t1->getItemAddMaxNum(itemNo);
            sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
            if (t3 != nullptr) {
                u32 t4 = t3->getItemAddMaxNum(itemNo);
                return (t2 + t4) >= num;
            } else {
                return t2 >= num;
            }
        } else {
            sItemManager::cItemBag* t3 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
            if (t3 != nullptr) {
                u32 t4 = t3->getItemAddMaxNum(itemNo);
                return t4 >= num;
            } else {
                return num <= 0u;
            }
        }
    }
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

inline uGUIBazaarPopItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopItemList::MyDTI uGUIBazaarPopItemList::DTI("uGUIBazaarPopItemList", &::uGUIBase::DTI, 4128ul, 0u, 0u);

MtObject* uGUIBazaarPopItemList::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopItemList;
}

const MtDTI& uGUIBazaarPopItemList::cItemData::getDTI() const {
    return uGUIBazaarPopItemList::cItemData::DTI;
}

inline uGUIBazaarPopItemList::cItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopItemList::cItemData::MyDTI uGUIBazaarPopItemList::cItemData::DTI("uGUIBazaarPopItemList::cItemData", &::MtObject::DTI, 432ul, 0u, 0u);

MtObject* uGUIBazaarPopItemList::cItemData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopItemList::cItemData;
}

const MtDTI& uGUIBazaarPopItemList::cItemPrice::getDTI() const {
    return uGUIBazaarPopItemList::cItemPrice::DTI;
}

inline uGUIBazaarPopItemList::cItemPrice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopItemList::cItemPrice::MyDTI uGUIBazaarPopItemList::cItemPrice::DTI("uGUIBazaarPopItemList::cItemPrice", &::MtObject::DTI, 72ul, 0u, 0u);

MtObject* uGUIBazaarPopItemList::cItemPrice::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopItemList::cItemPrice;
}

