// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIStorage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIItem01.h"
#include "uGUIPopDetail01.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIStorage::MyDTI uGUIStorage::DTI("uGUIStorage", &::uGUIItemBase01::DTI, 4464ul, 0u, 0u);

MtObject* uGUIStorage::MyDTI::newInstance() const {
    return new (16u) uGUIStorage;
}

uGUIStorage::uGUIStorage() : uGUIItemBase01(4) {
    orBaseF(BASEF_WINDOW);
    memset(&mTblGuideSTO[0], 0, sizeof(mTblGuideSTO));
    mPageTabNo = 0;
    mSwitch = SW_STORAGE;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
    mServerStorageType = mServerStorageTypeOld = nItem::STORAGE_TYPE_STORAGE_ALL;
    mIsBoxErrAna = false;
    mIsResetTab = false;
    mIsShareSameUnit = false;
}

uGUIStorage::~uGUIStorage() {
    if (mpShareUnit == nullptr) {
        return;
    }
    if (mIsShareSameUnit) {
        return;
    }
    mpShareUnit->kill();
    mpShareUnit = nullptr;
}

void uGUIStorage::setup() {
    uGUIItemBase01::setup();
    if (mIsEndLoadResource) {
        setRow(getRowEx());
        s32 tabNum = 10;
        mTab.setup(this, getInstance(24, false), tabNum, static_cast<f32>(getVariableInitParamS32FromId(6) * 10), uGUIBase::cReferenceUITab::ALIGN_LEFT);
        MT_CHAR temp_text[32];
        for (s32 i = 0; i < tabNum; ++i) {
            snprintf(temp_text, 32, "%d", i + 1);
            mTab.setTabMessage(i, temp_text);
        }
        mTab.setVisibleTabMax(getItemDrawNum() / 40);
        setTitle();
        mFromBag = nItem::STORAGE_TYPE_STORAGE_ALL;
        mToBag = nItem::STORAGE_TYPE_INVALID;
        setupToggleBtn();
        uGUIItemBase01* pUnit = createShareUnit();
        if (pUnit != nullptr) {
            sUnit::getInstance()->addBottom(LINE_19, pUnit, sUnitExt::GPT_UI_SUB);
            pUnit->setStopAllContol(true);
            pUnit->setShareUnit(this);
            pUnit->setOutsidePriority(10);
            pUnit->setDetailVisible(false);
            pUnit->setFocus(false);
            pUnit->setIsDetailCreate(false);
            pUnit->setUseEndShareUnit(false);
        }
        if (mpCtrlTab != nullptr) {
            mpCtrlTab->resetItemNum(mTab.getVisibleNum(), nullptr, 0);
            mTab.setupMouseTouchList(mpCtrlTab, -1);
        }
        setupGuideBtn();
        setDetailVisible(false);
        mIsResetTab = false;
    }
}

void uGUIStorage::loadItem() {
    loadItemEx();
    if (!mIsResetTab) {
        return;
    }
    u32 t0 = getItemDrawNum();
    if (t0 > 79u) {
        mTab.setVisibleTabMax(t0 / 40u);
    } else {
        mTab.setVisibleTabMax(0u);
    }
    mpCtrlTab->resetItemNum(static_cast<s32>(mTab.getVisibleNum()), static_cast<const u32*>(nullptr), 0);
    mTab.setupMouseTouchList(static_cast<cControl*>(mpCtrlTab), -1);
    mIsResetTab = false;
    mPageTabNo = 0;
}

void uGUIStorage::loadItemEx() {
    nGUIItem::cLoadCategory loadCategory;
    loadCategory.fill(false);
    loadCategory.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, true);
    mItemList.loadList(mStorageType, loadCategory, nGUIItem::cLoadOption(true, true, false, false), nGUIItem::cSwitchStorage(nItem::STORAGE_TYPE_INVALID, nItem::STORAGE_TYPE_INVALID));
    if (isCatchMode()) {
        nGUIItem::cItem pItem = static_cast<sGUIExt*>(sGUI::getInstance())->getSendItemData().mItem;
        setPutItem(&pItem, true);
    }
}

void uGUIStorage::kill() {
    this->uGUIItemBase01::kill();
    if (mpShareUnit == nullptr) {
        return;
    }
    if (mIsShareSameUnit) {
        return;
    }
    mpShareUnit->kill();
    mpShareUnit = nullptr;
}

void uGUIStorage::moveInput() {
    if (mIsExeCtrl) {
        mRefToggle.uGUIBase::cReferenceUIToggleBtn::setFocus(mCtrlFocus == 1);
        mRefToggle.uGUIBase::cReferenceUIToggleBtn::update();
        mRefToggle.execute();
    }
    this->uGUIItemBase01::moveInput();
}

void uGUIStorage::moveEvent() {
    this->uGUIItemBase01::moveEvent();
    if (!mRefToggle.isSwitch()) {
        return;
    }
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
        mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
        mServerStorageTypeOld = mServerStorageType;
        mServerStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
        mRefToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 80u));
        mIsResetTab = true;
        mIsForceUpdate = true;
    } else {
        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
            mStorageType = nCharacterData::ITEM_BAG_TYPE_EX_STORAGE;
            mServerStorageTypeOld = mServerStorageType;
            mServerStorageType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
            mRefToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 79u));
            if (!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
                if (!mIsBoxErrAna) {
                    sGUI* t0 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 306u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    mIsBoxErrAna = true;
                    mIsResetTab = true;
                    mIsForceUpdate = true;
                } else {
                    mIsResetTab = true;
                    mIsForceUpdate = true;
                }
            } else {
                mIsResetTab = true;
                mIsForceUpdate = true;
            }
        } else {
            mIsResetTab = true;
            mIsForceUpdate = true;
        }
    }
}

void uGUIStorage::move() {
    static_cast<sGUIExt*>(sGUI::getInstance())->reqGUITmpFlag(sGUIExt::GUITMP_FLAG_CAMERA_ZRESET_OFF);
    
    if (mpShareUnit != nullptr) {
        u32 num = 0;
        for (u32 i = 0; i < mItemList.size(getTab2Category()); i++) {
            nGUIItem::cItem* pItem = mItemList.getItem(getTab2Category(), i);
            if (pItem != nullptr && pItem->isSelect()) {
                num++;
            }
        }
        mpShareUnit->setSendCount(num);
        mpShareUnit->setPopupPos(POPUP_SUB, cGUIUtility::toVector3(getInstanceScreenPos(mData.mpINST_Null_detail01, getPos())));
    }
    
    uGUIItemBase01::move();
    
    if (mpDetail != nullptr) {
        cGUIInstNull* pNull = mData.mpINST_Null_detail00;
        mpDetail->setPos(cGUIUtility::toVector3(getInstanceScreenPos(pNull, getPos())));
    }
    
    setGuideBtn();
    
    if (mpCtrlTab != nullptr && isChangeRow()) {
        s32 rowNum = getItemDrawNum() / 5;
        if (rowNum > 8) {
            setRow(8);
            return;
        }
        setRow(rowNum + (getItemDrawNum() % 5 != 0 ? 1 : 0));
    }
}

void uGUIStorage::adjustScale() {
    uGUIItemBase01::adjustScale();
    if (mpShareUnit != nullptr && !mIsShareSameUnit) {
        MtVector3 pos(getInstancePositionRoot(mData.mpINST_Null_itemwindow, nullptr));
        mpShareUnit->setPos(pos);
    }
}

u32 uGUIStorage::evCtrlCatch(cControl::Message* msg) {
    uGUIItemBase01::evCtrlCatch(msg);
    if (!isCatchMode()) {
        nGUIItem::cItem* pItem = getSelectItem();
        if (pItem == nullptr || !pItem->isEnableData()) {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr && pUnit->isCheckMode()) {
                pUnit->evCheckModeClear(nullptr);
            }
            return 0;
        }
        if (mpShareUnit != nullptr) {
            // workaround
            nGUIItem::cItem& tmpItem = reinterpret_cast<sGUIExt::stSendItemParam&>(
                reinterpret_cast<u8*>(sGUI::getInstance())[0x368]).mTmpItem;
            tmpItem.copy(*pItem);
            setShareUnitStorageChange(pItem);
        }
    }
    evCatch(nullptr, nullptr);
    return 0;
}

u32 uGUIStorage::evCtrlDecide(cControl::Message* msg) {
    this->uGUIItemBase01::evCtrlDecide(msg);
    return 0;
}

u32 uGUIStorage::evCtrlToggle(cControl::Message* msg) {
    if (mRefToggle.mValueForbid == 2) {
        if (msg != nullptr) {
            msg->changeSE = 2;
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                }
            }
            if (isCheckMode()) {
                evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
            return evCtrlcReferenceUIToggleBtnSwitch(msg);
        } else {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                }
            }
            if (isCheckMode()) {
                evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
            return evCtrlcReferenceUIToggleBtnSwitch(msg);
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 20;
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                }
            }
            if (isCheckMode()) {
                evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
            return evCtrlcReferenceUIToggleBtnSwitch(msg);
        } else {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                }
            }
            if (isCheckMode()) {
                evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
            return evCtrlcReferenceUIToggleBtnSwitch(msg);
        }
    }
}

void uGUIStorage::updateInit() {
    this->uGUIItemBase01::updateInit();
    setFlowId(1u);
    if (mpShareUnit != nullptr) {
        if (!mIsShareSameUnit) {
            if (mpShareUnit->getFlowId() > 1u) {
                setWindowActive(true);
                setFlowId(2u);
            }
        } else {
            setFlowId(2u);
        }
    } else {
        setWindowActive(true);
        setFlowId(2u);
    }
}

void uGUIStorage::updateDetail() {
    if (mpDetail != nullptr) {
        if (isFocus()) {
            sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
            nGUIItem::cItem* t1 = mItemList.getItem(t0, static_cast<u32>(getSelectIdx()));
            mpDetail->setItemParam(t1, nCharacterData::EQUIP_SLOT_TYPE_START);
            mpDetail->mpOwner = static_cast<uGUIBase*>(this);
        } else {
            uGUIUseItemBase* v0_9 = mpShareUnit;
            if (v0_9 != nullptr) {
                const MtDTI& t2 = v0_9->getDTI();
                MT_CTSTR v0_1 = uGUIItemBase01::DTI.mName;
                for (const MtDTI* v0_0 = &t2;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        uGUIPopDetail01* t3 = mpDetail;
                        t3->setItemParam(static_cast<uGUIItemBase01*>(v0_9)->getSelectItem(), nCharacterData::EQUIP_SLOT_TYPE_START);
                        mpDetail->mpOwner = static_cast<uGUIBase*>(v0_9);
                        return;
                    }
                }
            }
        }
    }
}

void uGUIStorage::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 34u);
    setTitleCore(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u));
}

void uGUIStorage::setupGuideBtn() {
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblSTOGuide[7] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_Y, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 72), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_GRAB_ITEM, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 71), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 103), nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE),
    };
    for (u32 i = 0; i < 7; i++) {
        mTblGuideSTO[i].copy(tblSTOGuide[i]);
    }
    mButtonGuide.setGuideTable(mTblGuideSTO);
    mButtonGuide.setWidth(0.0f);
}

void uGUIStorage::setGuideBtn() {
    u32 bit = 0;
    if (isWindowActive()) {
        nGUIItem::cItem* pItem = getSelectItem();
        if (pItem != nullptr && pItem->getItemNo() != 0 && pItem->isEnableData()) {
            bit = isCatchMode() ? 0u : 17u;
            if (mRefToggle.mFocus && mRefToggle.mIsEnable) {
                bit = 64;
            } else if (isCheckMode()) {
                CHECK_MODE_STATE state = isCheckModeAll();
                if (state == 1) {
                    bit |= 4;
                } else if (state == 2) {
                    bit |= 8;
                }
            } else {
                bit |= 2;
            }
            if (mpDetail != nullptr && mpDetail->isVisible() && static_cast<s32>(mpDetail->mRefPageDot.getDispPageNum()) > 1) {
                bit |= 32;
            }
        } else if (mRefToggle.mFocus && mRefToggle.mIsEnable) {
            bit = 64;
        } else if (isCheckMode()) {
            CHECK_MODE_STATE state = isCheckModeAll();
            if (state == 2) {
                bit = 8;
            } else {
                bit = state == 1 ? 4u : 0u;
            }
        } else {
            bit = 2;
        }
    }
    mButtonGuide.setDispBit(bit);
}

void uGUIStorage::setWindowMouseOver() {
    cControl* t0 = mpCtrlButton;
    t0->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
}

u32 uGUIStorage::getToggleSwitchMsg() {
    return 80;
}

uGUIItemBase01* uGUIStorage::createShareUnit() {
    uGUIItem01* pUnit = new (16u) uGUIItem01(0u);
    mpShareUnit = pUnit;
    mIsShareSameUnit = false;
    return pUnit;
}

u8 uGUIStorage::getRowEx() {
    return 8;
}

void uGUIStorage::setShareUnitStorageChange(nGUIItem::cItem* pItem) {
    sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    uGUIItemBase01* pUnit;
    kindCast(pUnit, mpShareUnit);
    if (pItemBag != nullptr && pUnit != nullptr && pItem != nullptr) {
        if (pUnit->getDTI() == uGUIItem01::DTI) {
            pUnit->setTabIdx(getCategory2TabIdx(pItemBag->getStorageCategotyToItemCategory(pItem->getItemParam()->getItemCategory())));
        }
    }
}

const MtDTI& uGUIStorage::getDTI() const {
    return uGUIStorage::DTI;
}

bool uGUIStorage::isMatrixHeightLimitOver() {
    return true;
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIStorage::getTab2Category() {
    return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
}

bool uGUIStorage::isChangeRow() {
    return false;
}

u32 uGUIStorage::getToggleType() {
    return 2;
}

