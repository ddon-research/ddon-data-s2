// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIUseItemBase.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Stage.h"
#include "cControl.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopListDialog.h"
#include "uGUIPopNumber01.h"
#include "uGUIShopBuy.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MtVector3 elf_DefaultPopNumberPos_25b5710 __asm__("_ZL19DefaultPopNumberPos") __attribute__((visibility("hidden")));

static const MtVector3 DefaultPopNumberPos(540.0f, 240.0f, 0.0f);

MtObject* uGUIUseItemBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIUseItemBase::cGetItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIUseItemBase::cGetItemInfo;
}

void uGUIUseItemBase::cGetItemInfo::operator delete(void* p_addr) {
    uGUIUseItemBase::cGetItemInfo::getAllocator()->memFree(p_addr);
}

MtObject* uGUIUseItemBase::cEquipInfo::MyDTI::newInstance() const {
    return new (16u) uGUIUseItemBase::cEquipInfo;
}

uGUIUseItemBase::uGUIUseItemBase(u32 initFlags) : uGUIsMenuBase(initFlags, false) {
    mpDetail = nullptr;
    mpUnitPopNumber = nullptr;
    mpUnitPopCmd = nullptr;
    mpUnitPopCmd2 = nullptr;
    mpShareUnit = nullptr;
    mIsEndShareUnitUse = true;
    mpUnitPopBuy = nullptr;
    mpWaitPopBase = nullptr;
    mpUnitSystemMsg = nullptr;
    mpUnitPopList = nullptr;
    mEndMode = false;
    mPickType = 0u;
    mIsShopExecute = false;
    mIsForceUpdate = false;
    mDetailVisible = static_cast<sGUIExt*>(sGUI::getInstance())->isItemDetailVisibleDetail();
    mpGatheringData = nullptr;
    mFocus = true;
    mFromBagGroup = nItem::STORAGE_TYPE_INVALID;
    mToBagGroup = nItem::STORAGE_TYPE_INVALID;
    mFromBag = nItem::STORAGE_TYPE_INVALID;
    mToBag = nItem::STORAGE_TYPE_INVALID;
    mSendCount = 0;
    mIsExeCtrl = false;
    mOutsidePriorty = 11u;
    mFlowId = FLOW_NONE;
    mIsCatchTrg = false;
    mListDialog.setAutoDelete(false);
    orBaseF(BASEF_USE_ITEM_INFO);
}

uGUIUseItemBase::~uGUIUseItemBase() {
    if (mIsEndShareUnitUse) {
        if (mpShareUnit != nullptr) {
            mpShareUnit->setFlowId(10u);
            mpShareUnit->mEndMode = true;
            mIsEndShareUnitUse = false;
        }
    }
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpUnitPopNumber != nullptr) {
        mpUnitPopNumber->kill();
        mpUnitPopNumber = nullptr;
    }
    if (mpUnitPopCmd != nullptr) {
        mpUnitPopCmd->kill();
        mpUnitPopCmd = nullptr;
    }
    if (mpUnitPopCmd2 != nullptr) {
        mpUnitPopCmd2->kill();
        mpUnitPopCmd2 = nullptr;
    }
    if (mpUnitPopBuy != nullptr) {
        mpUnitPopBuy->kill();
        mpUnitPopBuy = nullptr;
    }
    if (mpUnitSystemMsg != nullptr) {
        mpUnitSystemMsg->kill();
        mpUnitSystemMsg = nullptr;
    }
    if (mpUnitPopList != nullptr) {
        mpUnitPopList->kill();
        mpUnitPopList = nullptr;
    }
    if (mpWaitPopBase != nullptr) {
        mpWaitPopBase->kill();
        mpWaitPopBase = nullptr;
    }
}

__attribute__((weak)) void uGUIUseItemBase::endShareUnit() {
    if (!mIsEndShareUnitUse) {
        return;
    }
    if (mpShareUnit == nullptr) {
        return;
    }
    mpShareUnit->setFlowId(10u);
    mpShareUnit->mEndMode = true;
    mIsEndShareUnitUse = false;
}

void uGUIUseItemBase::setup() {
    this->uGUIBase::setup();
}

void uGUIUseItemBase::kill() {
    this->uGUIBase::kill();
}

void uGUIUseItemBase::move() {
    if (mEndMode) {
        setStopAllContol(true);
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        setFlowId(10u);
        this->uGUIsMenuBase::move();
    } else {
        this->uGUIsMenuBase::move();
    }
}

void uGUIUseItemBase::updatePtr() {
    if (mpDetail != nullptr) {
        if (!mpDetail->isEnable()) {
            mpDetail = nullptr;
        }
    }
    if (mpShareUnit != nullptr) {
        if (!mpShareUnit->isEnable()) {
            mpShareUnit = nullptr;
        }
    }
    if (mpUnitPopNumber != nullptr) {
        if (!mpUnitPopNumber->isEnable()) {
            mpUnitPopNumber = nullptr;
        }
    }
    if (mpUnitPopCmd != nullptr) {
        if (!mpUnitPopCmd->isEnable()) {
            mpUnitPopCmd = nullptr;
        }
    }
    if (mpUnitPopCmd2 != nullptr) {
        if (!mpUnitPopCmd2->isEnable()) {
            mpUnitPopCmd2 = nullptr;
        }
    }
    if (mpUnitSystemMsg != nullptr) {
        if (!mpUnitSystemMsg->isEnable()) {
            mpUnitSystemMsg = nullptr;
        }
    }
    if (mpUnitPopList != nullptr) {
        if (!mpUnitPopList->isEnable()) {
            mpUnitPopList = nullptr;
        }
    }
    if (mpUnitPopBuy != nullptr) {
        if (!mpUnitPopBuy->isEnable()) {
            mpUnitPopBuy = nullptr;
        }
    }
    if (mpWaitPopBase != nullptr) {
        if (!mpWaitPopBase->isEnable()) {
            mpWaitPopBase = nullptr;
        }
    }
}

void uGUIUseItemBase::adjustScale() {
    this->uGUIBase::adjustScale();
    if (mpUnitPopNumber == nullptr) {
        return;
    }
    if (mPopupInfos.elems[3].mPosEnable) {
        f32 t0 = mPopupInfos.elems[3].mPos.y;
        f32 t1 = mPopupInfos.elems[3].mPos.z;
        mpUnitPopNumber->mPos.x = mPopupInfos.elems[3].mPos.x;
        mpUnitPopNumber->mPos.y = t0;
        mpUnitPopNumber->mPos.z = t1;
        mpUnitPopNumber->mPos.pad_ = 0.0f;
    } else {
        f32 t2 = getScaleForDefaultResolution(1.0f);
        const f32 t3 = elf_DefaultPopNumberPos_25b5710.y;
        const f32 t4 = elf_DefaultPopNumberPos_25b5710.z;
        mpUnitPopNumber->mPos.x = elf_DefaultPopNumberPos_25b5710.x * t2;
        mpUnitPopNumber->mPos.y = t3 * t2;
        mpUnitPopNumber->mPos.z = t4 * t2;
        mpUnitPopNumber->mPos.pad_ = 0.0f;
    }
}

void uGUIUseItemBase::releaseGlobalItem(bool isItemInit) {
    static_cast<sGUIExt*>(sGUI::getInstance())->releasePointerItem();
    static_cast<sGUIExt*>(sGUI::getInstance())->resetSendItemParameter(isItemInit);
}

bool uGUIUseItemBase::isCatchMode() {
    constexpr u32 t1 = 0x368;
    
    // workaround
    return static_cast<sGUIExt*>(sGUI::getInstance())->getSendItemUnit() != nullptr &&
           reinterpret_cast<sGUIExt::stSendItemParam*>(reinterpret_cast<u8*>(sGUI::getInstance()) + t1)->mItem.isEnableData();
}

void uGUIUseItemBase::updateWaitPopup() {
    if (mpUnitPopBuy != nullptr) {
        if (mIsShopExecute) {
            if (!mpUnitPopBuy->isActive()) {
                mIsShopExecute = false;
                setFlowId(4u);
            }
            return;
        }
    }
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    if (mpWaitPopBase != nullptr) {
        if (mpWaitPopBase->mResult != RESULT_EXIT) {
            return;
        } else {
            const MtDTI& t0 = mpWaitPopBase->getDTI();
            v0_1 = uGUIPopListDialog::DTI.mName;
            v0_0 = &t0;
        }
    } else {
        setFlowId(4u);
        return;
    }
    const MtDTI* v1_0;
    MT_CTSTR v1_1;
    for (;;) {
        if (v0_1 == v0_0->mName) {
            mpWaitPopBase->mEndType = 0;
            setFlowId(4u);
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                const MtDTI& t1 = mpWaitPopBase->getDTI();
                v1_1 = uGUISystemMsg::DTI.mName;
                v1_0 = &t1;
                break;
            }
        }
    }
    for (;;) {
        if (v1_1 != v1_0->mName) {
            if (v1_0->mpParent == nullptr) {
                setFlowId(4u);
                return;
            } else {
                v1_0 = v1_0->mpParent;
            }
        } else {
            break;
        }
    }
    mpWaitPopBase->mEndType = 0;
    setFlowId(4u);
}

bool uGUIUseItemBase::isEndPopup() {
    if (mpUnitPopBuy != nullptr && mIsShopExecute) {
        if (mpUnitPopBuy->isActive()) {
            return false;
        }
        mIsShopExecute = false;
        return true;
    }
    if (mpWaitPopBase == nullptr) {
        return true;
    }
    if (mpWaitPopBase->getResult() == RESULT_EXIT) {
        if (mpWaitPopBase->getDTI() == uGUIPopListDialog::DTI || mpWaitPopBase->getDTI() == uGUISystemMsg::DTI) {
            mpWaitPopBase->setEndType(ENDTYPE_KILL);
        }
        return true;
    }
    return false;
}

u32 uGUIUseItemBase::callbackUseItem(MtObject* pCaller, MtObject* pData) {
    if (pData != nullptr) {
        if (!pData->isKindOf(nGUIItem::cItem::DTI)) {
            return 1;
        } else {
            nGUIItem::RET_TYPE type = static_cast<nGUIItem::cItem*>(pData)->use();
            if (type != nGUIItem::RET_TYPE_ERROR) {
                setFlowId(8u);
                return static_cast<u32>(type);
            } else {
                return 1;
            }
        }
    } else {
        return 1;
    }
}

u32 uGUIUseItemBase::callbackThrowItem(MtObject* pCaller, MtObject* pData) {
    nGUIItem::cItem* p;
    kindCast(p, pData);
    if (p == nullptr) {
        return 1;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl != nullptr) {
        pPl->requestThrowItem(p->getItemParam() != nullptr ? p->getItemParam()->getItemNo() : p->getItemNo(), p->getUID());
    }
    setFlowId(10);
    return 0;
}

u32 uGUIUseItemBase::callbackPopDiscardItemNum(MtObject* pCaller, MtObject* pData) {
    u32 b2_8;
    if (pData == nullptr) {
        b2_8 = 1;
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
                if (mpUnitPopNumber != nullptr) {
                    mpUnitPopNumber->kill();
                    mpUnitPopNumber = nullptr;
                }
                uGUIPopNumber01* t1 = new (16u) uGUIPopNumber01;
                if ((mpUnitPopNumber = t1) == nullptr) {
                    b2_8 = 1;
                } else {
                    nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                    u16 t2 = p->getItemParam()->mItemParam.mItemNum_Guard;
                    t1->mMaxNum = t2;
                    t1->mNum = t2;
                    t1->mEndType = 0;
                    t1->_setFunc(static_cast<uGUIBase*>(this), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIUseItemBase::callbackPopItemList), pData);
                    mpUnitPopNumber->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    cGUIUtility::addChildUnit(static_cast<uGUIBase*>(this), static_cast<uGUIBase*>(mpUnitPopNumber));
                    mpUnitPopNumber->setSleepUnit(static_cast<uGUIBase*>(this));
                    mpWaitPopBase = static_cast<uGUIBase*>(mpUnitPopNumber);
                    setFlowId(5u);
                    b2_8 = 0;
                }
                return b2_8;
            }
        }
        b2_8 = 1;
    }
    return b2_8;
}

u32 uGUIUseItemBase::callbackPopDiscardItemList(MtObject* pCaller, MtObject* pData) {
    nGUIItem::cItemList* p;
    kindCast(p, pData);
    if (p == nullptr) {
        return 1;
    }
    if (mpUnitPopList != nullptr) {
        mpUnitPopList->kill();
        mpUnitPopList = nullptr;
    }
    mpUnitPopList = new (16u) uGUIPopListDialog();
    if (mpUnitPopList == nullptr) {
        return 0;
    }
        mpUnitPopList->setFunc(this, &uGUIUseItemBase::_callbackDiscardItems, pData);
        MtTypedArray<cItemParam> list;
        list.setAutoDelete(true);
        for (u32 i = 0; i < p->getCheckItemList().length(); i++) {
            cItemParam* pItemParam = new (16u) cItemParam();
            if (pItemParam == nullptr) {
                return 1;
            }
            nGUIItem::cItem* pParam = p->getCheckItemList().at(i);
            if (pParam == nullptr) {
                return 1;
            }
            pItemParam->copyParam(pParam->getItemParam());
            pItemParam->setItemNum(pParam->getNum());
            list.add(pItemParam);
        }
        mpUnitPopList->setItemList(list);
        mpUnitPopList->setBasePointerPriority(getNextBasePointerPriority(), 0);
        mpUnitPopList->setEndType(0);
        mpUnitPopList->setDefaultPos();
        cGUIUtility::addChildUnit(this, mpUnitPopList);
        mpWaitPopBase = mpUnitPopList;
        setFlowId(FLOW_WAIT_POPUP);
    return 0;
}

u32 uGUIUseItemBase::_callbackDiscardItem(MtObject* pCaller, MtObject* pData) {
    if (pData != nullptr) {
        if (pData->isKindOf(uGUIUseItemBase::cGetItemInfo::DTI)) {
            cGetItemInfo* pInfo = static_cast<cGetItemInfo*>(pData);
            nGUIItem::cItem* pItem = static_cast<nGUIItem::cItem*>(pInfo->mpParam);
            if (pItem != nullptr) {
                if (pItem->isKindOf(nGUIItem::cItem::DTI)) {
                    nGUIItem::RET_TYPE type = pItem->discard(pInfo->mNum);
                    if (type != nGUIItem::RET_TYPE_ERROR) {
                        setFlowId(8u);
                        return static_cast<u32>(type);
                    }
                }
            }
        }
    }
    return 1;
}

u32 uGUIUseItemBase::_callbackDiscardItems(MtObject* pCaller, MtObject* pData) {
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
                if (static_cast<nGUIItem::cItemList*>(pData)->discard(mFromBagGroup, mToBagGroup) == nGUIItem::RET_TYPE_ERROR) {
                    b2_7 = 1;
                } else {
                    mItemList.mWaitFlag = 2;
                    setFlowId(8u);
                    if (mpShareUnit != nullptr) {
                        mpShareUnit->mItemList.mWaitFlag = mItemList.getWaitFlag();
                        mpShareUnit->setFlowId(8u);
                    }
                    b2_7 = 3;
                }
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIUseItemBase::callbackGetItem(MtObject* pCaller, MtObject* pData, bool isUseNumbox, bool isAllNum) {
    u32 retType = 1;
    nGUIItem::cItem* p;
    kindCast(p, pData);
    if (p != nullptr) {
        if (mpUnitPopNumber != nullptr) {
            mpUnitPopNumber->kill();
            mpUnitPopNumber = nullptr;
        }
        if (isUseNumbox) {
            mpUnitPopNumber = new (16u) uGUIPopNumber01();
            if (mpUnitPopNumber != nullptr) {
                mpUnitPopNumber->setPos(mPopupInfos[3].mPos);
                mpUnitPopNumber->setSleepUnit(static_cast<uGUIBase*>(pCaller));
                u32 addNum = 0;
                sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(p->getToBagType());
                retType = 0;
                if (pBag != nullptr) {
                    addNum = pBag->getItemAddMaxNum(p->getItemNo());
                }
                uGUIPopNumber01* popup = mpUnitPopNumber;
                u32 t0 = p->getNum();
                popup->setMaxNum(addNum < t0 ? addNum : t0);
                mpUnitPopNumber->setFunc(this, &uGUIUseItemBase::_callbackGetItem, p);
                mpUnitPopNumber->setBasePointerPriority(getNextBasePointerPriority(), 0);
                sUnit::getInstance()->addBottom(LINE_19, mpUnitPopNumber, sUnitExt::GPT_UI_SUB);
            }
        } else {
            cGetItemInfo info;
            info.mpParam = p;
            if (isAllNum) {
                info.mNum = p->getNum();
            } else {
                info.mNum = p->getLimitNum();
            }
            retType = _callbackGetItem(this, &info);
        }
    }
    return retType;
}

u32 uGUIUseItemBase::_callbackGetItem(MtObject* pCaller, MtObject* pData) {
    if (pData == nullptr) {
        return 1;
    }
    cGetItemInfo* pInfo;
    kindCast(pInfo, pData);
    if (pInfo == nullptr) {
        return 1;
    }
    nGUIItem::cItem* pItem;
    kindCast(pItem, pInfo->mpParam);
    if (pItem == nullptr) {
        return 1;
    }
    uGUIPopNumber01* pUnit;
    if (pCaller->getDTI() == uGUIPopNumber01::DTI) {
        kindCast(pUnit, pCaller);
        if (pUnit == nullptr) {
            return 1;
        }
        pUnit->setFlowId(uGUIPopNumber01::FLOW_ID_EXIT);
    }
    nGUIItem::RET_TYPE type = pItem->sendItem(pItem->getBagType(), pItem->getToBagType(), pInfo->mNum, pItem->getToSlotNo());
    if (type == nGUIItem::RET_TYPE_ERROR) {
        return 1;
    }
    setWaitServer(4);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setWaitServer(mItemList.getWaitFlag());
    }
    return 3;
}

u32 uGUIUseItemBase::callbackGetItems(MtObject* pCaller, MtObject* pData) {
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
                if (static_cast<nGUIItem::cItemList*>(pData)->sendItems(mFromBagGroup, mToBagGroup) == nGUIItem::RET_TYPE_ERROR) {
                    b2_7 = 1;
                } else {
                    mItemList.mWaitFlag = 4;
                    setFlowId(8u);
                    if (mpShareUnit != nullptr) {
                        mpShareUnit->mItemList.mWaitFlag = mItemList.getWaitFlag();
                        mpShareUnit->setFlowId(8u);
                    }
                    b2_7 = 3;
                }
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIUseItemBase::callbackExchangeItem(MtObject* pCaller, MtObject* pData) {
    nGUIItem::cItemList* p;
    uGUIBase::kindCast(p, pData);
    if (p == nullptr) {
        return nGUIItem::RET_TYPE_ERROR;
    }
    nItem::E_STORAGE_TYPE eStorage = nItem::STORAGE_TYPE_INVALID;
    switch (p->getBagType()) {
    case nItem::STORAGE_TYPE_GROUP_STORAGE:
        eStorage = nItem::STORAGE_TYPE_STORAGE_ALL;
        break;
    case nItem::STORAGE_TYPE_STORAGE_EX1_ALL:
        eStorage = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
        break;
    case nItem::STORAGE_TYPE_TEMPORARY_USE_BAG:
        eStorage = nItem::STORAGE_TYPE_TEMPORARY_USE_BAG;
        break;
    default:
        break;
    }
    nGUIItem::RET_TYPE type = p->exchange(eStorage, p->getItemList());
    if (type == nGUIItem::RET_TYPE_ERROR) {
        return nGUIItem::RET_TYPE_ERROR;
    }
    mItemList.setWaitFlag(2048);
    setFlowId(8);
    return type;
}

u32 uGUIUseItemBase::callbackMoveItem(MtObject* pCaller, MtObject* pData) {
    u32 b2_3;
    if (pData == nullptr) {
        b2_3 = 1;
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
                b2_3 = 0;
                return b2_3;
            }
        }
        b2_3 = 1;
    }
    return b2_3;
}

u32 uGUIUseItemBase::callbackEquipItem(MtObject* pCaller, MtObject* pData) {
    u32 b2_7;
    if (pData == nullptr) {
        b2_7 = 1;
    } else {
        const MtDTI& t0 = pData->getDTI();
        MT_CTSTR v0_1 = uGUIUseItemBase::cEquipInfo::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                cEquipInfo* p = static_cast<cEquipInfo*>(pData);
                if (p->mpItem == nullptr) {
                    b2_7 = 1;
                } else {
                    p->mpItem->equip(0xFFFFFFFFu, 0xFFFFFFFFu, nCharacterData::EQUIP_TYPE_PERFORMANCE);
                    setFlowId(8u);
                    b2_7 = 0;
                }
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIUseItemBase::callbackSellItem(MtObject* pCaller, MtObject* pData) {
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
                if (mpUnitPopBuy == nullptr) {
                    b2_7 = 1;
                } else {
                    mpUnitPopBuy->setInfoSell(static_cast<const nGUIItem::cItem*>(pData));
                    mItemList.mWaitFlag = 4096;
                    mIsShopExecute = true;
                    setFlowId(5u);
                    b2_7 = 0;
                }
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIUseItemBase::_callbackSellItems(MtObject* pCaller, MtObject* pData) {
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
                if (static_cast<nGUIItem::cItemList*>(pData)->sell(mFromBagGroup, mToBagGroup) == nGUIItem::RET_TYPE_ERROR) {
                    b2_7 = 1;
                } else {
                    mItemList.mWaitFlag = 4096;
                    setFlowId(8u);
                    if (mpShareUnit != nullptr) {
                        mpShareUnit->mItemList.mWaitFlag = mItemList.getWaitFlag();
                        mpShareUnit->setFlowId(8u);
                    }
                    b2_7 = 3;
                }
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIUseItemBase::callbackPopSellItemList(MtObject* pCaller, MtObject* pData) {
    nGUIItem::cItemList* p;
    kindCast(p, pData);
    if (p == nullptr) {
        return 1;
    }
    if (mpUnitPopList != nullptr) {
        mpUnitPopList->kill();
        mpUnitPopList = nullptr;
    }
    mpUnitPopList = new (16u) uGUIPopListDialog();
    if (mpUnitPopList == nullptr) {
        return 0;
    }
    mpUnitPopList->setFunc(this, &uGUIUseItemBase::_callbackSellItems, pData);
    MtTypedArray<cItemParam> list;
    list.setAutoDelete(true);
    for (u32 i = 0; i < p->getCheckItemList().length(); i++) {
        cItemParam* pItemParam = new (16u) cItemParam();
        if (pItemParam == nullptr) {
            return 1;
        }
        nGUIItem::cItem* pParam = p->getCheckItemList().at(i);
        if (pParam == nullptr) {
            return 1;
        }
        pItemParam->copyParam(pParam->getItemParam());
        pItemParam->setItemNum(pParam->getNum());
        list.add(pItemParam);
    }
    mpUnitPopList->setItemList(list);
    mpUnitPopList->setBasePointerPriority(getNextBasePointerPriority(), 0);
    mpUnitPopList->setEndType(0);
    mpUnitPopList->setDefaultPos();
    cGUIUtility::addChildUnit(this, mpUnitPopList);
    mpWaitPopBase = mpUnitPopList;
    setFlowId(5);
    return 0;
}

u32 uGUIUseItemBase::callbackGetItemFromOm(MtObject* pCaller, MtObject* pData) {
    if (pData == nullptr) {
        return 1;
    }
    if (mpGatheringData == nullptr) {
        return 1;
    }
    sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    if (pItemBag == nullptr) {
        return 1;
    }
    if (pData->getDTI().getID() != MtArray::DTI.getID()) {
        cGetItemInfo* pInfo;
        kindCast(pInfo, pData);
        if (pInfo == nullptr) {
            return 1;
        }
        nGUIItem::cItem* pItem;
        kindCast(pItem, pInfo->mpParam);
        if (pItem == nullptr) {
            return 1;
        }
        mpGatheringData->mOmSendList.deleteAll(true);
        CDataGatheringItemGetRequest* pReq = new (16u) CDataGatheringItemGetRequest();
        pReq->m_ulID = pItem->getOmId();
        pReq->m_ulNum = pInfo->mNum;
        mpGatheringData->mOmSendList.add(pReq);
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->reqGetItemFromPickUI(mPickType, pItemBag, mpGatheringData) != nullptr) {
        setWaitServer(8);
    }
    return 0;
}

u32 uGUIUseItemBase::callbackSortMenu(MtObject* pCaller, MtObject* pData) {
    if (mpUnitPopCmd2 != nullptr) {
        mpUnitPopCmd2->kill();
        mpUnitPopCmd2 = nullptr;
        uGUIPopCmd01* t0 = createPopCmd01(false);
        if ((mpUnitPopCmd2 = t0) != nullptr) {
            t0->setSleepUnit(static_cast<uGUIBase*>(this));
            mpWaitPopBase = static_cast<uGUIBase*>(mpUnitPopCmd2);
            setFlowId(5u);
        }
        return 0;
    } else {
        uGUIPopCmd01* t0 = createPopCmd01(false);
        if ((mpUnitPopCmd2 = t0) != nullptr) {
            t0->setSleepUnit(static_cast<uGUIBase*>(this));
            mpWaitPopBase = static_cast<uGUIBase*>(mpUnitPopCmd2);
            setFlowId(5u);
        }
        return 0;
    }
}

u32 uGUIUseItemBase::callbackPopItemList(MtObject* pCaller, MtObject* pData) {
    cGetItemInfo* pInfo;
    kindCast(pInfo, pData);
    if (pInfo == nullptr) {
        return 1;
    }
    mDicardInfo.mpParam = pInfo->mpParam;
    mDicardInfo.mNum = pInfo->mNum;
    nGUIItem::cItem* pParam;
    kindCast(pParam, mDicardInfo.mpParam);
    if (pParam == nullptr) {
        return 1;
    }
    cItemParam* pItemParam = new (16u) cItemParam;
    if (pItemParam == nullptr) {
        return 1;
    }
    uGUIPopNumber01* pUnit = nullptr;
    if (pCaller->getDTI() == uGUIPopNumber01::DTI) {
        kindCast(pUnit, pCaller);
        if (pUnit == nullptr) {
            return 1;
        }
    }
    if (mpUnitPopList != nullptr) {
        mpUnitPopList->kill();
        mpUnitPopList = nullptr;
    }
    mpUnitPopList = new (16u) uGUIPopListDialog;
    if (mpUnitPopList != nullptr) {
        if (pUnit != nullptr) {
            pUnit->setUnit(mpUnitPopList);
            pUnit->setFlowId(uGUIPopNumber01::FLOW_ID_POP_DIALOG_WAIT);
            cGUIUtility::addChildUnit(pUnit, mpUnitPopList);
        } else {
            cGUIUtility::addChildUnit(this, mpUnitPopList);
        }
        mpUnitPopList->setFunc(this, &uGUIUseItemBase::_callbackDiscardItem, &mDicardInfo);
        mpUnitPopList->setText("以下の内容を破棄します。よろしいですか？", nullptr, 0, nullptr, 0);
        MtTypedArray<cItemParam> list;
        list.setAutoDelete(true);
        pItemParam->copyParam(pParam->getItemParam());
        pItemParam->setItemNum(mDicardInfo.mNum);
        list.add(pItemParam);
        mpUnitPopList->setItemList(list);
        mpUnitPopList->setBasePointerPriority(getNextBasePointerPriority(), 0);
        mpUnitPopList->setEndType(END_REASON_DEFAULT);
        setFlowId(FLOW_WAIT_POPUP);
    }
    return 0;
}

u32 uGUIUseItemBase::callbackOnlineShopDialog(MtObject* pCaller, MtObject* pData) {
    if (mpUnitSystemMsg != nullptr) {
        mpUnitSystemMsg->kill();
        mpUnitSystemMsg = nullptr;
    }
    uGUISystemMsg* t1 = new (16u) uGUISystemMsg(0u, 0u, false);
    mpUnitSystemMsg = t1;
    if (t1 == nullptr) {
        return 1;
    }
    cGUIUtility::addChildUnit(this, t1);
    mpWaitPopBase = mpUnitSystemMsg;
    setFlowId(5u);
    return 0;
}

void uGUIUseItemBase::updateOneFrameWait() {
    setFlowId(2u);
}

u32 uGUIUseItemBase::evCtrlChangeBoxCore(cControl::Message* msg, nGUIExt::MSG_REASON reason) {
    if (mpShareUnit != nullptr) {
        if (msg != nullptr) {
            if (msg->reason == reason) {
                setWindowActive(true);
                mpShareUnit->setWindowActive(false);
                mpShareUnit->execOneFrameWait();
                mpShareUnit->mFocus = false;
                mFocus = true;
            } else {
                setWindowActive(false);
                mpShareUnit->setWindowActive(true);
                mpShareUnit->execOneFrameWait();
                mpShareUnit->mFocus = true;
                mFocus = false;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            if (msg->reason == reason) {
                msg->changeSE = 0;
            }
        } else {
            setWindowActive(false);
            mpShareUnit->setWindowActive(true);
            mpShareUnit->execOneFrameWait();
            mpShareUnit->mFocus = true;
            mFocus = false;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        }
    } else {
        if (msg != nullptr) {
            if (msg->reason == reason) {
                msg->changeSE = 0;
            }
        }
    }
    return 0;
}

u32 uGUIUseItemBase::evCtrlChangeBox(cControl::Message* msg) {
    if (msg != nullptr) {
        evCtrlChangeBoxCore(msg, (msg->reason == nGUIExt::TRG_START) ? nGUIExt::BTN_START : msg->reason);
    } else {
        evCtrlChangeBoxCore(msg, nGUIExt::BTN_START);
    }
    return 0;
}

void uGUIUseItemBase::setPopupPos(uGUIUseItemBase::POPUP idx, const MtVector3& pos) {
    this->mPopupInfos[idx].mPosEnable = true;
    this->mPopupInfos[idx].mPos = pos;
}

void uGUIUseItemBase::setFlowId(u32 flowId) {
    mFlowId = flowId;
    switch (flowId - 2u) {
        case 0:
        {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateWait);
            break;
        }
        case 2:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateOneFrameWait);
            break;
        }
        case 3:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateWaitPopup);
            break;
        }
        case 6:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateWaitServer);
            break;
        }
        case 8:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateExit);
            break;
        }
        default:
        {
            break;
        }
    }
}

u32 uGUIUseItemBase::getFlowId() {
    return mFlowId;
}

MtObject* uGUIItemIcon::MyDTI::newInstance() const {
    return new (16u) uGUIItemIcon;
}

uGUIItemIcon::~uGUIItemIcon() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIItemIcon::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POINTER_GUI"), 129u, 1417529718l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIItemIcon::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(18u), true);
    setPlay(true);
    cGUIInstance* t0 = getInstance(6u, false);
    cGUIInstance* t1 = getInstance(7u, false);
    mIcon.uGUIBase::cReferenceUIIconItem::setup(static_cast<uGUIBase*>(this), t0, t1, getInstance(9u, false));
    setInstanceVisible(3u, false);
    setInstanceVisible(14u, false);
}

void uGUIItemIcon::kill() {
    this->uGUIBase::kill();
}

void uGUIItemIcon::move() {
    this->uGUIsMenuBase::move();
}

void uGUIItemIcon::setItemData(nGUIItem::cItem& item) {
    mIcon.setItem(&item);
}

const MtDTI& uGUIUseItemBase::getDTI() const {
    return uGUIUseItemBase::DTI;
}

s32 uGUIUseItemBase::getFreeSlotNum() {
    return 0;
}

void uGUIUseItemBase::updateExit() {
    mIsEndShareUnitUse = true;
    endShareUnit();
    end();
}

void uGUIUseItemBase::execOneFrameWait() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateOneFrameWait);
}

void uGUIUseItemBase::setFocus(bool b) {
    mFocus = b;
}

const MtDTI& uGUIItemIcon::getDTI() const {
    return uGUIItemIcon::DTI;
}

const MtDTI& uGUIUseItemBase::cEquipInfo::getDTI() const {
    return uGUIUseItemBase::cEquipInfo::DTI;
}

const MtDTI& uGUIUseItemBase::cGetItemInfo::getDTI() const {
    return uGUIUseItemBase::cGetItemInfo::DTI;
}

inline uGUIUseItemBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIUseItemBase::MyDTI uGUIUseItemBase::DTI("uGUIUseItemBase", &::uGUIsMenuBase::DTI, 3136ul, 0u, 1u);

inline uGUIUseItemBase::cGetItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIUseItemBase::cGetItemInfo::MyDTI uGUIUseItemBase::cGetItemInfo::DTI("uGUIUseItemBase::cGetItemInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline uGUIUseItemBase::cEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIUseItemBase::cEquipInfo::MyDTI uGUIUseItemBase::cEquipInfo::DTI("uGUIUseItemBase::cEquipInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline uGUIItemIcon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemIcon::MyDTI uGUIItemIcon::DTI("uGUIItemIcon", &::uGUIsMenuBase::DTI, 2880ul, 0u, 0u);

