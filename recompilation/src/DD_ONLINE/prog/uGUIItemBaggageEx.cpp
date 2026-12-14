// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nGUIItem.h"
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

const MtDTI& uGUIItemBaggageEx::getDTI() const {
    return uGUIItemBaggageEx::DTI;
}

void* uGUIItemBaggageEx::operator new(size_t sz, u32 align) {
    return uGUIItemBaggageEx::getAllocator()->memAlloc(sz, align, uGUIItemBaggageEx::DTI.getID());
}

uGUIItemBaggageEx::uGUIItemBaggageEx() {
    DDON_STUB("uGUIItemBaggageEx::uGUIItemBaggageEx")
    /* stub */
}

uGUIItemBaggageEx::uGUIItemBaggageEx(const uGUIItemBaggageEx::START_STORAGE_DATA* pStorage) {
    DDON_STUB("uGUIItemBaggageEx::uGUIItemBaggageEx")
    /* stub */
}

uGUIItemBaggageEx::uGUIItemBaggageEx(nItem::E_STORAGE_TYPE type) {
    DDON_STUB("uGUIItemBaggageEx::uGUIItemBaggageEx")
    /* stub */
}

uGUIItemBaggageEx::~uGUIItemBaggageEx() {
}

__attribute__((weak)) void uGUIItemBaggageEx::setup() {
    DDON_STUB("uGUIItemBaggageEx::setup")
    /* stub */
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

__attribute__((weak)) void uGUIItemBaggageEx::moveEvent() {
    DDON_STUB("uGUIItemBaggageEx::moveEvent")
    /* stub */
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

sItemManager::cItemBag::ITEM_CATEGORY uGUIItemBaggageEx::getTab2Category() {
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        return mCategory;
    } else {
        return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
    }
}

__attribute__((weak)) void uGUIItemBaggageEx::refresh() {
    DDON_STUB("uGUIItemBaggageEx::refresh")
    /* stub */
}

__attribute__((weak)) nItem::E_STORAGE_TYPE uGUIItemBaggageEx::getShareUnitServerStorageType() {
    DDON_STUB("uGUIItemBaggageEx::getShareUnitServerStorageType")
    return {};
}

bool uGUIItemBaggageEx::isStorageErrAnounce(uGUIItemBaggageEx::ACCESS_TYPE accessType) {
    // Approximate from the ELF
    if (static_cast<int>(accessType) <= 4) {
        if (mIsShareSameUnit) {
            if (mpShareUnit != nullptr) {
                return static_cast<uGUIItemBaggageEx*>(mpShareUnit)->isStorageErrAnounce(accessType);
            } else {
                return true;
            }
        } else {
            return mIsStorageErrAnaunce[accessType];
        }
    } else {
        return true;
    }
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

__attribute__((weak)) u32 uGUIItemBaggageEx::evSubMenu(cControl::Message* msg) {
    DDON_STUB("uGUIItemBaggageEx::evSubMenu")
    return {};
}

u32 uGUIItemBaggageEx::evSendEx(MtObject* pCaller, MtObject* pData) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

u32 uGUIItemBaggageEx::evSellsEx(MtObject* pCaller, MtObject* pData) {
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

u32 uGUIItemBaggageEx::evCtrlPullDownDecide(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        setInputEvent(77u);
    } else {
        setInputEvent(76u);
    }
    return 0;
}

u32 uGUIItemBaggageEx::evCtrlStorage(cControl::Message* msg) {
    if (mInputEventId != 0) {
        mpCtrlStorage->setCurrentPos(mpCtrlStorage->getOldPos(), false);
    } else {
        setInputEvent(79u);
    }
    return 0;
}

u32 uGUIItemBaggageEx::evCtrlChangeBox(cControl::Message* msg) {
    return this->uGUIItemBase01::evCtrlChangeBox(msg);
}

__attribute__((weak)) void uGUIItemBaggageEx::createVlistCtrl() {
    DDON_STUB("uGUIItemBaggageEx::createVlistCtrl")
    /* stub */
}

bool uGUIItemBaggageEx::exchangeStorageCatchItem() {
    // Approximate from the ELF
    sGUI* t0 = sGUI::getInstance();
    static_cast<sGUIExt*>(t0)->mSendItemParam.mTmpItem.mToBagType = getServerStorageType();
    return true;
}

bool uGUIItemBaggageEx::exchangeCatchItem(nItem::E_STORAGE_TYPE* pTargetType, nItem::E_STORAGE_TYPE* pBaseType) {
    *pTargetType = getServerStorageType();
    *pBaseType = getServerStorageType();
    return true;
}

__attribute__((weak)) void uGUIItemBaggageEx::updateInit() {
    DDON_STUB("uGUIItemBaggageEx::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIItemBaggageEx::updateWait() {
    DDON_STUB("uGUIItemBaggageEx::updateWait")
    /* stub */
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

void uGUIItemBaggageEx::updatePullDown() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIItemBaggageEx::updateSharePullDownChange() {
    DDON_STUB("uGUIItemBaggageEx::updateSharePullDownChange")
    /* stub */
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

__attribute__((weak)) void uGUIItemBaggageEx::setupGuideBtn() {
    DDON_STUB("uGUIItemBaggageEx::setupGuideBtn")
    /* stub */
}

__attribute__((weak)) void uGUIItemBaggageEx::setGuideBtn() {
    DDON_STUB("uGUIItemBaggageEx::setGuideBtn")
    /* stub */
}

bool uGUIItemBaggageEx::getVListChange() {
    return true;
}

void uGUIItemBaggageEx::setWindowMouseOver() {
    cControl* t0 = mpCtrlButton;
    t0->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
}

bool uGUIItemBaggageEx::isMatrixHeightLimitOver() {
    return true;
}

bool uGUIItemBaggageEx::isChangeRow() {
    return true;
}

bool uGUIItemBaggageEx::isUseBaggage() {
    return true;
}

__attribute__((weak)) void uGUIItemBaggageEx::loadItemEx() {
    DDON_STUB("uGUIItemBaggageEx::loadItemEx")
    /* stub */
}

bool uGUIItemBaggageEx::subMenuItemSpaceSetting(MtObject* p) {
    // Approximate from the ELF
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

__attribute__((weak)) bool uGUIItemBaggageEx::subMenuItemsSetting(MtObject* p) {
    DDON_STUB("uGUIItemBaggageEx::subMenuItemsSetting")
    return {};
}

u32 uGUIItemBaggageEx::getToggleType() {
    return 3;
}

u32 uGUIItemBaggageEx::getToggleSwitchMsg() {
    return 108;
}

__attribute__((weak)) uGUIItemBase01* uGUIItemBaggageEx::createShareUnit() {
    DDON_STUB("uGUIItemBaggageEx::createShareUnit")
    return nullptr;
}

u8 uGUIItemBaggageEx::getRowEx() {
    // Approximate from the ELF
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        u32 t0 = getItemDrawNum();
        u32 t1 = getItemDrawNum();
        if (t1 != static_cast<unsigned int>(((static_cast<unsigned long>(t1) * 0xCCCCCCCDul) >> 34) * 5ul)) {
            return static_cast<unsigned char>(((static_cast<unsigned long>(t0) * 0xCCCCCCCDul) >> 34) + 1ul);
        } else {
            return static_cast<unsigned char>((static_cast<unsigned long>(t0) * 0xCCCCCCCDul) >> 34);
        }
    } else {
        return 8;
    }
}

__attribute__((weak)) void uGUIItemBaggageEx::setShareUnitStorageChange(nGUIItem::cItem* pItem) {
    DDON_STUB("uGUIItemBaggageEx::setShareUnitStorageChange")
    /* stub */
}

__attribute__((weak)) void uGUIItemBaggageEx::createStorageListCore(nItem::E_STORAGE_TYPE exclusionStorage) {
    DDON_STUB("uGUIItemBaggageEx::createStorageListCore")
    /* stub */
}

__attribute__((weak)) void uGUIItemBaggageEx::setupPullDown() {
    DDON_STUB("uGUIItemBaggageEx::setupPullDown")
    /* stub */
}

__attribute__((weak)) void uGUIItemBaggageEx::changePullDown() {
    DDON_STUB("uGUIItemBaggageEx::changePullDown")
    /* stub */
}

inline uGUIItemBaggageEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBaggageEx::MyDTI uGUIItemBaggageEx::DTI("uGUIItemBaggageEx", &::uGUIStorage::DTI, 6720ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIItemBaggageEx::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemBaggageEx::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIItemBaggageEx::cStorageData::getDTI() const {
    return uGUIItemBaggageEx::cStorageData::DTI;
}

void* uGUIItemBaggageEx::cStorageData::operator new(size_t sz, u32 align) {
    return uGUIItemBaggageEx::cStorageData::getAllocator()->memAlloc(sz, align, uGUIItemBaggageEx::cStorageData::DTI.getID());
}

inline uGUIItemBaggageEx::cStorageData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBaggageEx::cStorageData::MyDTI uGUIItemBaggageEx::cStorageData::DTI("uGUIItemBaggageEx::cStorageData", &::cUIObject::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIItemBaggageEx::cStorageData::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemBaggageEx::cStorageData::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<uGUIItemBaggageEx::cStorageData>::~MtTypedArray();

