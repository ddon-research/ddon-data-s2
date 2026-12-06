// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nGUIItem.h"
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

const MtDTI& uGUIBoughtBox::getDTI() const {
    return uGUIBoughtBox::DTI;
}

void* uGUIBoughtBox::operator new(size_t sz, u32 align) {
    return uGUIBoughtBox::getAllocator()->memAlloc(sz, align, uGUIBoughtBox::DTI.getID());
}

uGUIBoughtBox::uGUIBoughtBox() : uGUIItemBase01(0u) {
    // Approximate from the ELF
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
    // Approximate from the ELF
    bool t0 = mIsBoughtBoxListOk;
    if (!t0) {
        return;
    }
    sItemManager* t1 = sItemManager::getInstance();
    sItemManager::cItemBag* pBag = t1->setLinkItem(nCharacterData::ITEM_BAG_TYPE_POST);
    if (pBag == nullptr) {
        return;
    }
    pBag->releaseBag();
}

__attribute__((weak)) void uGUIBoughtBox::setup() {
    DDON_STUB("uGUIBoughtBox::setup")
    /* stub */
}

void uGUIBoughtBox::move() {
    // Approximate from the ELF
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

sItemManager::cItemBag::ITEM_CATEGORY uGUIBoughtBox::getTab2Category() {
    return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
}

void uGUIBoughtBox::setFlowId(u32 flowId) {
    // Approximate from the ELF
    this->uGUIItemBase01::setFlowId(flowId);
    if (flowId != 2) {
        if (flowId == 8) {
            mIsExeCtrl = false;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2056) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2048) = 929;
        } else {
            if (flowId == 13) {
                mIsExeCtrl = true;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoughtBox::updateItemList);
            }
        }
    } else {
        if (mIsBoughtBoxListOk) {
            mIsExeCtrl = true;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2056) = 0;
            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2048) = 897;
        } else {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBoughtBox::updateItemList);
        }
    }
}

u32 uGUIBoughtBox::evCtrlSubWindow(cControl::Message* msg) {
    return 0;
}

u32 uGUIBoughtBox::getItemDrawNum() {
    return 40;
}

bool uGUIBoughtBox::isExecuteDecide() {
    return false;
}

__attribute__((weak)) void uGUIBoughtBox::loadItem() {
    DDON_STUB("uGUIBoughtBox::loadItem")
    /* stub */
}

void uGUIBoughtBox::updateItemList() {
    if (!mIsBoughtBoxListOk) {
        return;
    }
    settingItemInit();
    setFlowId(2u);
}

void uGUIBoughtBox::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u);
    setTitleCore(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 22u));
}

__attribute__((weak)) void uGUIBoughtBox::setupGuideBtn() {
    DDON_STUB("uGUIBoughtBox::setupGuideBtn")
    /* stub */
}

__attribute__((weak)) void uGUIBoughtBox::setGuideBtn() {
    DDON_STUB("uGUIBoughtBox::setGuideBtn")
    /* stub */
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

bool uGUIBoughtBox::getBoughtBoxListRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoughtBoxList();
}

void uGUIBoughtBox::getBoughtBoxListCallBack() {
    mIsBoughtBoxListOk = true;
    loadItem();
}

__attribute__((weak)) bool uGUIBoughtBox::getBoughtBoxSortDataRequestServer() {
    DDON_STUB("uGUIBoughtBox::getBoughtBoxSortDataRequestServer")
    return {};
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

__attribute__((weak)) bool uGUIBoughtBox::subMenuItemSetting(MtObject* p) {
    DDON_STUB("uGUIBoughtBox::subMenuItemSetting")
    return {};
}

__attribute__((weak)) bool uGUIBoughtBox::subMenuItemsSetting(MtObject* p) {
    DDON_STUB("uGUIBoughtBox::subMenuItemsSetting")
    return {};
}

MtObject* uGUIBoughtBox::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIBoughtBox;
}

