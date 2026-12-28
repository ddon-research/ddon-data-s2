// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIShop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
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
#include "../../XFramework/rArchive.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rShopGoods.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIItem01.h"
#include "uGUIPopDetail01.h"
#include "uGUIShopBuy.h"
#include "uGUISystemMsg.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShop::MyDTI uGUIShop::DTI("uGUIShop", &::uGUIBase::DTI, 27664ul, 0u, 0u);

inline uGUIShop::cScrollDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShop::cScrollDispList::MyDTI uGUIShop::cScrollDispList::DTI("uGUIShop::cScrollDispList", &::uGUIBase::cScrollListItemBase::DTI, 528ul, 0u, 0u);

inline uGUIShop::cScrollItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShop::cScrollItemList::MyDTI uGUIShop::cScrollItemList::DTI("uGUIShop::cScrollItemList", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUIShop::MyDTI::newInstance() const {
    return new (16u) uGUIShop;
}

MtObject* uGUIShop::cScrollDispList::MyDTI::newInstance() const {
    return new (16u) uGUIShop::cScrollDispList;
}

MtObject* uGUIShop::cScrollItemList::MyDTI::newInstance() const {
    return new (16u) uGUIShop::cScrollItemList;
}

uGUIShop::uGUIShop() : uGUIBase(1u, false), mpGUIRes(nullptr), mpCtrl(nullptr), mpGMDRes(nullptr), mpShopBuyRes(nullptr), mpItem01Res(nullptr), mpBuy(nullptr), mpItemDetail(nullptr), mpItem(nullptr), mpSystemMsg(nullptr), mType(sItemManager::cShop::SHOP_TYPE_GENERAL), mShopID(0u), mCompPawnId(0u), mIsUpdatePawnData(false), mItemListNum(0), mpGoods(nullptr), mIsEndInit(false), mListCursorNum(0), mSaveMoney(0u) {
    for (u32 i = 0; i < SHOP_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIShop"), 0, false);
}

uGUIShop::~uGUIShop() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpShopBuyRes != nullptr) {
        mpShopBuyRes->release();
        mpShopBuyRes = nullptr;
    }
    if (mpItem01Res != nullptr) {
        mpItem01Res->release();
        mpItem01Res = nullptr;
    }
    if (mpBuy != nullptr) {
        mpBuy->mEndType = 0;
        mpBuy->end();
    }
    mpBuy = nullptr;
    if (mpItemDetail != nullptr) {
        mpItemDetail->mEndType = 0;
        mpItemDetail->end();
    }
    mpItemDetail = nullptr;
    if (mpItem != nullptr) {
        mpItem->mEndType = 0;
        mpItem->end();
    }
    mpItem = nullptr;
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
    }
    mpSystemMsg = nullptr;
}

bool uGUIShop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SHOP_GUI"), 129u, 1476876146l))) == nullptr)) {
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

void uGUIShop::updatePtr() {
    if (mpBuy != nullptr) {
        if (!mpBuy->isEnable()) {
            mpBuy = nullptr;
        }
    }
    if (mpItemDetail != nullptr) {
        if (!mpItemDetail->isEnable()) {
            mpItemDetail = nullptr;
        }
    }
    if (mpItem != nullptr) {
        if (!mpItem->isEnable()) {
            mpItem = nullptr;
        }
    }
    if (mpSystemMsg != nullptr) {
        if (!mpSystemMsg->isEnable()) {
            mpSystemMsg = nullptr;
        }
    }
}

void uGUIShop::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_MENU), true);
    setPlay(true);
    initCommon();
    initItemList();
    initItem();
    initBuy();
    initItemDetail();
    deleteControl(mpCtrl);
    mpCtrl = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
    if (mpCtrl != nullptr) {
        mpCtrl->setMessageEvent(&uGUIShop::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrl->setMessageEvent(&uGUIShop::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrl->setMessageEvent(&uGUIShop::evCtrlStartMockUp, nGUIExt::TRG_CHKOUT, nullptr);
        mpCtrl->setMessageEvent(&uGUIShop::evCtrlStartSell, nGUIExt::TRG_START, nullptr);
        mpCtrl->setMessageEvent(&uGUIShop::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        mpCtrl->setUsePresetSE(true);
        mpCtrl->setCurrentPos(0, false);
        mpCtrl->setFocus(true);
        if (mpInstWindow != nullptr) {
            mpCtrl->addMouseTouchList(mpInstWindow, nullptr, 0, nullptr, 0, 1, -1);
        }
    }
    setNextFunc(&uGUIShop::updateWait);
    if (mType < sItemManager::cShop::SHOP_TYPE_DOGMA01 || mType > sItemManager::cShop::SHOP_TYPE_DOGMA03) {
        mSaveMoney = sItemManager::getInstance()->getGold();
    } else {
        mSaveMoney = sItemManager::getInstance()->getDogma();
    }
    mIsEndInit = false;
    initShopList();
}

void uGUIShop::initCommon() {
    setPlayingFlow(getFlow(4), true);
    play(0.0f);
    setWindowTitle(4, 2, 6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 29), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24));
    cGUIInstAnimation* pinst;
    getCastInstance(pinst, 243);
    mClose.setup(this, pinst, static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIShop::evCtrlCancel));
    getCastInstance(mpInstWindow, 220);
    setActiveBar(225);
    getCastInstance(pinst, 249);
    if (pinst != nullptr) {
        cGUIObjMessage* pmsg = static_cast<cGUIObjMessage*>(pinst->getObjectFromId(17));
        if (pmsg != nullptr) {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 16), 0, false);
        }
        pmsg = static_cast<cGUIObjMessage*>(pinst->getObjectFromId(18));
        if (pmsg != nullptr) {
            setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1), 0, false);
        }
    }
    mGuide.setup(this, getInstance(268, false), 0.0f);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblSHOPGuide[3] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 15), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU)
    };
    for (u32 i = 0; i < 3; ++i) {
        mTblGuide[i].copy(tblSHOPGuide[i]);
    }
    mGuide.setGuideTable(mTblGuide);
    updateGuide();
    getCastInstance(pinst, 271);
    if (pinst != nullptr) {
        pinst->setExecute(false);
    }
    getCastInstance(pinst, 272);
    if (pinst != nullptr) {
        pinst->setExecute(false);
    }
    getCastInstance(mpDetailNull, 208);
    getCastInstance(mpItemDetailNull, 274);
    getCastInstance(mpDialogNull, 242);
    getCastInstance(mpItemNull, 273);
}

__attribute__((weak)) void uGUIShop::initItemList() {
    DDON_STUB("uGUIShop::initItemList")
    /* stub */
}

void uGUIShop::initItem() {
    if (!isGoldType()) {
        return;
    }
    mpItem = new (16u) uGUIShopItem;
    if (mpItem == nullptr) {
        return;
    }
    MtVector4 pos = getInstancePositionRoot(mpItemNull, nullptr);
    mpItem->setPos(MtVector3(pos.x, pos.y, pos.z));
    pos = getInstancePositionRoot(mpItemDetailNull, nullptr);
    mpItem->setDetailPos(MtVector3(pos.x, pos.y, pos.z));
    sUnit* pUnit = sUnit::getInstance();
    pUnit->addBottom(static_cast<MOVE_LINE>(pUnit->getNextMoveLineId(getMoveLine())), mpItem, getUnitGroup());
}

void uGUIShop::initBuy() {
    uGUIShopBuy* t0 = mpBuy;
    if (t0 != nullptr) {
        return;
    }
    uGUIShopBuy* t1 = new (16u) uGUIShopBuy;
    if ((mpBuy = t1) == nullptr) {
        return;
    }
    sItemManager::cShop::ShopType t4 = mType;
    t1->setupBuy(t4);
    cGUIInstNull* t6 = mpDialogNull;
    MtVector4 frame56(getInstancePositionRoot(static_cast<cGUIInstance*>(t6), static_cast<MtVector3*>(nullptr)));
    uGUIShopBuy* t7 = mpBuy;
    f32 t8 = frame56.x;
    f32 t9 = frame56.y;
    f32 t10 = frame56.z;
    t7->mPos.x = t8;
    t7->mPos.y = t9;
    t7->mPos.z = t10;
    t7->mPos.pad_ = 0.0f;
    sUnit* t11 = sUnit::getInstance();
    unsigned int t12 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    u32 t13 = t11->getNextMoveLineId(mMoveLine);
    uGUIShopBuy* t15 = mpBuy;
    u64 t16 = getUnitGroup();
    t11->addBottom(static_cast<MOVE_LINE>(t13), static_cast<cUnit*>(t15), t16);
}

void uGUIShop::initItemDetail() {
    uGUIPopDetail01* t0 = mpItemDetail;
    if (t0 != nullptr) {
        return;
    }
    if ((mpItemDetail = new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(this), false)) == nullptr) {
        return;
    }
    cGUIInstNull* t4 = mpDetailNull;
    MtVector4 frame56(getInstancePositionRoot(static_cast<cGUIInstance*>(t4), static_cast<MtVector3*>(nullptr)));
    uGUIPopDetail01* t5 = mpItemDetail;
    f32 t6 = frame56.x;
    f32 t7 = frame56.y;
    f32 t8 = frame56.z;
    t5->mPos.x = t6;
    t5->mPos.y = t7;
    t5->mPos.z = t8;
    t5->mPos.pad_ = 0.0f;
    unsigned char t9 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t5) + 5320);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t5) + 5320) = t9 & 251;
    sContextManager* t10 = sContextManager::getInstance();
    cContextInstHm* pContext = t10->getContextMyPlayer();
    if (pContext != nullptr) {
        uGUIPopDetail01* t12 = mpItemDetail;
        cEquipData& t13 = cContextInterface::getContextEquip(pContext);
        t12->setCompereEquipData(t13);
        sUnit* t16 = sUnit::getInstance();
        unsigned int t17 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        u32 t18 = t16->getNextMoveLineId(mMoveLine);
        uGUIPopDetail01* t20 = mpItemDetail;
        u64 t21 = getUnitGroup();
        t16->addBottom(static_cast<MOVE_LINE>(t18), static_cast<cUnit*>(t20), t21);
    } else {
        sUnit* t16 = sUnit::getInstance();
        unsigned int t17 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        u32 t18 = t16->getNextMoveLineId(mMoveLine);
        uGUIPopDetail01* t20 = mpItemDetail;
        u64 t21 = getUnitGroup();
        t16->addBottom(static_cast<MOVE_LINE>(t18), static_cast<cUnit*>(t20), t21);
    }
}

u32 uGUIShop::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(74u);
    return 1;
}

u32 uGUIShop::evCtrlDecide(cControl::Message* pMsg) {
    cScrollItemList* pinfo = getSelectedItemInfo();
    if (pinfo != nullptr) {
        if (getIsBuy(pinfo->mPrice)) {
            setInputEvent(INPUTEVENT_BUY);
        }
    }
    return 0;
}

u32 uGUIShop::evCtrlStartMockUp(cControl::Message* pMsg) {
    if (mType == sItemManager::cShop::SHOP_TYPE_ARMS) {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIShop::evCtrlStartSell(cControl::Message* pMsg) {
    if (mpItem != nullptr) {
        setInputEvent(72u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIShop::evCtrlMouseClick(cControl::Message* pMsg) {
    setInputEvent(75u);
    return 1;
}

void uGUIShop::updateWait() {
    mDispList[0].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[1].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[2].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[3].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[4].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[5].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[6].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[7].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[8].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[9].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[10].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[11].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[12].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mDispList[13].mIcon.uGUIBase::cReferenceUIIconItem::update();
    if (mIsEndInit) {
        if (mpSystemMsg == nullptr) {
            if (!mIsUpdatePawnData) {
                if (mpItem != nullptr) {
                    if (mpItem->mFocus) {
                        goto region_c3caa2;
                    }
                }
            } else {
                goto region_c3caa2;
            }
        } else {
            goto region_c3caa2;
        }
    } else {
        goto region_c3caa2;
    }
    if (isWindowActive()) {
        if (mpItemDetail != nullptr) {
            mpItemDetail->mIsDraw = true;
        }
    }
    region_c3caa2:;
    mList.uGUIBase::cScrollList::update(getDeltaTime());
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    if (mpSystemMsg != nullptr) {
        if (mpSystemMsg->mResult == RESULT_EXIT) {
            s32 t0 = mpSystemMsg->getChoicePos(-1);
            if (t0 != -1) {
                if (t0 == 0) {
                    mCompPawnId = 0;
                } else {
                    if (static_cast<unsigned int>(t0 - 1) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(t0 - 1)] != nullptr) {
                            s32 t1 = static_cast<cPawnListParam*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray[static_cast<unsigned int>(t0 - 1)])->m_nPawnId;
                            if (t1 != static_cast<int>(mCompPawnId)) {
                                mCompPawnId = static_cast<u32>(t1);
                                if (t1 != static_cast<int>(cContextInterface::getPawnId(&mPawnContext))) {
                                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestPawnContext(mCompPawnId, &mPawnContext));
                                    mIsUpdatePawnData = true;
                                }
                            }
                        }
                    }
                }
            }
            resetItemDetail();
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->mEndType = 0;
                mpSystemMsg->end();
            }
            mpSystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        }
    }
    if (mIsUpdatePawnData) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
            resetItemDetail();
            mIsUpdatePawnData = false;
        }
    }
    if (mpItemDetail != nullptr) {
        if (!(((mpItemDetail->mBeFlag & 7u) != 2) || ((mpItemDetail->mUnitAttr & 18u) != 18))) {
            s32 v6_0;
            if (mList.mpVCtrl == nullptr) {
                v6_0 = 0;
            } else {
                v6_0 = mList.mpVCtrl->getDetailPos();
            }
            if (v6_0 < mItemListNum) {
                if (static_cast<unsigned int>(v6_0) < mList.mInfoArray.mLength) {
                    if (mList.mInfoArray.getBuffer()[v6_0] != nullptr) {
                        mpItemDetail->setItemParam(static_cast<cItemParam*>(nullptr), reinterpret_cast<rItemList::rItemParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mInfoArray.getBuffer()[v6_0]) + 40)), nCharacterData::EQUIP_SLOT_TYPE_START);
                        return;
                    }
                }
            }
        }
    }
}

void uGUIShop::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpShopBuyRes != nullptr) {
        mpShopBuyRes->release();
        mpShopBuyRes = nullptr;
    }
    if (mpItem01Res != nullptr) {
        mpItem01Res->release();
        mpItem01Res = nullptr;
    }
    if (mpBuy != nullptr) {
        mpBuy->mEndType = 0;
        mpBuy->end();
    }
    mpBuy = nullptr;
    if (mpItemDetail != nullptr) {
        mpItemDetail->mEndType = 0;
        mpItemDetail->end();
    }
    mpItemDetail = nullptr;
    if (mpItem != nullptr) {
        mpItem->mEndType = 0;
        mpItem->end();
    }
    mpItem = nullptr;
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->clearRequestPawnContext();
}

void uGUIShop::adjustScale() {
    uGUIBase::adjustScale();
    if (mpBuy != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mpDialogNull, nullptr));
        mpBuy->setPos(pos);
    }
    if (mpItemDetail != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mpDetailNull, nullptr));
        mpItemDetail->setPos(pos);
    }
    if (mpItem != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mpItemNull, nullptr));
        mpItem->setPos(pos);
        pos = getInstancePositionRoot(mpItemDetailNull, nullptr);
        mpItem->setDetailPos(pos);
    }
}

void uGUIShop::moveInput() {
    if (isChangeMoney()) {
        setInputEvent(INPUTEVENT_UPDATEDISP);
        return;
    }
    updateGuide();
    if (mgrOtherWindow()) {
        return;
    }
    mClose.execute();
    if (!mIsEndInit) {
        return;
    }
    mList.executeCtrl();
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
    }
}

void uGUIShop::moveEvent() {
    if (mList.moveEvent()) {
        reactive();
        updateListPage();
        if (mList.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            evBuy();
        }
    } else {
        switch (getInputEvent()) {
        case INPUTEVENT_INITLISTDISP:
            initShopList();
            break;
        case INPUTEVENT_UPDATECURSOR:
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
        case INPUTEVENT_UPDATEDISP:
            updateListPage();
            break;
        case INPUTEVENT_BUY:
            evBuy();
            break;
        case INPUTEVENT_SCROLLLIST_MOUSE_DECIDE:
            mList.moveEvent();
            reactive();
            evBuy();
            break;
        case INPUTEVENT_STARTMOCKUP:
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->exitGUI();
            }
            mpSystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mpSystemMsg = cGUIUtility::createPawnSelectDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 34), mCompPawnId);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpSystemMsg, getUnitGroup());
            mpSystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
            setReactiveWindowFunc(&uGUIShop::endMockupCallBack);
            nodispItemDetail();
            if (mpItem != nullptr) {
                mpItem->offFlag(uGUIShopItem::FLAG_CHANGE_BOX_OK);
            }
            break;
        case INPUTEVENT_STARTITEMDETAIL:
            resetItemDetail();
            dispItemDetail();
            break;
        case INPUTEVENT_NODISPITEMDETAIL:
            nodispItemDetail();
            break;
        case INPUTEVENT_STARTSELL:
            setupSell();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 6);
            break;
        case INPUTEVENT_END:
            end();
            break;
        case INPUTEVENT_ACTIVESHOP:
            reactive();
            break;
        }
    }
}

void uGUIShop::evBuy() {
    cScrollItemList* pinfo = getSelectedItemInfo();
    if (pinfo != nullptr && mpBuy != nullptr) {
        mpBuy->setInfoBuy(pinfo->mGoodsIndex, pinfo->mpItemParam, pinfo->mPrice);
        saveMoney();
        setReactiveWindowFunc(&uGUIShop::endBuyCallBack);
        switch (mType) {
        case sItemManager::cShop::SHOP_TYPE_DOGMA01:
        case sItemManager::cShop::SHOP_TYPE_DOGMA02:
        case sItemManager::cShop::SHOP_TYPE_DOGMA03:
            mpBuy->setBOType();
            break;
        default:
            break;
        }
        if (mpItem != nullptr) {
            mpItem->offFlag(uGUIShopItem::FLAG_CHANGE_BOX_OK);
        }
    }
}

void uGUIShop::endMockupCallBack() {
    if (mpItem != nullptr) {
        mpItem->onFlag(0u);
    }
    mpReactiveWindowFunc = static_cast<void(uGUIBase::*)()>(0);
}

void uGUIShop::resetItemDetail() {
    uGUIPopDetail01* v0_1 = mpItemDetail;
    if (v0_1 == nullptr) {
        return;
    }
    v0_1->setItemParam(static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr), nCharacterData::EQUIP_SLOT_TYPE_START);
    uGUIPopDetail01* v1_3 = mpItemDetail;
    cContextInstHm* v1_2;
    if (mCompPawnId != 0) {
        v1_2 = &mPawnContext;
    } else {
        v1_2 = sContextManager::getInstance()->getContextMyPlayer();
    }
    v1_3->setContext(v1_2, true);
    s32 v2_0;
    if (mList.mpVCtrl == nullptr) {
        v2_0 = 0;
    } else {
        v2_0 = mList.mpVCtrl->getDetailPos();
    }
    if (v2_0 < mItemListNum) {
        if (static_cast<unsigned int>(v2_0) < mList.mInfoArray.mLength) {
            if (mList.mInfoArray.mpArray[v2_0] != nullptr) {
                mpItemDetail->setItemParam(static_cast<cItemParam*>(nullptr), reinterpret_cast<rItemList::rItemParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mInfoArray.mpArray[v2_0]) + 40)), nCharacterData::EQUIP_SLOT_TYPE_START);
            }
        }
    }
    mpItemDetail->reqRefresh();
}

void uGUIShop::endBuyCallBack() {
    if (mpItem != nullptr) {
        mpItem->onFlag(0u);
    }
    resetItemDetail();
    mpReactiveWindowFunc = static_cast<void(uGUIBase::*)()>(0);
}

void uGUIShop::initScroll() {
    mList.setup(this, getInstance(0x9e, false), getInstance(0x107, false), getObjectFromId(0xf1, 0x11), &uGUIShop::updateScrollListDisp, &uGUIShop::updateScrollListHide);
    f32 top = 0.0f;
    for (s32 idx = 0; idx < mItemListNum; idx++) {
        cScrollItemList* plist;
        u32 itemid = mpGoods->at(idx)->mID;
        rItemList::rItemParam* pitem = sItemManager::getInstance()->getItemParam(itemid);
        if (pitem) {
            plist = new (16u) cScrollItemList(top, top + mListOfsH, pitem, itemid, mpGoods->at(idx)->mGoodsIndex, mpGoods->at(idx)->mPrice);
        } else {
            plist = new (16u) cScrollItemList(top, top + mListOfsH, nullptr, -1, -1, 0);
        }
        mList.addInfo(plist);
        top += mListOfsH;
    }
    for (s32 idx = 0; idx < 14; idx++) {
        mList.addItem(&mDispList[idx]);
    }
    f32 sizeh = 100.0f;
    cGUIObjPolygon* ppoly;
    getCastObject(ppoly, 0xf1, 0x11);
    if (ppoly) {
        sizeh = ppoly->getSize().y;
    }
    f32 barh = getVariableInitParamU32FromId(10);
    mList.setupList(barh, mListCursorNum * mListOfsH, 0.0f, sizeh, 0, 0.0f, true);
    cGUIInstNull* pinst = static_cast<cGUIInstNull*>(getInstance(12, false));
    cGUIInstAnimation* pcur;
    getCastInstance(pcur, 0xf6);
    if (pinst && pcur) {
        pcur->setPositionX(pinst->getPositionX() + getVariableInitParamU32FromId(8));
        pcur->setPositionY(mListBaseH);
        f32 curh = getVariableInitParamS32FromId(9);
        MtFloat2 size;
        size.x = getVariableInitParamU32FromId(5);
        size.y = curh - 12.0f;
        mList.setupCursor(pcur, size, curh);
        uGUIBase::cReferenceUIVlCursor* pCursor = mList.getCursor();
        pCursor->setPointerPosOfs(MtVector2(-30.0f, -4.0f));
    }
}

void uGUIShop::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pListItem == nullptr || pDispItem == nullptr) {
        return;
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    cScrollItemList* pinfo = static_cast<cScrollItemList*>(pListItem);
    pdisp->mInfoIndex = Index;
    if (pdisp->mpInstance != nullptr) {
        pdisp->mpInstance->setVisible(true);
        pdisp->mpInstance->setExecute(true);
        pdisp->mpInstance->setPositionY(static_cast<f32>(Index) * mListOfsH + mListBaseH);
    }
    if (pinfo->mpItem != nullptr) {
        if (pdisp->mpNameText != nullptr) {
            setObjectMessage(pdisp->mpNameText, pinfo->mpItemParam->getItemName(), 0u, false);
        }
        setListNameSequence(pdisp, pinfo);
        if (pdisp->mpPriceText != nullptr) {
            MtString str;
            str.format("%d", pinfo->mPrice);
            setObjectMessage(pdisp->mpPriceText, str, 0u, false);
        }
        pdisp->mIcon.setIconFromParam(pinfo->mpItemParam);
        pdisp->mIcon.setSize(static_cast<uGUIBase::cReferenceUIIconItem::SIZE>(38));
    } else {
        if (pdisp->mpNameText != nullptr) {
            setObjectMessage(pdisp->mpNameText, "", 0u, false);
        }
        if (pdisp->mpNameInstance != nullptr) {
            pdisp->mpNameInstance->setSequenceId(1000017u);
        }
        if (pdisp->mpPriceText != nullptr) {
            setObjectMessage(pdisp->mpPriceText, "", 0u, false);
        }
        pdisp->mIcon.setEmpty();
        pdisp->mIcon.setSize(static_cast<uGUIBase::cReferenceUIIconItem::SIZE>(38));
    }
}

void uGUIShop::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    if (pdisp->mpInstance == nullptr) {
        return;
    }
    pdisp->mpInstance->setVisible(false);
    pdisp->mpInstance->setExecute(false);
}

void uGUIShop::initCallBack(void* pParam) {
    mIsEndInit = true;
    sItemManager::stRequest* preq = static_cast<sItemManager::stRequest*>(pParam);
    if (preq->mErrCode < 0) {
        end();
        return;
    }
    sItemManager::cShop* pshop = sItemManager::getInstance()->getActiveShop();
    if (pshop != nullptr) {
        mpGoods = pshop->getGoodsList();
    } else {
        mpGoods = nullptr;
    }
    if (mpGoods != nullptr) {
        mItemListNum = mpGoods->size();
    } else {
        mItemListNum = 0;
    }
    if (mItemListNum == 0) {
        end();
        return;
    }
    initScroll();
    resetItemDetail();
    dispItemDetail();
    updateListDisp();
    updateGuide();
}

void uGUIShop::setupSellStatus() {
    mpItem->setDetailVisible(true);
    nodispItemDetail();
    saveMoney();
    updateGuide();
    setReactiveWindowFunc(&uGUIShop::endSellCallBack);
}

void uGUIShop::endSellCallBack() {
    if (mpItem != nullptr) {
        if (mpBuy != nullptr) {
            if (!mpBuy->isActive()) {
                if (mpItem != nullptr) {
                    if (!mpItem->mFocus) {
                        if (mType != sItemManager::cShop::SHOP_TYPE_ARMS) {
                            if (mpItemDetail != nullptr) {
                                if (mpItemDetail->isVisible()) {
                                    if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                                        mGuide.setDispBit(6u);
                                    } else {
                                        mGuide.setDispBit(2u);
                                    }
                                } else {
                                    mGuide.setDispBit(2u);
                                }
                            } else {
                                mGuide.setDispBit(2u);
                            }
                        } else {
                            if (mpItemDetail != nullptr) {
                                if (mpItemDetail->isVisible()) {
                                    if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                                        mGuide.setDispBit(7u);
                                    } else {
                                        mGuide.setDispBit(3u);
                                    }
                                } else {
                                    mGuide.setDispBit(3u);
                                }
                            } else {
                                mGuide.setDispBit(3u);
                            }
                        }
                    } else {
                        if (mpItemDetail != nullptr) {
                            if (mpItemDetail->isVisible()) {
                                if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                                    mGuide.setDispBit(4u);
                                } else {
                                    mGuide.setDispBit(0u);
                                }
                            } else {
                                mGuide.setDispBit(0u);
                            }
                        } else {
                            mGuide.setDispBit(0u);
                        }
                    }
                } else {
                    if (mType != sItemManager::cShop::SHOP_TYPE_ARMS) {
                        if (mpItemDetail != nullptr) {
                            if (mpItemDetail->isVisible()) {
                                if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                                    mGuide.setDispBit(6u);
                                } else {
                                    mGuide.setDispBit(2u);
                                }
                            } else {
                                mGuide.setDispBit(2u);
                            }
                        } else {
                            mGuide.setDispBit(2u);
                        }
                    } else {
                        if (mpItemDetail != nullptr) {
                            if (mpItemDetail->isVisible()) {
                                if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                                    mGuide.setDispBit(7u);
                                } else {
                                    mGuide.setDispBit(3u);
                                }
                            } else {
                                mGuide.setDispBit(3u);
                            }
                        } else {
                            mGuide.setDispBit(3u);
                        }
                    }
                }
            } else {
                if (mpItemDetail != nullptr) {
                    if (mpItemDetail->isVisible()) {
                        if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                            mGuide.setDispBit(4u);
                        } else {
                            mGuide.setDispBit(0u);
                        }
                    } else {
                        mGuide.setDispBit(0u);
                    }
                } else {
                    mGuide.setDispBit(0u);
                }
            }
        } else {
            if (mpItemDetail != nullptr) {
                if (mpItemDetail->isVisible()) {
                    if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                        mGuide.setDispBit(4u);
                    } else {
                        mGuide.setDispBit(0u);
                    }
                } else {
                    mGuide.setDispBit(0u);
                }
            } else {
                mGuide.setDispBit(0u);
            }
        }
    } else {
        if (mpItemDetail != nullptr) {
            if (mpItemDetail->isVisible()) {
                if (static_cast<int>(mpItemDetail->mRefPageDot.mDispPageNum) > 1) {
                    mGuide.setDispBit(4u);
                } else {
                    mGuide.setDispBit(0u);
                }
            } else {
                mGuide.setDispBit(0u);
            }
        } else {
            mGuide.setDispBit(0u);
        }
    }
    resetItemDetail();
    mpReactiveWindowFunc = static_cast<void(uGUIBase::*)()>(0);
}

void uGUIShop::updateListInfoDisp() {
    for (s32 idx = 0; idx < LIST_MAX; idx++) {
        cScrollDispList* pdisp = &mDispList[idx];
        if (pdisp->mIsVisible) {
            setListNameSequence(pdisp, static_cast<cScrollItemList*>(mList.getInfo(pdisp->mInfoIndex)));
        }
    }
}

const MtDTI& uGUIShop::getDTI() const {
    return uGUIShop::DTI;
}

const MtDTI& uGUIShop::cScrollItemList::getDTI() const {
    return uGUIShop::cScrollItemList::DTI;
}

const MtDTI& uGUIShop::cScrollDispList::getDTI() const {
    return uGUIShop::cScrollDispList::DTI;
}

template sItemManager::stRequest* sItemManager::cShop::getGoodsListReq<uGUIShop>(unsigned int, void(uGUIShop::*)(void*), void*);

