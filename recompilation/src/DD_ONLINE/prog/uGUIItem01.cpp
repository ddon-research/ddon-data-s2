// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

uGUIBazaarItem::uGUIBazaarItem() : uGUIItemBase01(0u) {
    mIsDetailCreate = true;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_PL;
    mServerStorageType = mServerStorageTypeOld = nItem::STORAGE_TYPE_GROUP_BAG;
    mIsCancel = false;
    mIsDecide = false;
    mDetailPos = MtVector3::Zero;
    mIsResetTab = false;
    memset(&mTblGuide[0], 0, sizeof(mTblGuide));
    orBaseF(BASEF_WINDOW);
}

uGUIBazaarItem::~uGUIBazaarItem() {
}

void uGUIBazaarItem::setup() {
    if (mStorageType != nCharacterData::ITEM_BAG_TYPE_PL) {
        mPageTabNo = 0;
        mSwitch = 2;
    } else {
        mSwitch = 1;
    }
    this->uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    nCharacterData::ITEM_BAG_TYPE t0 = mStorageType;
    cGUIInstance* t1 = getInstance(24u, false);
    if (t0 == nCharacterData::ITEM_BAG_TYPE_PL) {
        mTab.setup(static_cast<uGUIBase*>(this), t1, 1u, static_cast<float>(getVariableInitParamS32FromId(11u)), uGUIBase::cReferenceUITab::ALIGN_CENTER);
        mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 105u));
        mTab.setVisible(false);
    } else {
        mTab.setup(static_cast<uGUIBase*>(this), t1, 10u, static_cast<float>(getVariableInitParamS32FromId(6u) * 10), uGUIBase::cReferenceUITab::ALIGN_LEFT);
        MT_CHAR temp_text[32];
        snprintf(temp_text, 32ul, "%d", 1);
        mTab.setTabMessage(0u, temp_text);
        snprintf(temp_text, 32ul, "%d", 2);
        mTab.setTabMessage(1u, temp_text);
        snprintf(temp_text, 32ul, "%d", 3);
        mTab.setTabMessage(2u, temp_text);
        snprintf(temp_text, 32ul, "%d", 4);
        mTab.setTabMessage(3u, temp_text);
        snprintf(temp_text, 32ul, "%d", 5);
        mTab.setTabMessage(4u, temp_text);
        snprintf(temp_text, 32ul, "%d", 6);
        mTab.setTabMessage(5u, temp_text);
        snprintf(temp_text, 32ul, "%d", 7);
        mTab.setTabMessage(6u, temp_text);
        snprintf(temp_text, 32ul, "%d", 8);
        mTab.setTabMessage(7u, temp_text);
        snprintf(temp_text, 32ul, "%d", 9);
        mTab.setTabMessage(8u, temp_text);
        snprintf(temp_text, 32ul, "%d", 10);
        mTab.setTabMessage(9u, temp_text);
        mTab.setVisibleTabMax(getItemDrawNum() / 40u);
    }
    setTitle();
    cGUIInstance* t2 = getInstance(61u, false);
    mRefToggle.setup(static_cast<uGUIBase*>(this), t2, static_cast<u8>(0), static_cast<u8>(2), static_cast<u8>(2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 80u));
    if (mpCtrlTab != nullptr) {
        mpCtrlTab->resetItemNum(static_cast<s32>(mTab.getVisibleNum()), static_cast<const u32*>(nullptr), 0);
        mTab.setupMouseTouchList(static_cast<cControl*>(mpCtrlTab), -1);
        setRow(8);
    }
    mpDetail->mOutsidePriorty = 11;
    if (mpDetail != nullptr) {
        mpDetail->mIsDraw = false;
    }
    mIsResetTab = false;
    setupGuideBtn();
    setPopupPos(POPUP_DETAIL, mDetailPos);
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

void uGUIBazaarItem::moveInput() {
    mIsCatchTrg = false;
    this->uGUIBase::moveInput();
    if (mIsExeCtrl) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 != 2) {
            executeCtrl();
        }
    } else {
        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpCtrlTab->getCurrentPos()), true, true);
    }
    if (!mIsMouseOverPermit) {
        return;
    }
    mRefToggle.uGUIBase::cReferenceUIToggleBtn::setFocus(mCtrlFocus == 1);
    mRefToggle.uGUIBase::cReferenceUIToggleBtn::update();
    mRefToggle.execute();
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
    if (static_cast<unsigned int>(msg->reason) <= 42) {
        if (((0x54000000000ul >> (msg->reason & 63)) & 1ul) != 0) {
            mCtrlFocus = 0;
            evCtrlChangeBoxCore(msg, msg->reason);
        }
    }
    return 0;
}

u32 uGUIBazaarItem::evCtrlDecide(cControl::Message* msg) {
    if (mpCtrlMatrix != nullptr) {
        if (isFocus()) {
            sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
            if (mpCtrlMatrix != nullptr) {
                s32 t1 = mMatrixSelPos;
                if (t1 < static_cast<int>(getItemDrawNum())) {
                    if (mPageTabNo > 0) {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, t1 + (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))));
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    } else {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, static_cast<u32>(t1));
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    }
                } else {
                    nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
                    if (pItem != nullptr) {
                        if (pItem->isEnableData()) {
                            setMouseTouchCtrl(false);
                            mIsDecide = true;
                        }
                    }
                    return 0;
                }
            } else {
                if (static_cast<int>(getItemDrawNum()) > 0) {
                    if (mPageTabNo > 0) {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)));
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    } else {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, 0u);
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    }
                } else {
                    nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
                    if (pItem != nullptr) {
                        if (pItem->isEnableData()) {
                            setMouseTouchCtrl(false);
                            mIsDecide = true;
                        }
                    }
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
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

void uGUIBazaarItem::loadItem() {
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

MtObject* uGUIBazaarItem::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarItem;
}

const MtDTI& uGUIBazaarStorage::getDTI() const {
    return uGUIBazaarStorage::DTI;
}

void* uGUIBazaarStorage::operator new(size_t sz, u32 align) {
    return uGUIBazaarStorage::getAllocator()->memAlloc(sz, align, uGUIBazaarStorage::DTI.getID());
}

uGUIBazaarStorage::uGUIBazaarStorage() {
    mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
    mServerStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
    mServerStorageTypeOld = nItem::STORAGE_TYPE_STORAGE_ALL;
}

uGUIBazaarStorage::~uGUIBazaarStorage() {
}

void uGUIBazaarStorage::setupGuideBtn() {
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mButtonGuide.mpGuideDataPtr = &mTblGuide[0];
    mButtonGuide.mWidth = 0.0f;
}

void uGUIBazaarStorage::setGuideBtn() {
    if (isWindowActive()) {
        if (mRefToggle.mFocus) {
            mButtonGuide.setDispBit(mRefToggle.mIsEnable);
        } else {
            mButtonGuide.setDispBit(0u);
        }
    } else {
        mButtonGuide.setDispBit(0u);
    }
}

bool uGUIBazaarStorage::isMatrixHeightLimitOver() {
    return true;
}

MtObject* uGUIBazaarStorage::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarStorage;
}

const MtDTI& uGUIItem01::getDTI() const {
    return uGUIItem01::DTI;
}

void* uGUIItem01::operator new(size_t sz, u32 align) {
    return uGUIItem01::getAllocator()->memAlloc(sz, align, uGUIItem01::DTI.getID());
}

uGUIItem01::uGUIItem01(u32 initFlags) : uGUIItemBase01(initFlags), mIsSetDetailPos(true) {
    memset(mTblGuide, 0, sizeof(mTblGuide));
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setOpenSE(33u);
    mStorageType = nCharacterData::ITEM_BAG_TYPE_PL;
    mServerStorageType = mServerStorageTypeOld = nItem::STORAGE_TYPE_GROUP_BAG;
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
            setRow(static_cast<s32>((t1 / 5u) + (t3 != ((t3 / 5u) * 5u))));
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

void uGUIItem01::setupGuideBtn() {
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemBaggageGuide[7] = {
        { nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(45, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_GRAB_ITEM, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 71), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 103), nGUIExt::ICONTAGKB_2WAY },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_R2 },
    };
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemGuide[7] = {
        { nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(37, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_GRAB_ITEM, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 71), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 103), nGUIExt::ICONTAGKB_2WAY },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_R2 },
    };
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData* pGuideTbl = tblItemGuide;
    for (u32 i = 0; i < 7; i++) {
        mTblGuide[i].copy(pGuideTbl[i]);
    }
    mButtonGuide.setGuideTable(mTblGuide);
    f32 windowsize = 0.0f;
    cGUIInstance* pInst = getInstance(4, false);
    if (pInst != nullptr) {
        cGUIObjPolygon* pObjL = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 3));
        cGUIObjPolygon* pObjC = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 4));
        cGUIObjPolygon* pObjR = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 5));
        if (pObjL != nullptr && pObjC != nullptr && pObjR != nullptr) {
            windowsize = pObjL->mSize.x + pObjC->mSize.x + pObjR->mSize.x;
        }
    }
    mButtonGuide.setWidth(windowsize);
}

__attribute__((weak)) void uGUIItem01::setGuideBtn() {
    DDON_STUB("uGUIItem01::setGuideBtn")
    /* stub */
}

void uGUIItem01::setWindowMouseOver() {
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

bool uGUIItem01::isExecuteDecide() {
    sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
    if (mpCtrlMatrix != nullptr) {
        s32 t1 = mMatrixSelPos;
        if (t1 < static_cast<int>(getItemDrawNum())) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, t1 + (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))));
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, static_cast<u32>(t1));
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            if (pItem != nullptr) {
                if (pItem->mpParam != nullptr) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                        return false;
                    }
                } else {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                        return false;
                    }
                }
            }
            return true;
        }
    } else {
        if (static_cast<int>(getItemDrawNum()) > 0) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)));
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, 0u);
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            if (pItem != nullptr) {
                if (pItem->mpParam != nullptr) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                        return false;
                    }
                } else {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                        return false;
                    }
                }
            }
            return true;
        }
    }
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

MtObject* uGUIItem01::MyDTI::newInstance() const {
    return new (16u) uGUIItem01(0u);
}

const MtDTI& uGUIItemBase01::getDTI() const {
    return uGUIItemBase01::DTI;
}

uGUIItemBase01::uGUIItemBase01(u32 initFlags) : uGUIUseItemBase(initFlags) {
    mpGUIRes = nullptr;
    mCtrlFocusOld = CF_ITEM;
    mMatrixSelPos = 0;
    mCtrlFocus = CF_ITEM;
    mpCtrlTab = nullptr;
    mpCtrlMatrix = nullptr;
    mpCtrlH = nullptr;
    mpCtrlV = nullptr;
    mpCtrlButton = nullptr;
    mpUnitIcon = nullptr;
    mIsCatchMode = false;
    mIsDetailCreate = true;
    mIsDetailVisibleFirst = false;
    mIsMouseOverPermit = true;
    mIsMouseOver = false;
    mIsOnlineShopStart = false;
    mItemSpaceSize = MtSize::Zero;
    mRow = 0;
    mPageTabNo = 0;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
    mServerStorageType = nItem::STORAGE_TYPE_INVALID;
    mServerStorageTypeOld = nItem::STORAGE_TYPE_INVALID;
    clearZero(mData);
    mGUIItems.setAutoDelete(true);
    mCheckMode = false;
    setEndType(ENDTYPE_EXIT);
    mTicket = sArchiveManager::INVALID_TICKET;
    mSwitch = SW_ITEM;
    mVAR_sw = 2u;
    mVAR_change_flow = 1u;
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

void uGUIItemBase01::adjustScale() {
    MtVector3 pop_number_pos(getInstancePositionRoot(mData.mpINST_Null_popnumber, nullptr));
    setPopupPos(POPUP_NUMBER, pop_number_pos + mPos);
    uGUIUseItemBase::adjustScale();
    if (mpUnitPopBuy != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mData.mpINST_Null_popsell, nullptr));
        pos += mPos;
        mpUnitPopBuy->setPos(pos);
    }
}

void uGUIItemBase01::moveInput() {
    mIsCatchTrg = false;
    this->uGUIBase::moveInput();
    if (mIsExeCtrl) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 != 2) {
            executeCtrl();
        }
    } else {
        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpCtrlTab->getCurrentPos()), true, true);
    }
}

void uGUIItemBase01::moveEvent() {
    this->uGUIBase::moveEvent();
    switch (getInputEvent() - 67u) {
        case 0:
        {
            evCtrlCancel(static_cast<cControl::Message*>(nullptr));
            break;
        }
        case 1:
        {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                    evSubMenu(static_cast<cControl::Message*>(nullptr));
                } else {
                    evSubMenu(static_cast<cControl::Message*>(nullptr));
                }
            } else {
                evSubMenu(static_cast<cControl::Message*>(nullptr));
            }
            break;
        }
        case 2:
        {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                    evCheckMode(static_cast<cControl::Message*>(nullptr));
                } else {
                    evCheckMode(static_cast<cControl::Message*>(nullptr));
                }
            } else {
                evCheckMode(static_cast<cControl::Message*>(nullptr));
            }
            break;
        }
        case 3:
        {
            evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            break;
        }
        case 4:
        {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                    evCheckModeAll(static_cast<cControl::Message*>(nullptr));
                } else {
                    evCheckModeAll(static_cast<cControl::Message*>(nullptr));
                }
            } else {
                evCheckModeAll(static_cast<cControl::Message*>(nullptr));
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIItemBase01::setStopAllContol(bool b) {
}

void uGUIItemBase01::setTabIdx(s32 idx) {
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

nGUIItem::cItem* uGUIItemBase01::getSelectItem() {
    return mItemList.getItem(getTab2Category(), getSelectIdx());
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

void uGUIItemBase01::checkAddListMaxNum(nCharacterData::ITEM_BAG_TYPE type, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    checkAddListMaxNumCore(sItemManager::getInstance()->setLinkItem(type), pItemList, pMsg);
}

void uGUIItemBase01::checkAddListMaxNum(nItem::E_STORAGE_TYPE serverStorage, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    checkAddListMaxNumCore(sItemManager::getInstance()->setLinkItem(serverStorage), pItemList, pMsg);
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

uGUIItemBase01::CHECK_MODE_STATE uGUIItemBase01::isCheckModeAll() {
    if (isCheckMode()) {
        u32 numMax = getItemDrawNum();
        u32 t0 = getRowNum();
        if (mPageTabNo > 0) {
            return isCheckModeAllCore(mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)), (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))) + (((t0 * 5u) < numMax) ? (t0 * 5u) : numMax));
        } else {
            return isCheckModeAllCore(0u, ((t0 * 5u) < numMax) ? (t0 * 5u) : numMax);
        }
    } else {
        return CHECK_MODE_STATE_NONE;
    }
}

uGUIItemBase01::CHECK_MODE_STATE uGUIItemBase01::isCheckModeAllCore(u32 start, u32 num) {
    uGUIItemBase01::CHECK_MODE_STATE state = CHECK_MODE_STATE_ALL_CLEAR;
    u32 nonSpace = 0;
    for (u32 i = start; i < num; i++) {
        nGUIItem::cItem* pItem = mItemList.getItem(getTab2Category(), i);
        if (pItem == nullptr || !pItem->isEnableData()) {
            continue;
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->getUID())) {
            continue;
        }
        if (isCatchMode()) {
            continue;
        }
        nonSpace++;
        if (!pItem->isCheckMode()) {
            state = CHECK_MODE_STATE_ALL;
            break;
        }
    }
    if (nonSpace == 0) {
        state = CHECK_MODE_STATE_NONE;
    }
    return state;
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

u32 uGUIItemBase01::evDiscard(MtObject* pCaller, MtObject* pData) {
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

u32 uGUIItemBase01::evCatch(MtObject* pCaller, MtObject* pData) {
    if (mpCtrlMatrix == nullptr || !isFocus()) {
        return 0;
    }
    nGUIItem::cItem* pItem = getSelectItem();
    if (!isExecuteDecide()) {
        return 0;
    }
    bool isCatch = isCatchMode();
    if (!isCatch) {
        if (pItem == nullptr) {
            return 0;
        }
        if (!pItem->isEnableData()) {
            return 0;
        }
        if (mpShareUnit != nullptr) {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit->isCheckMode()) {
                pUnit->evCheckModeClear(nullptr);
            }
        }
        if (isCheckMode()) {
            evCheckModeClear(nullptr);
        }
    } else {
        if (pItem != nullptr) {
            if (!pItem->isPut()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20);
                return 0;
            }
            nGUIItem::cItem& catchItem = static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mItem;
            if (strcmp(catchItem.getUID(), pItem->getUID()) == 0) {
                catchCancel(true);
                setFlowId(FLOW_WAIT);
                return 0;
            }
        }
        execCatchFunc();
        return 0;
    }
    if (mCtrlFocus != 0) {
        return 0;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer()->pickItem(pItem->getItemParam(), getBasePointerPriority());
        static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer()->setVisibleIcon(true);
        mIsCatchTrg = true;
    }
    pItem->setGlobalItem(this);
    setPutItem(pItem, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4);
    setExchangeCtrl(true);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(true);
        mpShareUnit->execOneFrameWait();
    }
    setFlowId(FLOW_MOVE_ITEM);
    return 0;
}

u32 uGUIItemBase01::evThrow(MtObject* pCaller, MtObject* pData) {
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

u32 uGUIItemBase01::_evSend(MtObject* pCaller, MtObject* pData, bool isUseNumBox, bool isAllNum) {
    u32 retType = 0;
    if (pData->isKindOf(nGUIItem::cItem::DTI)) {
        retType = callbackGetItem(this, pData, isUseNumBox, isAllNum);
    } else if (pData->isKindOf(nGUIItem::cItemList::DTI)) {
        retType = callbackGetItems(this, pData);
    }
    if (getPopNumber() != nullptr) {
        releaseGlobalItem(false);
    }
    setExchangeCtrl(false);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(false);
    }
    if (retType != 3) {
        mpWaitPopBase = getPopNumber();
        setFlowId(5);
    }
    return 0;
}

u32 uGUIItemBase01::evSendBag(MtObject* pCaller, MtObject* pData) {
    if (pData != nullptr) {
        if (pData->isKindOf(nGUIItem::cItem::DTI)) {
            u32 addLimit = 0;
            s32 errMsg = -1;
            s32 slotNo = -1;
            checkAddStackNum(nCharacterData::ITEM_BAG_TYPE_PL, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
            u32 t1 = addLimit;
            if (t1 != 0) {
                sItemManager* t2 = sItemManager::getInstance();
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                rItemList::rItemParam* t3 = p->getResourceParam();
                nItem::E_STORAGE_TYPE t4 = t2->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, t3);
                p->mToBagType = t4;
                s32 t6 = slotNo;
                p->mLimitNum3 = t1;
                p->mToSlotNo = (t6 <= 0) ? (-1) : t6;
                MtObject* t7 = pCaller;
                _evSend(t7, pData, false, false);
                return 0;
            }
        }
    }
    return 1;
}

u32 uGUIItemBase01::evSendsBag(MtObject* pCaller, MtObject* pData) {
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
                uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
                if (pUnit == nullptr) {
                    b2_7 = 1;
                } else {
                    if (pUnit->mStorageType == nCharacterData::ITEM_BAG_TYPE_MAX) {
                        b2_7 = 1;
                    } else {
                        if (pUnit->mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE) {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = 30;
                        } else {
                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = 31;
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
    setCheckMode(false);
    for (u32 i = 0; i < mItemList.mCheckList.size(); i++) {
        nGUIItem::cItem* pItem = mItemList.mCheckList.at(i);
        if (pItem != nullptr) {
            pItem->setCheckMode(false);
        }
    }
    mItemList.mCheckList.clear(false);
    return 0;
}

bool uGUIItemBase01::isUpdateItemCBF() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(8) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(4) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(2) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(1) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(2048) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(4096) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(8192) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    return false;
}

bool uGUIItemBase01::isMatrixHeightLimitOver() {
    return false;
}

__attribute__((weak)) void uGUIItemBase01::setupItem(uGUIItemBase01::cGUIItem* pItem, cGUIInstNull* pInst) {
    DDON_STUB("uGUIItemBase01::setupItem")
    /* stub */
}

void uGUIItemBase01::setRow(s32 idx) {
    if (idx != 0) {
        if (mData.mpINST_fix_window != nullptr) {
            mData.mpINST_fix_window->setCurrentFrame(static_cast<float>(idx - 1), true);
        }
        if (mData.mpINST_fix_item_frame != nullptr) {
            mData.mpINST_fix_item_frame->setCurrentFrame(static_cast<float>(idx - 1), true);
        }
        if (mData.mpINST_window_frame == nullptr) {
            s32 offset = getVariableInitParamS32FromId(4u);
            if (mData.mpINST_Null_under != nullptr) {
                mData.mpINST_Null_under->setPositionY(mDefaultUnderPos.y + static_cast<float>(offset * (idx - 1)));
            }
            mRow = idx;
            if (mpCtrlMatrix != nullptr) {
                if (mpCtrlMatrix->mRow == idx) {
                    if (mpCtrlMatrix->mColumn != 5) {
                        mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                        mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                    }
                } else {
                    mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                    mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                }
            }
        } else {
            mData.mpINST_window_frame->setCurrentFrame(static_cast<float>(idx - 1), true);
            s32 offset = getVariableInitParamS32FromId(4u);
            if (mData.mpINST_Null_under != nullptr) {
                mData.mpINST_Null_under->setPositionY(mDefaultUnderPos.y + static_cast<float>(offset * (idx - 1)));
            }
            mRow = idx;
            if (mpCtrlMatrix != nullptr) {
                if (mpCtrlMatrix->mRow == idx) {
                    if (mpCtrlMatrix->mColumn != 5) {
                        mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                        mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                    }
                } else {
                    mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                    mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                }
            }
        }
    }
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

void uGUIItemBase01::createVlistCtrl() {
    mpCtrlV = createControl<uGUIBase::cVerticalList>(2, nullptr, 1);
    mpCtrlV->setFocus(true);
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

void uGUIItemBase01::updateWaitServer() {
    settingItem(false, false);
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & mItemList.mWaitFlag) != 0) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mpEquipList == nullptr) {
        mItemList.mWaitFlag = 0;
        mIsForceUpdate = true;
        if (mpDetail != nullptr) {
            mpDetail->reqRefresh();
        }
        evCheckModeClear(static_cast<cControl::Message*>(nullptr));
        setFlowId(2u);
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
            releaseGlobalItem(false);
            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
        } else {
            releaseGlobalItem(false);
            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
        }
    }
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

void uGUIItemBase01::updateDetail() {
    if (mpDetail == nullptr) {
        return;
    }
    sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
    if (mpCtrlMatrix != nullptr) {
        s32 t1 = mMatrixSelPos;
        if (t1 < static_cast<int>(getItemDrawNum())) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, t1 + (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))));
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, static_cast<u32>(t1));
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            const MtDTI& t2 = getDTI();
            if (t2.getID() == uGUIShopItem::DTI.mID) {
                if (isFocus()) {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                if (mPopupInfos.elems[2].mPosEnable) {
                    mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                    mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                    mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                    mpDetail->mPos.pad_ = 0.0f;
                }
            }
        }
    } else {
        if (static_cast<int>(getItemDrawNum()) > 0) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)));
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, 0u);
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            const MtDTI& t2 = getDTI();
            if (t2.getID() == uGUIShopItem::DTI.mID) {
                if (isFocus()) {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                if (mPopupInfos.elems[2].mPosEnable) {
                    mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                    mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                    mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                    mpDetail->mPos.pad_ = 0.0f;
                }
            }
        }
    }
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
    if (p != nullptr) {
        if (!p->isKindOf(uGUIPopCmd01::DTI)) {
            return false;
        } else {
            if (mpShareUnit != nullptr) {
                setExchangeCtrl(false);
                mpShareUnit->setExchangeCtrl(false);
                mpShareUnit->setFlowId(6u);
                const MtDTI& t0 = getDTI();
                if (t0.getID() == uGUIItem01::DTI.mID) {
                    static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                    return true;
                } else {
                    const MtDTI& t1 = getDTI();
                    if (t1.getID() == uGUIStorage::DTI.mID) {
                        static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                    }
                    return true;
                }
            } else {
                static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                return true;
            }
        }
    } else {
        return false;
    }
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

sItemManager::cItemBag::ITEM_CATEGORY uGUIItemBase01::getTab2Category() {
    switch (getTabIdx()) {
    case 0:
        return sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM;
    case 1:
        return sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM;
    case 2:
        return sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM;
    case 3:
        return sItemManager::cItemBag::ITEM_CATEGORY_JOB_ITEM;
    }
    return sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM;
}

s32 uGUIItemBase01::getCategory2TabIdx(sItemManager::cItemBag::ITEM_CATEGORY category) {
    switch (static_cast<unsigned int>(category - 1)) {
        case 0:
        {
            return 0;
        }
        case 1:
        {
            return 1;
        }
        case 2:
        {
            return 2;
        }
        case 4:
        {
            return 3;
        }
        default:
        {
            return 0;
        }
    }
}

s32 uGUIItemBase01::getSelectIdx() {
    s32 ret = 0;
    if (mpCtrlMatrix != nullptr) {
        ret = mMatrixSelPos;
    }
    if (ret < static_cast<s32>(getItemDrawNum())) {
        ret += getStartIndex();
    } else {
        ret = -1;
    }
    return ret;
}

u32 uGUIItemBase01::getItemDrawNum() {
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

u32 uGUIItemBase01::evCtrlSubWindow(cControl::Message* msg) {
    // Approximate from the ELF
    cMatrix* t0 = mpCtrlMatrix;
    if (t0 != nullptr) {
        if (!isCatchMode()) {
            uGUIPopCmd01* p = createPopCmd01(false);
            if (p != nullptr) {
                s32 t3 = mMatrixSelPos;
                MtObject* * t4 = mGUIItems.getBuffer();
                MtObject* t5 = t4[t3];
                if (t5 != nullptr) {
                    cGUIObject* t6 = static_cast<cGUIItem*>(t5)->mIcon.mpObjNullPointer;
                    MtVector2 frame64(getObjectScreenPos(t6, MtVector3::Zero));
                    f32 t7 = mPos.x;
                    f32 t8 = frame64.x;
                    f32 t9 = mPos.y;
                    f32 t10 = frame64.y;
                    frame64.x = t7 + t8;
                    frame64.y = t9 + t10;
                    p->mPosReserve.x = frame64.x;
                    p->mPosReserve.y = t9 + t10;
                    p->mPosReserve.z = 0.0f;
                    p->mPosReserve.pad_ = 0.0f;
                    uGUIUseItemBase* t11 = mpShareUnit;
                    if (t11 != nullptr) {
                        setExchangeCtrl(false);
                        uGUIUseItemBase* t13 = mpShareUnit;
                        t13->setExchangeCtrl(false);
                        uGUIUseItemBase* t15 = mpShareUnit;
                        t15->setFlowId(6u);
                        const MtDTI& t17 = getDTI();
                        u32 t19 = t17.getID();
                        sGUI* t20 = sGUI::getInstance();
                        rGUIMessage* t21 = mpGUIMsgs.elems[0];
                        u32 t22 = uGUIStorage::DTI.mID;
                        MT_CTSTR t23 = static_cast<sGUIExt*>(t20)->getMsgFromIdxInfo(t21, 13u);
                        p->_addItem(static_cast<uGUIBase*>(this), t23, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortBest), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                        sGUI* t26 = sGUI::getInstance();
                        rGUIMessage* t27 = mpGUIMsgs.elems[0];
                        if (t19 == t22) {
                            MT_CTSTR t28 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 15u);
                            p->_addItem(static_cast<uGUIBase*>(this), t28, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMaterialPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t31 = sGUI::getInstance();
                            rGUIMessage* t32 = mpGUIMsgs.elems[0];
                            MT_CTSTR t33 = static_cast<sGUIExt*>(t31)->getMsgFromIdxInfo(t32, 14u);
                            p->_addItem(static_cast<uGUIBase*>(this), t33, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortWeaponPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t36 = sGUI::getInstance();
                            rGUIMessage* t37 = mpGUIMsgs.elems[0];
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t36)->getMsgFromIdxInfo(t37, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        } else {
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        }
                    } else {
                        const MtDTI& t17 = getDTI();
                        u32 t19 = t17.getID();
                        sGUI* t20 = sGUI::getInstance();
                        rGUIMessage* t21 = mpGUIMsgs.elems[0];
                        u32 t22 = uGUIStorage::DTI.mID;
                        MT_CTSTR t23 = static_cast<sGUIExt*>(t20)->getMsgFromIdxInfo(t21, 13u);
                        p->_addItem(static_cast<uGUIBase*>(this), t23, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortBest), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                        sGUI* t26 = sGUI::getInstance();
                        rGUIMessage* t27 = mpGUIMsgs.elems[0];
                        if (t19 == t22) {
                            MT_CTSTR t28 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 15u);
                            p->_addItem(static_cast<uGUIBase*>(this), t28, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMaterialPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t31 = sGUI::getInstance();
                            rGUIMessage* t32 = mpGUIMsgs.elems[0];
                            MT_CTSTR t33 = static_cast<sGUIExt*>(t31)->getMsgFromIdxInfo(t32, 14u);
                            p->_addItem(static_cast<uGUIBase*>(this), t33, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortWeaponPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t36 = sGUI::getInstance();
                            rGUIMessage* t37 = mpGUIMsgs.elems[0];
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t36)->getMsgFromIdxInfo(t37, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        } else {
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        }
                    }
                } else {
                    uGUIUseItemBase* t11 = mpShareUnit;
                    if (t11 != nullptr) {
                        setExchangeCtrl(false);
                        uGUIUseItemBase* t13 = mpShareUnit;
                        t13->setExchangeCtrl(false);
                        uGUIUseItemBase* t15 = mpShareUnit;
                        t15->setFlowId(6u);
                        const MtDTI& t17 = getDTI();
                        u32 t19 = t17.getID();
                        sGUI* t20 = sGUI::getInstance();
                        rGUIMessage* t21 = mpGUIMsgs.elems[0];
                        u32 t22 = uGUIStorage::DTI.mID;
                        MT_CTSTR t23 = static_cast<sGUIExt*>(t20)->getMsgFromIdxInfo(t21, 13u);
                        p->_addItem(static_cast<uGUIBase*>(this), t23, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortBest), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                        sGUI* t26 = sGUI::getInstance();
                        rGUIMessage* t27 = mpGUIMsgs.elems[0];
                        if (t19 == t22) {
                            MT_CTSTR t28 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 15u);
                            p->_addItem(static_cast<uGUIBase*>(this), t28, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMaterialPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t31 = sGUI::getInstance();
                            rGUIMessage* t32 = mpGUIMsgs.elems[0];
                            MT_CTSTR t33 = static_cast<sGUIExt*>(t31)->getMsgFromIdxInfo(t32, 14u);
                            p->_addItem(static_cast<uGUIBase*>(this), t33, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortWeaponPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t36 = sGUI::getInstance();
                            rGUIMessage* t37 = mpGUIMsgs.elems[0];
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t36)->getMsgFromIdxInfo(t37, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        } else {
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        }
                    } else {
                        const MtDTI& t17 = getDTI();
                        u32 t19 = t17.getID();
                        sGUI* t20 = sGUI::getInstance();
                        rGUIMessage* t21 = mpGUIMsgs.elems[0];
                        u32 t22 = uGUIStorage::DTI.mID;
                        MT_CTSTR t23 = static_cast<sGUIExt*>(t20)->getMsgFromIdxInfo(t21, 13u);
                        p->_addItem(static_cast<uGUIBase*>(this), t23, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortBest), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                        sGUI* t26 = sGUI::getInstance();
                        rGUIMessage* t27 = mpGUIMsgs.elems[0];
                        if (t19 == t22) {
                            MT_CTSTR t28 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 15u);
                            p->_addItem(static_cast<uGUIBase*>(this), t28, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMaterialPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t31 = sGUI::getInstance();
                            rGUIMessage* t32 = mpGUIMsgs.elems[0];
                            MT_CTSTR t33 = static_cast<sGUIExt*>(t31)->getMsgFromIdxInfo(t32, 14u);
                            p->_addItem(static_cast<uGUIBase*>(this), t33, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortWeaponPri), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            sGUI* t36 = sGUI::getInstance();
                            rGUIMessage* t37 = mpGUIMsgs.elems[0];
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t36)->getMsgFromIdxInfo(t37, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        } else {
                            MT_CTSTR t38 = static_cast<sGUIExt*>(t26)->getMsgFromIdxInfo(t27, 12u);
                            p->_addItem(static_cast<uGUIBase*>(this), t38, static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortSellName), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                            mpWaitPopBase = static_cast<uGUIBase*>(p);
                            setFlowId(5u);
                            return 0;
                        }
                    }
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

u32 uGUIItemBase01::evCtrlCheckMode(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_MCLICK) {
        mCtrlFocus = 0;
        evCtrlChangeBoxCore(msg, nGUIExt::MOUSE_MCLICK);
        uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
        if (pUnit != nullptr) {
            if (pUnit->isCheckMode()) {
                pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
        }
        setInputEvent(69u);
        return 0;
    } else {
        setInputEvent(69u);
        return 0;
    }
}

u32 uGUIItemBase01::evCtrlCatch(cControl::Message* msg) {
    if (static_cast<unsigned int>(msg->reason) <= 42) {
        if (((0x54000000000ul >> (msg->reason & 63)) & 1ul) != 0) {
            mCtrlFocus = 0;
            evCtrlChangeBoxCore(msg, msg->reason);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlDecide(cControl::Message* msg) {
    if (mInputEventId < INPUTEVENT_START) {
        if (isCatchMode()) {
            evCatch(nullptr, nullptr);
        } else {
            setInputEvent(INPUT_EVENT_BASE_SUBMENU);
        }
    }
    return 0;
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

MtObject* uGUIItemBase01::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uGUIItemBase01::cGUIItem::getDTI() const {
    return uGUIItemBase01::cGUIItem::DTI;
}

MtObject* uGUIItemBase01::cGUIItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemBase01::cGUIItem;
}

uGUIItem01::~uGUIItem01() {
}

const MtDTI& uGUIItemKeyItem01::getDTI() const {
    return uGUIItemKeyItem01::DTI;
}

uGUIItemKeyItem01::~uGUIItemKeyItem01() {
}

void uGUIItemKeyItem01::setup() {
    // Approximate from the ELF
    this->uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setTitle();
    cControl* t0 = mpCtrlButton;
    if (t0 != nullptr) {
        t0->messageEvent[8] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIItemKeyItem01::evCtrlStart);
        t0->mpMessageEventData[8] = nullptr;
        t0->mAutoDispatch = true;
        u32 t1 = getItemDrawNum();
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 1120);
        u32 t3 = getItemDrawNum();
        setRow(static_cast<s32>((t1 / 5u) + (t3 != ((t3 / 5u) * 5u))));
    } else {
        u32 t1 = getItemDrawNum();
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 1120);
        u32 t3 = getItemDrawNum();
        setRow(static_cast<s32>((t1 / 5u) + (t3 != ((t3 / 5u) * 5u))));
    }
}

void uGUIItemKeyItem01::move() {
    this->uGUIItemBase01::move();
    uGUIPopDetail01* t1 = mpDetail;
    if (t1 == nullptr) {
        return;
    }
    cGUIInstNull* t2 = mData.mpINST_Null_detail01;
    MtVector2 frame48(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t2), MtVector3::Zero));
    f32 t3 = frame48.x;
    f32 t4 = frame48.y;
    t1->mPos.x = t3;
    t1->mPos.y = t4;
    t1->mPos.z = 0.0f;
    t1->mPos.pad_ = 0.0f;
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIItemKeyItem01::getTab2Category() {
    return sItemManager::cItemBag::ITEM_CATEGORY_KEY_ITEM;
}

u32 uGUIItemKeyItem01::evCtrlDecide(cControl::Message* msg) {
    return 0;
}

u32 uGUIItemKeyItem01::evCtrlStart(cControl::Message* msg) {
    if (isFocus()) {
        if (!isCatchMode()) {
            setFlowId(10u);
        }
    }
    return 0;
}

u32 uGUIItemKeyItem01::evCtrlCheckMode(cControl::Message* msg) {
    return 0;
}

u32 uGUIItemKeyItem01::getItemDrawNum() {
    return 20;
}

bool uGUIItemKeyItem01::isExecuteDecide() {
    return false;
}

void uGUIItemKeyItem01::loadItem() {
    nGUIItem::cLoadCategory cat;
    cat.fill(false);
    cat.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_KEY_ITEM, true);
    mItemList.loadList(nCharacterData::ITEM_BAG_TYPE_PL, cat, nGUIItem::cLoadOption(true, true, false, false), nGUIItem::cSwitchStorage(static_cast<nItem::E_STORAGE_TYPE>(0), static_cast<nItem::E_STORAGE_TYPE>(0)));
}

void uGUIItemKeyItem01::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 36u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u);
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

__attribute__((weak)) MtObject* uGUIItemKeyItem01::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemKeyItem01::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIShopItem::getDTI() const {
    return uGUIShopItem::DTI;
}

void* uGUIShopItem::operator new(size_t sz, u32 align) {
    return uGUIShopItem::getAllocator()->memAlloc(sz, align, uGUIShopItem::DTI.getID());
}

uGUIShopItem::uGUIShopItem() : uGUIItem01(4u), mFlag(0u) {
    mIsDetailCreate = true;
    mIsSetDetailPos = false;
    mDetailPos = MtVector3::Zero;
    mIsSellWindowWakeup = false;
    onFlag(FLAG_CHANGE_BOX_OK);
}

uGUIShopItem::~uGUIShopItem() {
    // Approximate from the ELF
}

void uGUIShopItem::setup() {
    this->uGUIItem01::setup();
    setTitle();
    cControl* t0 = mpCtrlButton;
    if (t0 != nullptr) {
        t0->messageEvent[8] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIShopItem::evCtrlCheckModeAll);
        t0->mpMessageEventData[8] = nullptr;
        t0->mAutoDispatch = true;
    }
    setPopupPos(POPUP_DETAIL, mDetailPos);
    if (mpDetail != nullptr) {
        mpDetail->mIsDraw = false;
    }
    setupGuideBtn();
    setFocus(false);
    mCloseButton.mEnable = false;
}

void uGUIShopItem::setFocus(bool b) {
    mFocus = b;
    setWindowActive(b);
}

void uGUIShopItem::updateWait() {
    if (!mIsDetailVisibleFirst) {
        mIsDetailVisibleFirst = true;
        mDetailVisible = true;
    }
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    setGuideBtn();
    mFlag = mFlag & 0xFFFFFFFDu;
}

void uGUIShopItem::adjustScale() {
    this->uGUIItemBase01::adjustScale();
}

__attribute__((weak)) u32 uGUIShopItem::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIShopItem::evCtrlDecide")
    return {};
}

u32 uGUIShopItem::evCtrlCancel(cControl::Message* msg) {
    if (isCheckMode()) {
        setInputEvent(70u);
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 6u);
        setFocus(false);
        if (mpDetail != nullptr) {
            mpDetail->mIsDraw = false;
        }
        mIsSellWindowWakeup = false;
    }
    return 0;
}

u32 uGUIShopItem::evCtrlCatch(cControl::Message* msg) {
    return 0;
}

u32 uGUIShopItem::evCtrlChangeBox(cControl::Message* msg) {
    if ((mFlag & 1u) != 0) {
        setFocus(true);
        mIsSellWindowWakeup = true;
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
    }
    return 0;
}

u32 uGUIShopItem::evCtrlCheckMode(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_MCLICK) {
        evCtrlChangeBox(static_cast<cControl::Message*>(nullptr));
        if ((mFlag & 1u) != 0) {
            setInputEvent(69u);
        }
    } else {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIShopItem::evCtrlSubWindow(cControl::Message* msg) {
    if (mpCtrlMatrix != nullptr) {
        isCatchMode();
    }
    return 0;
}

u32 uGUIShopItem::evCtrlCheckModeAll(cControl::Message* msg) {
    if (isCheckMode()) {
        setInputEvent(71u);
    } else {
        evCtrlCancel(static_cast<cControl::Message*>(nullptr));
    }
    return 0;
}

void uGUIShopItem::setDetailPos(const MtVector3& pos) {
    mDetailPos = pos;
    setPopupPos(POPUP_DETAIL, mDetailPos);
}

void uGUIShopItem::setDetailVisible(bool isVisible) {
    if (mpDetail == nullptr) {
        return;
    }
    mpDetail->mIsDraw = isVisible;
    if (!isVisible) {
        return;
    }
    mpDetail->reqRefresh();
    mIsSellWindowWakeup = false;
}

void uGUIShopItem::onFlag(u32 flag) {
    mFlag |= 1 << flag;
    if (flag == FLAG_CHANGE_BOX_OK) {
        setMouseTouchCtrl(true);
    }
}

__attribute__((weak)) void uGUIShopItem::offFlag(u32 flag) {
    DDON_STUB("uGUIShopItem::offFlag")
    /* stub */
}

bool uGUIShopItem::isFlag(u32 flag) {
    return ((mFlag >> (flag & 31u)) & 1u) != 0;
}

void uGUIShopItem::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 35u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 16u);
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

__attribute__((weak)) void uGUIShopItem::setupGuideBtn() {
    DDON_STUB("uGUIShopItem::setupGuideBtn")
    /* stub */
}

__attribute__((weak)) void uGUIShopItem::setGuideBtn() {
    DDON_STUB("uGUIShopItem::setGuideBtn")
    /* stub */
}

void uGUIShopItem::setWindowMouseOver() {
    cControl* t0 = mpCtrlButton;
    t0->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
}

MtObject* uGUIShopItem::MyDTI::newInstance() const {
    return new (16u) uGUIShopItem;
}

inline uGUIItemBase01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBase01::MyDTI uGUIItemBase01::DTI("uGUIItemBase01", &::uGUIUseItemBase::DTI, 4000ul, 0u, 1u);

inline uGUIItemBase01::cGUIItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBase01::cGUIItem::MyDTI uGUIItemBase01::cGUIItem::DTI("uGUIItemBase01::cGUIItem", &::MtObject::DTI, 448ul, 0u, 0u);

inline uGUIItem01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItem01::MyDTI uGUIItem01::DTI("uGUIItem01", &::uGUIItemBase01::DTI, 4272ul, 0u, 0u);

inline uGUIItemKeyItem01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemKeyItem01::MyDTI uGUIItemKeyItem01::DTI("uGUIItemKeyItem01", &::uGUIItemBase01::DTI, 4000ul, 0u, 0u);

inline uGUIShopItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShopItem::MyDTI uGUIShopItem::DTI("uGUIShopItem", &::uGUIItem01::DTI, 4304ul, 0u, 0u);

inline uGUIBazaarItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItem::MyDTI uGUIBazaarItem::DTI("uGUIBazaarItem", &::uGUIItemBase01::DTI, 4256ul, 0u, 0u);

inline uGUIBazaarStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarStorage::MyDTI uGUIBazaarStorage::DTI("uGUIBazaarStorage", &::uGUIBazaarItem::DTI, 4256ul, 0u, 0u);

template MtTypedArray<uGUIItemBase01::cGUIItem>::~MtTypedArray();

