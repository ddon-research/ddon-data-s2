// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "uGUIItem01.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nGUIItem.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIGPShop.h"
#include "uGUIPointer.h"
#include "uGUIPopBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopListDialog.h"
#include "uGUIPopNumber01.h"
#include "uGUIShopBuy.h"
#include "uGUIStorage.h"
#include "uGUISystemMsg.h"
#include "uGUIUseItemBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIBazaarItem::getDTI() const {
    return uGUIBazaarItem::DTI;
}

void* uGUIBazaarItem::operator new(size_t sz, u32 align) {
    return uGUIBazaarItem::getAllocator()->memAlloc(sz, align, uGUIBazaarItem::DTI.getID());
}

uGUIBazaarItem::~uGUIBazaarItem() {
}

__attribute__((weak)) void uGUIBazaarItem::setup() {
    DDON_STUB("uGUIBazaarItem::setup")
    /* stub */
}

void uGUIBazaarItem::updateWait() {
    if (!mIsDetailVisibleFirst) {
        mIsDetailVisibleFirst = true;
        mDetailVisible = true;
    }
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    if (mpDetail == nullptr) {
        return;
    }
    mpDetail->mIsDraw = true;
}

__attribute__((weak)) void uGUIBazaarItem::moveInput() {
    DDON_STUB("uGUIBazaarItem::moveInput")
    /* stub */
}

void uGUIBazaarItem::moveEvent() {
    this->uGUIItemBase01::moveEvent();
    if (!mRefToggle.isSwitch()) {
        return;
    }
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
        mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
        mServerStorageTypeOld = mServerStorageType;
        mServerStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
        mRefToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 80u));
    } else {
        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
            mStorageType = nCharacterData::ITEM_BAG_TYPE_EX_STORAGE;
            mServerStorageTypeOld = mServerStorageType;
            mServerStorageType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
            mRefToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 79u));
        }
    }
    mIsResetTab = true;
    mIsForceUpdate = true;
}

void uGUIBazaarItem::move() {
    if (mpCtrlV != nullptr) {
        mRefToggle.uGUIBase::cReferenceUIToggleBtn::setFocus(mCtrlFocus == 1);
        setGuideBtn();
    }
    this->uGUIItemBase01::move();
}

u32 uGUIBazaarItem::evCtrlCatch(cControl::Message* msg) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(msg->reason) <= 42) {
        if (((0x54000000000ul >> static_cast<unsigned long>(msg->reason & 63)) & 1ul) != 0) {
            mCtrlFocus = 0;
            evCtrlChangeBoxCore(msg, msg->reason);
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUIBazaarItem::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIBazaarItem::evCtrlDecide")
    return {};
}

u32 uGUIBazaarItem::evCtrlCancel(cControl::Message* msg) {
    if (isFocus()) {
        mIsCancel = true;
        mBaseF = mBaseF | 4u;
        setFlowId(10u);
    }
    return 0;
}

u32 uGUIBazaarItem::evCtrlSubWindow(cControl::Message* msg) {
    return 0;
}

u32 uGUIBazaarItem::evCtrlCheckMode(cControl::Message* msg) {
    return 0;
}

void uGUIBazaarItem::setDetailVisible(bool isVisible) {
    if (mpDetail == nullptr) {
        return;
    }
    mpDetail->mIsDraw = isVisible;
}

void uGUIBazaarItem::setDetailPos(MtVector3& pos) {
    mDetailPos = pos;
}

bool uGUIBazaarItem::isMatrixHeightLimitOver() {
    return false;
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIBazaarItem::getTab2Category() {
    if (mStorageType != nCharacterData::ITEM_BAG_TYPE_PL) {
        return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
    } else {
        return sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM;
    }
}

__attribute__((weak)) void uGUIBazaarItem::loadItem() {
    alignas(u64) nDDOUtility::cArray<bool, 7> t1 = {};
    // workaround
    nGUIItem::cLoadCategory& cat = reinterpret_cast<nGUIItem::cLoadCategory&>(t1);
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        cat.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM, true);
    } else {
        cat.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, true);
    }
    alignas(u64) volatile bool t2[sizeof(nGUIItem::cLoadOption)];
    u64 t3;
    // workaround
    mItemList.loadList(mStorageType, cat,
                       (t2[0] = true, t2[1] = true, t2[2] = true, t2[3] = false,
                        *reinterpret_cast<const nGUIItem::cLoadOption*>(const_cast<const bool*>(t2))),
                       (t3 = nItem::STORAGE_TYPE_INVALID,
                        *reinterpret_cast<const nGUIItem::cSwitchStorage*>(&t3)));
    if (mIsResetTab) {
        s32 tabNum = getItemDrawNum() / 40u;
        mTab.setVisibleTabMax(tabNum);
        mpCtrlTab->resetItemNum(mTab.getVisibleNum(), nullptr, 0);
        mTab.setupMouseTouchList(mpCtrlTab, -1);
        mIsResetTab = false;
        mPageTabNo = 0;
    }
}

void uGUIBazaarItem::setTitle() {
    // Approximate from the ELF
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u);
        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
        setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t0, 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t2, 0u, false);
        if (mData.mpOBJ_msg_top_m_top00 != nullptr) {
            if (mData.mpOBJ_msg_top_m_top01 != nullptr) {
                mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
            }
        }
    } else {
        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 34u);
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u);
            setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t1, 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t2, 0u, false);
            if (mData.mpOBJ_msg_top_m_top00 != nullptr) {
                if (mData.mpOBJ_msg_top_m_top01 != nullptr) {
                    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
                }
            }
        }
    }
}

void uGUIBazaarItem::setupGuideBtn() {
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mButtonGuide.mpGuideDataPtr = &mTblGuide[0];
    mButtonGuide.mWidth = 0.0f;
}

inline uGUIBazaarItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItem::MyDTI uGUIBazaarItem::DTI("uGUIBazaarItem", &::uGUIItemBase01::DTI, 4256ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIBazaarItem::MyDTI::newInstance() const {
    DDON_STUB("uGUIBazaarItem::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIItem01::getDTI() const {
    return uGUIItem01::DTI;
}

void* uGUIItem01::operator new(size_t sz, u32 align) {
    return uGUIItem01::getAllocator()->memAlloc(sz, align, uGUIItem01::DTI.getID());
}

void uGUIItem01::setup() {
    // Approximate from the ELF
    this->uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    } else {
        cGUIInstance* t0 = getInstance(24u, false);
        mTab.setup(static_cast<uGUIBase*>(this), t0, 4u, static_cast<float>(getVariableInitParamS32FromId(11u)), uGUIBase::cReferenceUITab::ALIGN_CENTER);
        mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 104u));
        mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 105u));
        mTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 106u));
        mTab.setTabMessage(3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 108u));
        setTitle();
        if (mpCtrlTab != nullptr) {
            mpCtrlTab->resetItemNum(static_cast<s32>(mTab.mWork.mLength), static_cast<const u32*>(nullptr), 0);
            mTab.setupMouseTouchList(static_cast<cControl*>(mpCtrlTab), -1);
            u32 t1 = getItemDrawNum();
            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 1120);
            u32 t3 = getItemDrawNum();
            setRow(static_cast<s32>(static_cast<unsigned int>(((static_cast<unsigned long>(t1) * 0xCCCCCCCDul) >> 34) + (t3 != static_cast<unsigned int>(((static_cast<unsigned long>(t3) * 0xCCCCCCCDul) >> 34) * 5ul)))));
        }
        if (mpShareUnit != nullptr) {
            const MtDTI& t4 = mpShareUnit->getDTI();
            MT_CTSTR v0_1 = uGUIStorage::DTI.mName;
            for (const MtDTI* v0_0 = &t4;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    setWindowActive(false);
                    mCloseButton.mEnable = false;
                    setupGuideBtn();
                    return;
                }
            }
        }
    }
    setupGuideBtn();
}

__attribute__((weak)) void uGUIItem01::move() {
    DDON_STUB("uGUIItem01::move")
    /* stub */
}

void uGUIItem01::adjustScale() {
    this->uGUIItemBase01::adjustScale();
}

__attribute__((weak)) void uGUIItem01::loadItem() {
    DDON_STUB("uGUIItem01::loadItem")
    /* stub */
}

void uGUIItem01::setTitle() {
    // Approximate from the ELF
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t0, 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t1, 0u, false);
    if (mData.mpOBJ_msg_top_m_top00 == nullptr) {
        return;
    }
    if (mData.mpOBJ_msg_top_m_top01 == nullptr) {
        return;
    }
    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
}

void uGUIItem01::updateDetail() {
    this->uGUIItemBase01::updateDetail();
    setGuideBtn();
}

void uGUIItem01::updateExit() {
    mIsEndShareUnitUse = true;
    endShareUnit();
    end();
    sItemManager::getInstance()->sendSortData(false);
}

__attribute__((weak)) void uGUIItem01::setupGuideBtn() {
    DDON_STUB("uGUIItem01::setupGuideBtn")
    /* stub */
}

__attribute__((weak)) void uGUIItem01::setGuideBtn() {
    DDON_STUB("uGUIItem01::setGuideBtn")
    /* stub */
}

void uGUIItem01::setWindowMouseOver() {
    // Approximate from the ELF
    if (mpShareUnit != nullptr) {
        const MtDTI& t0 = mpShareUnit->getDTI();
        MT_CTSTR v0_1 = uGUIStorage::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                cControl* t1 = mpCtrlButton;
                t1->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) bool uGUIItem01::isExecuteDecide() {
    DDON_STUB("uGUIItem01::isExecuteDecide")
    return {};
}

__attribute__((weak)) u32 uGUIItem01::evCtrlCatch(cControl::Message* msg) {
    DDON_STUB("uGUIItem01::evCtrlCatch")
    return {};
}

u32 uGUIItem01::evCtrlStart(cControl::Message* msg) {
    if (isFocus()) {
        if (!isCatchMode()) {
            setFlowId(10u);
        }
    }
    return 0;
}

__attribute__((weak)) MtObject* uGUIItem01::MyDTI::newInstance() const {
    DDON_STUB("uGUIItem01::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIItemBase01::getDTI() const {
    return uGUIItemBase01::DTI;
}

uGUIItemBase01::uGUIItemBase01(u32 initFlags) : uGUIUseItemBase(initFlags), mData() {
    // Approximate from the ELF
    mpGUIRes = nullptr;
    mpUnitIcon = nullptr;
    mIsCatchMode = false;
    mCtrlFocusOld = 0;
    mMatrixSelPos = 0;
    mCtrlFocus = 0;
    mpCtrlTab = nullptr;
    mpCtrlMatrix = nullptr;
    mpCtrlH = nullptr;
    mpCtrlV = nullptr;
    mpCtrlButton = nullptr;
    mIsDetailCreate = true;
    mIsDetailVisibleFirst = false;
    mIsMouseOverPermit = true;
    mIsMouseOver = false;
    mIsOnlineShopStart = false;
    mItemSpaceSize.w = static_cast<s32>(static_cast<unsigned int>(MtSize::Zero.wh));
    mItemSpaceSize.h = static_cast<s32>(MtSize::Zero.wh >> 32);
    mRow = 0;
    mPageTabNo = 0;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
    mServerStorageType = nItem::STORAGE_TYPE_INVALID;
    mServerStorageTypeOld = nItem::STORAGE_TYPE_INVALID;
    mGUIItems.mAutoDelete = true;
    mCheckMode = false;
    mEndType = 1;
    mTicket = sArchiveManager::INVALID_TICKET;
    mSwitch = 0;
    mVAR_sw = 2;
    mVAR_change_flow = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIItem01"), 0u, false);
}

__attribute__((noinline)) uGUIItemBase01::~uGUIItemBase01() {
    DDON_STUB("uGUIItemBase01::~uGUIItemBase01")
    /* stub */
}

bool uGUIItemBase01::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ITEM01_GUI"), 129u, 1470964587l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_ITEM_STRAGE_BOX_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_PARAMETER_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_ITEM_STRAGE_BOX_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_PARAMETER_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUIItemBase01::setup() {
    DDON_STUB("uGUIItemBase01::setup")
    /* stub */
}

void uGUIItemBase01::kill() {
    this->uGUIUseItemBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUIItemBase01::move() {
    DDON_STUB("uGUIItemBase01::move")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::adjustScale() {
    DDON_STUB("uGUIItemBase01::adjustScale")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::moveInput() {
    DDON_STUB("uGUIItemBase01::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::moveEvent() {
    DDON_STUB("uGUIItemBase01::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::setStopAllContol(bool b) {
}

void uGUIItemBase01::setTabIdx(s32 idx) {
    // Approximate from the ELF
    if (mpCtrlTab != nullptr) {
        mpCtrlTab->setCurrentPos(idx, false);
        mServerStorageTypeOld = mServerStorageType;
        sItemManager* t0 = sItemManager::getInstance();
        nCharacterData::ITEM_BAG_TYPE t1 = mStorageType;
        mServerStorageType = t0->getItemNetStorageType(t1, getTab2Category());
        u32 t2 = getItemDrawNum();
        if (static_cast<unsigned int>(mMatrixSelPos) < t2) {
            mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
        } else {
            mpCtrlMatrix->setCurrentPos(0, false);
            mMatrixSelPos = 0;
        }
        mPageTabNo = 0;
        settingItem(true, true);
    } else {
        u32 t2 = getItemDrawNum();
        if (static_cast<unsigned int>(mMatrixSelPos) < t2) {
            mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
        } else {
            mpCtrlMatrix->setCurrentPos(0, false);
            mMatrixSelPos = 0;
        }
        mPageTabNo = 0;
        settingItem(true, true);
    }
}

__attribute__((weak)) nGUIItem::cItem* uGUIItemBase01::getSelectItem() {
    DDON_STUB("uGUIItemBase01::getSelectItem")
    return nullptr;
}

void uGUIItemBase01::refresh() {
    mItemList.deleteAll();
    loadItem();
    settingItemInit();
}

__attribute__((weak)) void uGUIItemBase01::setPutItem(nGUIItem::cItem* pCatchItem, bool isTogle) {
    DDON_STUB("uGUIItemBase01::setPutItem")
    /* stub */
}

void uGUIItemBase01::checkAddStackNum(nCharacterData::ITEM_BAG_TYPE type, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg, s32* pSlotNo) {
    *pMsg = -1;
    *pSlotNo = -1;
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(type);
    *pMsg = -1;
    *pSlotNo = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    *pAddNum = pBag->getItemMaxStackSlotNo(pItem->getItemParam()->getItemNo(), pSlotNo);
    if ((*pAddNum) != 0) {
        return;
    }
    if (pBag->getEmptySlotNum(pBag->getStorageCategotyToItemCategory(pItem->getItemParam()->getItemCategory())) != 0) {
        *pAddNum = pItem->getResourceParam()->getStackMax(type);
        *pSlotNo = 0;
    } else {
        *pMsg = 272;
    }
}

void uGUIItemBase01::checkAddStackNum(nItem::E_STORAGE_TYPE serverStorage, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg, s32* pSlotNo) {
    *pMsg = -1;
    *pSlotNo = -1;
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(serverStorage);
    nCharacterData::ITEM_BAG_TYPE type = sItemManager::getInstance()->getItemBagTypeToServer(serverStorage);
    *pMsg = -1;
    *pSlotNo = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    *pAddNum = pBag->getItemMaxStackSlotNo(pItem->getItemParam()->getItemNo(), pSlotNo);
    if ((*pAddNum) != 0) {
        return;
    }
    if (pBag->getEmptySlotNum(pBag->getStorageCategotyToItemCategory(pItem->getItemParam()->getItemCategory())) != 0) {
        *pAddNum = pItem->getResourceParam()->getStackMax(type);
        *pSlotNo = 0;
    } else {
        *pMsg = 272;
    }
}

void uGUIItemBase01::checkAddMaxNum(nCharacterData::ITEM_BAG_TYPE type, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg) {
    // Approximate from the ELF
    sItemManager* t0 = sItemManager::getInstance();
    sItemManager::cItemBag* pBag = t0->setLinkItem(type);
    *pMsg = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    cItemParam* t2 = pItem->getItemParam();
    u32 t3 = t2->getItemNo();
    u32 t4 = pBag->getItemAddMaxNum(t3);
    *pAddNum = t4;
    cItemParam* t6 = pItem->getItemParam();
    u16 t7 = t6->mItemParam.mItemNum_Guard;
    if ((*pAddNum) < t7) {
        if ((*pAddNum) != 0) {
            *pMsg = 273;
        } else {
            *pMsg = 272;
        }
    }
}

void uGUIItemBase01::checkAddMaxNum(nItem::E_STORAGE_TYPE type, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg) {
    // Approximate from the ELF
    sItemManager* t0 = sItemManager::getInstance();
    sItemManager::cItemBag* pBag = t0->setLinkItem(type);
    *pMsg = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    cItemParam* t2 = pItem->getItemParam();
    u32 t3 = t2->getItemNo();
    u32 t4 = pBag->getItemAddMaxNum(t3);
    *pAddNum = t4;
    cItemParam* t6 = pItem->getItemParam();
    u16 t7 = t6->mItemParam.mItemNum_Guard;
    if ((*pAddNum) < t7) {
        if ((*pAddNum) != 0) {
            *pMsg = 273;
        } else {
            *pMsg = 272;
        }
    }
}

__attribute__((weak)) void uGUIItemBase01::checkAddListMaxNumCore(sItemManager::cItemBag* pBag, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    DDON_STUB("uGUIItemBase01::checkAddListMaxNumCore")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::checkAddListMaxNum(nCharacterData::ITEM_BAG_TYPE type, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    DDON_STUB("uGUIItemBase01::checkAddListMaxNum")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::checkAddListMaxNum(nItem::E_STORAGE_TYPE serverStorage, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    DDON_STUB("uGUIItemBase01::checkAddListMaxNum")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::setPutItemCore(nGUIItem::cItem* pCatchItem, u32 checkBit) {
    DDON_STUB("uGUIItemBase01::setPutItemCore")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::catchCancel(bool isSe) {
    DDON_STUB("uGUIItemBase01::catchCancel")
    /* stub */
}

void uGUIItemBase01::setFlowId(u32 flowId) {
    this->uGUIUseItemBase::setFlowId(flowId);
    switch (flowId - 1u) {
        case 0:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateInit);
            break;
        }
        case 1:
        {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWait);
            break;
        }
        case 3:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateOneFrameWait);
            break;
        }
        case 4:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWaitPopup);
            break;
        }
        case 5:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateShareWaitPopup);
            break;
        }
        case 6:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWaitPopup);
            break;
        }
        case 7:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWaitServer);
            break;
        }
        case 8:
        {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateMoveItem);
            break;
        }
        case 9:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateExit);
            break;
        }
        case 10:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateOnlineShop);
            break;
        }
        case 11:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateOnlineShopWait);
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) uGUIItemBase01::CHECK_MODE_STATE uGUIItemBase01::isCheckModeAll() {
    DDON_STUB("uGUIItemBase01::isCheckModeAll")
    return {};
}

__attribute__((weak)) uGUIItemBase01::CHECK_MODE_STATE uGUIItemBase01::isCheckModeAllCore(u32 start, u32 num) {
    DDON_STUB("uGUIItemBase01::isCheckModeAllCore")
    return {};
}

nItem::E_STORAGE_TYPE uGUIItemBase01::getServerStorageType() {
    return mServerStorageType;
}

u32 uGUIItemBase01::evSortBest(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_ID, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSortSellName(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_NAME, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSortMaterialPri(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_MATERIAL_PRI, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSortWeaponPri(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_WEAPON_PRI, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evSell(MtObject* pCaller, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::evSell")
    return {};
}

u32 uGUIItemBase01::evSellsFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    return evSell(pCaller, pData);
}

u32 uGUIItemBase01::evSellsFromBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    return evSell(pCaller, pData);
}

u32 uGUIItemBase01::evSellsFromExBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    return evSell(pCaller, pData);
}

u32 uGUIItemBase01::evUse(MtObject* pCaller, MtObject* pData) {
    callbackUseItem(static_cast<MtObject*>(this), pData);
    releaseGlobalItem(false);
    setFlowId(8u);
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evDiscard(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    const MtDTI& t0 = pData->getDTI();
    MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v1_0;
    MT_CTSTR v1_1;
    for (;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                const MtDTI& t1 = pData->getDTI();
                v1_1 = nGUIItem::cItemList::DTI.mName;
                v1_0 = &t1;
                break;
            }
        } else {
            callbackPopDiscardItemNum(static_cast<MtObject*>(this), pData);
            if (mpUnitPopNumber != nullptr) {
                releaseGlobalItem(false);
            }
            setExchangeCtrl(false);
            if (mpShareUnit != nullptr) {
                mpShareUnit->setExchangeCtrl(false);
            }
            return 0;
        }
    }
    for (;;) {
        if (v1_1 != v1_0->mName) {
            if (v1_0->mpParent != nullptr) {
                v1_0 = v1_0->mpParent;
            } else {
                break;
            }
        } else {
            if (callbackPopDiscardItemList(static_cast<MtObject*>(this), pData) == 0) {
                uGUIPopListDialog* t2 = getPopListDialog();
                if (t2 != nullptr) {
                    t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 40u), static_cast<MT_CTSTR>(nullptr), 0, static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
    }
    setExchangeCtrl(false);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(false);
    }
    return 0;
}

u32 uGUIItemBase01::evDiscardsFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    evDiscard(pCaller, pData);
    return 0;
}

u32 uGUIItemBase01::evDiscardsFromBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    evDiscard(pCaller, pData);
    return 0;
}

u32 uGUIItemBase01::evDiscardsFromExBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    evDiscard(pCaller, pData);
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evCatch(MtObject* pCaller, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::evCatch")
    return {};
}

u32 uGUIItemBase01::evThrow(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        if (sArea::getInstance()->mpArea[2] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 350)) == 0) {
                callbackThrowItem(static_cast<MtObject*>(this), pData);
                mBaseF = mBaseF | 4u;
            }
        }
    }
    releaseGlobalItem(false);
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::_evSend(MtObject* pCaller, MtObject* pData, bool isUseNumBox, bool isAllNum) {
    DDON_STUB("uGUIItemBase01::_evSend")
    return {};
}

__attribute__((weak)) u32 uGUIItemBase01::evSendBag(MtObject* pCaller, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::evSendBag")
    return {};
}

u32 uGUIItemBase01::evSendsBag(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBagFromBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBagFromExBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBag(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, p->getResourceParam());
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_ALL;
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBoxFromBag(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBoxFromExBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_ALL;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendEx(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsExFromBag(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsExFromBox(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    mToBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumEx(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendBaggage(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (mpShareUnit == nullptr) {
                    b2_7 = 1;
                } else {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpShareUnit) + 3296)) == 7) {
                        b2_7 = 1;
                    } else {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpShareUnit) + 3296)) == 5) {
                            nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                            p->mToBagType = nItem::STORAGE_TYPE_BAGGAGE_FREE;
                        } else {
                            nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                            p->mToBagType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
                        }
                        _evSend(pCaller, pData, false, true);
                        b2_7 = 0;
                    }
                }
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBaggageFreeFromBag(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_BAGGAGE_FREE;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBaggageRental00FromBag(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItemList::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBaggageFree(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = nItem::STORAGE_TYPE_BAGGAGE_FREE;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBaggageRental00(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                p->mToBagType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

__attribute__((weak)) u32 uGUIItemBase01::evSortMenu(MtObject* pCaller, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::evSortMenu")
    return {};
}

u32 uGUIItemBase01::evOnlineShop(MtObject* pCaller, MtObject* pData) {
    u32 retType = callbackOnlineShopDialog(pCaller, pData);
    if (retType != 1) {
        uGUISystemMsg* pUnit = getPopSystemMsg();
        if (pUnit != nullptr) {
            pUnit->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 49u), -1);
            pUnit->mMode = 2;
            pUnit->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            pUnit->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            pUnit->setDefaultChoicePos(1, -1);
            pUnit->setCancelChoicePos(1, -1);
        }
        if (mpShareUnit != nullptr) {
            setExchangeCtrl(false);
            mpShareUnit->setExchangeCtrl(false);
            mpShareUnit->setFlowId(6u);
        }
        setFlowId(11u);
        return 0;
    } else {
        return 0;
    }
}

void uGUIItemBase01::setExchangeCtrl(bool b) {
    if (mpCtrlButton == nullptr) {
        return;
    }
    mpCtrlButton->setFocus(b);
}

void uGUIItemBase01::setExeCtrl(bool b) {
    mIsExeCtrl = b;
}

void uGUIItemBase01::setMouseTouchCtrl(bool b) {
    mIsMouseOverPermit = b;
}

u32 uGUIItemBase01::evCheckModeClear(cControl::Message* msg) {
    // Approximate from the ELF
    mCheckMode = false;
    u32 v0_0 = mItemList.mCheckList.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mItemList.mCheckList.mpArray;
        for (u32 i = 0;;) {
            if (v0_1[i] != nullptr) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[i]) + 75) = 0;
            }
            if ((i + 1u) < v0_0) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    mItemList.mCheckList.mLength = 0;
    return 0;
}

__attribute__((weak)) bool uGUIItemBase01::isUpdateItemCBF() {
    DDON_STUB("uGUIItemBase01::isUpdateItemCBF")
    return {};
}

bool uGUIItemBase01::isMatrixHeightLimitOver() {
    return false;
}

__attribute__((weak)) void uGUIItemBase01::setupItem(uGUIItemBase01::cGUIItem* pItem, cGUIInstNull* pInst) {
    DDON_STUB("uGUIItemBase01::setupItem")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::setRow(s32 idx) {
    DDON_STUB("uGUIItemBase01::setRow")
    /* stub */
}

void uGUIItemBase01::setTitleCore(MT_CTSTR title1, MT_CTSTR title2) {
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), title1, 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), title2, 0u, false);
    if (mData.mpOBJ_msg_top_m_top00 == nullptr) {
        return;
    }
    if (mData.mpOBJ_msg_top_m_top01 == nullptr) {
        return;
    }
    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
}

__attribute__((weak)) void uGUIItemBase01::execCatchFunc() {
    DDON_STUB("uGUIItemBase01::execCatchFunc")
    /* stub */
}

bool uGUIItemBase01::exchangeStorageCatchItem() {
    // Approximate from the ELF
    const MtDTI& t0 = getDTI();
    if (t0.getID() == uGUIItem01::DTI.mID) {
        sGUI* t1 = sGUI::getInstance();
        static_cast<sGUIExt*>(t1)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, static_cast<sGUIExt*>(t1)->mSendItemParam.mTmpItem.getResourceParam());
        return true;
    } else {
        const MtDTI& t2 = getDTI();
        if (t2.getID() == uGUIStorage::DTI.mID) {
            if (mStorageType != nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01) {
                if (mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE) {
                    sGUI* t3 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t3)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_FREE, static_cast<sGUIExt*>(t3)->mSendItemParam.mTmpItem.getResourceParam());
                    return true;
                } else {
                    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                        if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
                            sGUI* t5 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t5)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_STORAGE_EX1_ALL, static_cast<sGUIExt*>(t5)->mSendItemParam.mTmpItem.getResourceParam());
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        sGUI* t6 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t6)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_STORAGE, static_cast<sGUIExt*>(t6)->mSendItemParam.mTmpItem.getResourceParam());
                        return true;
                    }
                }
            } else {
                if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_BAGGAGE_RENTAL01)) {
                    sGUI* t4 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t4)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_RENTAL01, static_cast<sGUIExt*>(t4)->mSendItemParam.mTmpItem.getResourceParam());
                    return true;
                } else {
                    return false;
                }
            }
        } else {
            return true;
        }
    }
}

bool uGUIItemBase01::exchangeCatchItem(nItem::E_STORAGE_TYPE* pTargetType, nItem::E_STORAGE_TYPE* pBaseType) {
    // Approximate from the ELF
    if (pTargetType != nullptr) {
        if (pBaseType != nullptr) {
            const MtDTI& t0 = getDTI();
            if (t0.getID() == uGUIItem01::DTI.mID) {
                sItemManager* t1 = sItemManager::getInstance();
                nItem::E_STORAGE_TYPE t2 = t1->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                *pTargetType = t1->getItemNetStorageType(t2, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                sItemManager* t3 = sItemManager::getInstance();
                nItem::E_STORAGE_TYPE t4 = t3->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                *pBaseType = t3->getItemNetStorageType(t4, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                return true;
            } else {
                const MtDTI& t5 = getDTI();
                if (t5.getID() == uGUIStorage::DTI.mID) {
                    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE) {
                        *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_FREE, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                        sItemManager* t6 = sItemManager::getInstance();
                        nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                        *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                        return true;
                    } else {
                        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                            *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_STORAGE_EX1_ALL, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                            sItemManager* t6 = sItemManager::getInstance();
                            nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                            *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                            return true;
                        } else {
                            if (mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01) {
                                *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_RENTAL01, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                sItemManager* t6 = sItemManager::getInstance();
                                nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                                *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                return true;
                            } else {
                                *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_STORAGE, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                sItemManager* t6 = sItemManager::getInstance();
                                nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                                *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                return true;
                            }
                        }
                    }
                } else {
                    return true;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUIItemBase01::createVlistCtrl() {
    DDON_STUB("uGUIItemBase01::createVlistCtrl")
    /* stub */
}

void uGUIItemBase01::evCancelFunc(cControl::Message* msg) {
    setInputEvent(73u);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    setFlowId(10u);
}

void uGUIItemBase01::updateInit() {
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    setFlowId(2u);
}

void uGUIItemBase01::updateWait() {
    if (!mIsDetailVisibleFirst) {
        mIsDetailVisibleFirst = true;
        mDetailVisible = true;
    }
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

__attribute__((weak)) void uGUIItemBase01::updateWaitServer() {
    DDON_STUB("uGUIItemBase01::updateWaitServer")
    /* stub */
}

void uGUIItemBase01::updateMoveItem() {
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateWaitSort() {
    settingItem(false, true);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mpEquipList == nullptr) {
        mItemList.mWaitFlag = 0;
        mIsForceUpdate = true;
        if (mpDetail != nullptr) {
            mpDetail->reqRefresh();
        }
        setFlowId(2u);
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
        }
        releaseGlobalItem(false);
        mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    }
}

void uGUIItemBase01::updateWaitPopup() {
    this->uGUIUseItemBase::updateWaitPopup();
    if (isEndPopup()) {
        if (isUpdateItemCBF()) {
            releaseGlobalItem(false);
        } else {
            settingItem(false, true);
            setFlowId(2u);
            if (mpDetail != nullptr) {
                mpDetail->reqRefresh();
            } else {
                if (mpShareUnit->getPopDetail() != nullptr) {
                    mpShareUnit->getPopDetail()->reqRefresh();
                }
            }
        }
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
        }
    }
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateShareWaitPopup() {
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateOnlineShop() {
    if (!isEndPopup()) {
        return;
    }
    uGUISystemMsg* pUnit = getPopSystemMsg();
    if (pUnit != nullptr) {
        if (pUnit->getChoicePos(-1) == 0) {
            uGUIGPShop* t0 = new (16u) uGUIGPShop;
            if ((mpWaitPopBase = static_cast<uGUIBase*>(t0)) != nullptr) {
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                static_cast<uGUIGPShop*>(mpWaitPopBase)->setStartType(uGUIGPShop::SHOPMENU_CHARGE);
                mpWaitPopBase->mEndType = 0;
            }
            setFlowId(5u);
        } else {
            setFlowId(5u);
        }
    } else {
        setFlowId(5u);
    }
}

void uGUIItemBase01::updateOnlineShopWait() {
    if (mpWaitPopBase != nullptr) {
        if (mpWaitPopBase->mResult == RESULT_EXIT) {
            setFlowId(2u);
            setExchangeCtrl(true);
            if (mpShareUnit != nullptr) {
                mpShareUnit->setExchangeCtrl(true);
                mpShareUnit->execOneFrameWait();
            }
        }
    } else {
        setFlowId(2u);
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
        }
    }
}

__attribute__((weak)) void uGUIItemBase01::settingItemInit() {
    DDON_STUB("uGUIItemBase01::settingItemInit")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::settingItem(bool isEnableGuide, bool isSetting) {
    DDON_STUB("uGUIItemBase01::settingItem")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::updateDetail() {
    DDON_STUB("uGUIItemBase01::updateDetail")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::executeCtrl() {
    DDON_STUB("uGUIItemBase01::executeCtrl")
    /* stub */
}

bool uGUIItemBase01::isExecuteDecide() {
    return true;
}

__attribute__((weak)) void uGUIItemBase01::moveMousePointerCtrl(bool isEnableGuide) {
    DDON_STUB("uGUIItemBase01::moveMousePointerCtrl")
    /* stub */
}

__attribute__((weak)) bool uGUIItemBase01::subMenuItemSetting(MtObject* p) {
    DDON_STUB("uGUIItemBase01::subMenuItemSetting")
    return {};
}

__attribute__((weak)) bool uGUIItemBase01::subMenuItemsSetting(MtObject* p) {
    DDON_STUB("uGUIItemBase01::subMenuItemsSetting")
    return {};
}

bool uGUIItemBase01::subMenuItemSpaceSetting(MtObject* p) {
    // Approximate from the ELF
    if ((p != nullptr) && p->isKindOf(uGUIPopCmd01::DTI)) {
        if (mpShareUnit != nullptr) {
            setExchangeCtrl(false);
            mpShareUnit->setExchangeCtrl(false);
            mpShareUnit->setFlowId(6u);
            if (getDTI().getID() == uGUIItem01::DTI.mID) {
                static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
            } else {
                if (getDTI().getID() == uGUIStorage::DTI.mID) {
                    static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                }
            }
        } else {
            static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
        }
        return true;
    }
    return false;
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemStorageBagSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::subMenuItemStorageBagSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemStorageBoxSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE type) {
    DDON_STUB("uGUIItemBase01::subMenuItemStorageBoxSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemStorageExBoxSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::subMenuItemStorageExBoxSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemExBoxSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE type) {
    DDON_STUB("uGUIItemBase01::subMenuItemExBoxSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemBagSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE type) {
    DDON_STUB("uGUIItemBase01::subMenuItemBagSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemBaggageSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE targetType) {
    DDON_STUB("uGUIItemBase01::subMenuItemBaggageSetting")
    /* stub */
}

__attribute__((weak)) sItemManager::cItemBag::ITEM_CATEGORY uGUIItemBase01::getTab2Category() {
    DDON_STUB("uGUIItemBase01::getTab2Category")
    return {};
}

__attribute__((weak)) s32 uGUIItemBase01::getCategory2TabIdx(sItemManager::cItemBag::ITEM_CATEGORY category) {
    DDON_STUB("uGUIItemBase01::getCategory2TabIdx")
    return {};
}

__attribute__((weak)) s32 uGUIItemBase01::getSelectIdx() {
    DDON_STUB("uGUIItemBase01::getSelectIdx")
    return {};
}

u32 uGUIItemBase01::getItemDrawNum() {
    // Approximate from the ELF
    if (mItemList.getBagType(getTab2Category()) != nItem::STORAGE_TYPE_INVALID) {
        sItemManager* t0 = sItemManager::getInstance();
        sItemManager::cItemBag* pItemBag = t0->setLinkItem(t0->getItemBagType(mItemList.getBagType(getTab2Category())));
        if (pItemBag != nullptr) {
            sItemManager::cItemBag::ITEM_CATEGORY t1 = getTab2Category();
            switch (static_cast<unsigned int>(t1 - 1)) {
                case 0:
                {
                    return pItemBag->getUseItemSlotNum();
                }
                case 1:
                {
                    return pItemBag->getMaterialItemSlotNum();
                }
                case 2:
                {
                    return pItemBag->getArmItemSlotNum();
                }
                case 4:
                {
                    return pItemBag->getJobItemSlotNum();
                }
                case 8:
                {
                    return pItemBag->getAllItemSlotNum();
                }
                default:
                {
                    return 0;
                }
            }
        } else {
            return getRowNum() * 5u;
        }
    } else {
        return getRowNum() * 5u;
    }
}

u32 uGUIItemBase01::getItemMaxDrawNum() {
    return getRowNum() * 5u;
}

u32 uGUIItemBase01::getRowNum() {
    return static_cast<u32>(mRow);
}

bool uGUIItemBase01::getVListChange() {
    return false;
}

u32 uGUIItemBase01::evCtrlMove(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (mpCtrlMatrix != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            if (msg->reason == nGUIExt::MOUSE_OVER) {
                s32 t0 = msg->mouse_hit_id;
                mMatrixSelPos = t0;
                mpCtrlMatrix->setCurrentPos(t0, false);
                mIsMouseOver = true;
                setInputEvent(72u);
                return 0;
            }
            mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
            setGuideBtn();
            setInputEvent(72u);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlMouseOut(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpCtrlMatrix != nullptr) {
            if (msg->reason == nGUIExt::MOUSE_START) {
                mIsMouseOver = false;
            }
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlLBRB(cControl::Message* msg) {
    // Approximate from the ELF
    s32 j0;
    if (msg != nullptr) {
        if (mpCtrlH != nullptr) {
            if (mpCtrlTab != nullptr) {
                const MtDTI& t0 = getDTI();
                if (t0.getID() == uGUIItem01::DTI.mID) {
                    catchCancel(false);
                    setFlowId(2u);
                }
                sItemManager::cItemBag::ITEM_CATEGORY cat = getTab2Category();
                if (cat == sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM) {
                    if (mpCtrlTab != nullptr) {
                        j0 = mpCtrlTab->getCurrentPos();
                    } else {
                        j0 = 0;
                    }
                    mPageTabNo = j0;
                } else {
                    mPageTabNo = 0;
                }
                mServerStorageTypeOld = mServerStorageType;
                mServerStorageType = sItemManager::getInstance()->getItemNetStorageType(mStorageType, cat);
                if (mpCtrlMatrix != nullptr) {
                    u32 t1 = getItemDrawNum();
                    if (static_cast<unsigned int>(mMatrixSelPos) < t1) {
                        mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
                    } else {
                        mpCtrlMatrix->setCurrentPos(0, false);
                        mMatrixSelPos = 0;
                    }
                }
                settingItemInit();
            }
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evCtrlSubWindow(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evCtrlSubWindow")
    return {};
}

__attribute__((weak)) u32 uGUIItemBase01::evCtrlCheckMode(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evCtrlCheckMode")
    return {};
}

u32 uGUIItemBase01::evCtrlCatch(cControl::Message* msg) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(msg->reason) <= 42) {
        if (((0x54000000000ul >> static_cast<unsigned long>(msg->reason & 63)) & 1ul) != 0) {
            mCtrlFocus = 0;
            evCtrlChangeBoxCore(msg, msg->reason);
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evCtrlDecide")
    return {};
}

u32 uGUIItemBase01::evCtrlCancel(cControl::Message* msg) {
    if (isFocus()) {
        if (isCheckMode()) {
            setInputEvent(70u);
        } else {
            if (isCatchMode()) {
                catchCancel(true);
                setFlowId(2u);
            } else {
                evCancelFunc(msg);
            }
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlChangeBox(cControl::Message* msg) {
    if (msg != nullptr) {
        if (isCheckMode() && (msg->reason == nGUIExt::TRG_START)) {
            setInputEvent(71u);
            return 0;
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(static_cast<uGUIBase*>(this))) {
            if (isFocus()) {
                if (!isCatchMode()) {
                    setFlowId(10u);
                }
            }
            return 0;
        } else {
            u32 result = this->uGUIUseItemBase::evCtrlChangeBox(msg);
            if (!mFocus) {
                mIsMouseOver = false;
            }
            return result;
        }
    } else {
        u32 result = this->uGUIUseItemBase::evCtrlChangeBox(static_cast<cControl::Message*>(nullptr));
        if (!mFocus) {
            mIsMouseOver = false;
        }
        return result;
    }
}

u32 uGUIItemBase01::evCtrlStart(cControl::Message* msg) {
    if (isFocus()) {
        if (!isCatchMode()) {
            setFlowId(10u);
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evCtrlMoveFocusCtrl(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evCtrlMoveFocusCtrl")
    return {};
}

u32 uGUIItemBase01::evCtrlRelease(cControl::Message* msg) {
    if (isCatchMode()) {
        setInputEvent(67u);
    }
    return 0;
}

__attribute__((weak)) u32 uGUIItemBase01::evSubMenu(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evSubMenu")
    return {};
}

__attribute__((weak)) u32 uGUIItemBase01::evCheckMode(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evCheckMode")
    return {};
}

__attribute__((weak)) u32 uGUIItemBase01::evCheckModeAll(cControl::Message* msg) {
    DDON_STUB("uGUIItemBase01::evCheckModeAll")
    return {};
}

u32 uGUIItemBase01::evCtrlDrag(cControl::Message* msg) {
    // Approximate from the ELF
    bool t0 = isCatchMode();
    if (msg != nullptr) {
        if (!t0) {
            s32 t1 = msg->mouse_hit_id;
            if (t1 != -1) {
                mMatrixSelPos = t1;
                mpCtrlMatrix->setCurrentPos(t1, false);
                mIsMouseOver = true;
                return evCtrlCatch(msg);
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

u32 uGUIItemBase01::evCtrlDrop(cControl::Message* msg) {
    // Approximate from the ELF
    if (isCatchMode()) {
        if (msg != nullptr) {
            s32 t0 = msg->mouse_hit_id;
            if (t0 != -1) {
                mMatrixSelPos = t0;
                mpCtrlMatrix->setCurrentPos(t0, false);
                mIsMouseOver = true;
                return evCtrlCatch(msg);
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

inline uGUIItemBase01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBase01::MyDTI uGUIItemBase01::DTI("uGUIItemBase01", &::uGUIUseItemBase::DTI, 4000ul, 0u, 1u);

MtObject* uGUIItemBase01::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uGUIItemBase01::cGUIItem::getDTI() const {
    return uGUIItemBase01::cGUIItem::DTI;
}

inline uGUIItemBase01::cGUIItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBase01::cGUIItem::MyDTI uGUIItemBase01::cGUIItem::DTI("uGUIItemBase01::cGUIItem", &::MtObject::DTI, 448ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIItemBase01::cGUIItem::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemBase01::cGUIItem::MyDTI::newInstance")
    return nullptr;
}

uGUIItem01::~uGUIItem01() {
}

template MtTypedArray<uGUIItemBase01::cGUIItem>::~MtTypedArray();

