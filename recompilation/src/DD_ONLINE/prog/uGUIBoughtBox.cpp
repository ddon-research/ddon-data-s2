// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBoughtBox.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#include "uGUIItem01.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBoughtBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBoughtBox::MyDTI uGUIBoughtBox::DTI("uGUIBoughtBox", &::uGUIItemBase01::DTI, 4144ul, 0u, 0u);

MtObject* uGUIBoughtBox::MyDTI::newInstance() const {
    return new (16u) uGUIBoughtBox;
}

void* uGUIBoughtBox::operator new(size_t sz, u32 align) {
    return uGUIBoughtBox::getAllocator()->memAlloc(sz, align, uGUIBoughtBox::DTI.getID());
}

uGUIBoughtBox::uGUIBoughtBox() : uGUIItemBase01(0u) {
    mBaseF = mBaseF | 80u;
    mSwitch = 3;
    mIsBoughtBoxListOk = false;
    mIsSetDetailPos = true;
    mOpenSeNo = 39;
    mTblGuide[2].mIsIgnoreModifier = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4105) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 4109) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 4111) = 0;
    mTblGuide[2].mpKbdMsg = nullptr;
    mTblGuide[2].mpMsg = nullptr;
    mTblGuide[2].mWayType = nGUIExt::ICONTAGKB_NONE;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4084) = 0;
    mTblGuide[2].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_BLANK;
    mTblGuide[2].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[1].mIsIgnoreModifier = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4065) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 4069) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 4071) = 0;
    mTblGuide[1].mpKbdMsg = nullptr;
    mTblGuide[1].mpMsg = nullptr;
    mTblGuide[1].mWayType = nGUIExt::ICONTAGKB_NONE;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4044) = 0;
    mTblGuide[1].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_BLANK;
    mTblGuide[1].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mIsIgnoreModifier = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4025) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 4029) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 4031) = 0;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 4004) = 0;
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_BLANK;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_POST;
    mServerStorageType = nItem::STORAGE_TYPE_POST;
    mServerStorageTypeOld = nItem::STORAGE_TYPE_POST;
}

uGUIBoughtBox::~uGUIBoughtBox() {
    if (!mIsBoughtBoxListOk) {
        return;
    }
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_POST);
    if (pBag == nullptr) {
        return;
    }
    pBag->releaseBag();
}

void uGUIBoughtBox::setup() {
    uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    u32 uTabMax = 10;
    u32 uTabNum = 10;
    u32 uTabAdd = 0;
    u32 uRowNum = 8;
    mTab.setup(this, getInstance(24, false), uTabNum, static_cast<f32>(getVariableInitParamS32FromId(12) * uTabNum), cReferenceUITab::ALIGN_LEFT);
    for (u32 i = 0; i < uTabNum; i++) {
        MtString str;
        str.format("%d", i + 1);
        mTab.setTabMessage(i, str);
    }
    mTab.setVisibleTabMax(uTabMax);
    setTitle();
    if (mpCtrlTab) {
        mpCtrlTab->resetItemNum(uTabNum + uTabAdd, nullptr, 0);
        setRow(uRowNum);
        mTab.setupMouseTouchList(mpCtrlTab, -1);
    }
    f32 windowsize = 0.0f;
    cGUIInstance* pInst = getInstance(4, false);
    if (pInst) {
        cGUIObjPolygon* pObjL = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 3));
        cGUIObjPolygon* pObjC = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 4));
        cGUIObjPolygon* pObjR = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 5));
        if (pObjL && pObjC && pObjR) {
            windowsize = pObjL->getSize().x + pObjC->getSize().x + pObjR->getSize().x;
        }
    }
    mButtonGuide.setWidth(windowsize);
    setupGuideBtn();
    setGuideBtn();
    if (!mIsSetDetailPos) {
        setPopupPos(POPUP_DETAIL, mDetailPos);
    }
}

void uGUIBoughtBox::move() {
    this->uGUIItemBase01::move();
    uGUIPopDetail01* t1 = mpDetail;
    if (t1 == nullptr) {
        return;
    }
    bool t2 = mIsSetDetailPos;
    if (!t2) {
        return;
    }
    cGUIInstNull* t3 = mData.mpINST_Null_detail01;
    MtVector2 frame48(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t3), MtVector3::Zero));
    f32 t4 = frame48.x;
    f32 t5 = frame48.y;
    t1->mPos.x = t4;
    t1->mPos.y = t5;
    t1->mPos.z = 0.0f;
    t1->mPos.pad_ = 0.0f;
}

void uGUIBoughtBox::loadItem() {
    if (!mIsBoughtBoxListOk) {
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_POST);
        if (pBag == nullptr) {
            return;
        }
        pBag->releaseBag();
        pBag->setUseItemSlotNum(0);
        pBag->setArmItemSlotNum(0);
        pBag->setMaterialItemSlotNum(0);
        pBag->setKeyItemSlotNum(0);
        pBag->setJobItemSlotNum(0);
        pBag->setAllItemSlotNum(sGame::getInstance()->getCharData()->mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_POST - 1]);
        sItemManager::getInstance()->createItemSlot(nCharacterData::ITEM_BAG_TYPE_POST);
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIBoughtBox::getBoughtBoxSortDataRequestServer);
            mServerCommandStatusRsv = cNetGameServer::COM_ITEM_SORTDATA_GET_BIN;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIBoughtBox::getBoughtBoxSortDataCallBack);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIBoughtBox::getBoughtBoxSortDataRequestServer);
            mServerCommandStatus = cNetGameServer::COM_ITEM_SORTDATA_GET_BIN;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIBoughtBox::getBoughtBoxSortDataCallBack);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIBoughtBox::getBoughtBoxListRequestServer);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_POST_ITEM_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIBoughtBox::getBoughtBoxListCallBack);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIBoughtBox::getBoughtBoxListRequestServer);
            mServerCommandStatus = cNetGameServer::COM_GET_POST_ITEM_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIBoughtBox::getBoughtBoxListCallBack);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        mItemList.deleteAll();
        nGUIItem::cLoadCategory category;
        category.fill(false);
        category.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, true);
        mItemList.loadList(mStorageType, category, nGUIItem::cLoadOption(true, true, false, false), nGUIItem::cSwitchStorage(nItem::STORAGE_TYPE_INVALID, nItem::STORAGE_TYPE_INVALID));
    }
}

bool uGUIBoughtBox::getBoughtBoxSortDataRequestServer() {
    CommonU32Vec reqList;
    reqList.setAutoDelete(true);
    CDataCommonU32* pData = new (16u) CDataCommonU32(9);
    if (pData != nullptr) {
        reqList.add(pData);
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getItemSortData(reqList);
}

void uGUIBoughtBox::getBoughtBoxSortDataCallBack() {
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_POST);
    if (pBag != nullptr) {
        pBag->createSortDataToServer(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM);
    }
    sItemManager::getInstance()->releaseSortBinary(0u, true);
    sItemManager::getInstance()->releaseSortBinary(1u, true);
    sItemManager::getInstance()->releaseSortBinary(2u, true);
    sItemManager::getInstance()->releaseSortBinary(3u, true);
    sItemManager::getInstance()->releaseSortBinary(4u, true);
    sItemManager::getInstance()->releaseSortBinary(5u, true);
    sItemManager::getInstance()->releaseSortBinary(6u, true);
    sItemManager::getInstance()->releaseSortBinary(7u, true);
    sItemManager::getInstance()->releaseSortBinary(8u, true);
    sItemManager::getInstance()->releaseSortBinary(9u, true);
    sItemManager::getInstance()->releaseSortBinary(10u, true);
    sItemManager::getInstance()->releaseSortBinary(11u, true);
}

bool uGUIBoughtBox::getBoughtBoxListRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoughtBoxList();
}

void uGUIBoughtBox::getBoughtBoxListCallBack() {
    mIsBoughtBoxListOk = true;
    loadItem();
}

void uGUIBoughtBox::updateItemList() {
    if (!mIsBoughtBoxListOk) {
        return;
    }
    settingItemInit();
    setFlowId(2u);
}

void uGUIBoughtBox::updateDetail() {
    this->uGUIItemBase01::updateDetail();
    setGuideBtn();
}

void uGUIBoughtBox::updateExit() {
    mIsEndShareUnitUse = true;
    endShareUnit();
    end();
    sItemManager::getInstance()->sendSortDataOnce(9u, true);
}

u32 uGUIBoughtBox::evCtrlDecide(cControl::Message* msg) {
    if (mIsBoughtBoxListOk) {
        if (isCatchMode()) {
            evCatch(static_cast<MtObject*>(nullptr), static_cast<MtObject*>(nullptr));
        } else {
            setInputEvent(68u);
        }
    }
    return 0;
}

u32 uGUIBoughtBox::evCtrlSubWindow(cControl::Message* msg) {
    return 0;
}

void uGUIBoughtBox::setFlowId(u32 flowId) {
    this->uGUIItemBase01::setFlowId(flowId);
    if (flowId != 2) {
        if (flowId == 8) {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoughtBox::updateWaitServer);
        } else {
            if (flowId == 13) {
                mIsExeCtrl = true;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoughtBox::updateItemList);
            }
        }
    } else {
        if (mIsBoughtBoxListOk) {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoughtBox::updateWait);
        } else {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoughtBox::updateItemList);
        }
    }
}

__attribute__((weak)) bool uGUIBoughtBox::subMenuItemSetting(MtObject* p) {
    DDON_STUB("uGUIBoughtBox::subMenuItemSetting")
    return {};
}

bool uGUIBoughtBox::subMenuItemsSetting(MtObject* p) {
    uGUIPopCmd01* pSubMenu;
    kindCast(pSubMenu, p);
    if (pSubMenu == nullptr) {
        return false;
    }
    nGUIItem::cItem* pItem = getSelectItem();
    nGUIItem::cItem& tmpItem = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItem();
    nGUIItem::cItemList& tmpItemList = mItemList;
    tmpItem.copy(*pItem);
    tmpItem.setToSlotNo(-1);
    uGUIPopBase::MODE mode = uGUIPopBase::MODE_DISABLE;
    s32 errMsg = -1;
    if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        checkAddListMaxNum(nCharacterData::ITEM_BAG_TYPE_PL, &tmpItemList.getCheckItemList(), &errMsg);
        mode = errMsg == -1 ? uGUIPopBase::MODE_DEFAULT : uGUIPopBase::MODE_DISABLE;
    } else {
        errMsg = 227;
    }
    pSubMenu->addItem(this, getGMDMsg(23, 0), &uGUIBoughtBox::evSendsBagFromPost, &tmpItemList, mode, errMsg);
    checkAddListMaxNum(nCharacterData::ITEM_BAG_TYPE_STORAGE, &tmpItemList.getCheckItemList(), &errMsg);
    mode = errMsg == -1 ? uGUIPopBase::MODE_DEFAULT : uGUIPopBase::MODE_DISABLE;
    pSubMenu->addItem(this, getGMDMsg(24, 0), &uGUIBoughtBox::evSendsBoxFromPost, &tmpItemList, mode, errMsg);
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
        checkAddListMaxNum(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE, &tmpItemList.getCheckItemList(), &errMsg);
        mode = errMsg == -1 ? uGUIPopBase::MODE_DEFAULT : uGUIPopBase::MODE_DISABLE;
        pSubMenu->addItem(this, getGMDMsg(25, 0), &uGUIBoughtBox::evSendsExFromPost, &tmpItemList, mode, errMsg);
    } else {
        errMsg = 271;
        pSubMenu->addItem(this, getGMDMsg(25, 0), &uGUIBoughtBox::evSendsExFromPost, nullptr, uGUIPopBase::MODE_DISABLE, errMsg);
    }
    return true;
}

u32 uGUIBoughtBox::evSendsBagFromPost(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_POST;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    return evSendsBag(pCaller, pData);
}

u32 uGUIBoughtBox::evSendsBoxFromPost(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_POST;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    return evSendsBox(pCaller, pData);
}

u32 uGUIBoughtBox::evSendsExFromPost(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_POST;
    mToBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    return evSendsBox(pCaller, pData);
}

void uGUIBoughtBox::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u);
    setTitleCore(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u));
}

void uGUIBoughtBox::setupGuideBtn() {
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemGuide[3] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY)
    };
    for (u32 i = 0; i < 3; ++i) {
        mTblGuide[i].copy(tblItemGuide[i]);
    }
    mButtonGuide.setGuideTable(mTblGuide);
    mButtonGuide.setWidth(0.0f);
}

void uGUIBoughtBox::setGuideBtn() {
    u32 bit = 0;
    nGUIItem::cItem* pItem = getSelectItem();
    if (pItem != nullptr && pItem->getItemNo() != 0) {
        bit = 1;
    }
    if (isCheckMode()) {
        CHECK_MODE_STATE state = isCheckModeAll();
        if (state == 1) {
            bit |= 2;
        } else if (state == 2) {
            bit |= 4;
        }
    }
    mButtonGuide.setDispBit(bit);
}

const MtDTI& uGUIBoughtBox::getDTI() const {
    return uGUIBoughtBox::DTI;
}

bool uGUIBoughtBox::isExecuteDecide() {
    return false;
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIBoughtBox::getTab2Category() {
    return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
}

u32 uGUIBoughtBox::getItemDrawNum() {
    return 40;
}

