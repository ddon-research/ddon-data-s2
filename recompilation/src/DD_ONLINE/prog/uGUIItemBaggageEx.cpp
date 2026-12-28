// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIItemBaggageEx.h"
#include "Protocol/PacketData/Item.h"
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
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "uGUIBase.h"
#include "uGUIItem01.h"
#include "uGUIPointer.h"
#include "uGUIPopBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIStorage.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const nItem::E_STORAGE_TYPE elf_guide_window_change_1f447c0[4] __asm__("_ZZN17uGUIItemBaggageEx18setGuideWindowSizeEvE19guide_window_change") __attribute__((visibility("hidden")));

inline uGUIItemBaggageEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBaggageEx::MyDTI uGUIItemBaggageEx::DTI("uGUIItemBaggageEx", &::uGUIStorage::DTI, 6720ul, 0u, 0u);

inline uGUIItemBaggageEx::cStorageData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBaggageEx::cStorageData::MyDTI uGUIItemBaggageEx::cStorageData::DTI("uGUIItemBaggageEx::cStorageData", &::cUIObject::DTI, 24ul, 0u, 0u);

MtObject* uGUIItemBaggageEx::MyDTI::newInstance() const {
    return new (16u) uGUIItemBaggageEx;
}

void* uGUIItemBaggageEx::operator new(size_t sz, u32 align) {
    return uGUIItemBaggageEx::getAllocator()->memAlloc(sz, align, uGUIItemBaggageEx::DTI.getID());
}

MtObject* uGUIItemBaggageEx::cStorageData::MyDTI::newInstance() const {
    return new (16u) uGUIItemBaggageEx::cStorageData;
}

void* uGUIItemBaggageEx::cStorageData::operator new(size_t sz, u32 align) {
    return uGUIItemBaggageEx::cStorageData::getAllocator()->memAlloc(sz, align, uGUIItemBaggageEx::cStorageData::DTI.getID());
}

uGUIItemBaggageEx::uGUIItemBaggageEx() {
    initialize();
}

uGUIItemBaggageEx::uGUIItemBaggageEx(const uGUIItemBaggageEx::START_STORAGE_DATA* pStorage) {
    if (pStorage == nullptr) {
        return;
    }
    initialize();
    mServerStorageType = mServerStorageTypeOld = pStorage->mStartStorageLeft;
    mShareUnitStartStorage = pStorage->mStartStorageRight;
    setStorageType(pStorage->mStartStorageLeft);
}

uGUIItemBaggageEx::uGUIItemBaggageEx(nItem::E_STORAGE_TYPE type) {
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mTblGuide[1].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[1].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[1].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[1].mIsIgnoreModifier = false;
    mTblGuide[1].mpKbdMsg = nullptr;
    mTblGuide[1].mpMsg = nullptr;
    mTblGuide[2].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[2].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[2].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[2].mIsIgnoreModifier = false;
    mTblGuide[2].mpKbdMsg = nullptr;
    mTblGuide[2].mpMsg = nullptr;
    mTblGuide[3].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[3].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[3].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[3].mIsIgnoreModifier = false;
    mTblGuide[3].mpKbdMsg = nullptr;
    mTblGuide[3].mpMsg = nullptr;
    mTblGuide[4].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[4].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[4].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[4].mIsIgnoreModifier = false;
    mTblGuide[4].mpKbdMsg = nullptr;
    mTblGuide[4].mpMsg = nullptr;
    mTblGuide[5].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[5].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[5].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[5].mIsIgnoreModifier = false;
    mTblGuide[5].mpKbdMsg = nullptr;
    mTblGuide[5].mpMsg = nullptr;
    mTblGuide[6].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[6].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[6].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[6].mIsIgnoreModifier = false;
    mTblGuide[6].mpKbdMsg = nullptr;
    mTblGuide[6].mpMsg = nullptr;
    mTblGuide[7].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_ERROR;
    mTblGuide[7].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[7].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[7].mIsIgnoreModifier = false;
    mTblGuide[7].mpKbdMsg = nullptr;
    mTblGuide[7].mpMsg = nullptr;
    mBaseF = mBaseF | 64u;
    mCtrlFocus = 1;
    mCtrlFocusOld = 1;
    memset(static_cast<void*>(&mTblGuideSTO[0]), 0, 280ul);
    mMenuStorageTo[4] = nItem::STORAGE_TYPE_INVALID;
    mMenuStorageTo[5] = nItem::STORAGE_TYPE_INVALID;
    mMenuStorageTo[2] = nItem::STORAGE_TYPE_INVALID;
    mMenuStorageTo[3] = nItem::STORAGE_TYPE_INVALID;
    mMenuStorageTo[0] = nItem::STORAGE_TYPE_INVALID;
    mMenuStorageTo[1] = nItem::STORAGE_TYPE_INVALID;
    mpCtrlStorage = nullptr;
    mPageTabNo = 0;
    mSwitch = 4;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_MAX;
    mStorageList.mAutoDelete = true;
    mShareUnitStartStorage = nItem::STORAGE_TYPE_INVALID;
    mGuideWindowSize = 0.0f;
    mIsStorageErrAnaunce[4] = false;
    mCategory = sItemManager::cItemBag::ITEM_CATEGORY_NONE;
    mIsStorageErrAnaunce[0] = false;
    mIsStorageErrAnaunce[1] = false;
    mIsStorageErrAnaunce[2] = false;
    mIsStorageErrAnaunce[3] = false;
    mServerStorageTypeOld = type;
    mServerStorageType = mServerStorageTypeOld;
    mCategory = sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
    mStorageType = sItemManager::getInstance()->getItemBagTypeToServer(type);
    sItemManager::cItemBag* t0 = sItemManager::getInstance()->setLinkItem(type);
    if (t0 == nullptr) {
        return;
    }
    mCategory = t0->convServerSlotType(type);
}

uGUIItemBaggageEx::~uGUIItemBaggageEx() {
}

void uGUIItemBaggageEx::setup() {
    uGUIStorage::setup();
    if (mIsEndLoadResource) {
        mpCtrlStorage = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
        if (mpCtrlStorage != nullptr) {
            mpCtrlStorage->setTabType(true);
            mpCtrlStorage->setTrgLoop(true);
            mpCtrlStorage->setMessageEvent(&uGUIItemBaggageEx::evCtrlStorage, nGUIExt::TRG_LB, nullptr);
            mpCtrlStorage->setMessageEvent(&uGUIItemBaggageEx::evCtrlStorage, nGUIExt::TRG_RB, nullptr);
            mpCtrlStorage->setFocus(false);
        }
        nItem::E_STORAGE_TYPE serverStorageType;
        if (mIsShareSameUnit) {
            uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
            serverStorageType = nItem::STORAGE_TYPE_INVALID;
            if (pUnit != nullptr) {
                serverStorageType = pUnit->getServerStorageType();
            }
        } else {
            serverStorageType = mShareUnitStartStorage;
        }
        createStorageList(serverStorageType);
        bool isWindowDefault = true;
        for (u32 i = 0; i < 4; i++) {
            if (mServerStorageType == ::elf_guide_window_change_1f447c0[i]) {
                isWindowDefault = false;
                break;
            }
        }
        if (isWindowDefault || getRowEx() >= 8) {
            mButtonGuide.setWidth(0.0f);
        } else {
            mButtonGuide.setWidth(mGuideWindowSize);
        }
        setupPullDown();
    }
}

u32 uGUIItemBaggageEx::evCtrlStorage(cControl::Message* msg) {
    if (mInputEventId != 0) {
        mpCtrlStorage->setCurrentPos(mpCtrlStorage->getOldPos(), false);
    } else {
        setInputEvent(79u);
    }
    return 0;
}

void uGUIItemBaggageEx::setupPullDown() {
    cGUIInstance* pPulldown = getInstance(68, false);
    cGUIInstance* pMaskPulldown = getInstance(72, false);
    cGUIInstance* pWindow = getInstance(70, false);
    cGUIInstance* pCursor = getInstance(76, false);
    cGUIInstance* pMaskPulldownList = getInstance(71, false);
    cGUIInstance* pMsgList = getInstance(69, false);
    cGUIInstance* pNullPullScrollId = getInstance(73, false);
    cGUIInstance* pNullScroll01Id = getInstance(74, false);
    cGUIInstance* pScrbar = getInstance(77, false);
    f32 uiWidth = getVariableInitParamS32FromId(16);
    s32 visibleSize = mStorageList.length();
    mStoragePullDown.setup(this, pPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, pMsgList, pNullPullScrollId, pNullScroll01Id, pScrbar, uiWidth, visibleSize);
    mpCtrlV->addMouseTouchList(mStoragePullDown.getInstance(), mStoragePullDown.getMouseOverObject(), 0, nullptr, 1, 1, -1);
}

void uGUIItemBaggageEx::kill() {
    this->uGUIStorage::kill();
}

void uGUIItemBaggageEx::moveInput() {
    this->uGUIItemBase01::moveInput();
    if (isWindowActive()) {
        mStoragePullDown.uGUIBase::cReferenceUIPullDown::setFocus(mCtrlFocus == 1);
        if (mStoragePullDown.mState != uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            mpCtrlStorage->setFocus(false);
        } else {
            mpCtrlStorage->setFocus(mCtrlFocus == 1);
        }
    } else {
        mStoragePullDown.uGUIBase::cReferenceUIPullDown::setFocus(false);
        mpCtrlStorage->setFocus(false);
    }
    mStoragePullDown.execute();
    mpCtrlStorage->execute();
    if (mServerStorageType != mServerStorageTypeOld) {
        setInputEvent(75u);
    }
}

void uGUIItemBaggageEx::moveEvent() {
    uGUIItemBase01::moveEvent();
    mStoragePullDown.moveEvent();
    switch (getInputEvent() - 75u) {
    case 2:
        mpCtrlV->setCurrentPos(0, false);
        setCtrlFocus(1);
    case 1:
        mStoragePullDown.setFocus(true);
        mStoragePullDown.wakeup();
        setFlowId(13);
        evCheckModeClear(nullptr);
        catchCancel(false);
        setExchangeCtrl(false);
        mpShareUnit->setExchangeCtrl(false);
        mpShareUnit->setFlowId(14);
        break;
    case 4:
    {
        s32 index = mpCtrlStorage->getCurrentPos();
        if (index < 0 || mStorageList.length() <= index) {
            break;
        }
        cStorageData* pData = mStorageList.at(index);
        if (pData != nullptr) {
            mServerStorageType = pData->mData.mStorageType;
            mStoragePullDown.setIdx(index);
        }
        if (!mIsShareSameUnit) {
            setFlowId(4);
        } else {
            setFlowId(2);
        }
        mpShareUnit->setFlowId(15);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        evCheckModeClear(nullptr);
        catchCancel(false);
    }
    case 0:
    {
        setStorageType(mServerStorageType);
        mServerStorageTypeOld = mServerStorageType;
        nItem::E_STORAGE_TYPE exclusionStorage = nItem::STORAGE_TYPE_INVALID;
        uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
        if (pUnit != nullptr) {
            exclusionStorage = pUnit->getServerStorageType();
        }
        createStorageList(exclusionStorage);
        mIsResetTab = true;
        mIsForceUpdate = true;
        changePullDown();
        break;
    }
    default:
        break;
    }
}

void uGUIItemBaggageEx::changePullDown() {
    mStoragePullDown.deleteMsgList();
    s32 index = 0;
    for (u32 i = 0; i < mStorageList.length(); i++) {
        cStorageData* pData = mStorageList.at(i);
        if (pData != nullptr) {
            mStoragePullDown.addMessage(getGMDMsg(pData->mData.mMsgIndex, 0), true);
            if (mServerStorageType == pData->mData.mStorageType) {
                index = i;
            }
        }
    }
    mStoragePullDown.setIdx(index);
    mStoragePullDown.setVisibleSize(mStorageList.length());
    cStorageData* pStorageData = getStorageData();
    if (pStorageData != nullptr) {
        mServerStorageType = pStorageData->mData.mStorageType;
    }
    mpCtrlStorage->setCurrentPos(index, false);
}

void uGUIItemBaggageEx::setFlowId(u32 flowId) {
    this->uGUIItemBase01::setFlowId(flowId);
    if (flowId != 15) {
        if (flowId == 14) {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBaggageEx::updateShareWaitPullDown);
        } else {
            if (flowId == 13) {
                mIsExeCtrl = false;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBaggageEx::updatePullDown);
            }
        }
    } else {
        mIsExeCtrl = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBaggageEx::updateSharePullDownChange);
    }
}

void uGUIItemBaggageEx::updatePullDown() {
    if (mStoragePullDown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
        if (mStoragePullDown.mCursorIdx > -1) {
            if (static_cast<unsigned int>(mStoragePullDown.mCursorIdx) < mStorageList.mLength) {
                if (mStorageList.mpArray[static_cast<unsigned int>(mStoragePullDown.mCursorIdx)] != nullptr) {
                    mServerStorageType = static_cast<cStorageData*>(mStorageList.mpArray[static_cast<unsigned int>(mStoragePullDown.mCursorIdx)])->mData.mStorageType;
                    mpCtrlStorage->setCurrentPos(mStoragePullDown.mCursorIdx, false);
                }
            }
        }
        setExchangeCtrl(true);
        if (mIsShareSameUnit) {
            setFlowId(2u);
        } else {
            setFlowId(4u);
        }
        mpShareUnit->setFlowId(15u);
    }
    mStoragePullDown.uGUIBase::cReferenceUIPullDown::update();
    settingItem(false, true);
}

void uGUIItemBaggageEx::updateShareWaitPullDown() {
    mStoragePullDown.uGUIBase::cReferenceUIPullDown::update();
    settingItem(false, true);
}

void uGUIItemBaggageEx::updateSharePullDownChange() {
    setExchangeCtrl(true);
    setFlowId(2u);
    uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
    if (pUnit != nullptr) {
        nItem::E_STORAGE_TYPE t1 = pUnit->getServerStorageType();
        createStorageListCore(t1);
        if (mpCtrlStorage != nullptr) {
            mpCtrlStorage->resetItemNum(static_cast<s32>(mStorageList.mLength), static_cast<const u32*>(nullptr), 0);
        }
        changePullDown();
        mStoragePullDown.uGUIBase::cReferenceUIPullDown::update();
        settingItem(false, true);
    } else {
        changePullDown();
        mStoragePullDown.uGUIBase::cReferenceUIPullDown::update();
        settingItem(false, true);
    }
}

void uGUIItemBaggageEx::refresh() {
    mItemList.deleteAll();
    loadItem();
    nItem::E_STORAGE_TYPE v0_0 = mServerStorageType;
    unsigned int i0_1 = 0;
    for (const nItem::E_STORAGE_TYPE* p0_2 = elf_guide_window_change_1f447c0; i0_1 <= 3u; i0_1 += 1u, p0_2 += 1) {
        if ((*p0_2) == v0_0) {
            if (getRowEx() <= 7) {
                mButtonGuide.mWidth = mGuideWindowSize;
                settingItemInit();
                return;
            } else {
                break;
            }
        }
    }
    mButtonGuide.mWidth = 0.0f;
    settingItemInit();
}

nItem::E_STORAGE_TYPE uGUIItemBaggageEx::getShareUnitServerStorageType() {
    uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
    if (pUnit != nullptr) {
        return pUnit->getServerStorageType();
    } else {
        return nItem::STORAGE_TYPE_INVALID;
    }
}

bool uGUIItemBaggageEx::isStorageErrAnounce(uGUIItemBaggageEx::ACCESS_TYPE accessType) {
    bool isResult = true;
    if (accessType < ACCESS_TYPE_NUM) {
        if (mIsShareSameUnit) {
            uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
            if (pUnit != nullptr) {
                isResult = pUnit->isStorageErrAnounce(accessType);
            }
        } else {
            isResult = mIsStorageErrAnaunce[accessType];
        }
    }
    return isResult;
}

void uGUIItemBaggageEx::evCancelFunc(cControl::Message* msg) {
    if (mCtrlFocus == 0) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            this->uGUIItemBase01::evCancelFunc(msg);
        } else {
            mpCtrlV->setCurrentPos(0, false);
            mCtrlFocus = 1;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        }
    } else {
        this->uGUIItemBase01::evCancelFunc(msg);
    }
}

u32 uGUIItemBaggageEx::evSubMenu(cControl::Message* msg) {
    uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
    nGUIItem::cItem* pItem = getSelectItem();
    if (pUnit != nullptr) {
        if (pItem != nullptr) {
            nItem::E_STORAGE_TYPE t1 = pUnit->getServerStorageType();
            if (static_cast<unsigned int>(t1) <= 13) {
                if (((8334u >> (t1 & 31)) & 1u) != 0) {
                    nItem::E_STORAGE_TYPE serverStorageType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, pItem->getItemParam()->getItemParam());
                    if (serverStorageType != nItem::STORAGE_TYPE_INVALID) {
                        pUnit->mServerStorageType = serverStorageType;
                    }
                }
            }
        }
    }
    return this->uGUIItemBase01::evSubMenu(msg);
}

u32 uGUIItemBaggageEx::evSendEx(MtObject* pCaller, MtObject* pData) {
    u32 b1_7;
    if (pData == nullptr) {
        b1_7 = 1;
    } else {
        const MtDTI& t0_ = pData->getDTI();
        MT_CTSTR t2 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0_;;) {
            const MT_CTSTR t3 = v0_0->mName;
            if (t2 != t3) {
                MtDTI* t4 = v0_0->mpParent;
                if (t4 != nullptr) {
                    v0_0 = t4;
                } else {
                    b1_7 = 1;
                    break;
                }
            } else {
                nItem::E_STORAGE_TYPE t5 = mToBag;
                u32 addLimit = 0;
                s32 errMsg = -1;
                s32 slotNo = -1;
                checkAddStackNum(t5, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
                u32 t7 = addLimit;
                if (t7 == 0) {
                    b1_7 = 1;
                } else {
                    nItem::E_STORAGE_TYPE t8 = mToBag;
                    nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                    p->mToBagType = t8;
                    nItem::E_STORAGE_TYPE t9 = mFromBag;
                    p->mBagType = t9;
                    s32 t10 = slotNo;
                    p->mLimitNum3 = t7;
                    p->mToSlotNo = (t10 <= 0) ? (-1) : t10;
                    _evSend(pCaller, pData, false, false);
                    b1_7 = 0;
                }
                break;
            }
        }
    }
    return b1_7;
}

u32 uGUIItemBaggageEx::evSendExMenu1(MtObject* pCaller, MtObject* pData) {
    nItem::E_STORAGE_TYPE t2 = mMenuStorageTo[0];
    mToBag = t2;
    nItem::E_STORAGE_TYPE t3 = mServerStorageType;
    mFromBag = t3;
    u32 b1_7;
    if (pData == nullptr) {
        b1_7 = 1;
    } else {
        const MtDTI& t0_ = pData->getDTI();
        MT_CTSTR t4 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0_;;) {
            const MT_CTSTR t5 = v0_0->mName;
            if (t4 != t5) {
                MtDTI* t6 = v0_0->mpParent;
                if (t6 != nullptr) {
                    v0_0 = t6;
                } else {
                    b1_7 = 1;
                    break;
                }
            } else {
                nItem::E_STORAGE_TYPE t7 = mToBag;
                u32 addLimit = 0;
                s32 errMsg = -1;
                s32 slotNo = -1;
                checkAddStackNum(t7, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
                u32 t9 = addLimit;
                if (t9 == 0) {
                    b1_7 = 1;
                } else {
                    nItem::E_STORAGE_TYPE t10 = mToBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(t10);
                    nItem::E_STORAGE_TYPE t11 = mFromBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(t11);
                    s32 t12 = slotNo;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 24) = t9;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 32) = static_cast<unsigned int>((t12 <= 0) ? (-1) : t12);
                    _evSend(pCaller, pData, false, false);
                    b1_7 = 0;
                }
                break;
            }
        }
    }
    return b1_7;
}

u32 uGUIItemBaggageEx::evSendExMenu2(MtObject* pCaller, MtObject* pData) {
    nItem::E_STORAGE_TYPE t2 = mMenuStorageTo[1];
    mToBag = t2;
    nItem::E_STORAGE_TYPE t3 = mServerStorageType;
    mFromBag = t3;
    u32 b1_7;
    if (pData == nullptr) {
        b1_7 = 1;
    } else {
        const MtDTI& t0_ = pData->getDTI();
        MT_CTSTR t4 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0_;;) {
            const MT_CTSTR t5 = v0_0->mName;
            if (t4 != t5) {
                MtDTI* t6 = v0_0->mpParent;
                if (t6 != nullptr) {
                    v0_0 = t6;
                } else {
                    b1_7 = 1;
                    break;
                }
            } else {
                nItem::E_STORAGE_TYPE t7 = mToBag;
                u32 addLimit = 0;
                s32 errMsg = -1;
                s32 slotNo = -1;
                checkAddStackNum(t7, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
                u32 t9 = addLimit;
                if (t9 == 0) {
                    b1_7 = 1;
                } else {
                    nItem::E_STORAGE_TYPE t10 = mToBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(t10);
                    nItem::E_STORAGE_TYPE t11 = mFromBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(t11);
                    s32 t12 = slotNo;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 24) = t9;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 32) = static_cast<unsigned int>((t12 <= 0) ? (-1) : t12);
                    _evSend(pCaller, pData, false, false);
                    b1_7 = 0;
                }
                break;
            }
        }
    }
    return b1_7;
}

u32 uGUIItemBaggageEx::evSendExMenu3(MtObject* pCaller, MtObject* pData) {
    nItem::E_STORAGE_TYPE t2 = mMenuStorageTo[2];
    mToBag = t2;
    nItem::E_STORAGE_TYPE t3 = mServerStorageType;
    mFromBag = t3;
    u32 b1_7;
    if (pData == nullptr) {
        b1_7 = 1;
    } else {
        const MtDTI& t0_ = pData->getDTI();
        MT_CTSTR t4 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0_;;) {
            const MT_CTSTR t5 = v0_0->mName;
            if (t4 != t5) {
                MtDTI* t6 = v0_0->mpParent;
                if (t6 != nullptr) {
                    v0_0 = t6;
                } else {
                    b1_7 = 1;
                    break;
                }
            } else {
                nItem::E_STORAGE_TYPE t7 = mToBag;
                u32 addLimit = 0;
                s32 errMsg = -1;
                s32 slotNo = -1;
                checkAddStackNum(t7, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
                u32 t9 = addLimit;
                if (t9 == 0) {
                    b1_7 = 1;
                } else {
                    nItem::E_STORAGE_TYPE t10 = mToBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(t10);
                    nItem::E_STORAGE_TYPE t11 = mFromBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(t11);
                    s32 t12 = slotNo;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 24) = t9;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 32) = static_cast<unsigned int>((t12 <= 0) ? (-1) : t12);
                    _evSend(pCaller, pData, false, false);
                    b1_7 = 0;
                }
                break;
            }
        }
    }
    return b1_7;
}

u32 uGUIItemBaggageEx::evSendExMenu4(MtObject* pCaller, MtObject* pData) {
    nItem::E_STORAGE_TYPE t2 = mMenuStorageTo[3];
    mToBag = t2;
    nItem::E_STORAGE_TYPE t3 = mServerStorageType;
    mFromBag = t3;
    u32 b1_7;
    if (pData == nullptr) {
        b1_7 = 1;
    } else {
        const MtDTI& t0_ = pData->getDTI();
        MT_CTSTR t4 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0_;;) {
            const MT_CTSTR t5 = v0_0->mName;
            if (t4 != t5) {
                MtDTI* t6 = v0_0->mpParent;
                if (t6 != nullptr) {
                    v0_0 = t6;
                } else {
                    b1_7 = 1;
                    break;
                }
            } else {
                nItem::E_STORAGE_TYPE t7 = mToBag;
                u32 addLimit = 0;
                s32 errMsg = -1;
                s32 slotNo = -1;
                checkAddStackNum(t7, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
                u32 t9 = addLimit;
                if (t9 == 0) {
                    b1_7 = 1;
                } else {
                    nItem::E_STORAGE_TYPE t10 = mToBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(t10);
                    nItem::E_STORAGE_TYPE t11 = mFromBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(t11);
                    s32 t12 = slotNo;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 24) = t9;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 32) = static_cast<unsigned int>((t12 <= 0) ? (-1) : t12);
                    _evSend(pCaller, pData, false, false);
                    b1_7 = 0;
                }
                break;
            }
        }
    }
    return b1_7;
}

u32 uGUIItemBaggageEx::evSendExMenu5(MtObject* pCaller, MtObject* pData) {
    nItem::E_STORAGE_TYPE t2 = mMenuStorageTo[4];
    mToBag = t2;
    nItem::E_STORAGE_TYPE t3 = mServerStorageType;
    mFromBag = t3;
    u32 b1_7;
    if (pData == nullptr) {
        b1_7 = 1;
    } else {
        const MtDTI& t0_ = pData->getDTI();
        MT_CTSTR t4 = nGUIItem::cItem::DTI.mName;
        for (const MtDTI* v0_0 = &t0_;;) {
            const MT_CTSTR t5 = v0_0->mName;
            if (t4 != t5) {
                MtDTI* t6 = v0_0->mpParent;
                if (t6 != nullptr) {
                    v0_0 = t6;
                } else {
                    b1_7 = 1;
                    break;
                }
            } else {
                nItem::E_STORAGE_TYPE t7 = mToBag;
                u32 addLimit = 0;
                s32 errMsg = -1;
                s32 slotNo = -1;
                checkAddStackNum(t7, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
                u32 t9 = addLimit;
                if (t9 == 0) {
                    b1_7 = 1;
                } else {
                    nItem::E_STORAGE_TYPE t10 = mToBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(t10);
                    nItem::E_STORAGE_TYPE t11 = mFromBag;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(t11);
                    s32 t12 = slotNo;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 24) = t9;
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 32) = static_cast<unsigned int>((t12 <= 0) ? (-1) : t12);
                    _evSend(pCaller, pData, false, false);
                    b1_7 = 0;
                }
                break;
            }
        }
    }
    return b1_7;
}

u32 uGUIItemBaggageEx::evSendNumEx(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = mToBag;
                p->mBagType = mFromBag;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendNumExMenu1(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[0];
    mFromBag = mServerStorageType;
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
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(mToBag);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(mFromBag);
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendNumExMenu2(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[1];
    mFromBag = mServerStorageType;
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
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(mToBag);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(mFromBag);
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendNumExMenu3(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[2];
    mFromBag = mServerStorageType;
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
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(mToBag);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(mFromBag);
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendNumExMenu4(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[3];
    mFromBag = mServerStorageType;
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
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(mToBag);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(mFromBag);
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendNumExMenu5(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[4];
    mFromBag = mServerStorageType;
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
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 84) = static_cast<unsigned int>(mToBag);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pData) + 80) = static_cast<unsigned int>(mFromBag);
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendsEx(MtObject* pCaller, MtObject* pData) {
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendsExMenu1(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[0];
    mFromBag = mServerStorageType;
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendsExMenu2(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[1];
    mFromBag = mServerStorageType;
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendsExMenu3(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[2];
    mFromBag = mServerStorageType;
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendsExMenu4(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[3];
    mFromBag = mServerStorageType;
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSendsExMenu5(MtObject* pCaller, MtObject* pData) {
    mToBag = mMenuStorageTo[4];
    mFromBag = mServerStorageType;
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBaggageEx::evSellsEx(MtObject* pCaller, MtObject* pData) {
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
                mFromBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mFromBag);
                mToBagGroup = sItemManager::getInstance()->getItemBagGroupeType(mToBag);
                evSell(pCaller, pData);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

__attribute__((weak)) u32 uGUIItemBaggageEx::evStorageDesignationCore(MtObject* pCaller, MtObject* pData, bool isNum) {
    DDON_STUB("uGUIItemBaggageEx::evStorageDesignationCore")
    return {};
}

u32 uGUIItemBaggageEx::evStorageDesignation(MtObject* pCaller, MtObject* pData) {
    evStorageDesignationCore(pCaller, pData, false);
    return 0;
}

u32 uGUIItemBaggageEx::evStorageDesignationNum(MtObject* pCaller, MtObject* pData) {
    evStorageDesignationCore(pCaller, pData, true);
    return 0;
}

void uGUIItemBaggageEx::loadItemEx() {
    nGUIItem::cLoadCategory loadCategory;
    loadCategory.fill(false);
    loadCategory.setEnableCategory(mCategory, true);
    mItemList.loadList(mStorageType, loadCategory, nGUIItem::cLoadOption(true, true, false, false), nGUIItem::cSwitchStorage(nItem::STORAGE_TYPE_INVALID, nItem::STORAGE_TYPE_INVALID));
    if (isCatchMode()) {
        nGUIItem::cItem pItem = static_cast<sGUIExt*>(sGUI::getInstance())->getSendItemData().mItem;
        setPutItem(&pItem, false);
    }
}

void uGUIItemBaggageEx::createVlistCtrl() {
    mpCtrlV = createControl<uGUIBase::cVerticalList>(2, nullptr, 1);
    mpCtrlV->setMessageEvent(&uGUIItemBaggageEx::evCtrlPullDownDecide, nGUIExt::TRG_DECIDE, nullptr);
    mpCtrlV->setMessageEvent(&uGUIItemBaggageEx::evCtrlPullDownDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    mpCtrlV->setMessageEvent(&uGUIItemBaggageEx::evCtrlChangeBox, nGUIExt::TRG_START, nullptr);
    mpCtrlV->setFocus(true);
}

u32 uGUIItemBaggageEx::evCtrlPullDownDecide(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        setInputEvent(77u);
    } else {
        setInputEvent(76u);
    }
    return 0;
}

u32 uGUIItemBaggageEx::evCtrlChangeBox(cControl::Message* msg) {
    return this->uGUIItemBase01::evCtrlChangeBox(msg);
}

void uGUIItemBaggageEx::setWindowMouseOver() {
    cControl* t0 = mpCtrlButton;
    t0->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
}

bool uGUIItemBaggageEx::exchangeStorageCatchItem() {
    sGUI* t0 = sGUI::getInstance();
    static_cast<sGUIExt*>(t0)->mSendItemParam.mTmpItem.mToBagType = getServerStorageType();
    return true;
}

bool uGUIItemBaggageEx::exchangeCatchItem(nItem::E_STORAGE_TYPE* pTargetType, nItem::E_STORAGE_TYPE* pBaseType) {
    *pTargetType = getServerStorageType();
    *pBaseType = getServerStorageType();
    return true;
}

void uGUIItemBaggageEx::updateInit() {
        uGUIStorage::updateInit();
    mStoragePullDown.deleteMsgList();
        s32 index = 0;
        for (u32 i = 0; i < mStorageList.length(); i++) {
            cStorageData* pData = mStorageList.at(i);
            if (pData != nullptr) {
                mStoragePullDown.addMessage(getGMDMsg(pData->mData.mMsgIndex, 0), true);
                if (mServerStorageType == pData->mData.mStorageType) {
                    index = i;
                }
            }
        }
        mStoragePullDown.setIdx(index);
        if (mpCtrlStorage != nullptr) {
            mpCtrlStorage->setCurrentPos(index, false);
        }
}

void uGUIItemBaggageEx::updateWait() {
    uGUIItemBase01::updateWait();
    mStoragePullDown.update();
    bool isAccess = true;
    nGpCourse::E_GP_COURSE_EFFECT courseEffect = nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND;
    u32 msgIdx = 306;
    cStorageData* pStorageData = getStorageData();
    ACCESS_TYPE accessType = ACCESS_TYPE_UNKNOWN;
    if (pStorageData != nullptr) {
        accessType = pStorageData->mData.mType;
    }
    switch (accessType) {
    case ACCESS_TYPE_EX_ACCOUNTING:
        isAccess = false;
        courseEffect = nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND;
        break;
    case ACCESS_TYPE_BAGGAGE_ACCOUNTIONG:
        isAccess = false;
        courseEffect = nGpCourse::GP_COURSE_EFFECT_BAGGAGE_RENTAL01;
        break;
    }
    if (!isAccess) {
        if (!sGame::getInstance()->isChargeEffect(courseEffect) && !isStorageErrAnounce(accessType)) {
            sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
            pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(pGUI->getMsgCommonDialog(), msgIdx), 1, nullptr, nullptr, 0, 0, true);
            setStorageErrAnounce(accessType, true);
        }
    }
}

void uGUIItemBaggageEx::updateMoveItem() {
    this->uGUIItemBase01::updateMoveItem();
    mStoragePullDown.uGUIBase::cReferenceUIPullDown::update();
}

void uGUIItemBaggageEx::updateExit() {
    mIsEndShareUnitUse = true;
    endShareUnit();
    end();
    sItemManager::getInstance()->sendSortData(true);
}

void uGUIItemBaggageEx::setTitle() {
    if (mIsShareSameUnit) {
        MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 52u);
        setTitleCore(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 53u));
    } else {
        MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 50u);
        setTitleCore(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 51u));
    }
}

void uGUIItemBaggageEx::setupGuideBtn() {
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemBaggageGuide[8] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(56, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(57, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_GRAB_ITEM, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 71), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 103), nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_R2)
    };
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData* pGuideTbl = tblItemBaggageGuide;
    for (u32 i = 0; i < 8; ++i) {
        mTblGuide[i].copy(pGuideTbl[i]);
    }
    mButtonGuide.setGuideTable(mTblGuide);
    cGUIInstance* pInst = getInstance(4, false);
    if (pInst) {
        cGUIObjPolygon* pObjL = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 3));
        cGUIObjPolygon* pObjC = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 4));
        cGUIObjPolygon* pObjR = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 5));
        if (pObjL && pObjC && pObjR) {
            mGuideWindowSize = pObjL->getSize().x + pObjC->getSize().x + pObjR->getSize().x;
        }
    }
}

void uGUIItemBaggageEx::setGuideBtn() {
    u32 bit = 0;
    if (isWindowActive()) {
        nGUIItem::cItem* pItem = getSelectItem();
        if (pItem != nullptr && pItem->getItemNo() != 0) {
            bit |= ITM_CHECK;
        }
        if (!isCatchMode()) {
            nGUIItem::cItem* pItem = getSelectItem();
            if (pItem != nullptr && pItem->getItemNo() != 0) {
                bit |= ITM_CATCH;
            }
        } else {
            bit = 0;
        }
        if (mStoragePullDown.mFocus) {
            bit = 0;
        } else if (mpShareUnit != nullptr) {
            if (isCheckMode()) {
                CHECK_MODE_STATE state = isCheckModeAll();
                if (state == CHECK_MODE_STATE_ALL_CLEAR) {
                    bit |= ITM_CHECK_ALL_CLEAR;
                } else if (state == CHECK_MODE_STATE_ALL) {
                    bit |= ITM_CHECK_ALL;
                }
            } else if (mIsShareSameUnit) {
                bit |= ITM_TRANS_LEFT;
            } else {
                bit |= ITM_TRANS_RIGHT;
            }
            uGUIPopDetail01* pDetail = nullptr;
            if (mIsShareSameUnit) {
                pDetail = mpShareUnit->getPopDetail();
            } else {
                pDetail = mpDetail;
            }
            if (pDetail != nullptr && pDetail->isVisible()) {
                if (pDetail->getMaxPageNum() > 1) {
                    bit |= ITM_CHG_INF;
                }
            }
        }
    }
    mButtonGuide.setDispBit(bit);
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIItemBaggageEx::getTab2Category() {
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        return mCategory;
    } else {
        return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
    }
}

bool uGUIItemBaggageEx::subMenuItemSpaceSetting(MtObject* p) {
    if ((p != nullptr) && p->isKindOf(uGUIPopCmd01::DTI)) {
        if (mpShareUnit != nullptr) {
            setExchangeCtrl(false);
            mpShareUnit->setExchangeCtrl(false);
            mpShareUnit->setFlowId(6u);
            static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
        }
        return true;
    }
    return false;
}

__attribute__((weak)) bool uGUIItemBaggageEx::subMenuItemSetting(MtObject* p) {
    DDON_STUB("uGUIItemBaggageEx::subMenuItemSetting")
    return {};
}

bool uGUIItemBaggageEx::subMenuItemsSetting(MtObject* p) {
    uGUIPopCmd01* pSubMenu;
    kindCast(pSubMenu, p);
    if (pSubMenu == nullptr) {
        return false;
    }
    uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
    uGUIPopBase::MODE mode = uGUIPopBase::MODE_DISABLE;
    uGUIPopBase::MODE onlineShopMenuMode = uGUIPopBase::MODE_DISABLE;
    s32 errMsg = -1;
    nGUIItem::cItem* pItem = getSelectItem();
    nGUIItem::cItem& tmpItem = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItem();
    nGUIItem::cItemList& tmpItemList = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItemList();
    if (mpShareUnit != nullptr && pUnit != nullptr) {
    bool isAccess = false;
    bool isSellOther = true;
    bool isSell = true;
    cStorageData* pStorageData = getStorageData();
    ACCESS_TYPE accessType = ACCESS_TYPE_UNKNOWN;
    if (pStorageData != nullptr) {
        accessType = pStorageData->mData.mType;
        getStorageAccessStatus(accessType, mode, onlineShopMenuMode, errMsg, isAccess, isSellOther);
    }
    pStorageData = pUnit->getStorageData();
    accessType = ACCESS_TYPE_UNKNOWN;
    if (pStorageData != nullptr) {
        accessType = pStorageData->mData.mType;
    }
    getStorageAccessStatus(accessType, mode, onlineShopMenuMode, errMsg, isAccess, isSell);
    tmpItem.copy(*pItem);
    tmpItem.setToSlotNo(-1);
    tmpItem.setLimitNumToStorage(0);
    tmpItem.setLimitNumToBag(0);
    setExchangeCtrl(false);
    mpShareUnit->setExchangeCtrl(false);
    mpShareUnit->setFlowId(6);
    if (!isAccess) {
        mode = uGUIPopBase::MODE_DISABLE;
    } else {
        MtTypedArray<nGUIItem::cItem> checkList(mItemList.getCheckItemList());
        checkAddListMaxNum(pUnit->getServerStorageType(), &checkList, &errMsg);
        mode = errMsg != -1 ? uGUIPopBase::MODE_DISABLE : uGUIPopBase::MODE_DEFAULT;
    }
    mFromBag = mServerStorageType;
    mToBag = pUnit->getServerStorageType();
    if (mIsShareSameUnit) {
        pSubMenu->addItem(this, getGMDMsg(54, 0), &uGUIItemBaggageEx::evSendsEx, &mItemList, mode, errMsg);
    } else {
        pSubMenu->addItem(this, getGMDMsg(55, 0), &uGUIItemBaggageEx::evSendsEx, &mItemList, mode, errMsg);
    }
    pSubMenu->addItem(this, getGMDMsg(67, 0), &uGUIItemBaggageEx::evStorageDesignation, &mItemList, uGUIPopBase::MODE_DEFAULT, -1);
    pSubMenu->addItem(this, getGMDMsg(48, 0), &uGUIItemBase01::evOnlineShop, nullptr, onlineShopMenuMode, -1);
    if (isSellOther) {
        pSubMenu->addItem(this, getGMDMsg(16, 0), &uGUIItemBaggageEx::evSellsEx, &mItemList, uGUIPopBase::MODE_DEFAULT, -1);
    }
    }
    return true;
}

u32 uGUIItemBaggageEx::getToggleType() {
    return 3;
}

u32 uGUIItemBaggageEx::getToggleSwitchMsg() {
    return 108;
}

uGUIItemBase01* uGUIItemBaggageEx::createShareUnit() {
    uGUIItemBaggageEx* pUnit = nullptr;
    if (mpShareUnit == nullptr) {
        pUnit = new (16u) uGUIItemBaggageEx(mShareUnitStartStorage);
        mpShareUnit = pUnit;
        if (pUnit != nullptr) {
            pUnit->mIsShareSameUnit = true;
        }
    }
    return pUnit;
}

u8 uGUIItemBaggageEx::getRowEx() {
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        u32 t0 = getItemDrawNum();
        u32 t1 = getItemDrawNum();
        if (t1 != ((t1 / 5u) * 5u)) {
            return static_cast<unsigned char>((t0 / 5u) + 1u);
        } else {
            return static_cast<unsigned char>(t0 / 5u);
        }
    } else {
        return 8;
    }
}

void uGUIItemBaggageEx::setShareUnitStorageChange(nGUIItem::cItem* pItem) {
    uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
    if (pUnit == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    nItem::E_STORAGE_TYPE t0 = pUnit->getServerStorageType();
    if (static_cast<unsigned int>(t0) <= 13) {
        if (((8334u >> (t0 & 31)) & 1u) != 0) {
            nItem::E_STORAGE_TYPE serverStorageType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, pItem->getItemParam()->getItemParam());
            pUnit->mServerStorageType = serverStorageType;
        }
    }
}

__attribute__((weak)) void uGUIItemBaggageEx::createStorageListCore(nItem::E_STORAGE_TYPE exclusionStorage) {
    DDON_STUB("uGUIItemBaggageEx::createStorageListCore")
    /* stub */
}

const MtDTI& uGUIItemBaggageEx::getDTI() const {
    return uGUIItemBaggageEx::DTI;
}

bool uGUIItemBaggageEx::isMatrixHeightLimitOver() {
    return true;
}

bool uGUIItemBaggageEx::getVListChange() {
    return true;
}

bool uGUIItemBaggageEx::isChangeRow() {
    return true;
}

bool uGUIItemBaggageEx::isUseBaggage() {
    return true;
}

const MtDTI& uGUIItemBaggageEx::cStorageData::getDTI() const {
    return uGUIItemBaggageEx::cStorageData::DTI;
}

template MtTypedArray<uGUIItemBaggageEx::cStorageData>::~MtTypedArray();

