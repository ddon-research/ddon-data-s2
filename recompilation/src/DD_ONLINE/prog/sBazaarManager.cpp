// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sBazaarManager.h"
#include "Protocol/PacketData/Bazaar.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/UserSession/S2C.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sBazaarManager* sBazaarManager::mpInstance;

MtObject* sBazaarManager::cBazaarCharListData::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarCharListData;
}

void sBazaarManager::cBazaarCharListData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "出品状況", &mState, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "アイテムID", &mItemId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "個数", &mNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "単価", &mPrice, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "売上金", &mProceeds, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "バザーID", &mBazaarId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CharID", &mCharId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "シーケンスID", &mSequence, 0u, 0u);
}

void sBazaarManager::cBazaarCharListData::calcElapsedTime() {
    const MtTime rTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
    if (rTime.getTime() > getTime()) {
        if (mState == STATE_LOCK) {
            u64 tmp_sec = rTime.getTime() - getTime();
            u32 day = tmp_sec / 86400;
            u32 d_hour = 0;
            if (day != 0) {
                d_hour = day * 24;
            }
            tmp_sec -= day * 86400;
            u32 hour = tmp_sec / 3600;
            tmp_sec -= hour * 3600;
            u32 min = tmp_sec / 60;
            hour += d_hour;
            mElapsedTimeStr.format("%02d:%02d", hour, min);
        } else {
            mElapsedTimeCol = 2;
            mElapsedTimeStr.format("%02d:%02d", 0, 0);
        }
    } else {
        mElapsedTimeCol = 0;
        u64 tmp_sec = getTime() - rTime.getTime();
        u32 day = tmp_sec / 86400;
        u32 d_hour = 0;
        if (day != 0) {
            d_hour = day * 24;
        }
        tmp_sec -= day * 86400;
        u32 hour = tmp_sec / 3600;
        tmp_sec -= hour * 3600;
        u32 min = tmp_sec / 60;
        hour += d_hour;
        if (hour == 0 || (hour <= 1 && min == 0)) {
            mElapsedTimeCol = 1;
        }
        mElapsedTimeStr.format("%02d:%02d", hour, min);
    }
}

MtObject* sBazaarManager::cBazaarCharListCtrl::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarCharListCtrl;
}

sBazaarManager::cBazaarCharListCtrl::~cBazaarCharListCtrl() {
    if (mData.mLength != 0) {
        u32 v0_0 = mData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mData.mpArray[i0_3];
                v1_0 = mData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mData.mpArray));
    }
    mData.mpArray = nullptr;
    mData.mBufsiz = 0;
    mData.mLength = 0;
}

void sBazaarManager::cBazaarCharListCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mData", static_cast<MtObject*>(&mData), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSelectNo", &mSelectNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPossibleNum", &mPossibleNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAddNum", &mAddNum, 1u, 0u);
}

u32 sBazaarManager::cBazaarCharListCtrl::getItemSlot() {
    u32 num = 0;
    for (u32 i = 0; i < mData.length(); i++) {
        sBazaarManager::cBazaarCharListData* pData = getBazaarCharListData(i);
        if (pData != nullptr && pData->mState != sBazaarManager::cBazaarCharListData::STATE_NONE) {
            num++;
        }
    }
    return num < mPossibleNum ? mPossibleNum - num : 0;
}

sBazaarManager::cBazaarCharListData* sBazaarManager::cBazaarCharListCtrl::getBazaarCharListData(u32 index) {
    if (index < mData.mLength) {
        return static_cast<cBazaarCharListData*>(mData.mpArray[index]);
    } else {
        return nullptr;
    }
}

bool sBazaarManager::cBazaarCharListCtrl::isUpdate() {
    if (mUpdateCnt == mUpdateCntOld) {
        return false;
    } else {
        mUpdateCntOld = mUpdateCnt;
        return true;
    }
}

MtObject* sBazaarManager::cBazaarProceedsCtrl::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarProceedsCtrl;
}

sBazaarManager::cBazaarProceedsCtrl::~cBazaarProceedsCtrl() {
}

void sBazaarManager::cBazaarProceedsCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "売上金", &mProceeds, 0u, 0u);
}

MtObject* sBazaarManager::cBazaarItemListData::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarItemListData;
}

void sBazaarManager::cBazaarItemListData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "アイテムID", &mItemId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpItemParam", reinterpret_cast<MtObject* *>(&mpItemParam), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "件数", &mEventNum, 0u, 0u);
}

MtObject* sBazaarManager::cBazaarItemListCtrl::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarItemListCtrl;
}

sBazaarManager::cBazaarItemListCtrl::~cBazaarItemListCtrl() {
    if (mItemList.mLength != 0) {
        u32 v0_0 = mItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItemList.mpArray[i0_3];
                v1_0 = mItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemList.mpArray));
    }
    mItemList.mpArray = nullptr;
    mItemList.mBufsiz = 0;
    mItemList.mLength = 0;
}

void sBazaarManager::cBazaarItemListCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mItemList", static_cast<MtObject*>(&mItemList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "件数", reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemListCtrl::getListNum), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01abd1a0 __attribute__((used)) = &sBazaarManager::cBazaarItemListCtrl::getListNum;

void sBazaarManager::cBazaarItemListCtrl::setSelectNo(s32 index) {
    if (mSelectNo != index) {
        sBazaarManager* v0_8 = sBazaarManager::getInstance();
        if (v0_8->mPurchaseItemList.mLength != 0) {
            u32 v0_0 = v0_8->mPurchaseItemList.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (v0_8->mPurchaseItemList.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete v0_8->mPurchaseItemList.mpArray[i0_3];
                    v1_0 = v0_8->mPurchaseItemList.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (v0_8->mPurchaseItemList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mPurchaseItemList.mpArray));
        }
        v0_8->mPurchaseItemList.mpArray = nullptr;
        v0_8->mPurchaseItemList.mBufsiz = 0;
        v0_8->mPurchaseItemList.mLength = 0;
    }
    mSelectNo = index;
}

void sBazaarManager::clearAnExhibitItemProceedsList() {
    if (mPurchaseItemList.mLength != 0) {
        u32 v0_0 = mPurchaseItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPurchaseItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPurchaseItemList.mpArray[i0_3];
                v1_0 = mPurchaseItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPurchaseItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPurchaseItemList.mpArray));
    }
    mPurchaseItemList.mpArray = nullptr;
    mPurchaseItemList.mBufsiz = 0;
    mPurchaseItemList.mLength = 0;
}

u32 sBazaarManager::cBazaarItemListCtrl::getItemNo() {
    if (mSelectNo > -1) {
        if (static_cast<unsigned int>(mSelectNo) < mItemList.mLength) {
            if (mItemList.mpArray[static_cast<unsigned int>(mSelectNo)] != nullptr) {
                return static_cast<sBazaarManager::cBazaarItemListData*>(mItemList.mpArray[static_cast<unsigned int>(mSelectNo)])->getItemId();
            }
        }
    }
    return 0;
}

MtObject* sBazaarManager::cBazaarItemInfoData::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarItemInfoData;
}

void sBazaarManager::cBazaarItemInfoData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "アイテムID", &mItemId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpItemParam", reinterpret_cast<MtObject* *>(&mpItemParam), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "バザーID", &mBazaarId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "シーケンス", &mSequence, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "個数", &mNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "単価", &mPrice, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "出品日時", reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemInfoData::getExhibitTimeStr), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MT_CTSTR sBazaarManager::cBazaarItemInfoData::getExhibitTimeStr() {
    // workaround
    MtTime rTime(*reinterpret_cast<const MtTime*>(&mTime));
    cGUIUtility::makeDateTimeString(rTime, mExhibitTimeStr, 0x3e);
    return mExhibitTimeStr.ptr();
}

MtObject* sBazaarManager::cBazaarItemHistoryData::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarItemHistoryData;
}

void sBazaarManager::cBazaarItemHistoryData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "アイテムID", &mItemId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpItemParam", reinterpret_cast<MtObject* *>(&mpItemParam), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "個数", &mNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "単価", &mPrice, 0u, 0u);
}

MtObject* sBazaarManager::cBazaarItemInfoCtrl::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarItemInfoCtrl;
}

sBazaarManager::cBazaarItemInfoCtrl::~cBazaarItemInfoCtrl() {
    if (mItemInfo.mLength != 0) {
        u32 v0_0 = mItemInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItemInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItemInfo.mpArray[i0_3];
                v1_0 = mItemInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemInfo.mpArray));
    }
    mItemInfo.mpArray = nullptr;
    mItemInfo.mBufsiz = 0;
    mItemInfo.mLength = 0;
    if (mItemHistory.mLength != 0) {
        u32 v3_0 = mItemHistory.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mItemHistory.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mItemHistory.mpArray[i3_3];
                v4_0 = mItemHistory.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemHistory.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemHistory.mpArray));
    }
    mItemHistory.mpArray = nullptr;
    mItemHistory.mBufsiz = 0;
    mItemHistory.mLength = 0;
}

void sBazaarManager::cBazaarItemInfoCtrl::init() {
    if (mItemInfo.mLength != 0) {
        u32 v0_0 = mItemInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItemInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItemInfo.mpArray[i0_3];
                v1_0 = mItemInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemInfo.mpArray));
    }
    mItemInfo.mpArray = nullptr;
    mItemInfo.mBufsiz = 0;
    mItemInfo.mLength = 0;
    if (mItemHistory.mLength != 0) {
        u32 v3_0 = mItemHistory.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mItemHistory.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mItemHistory.mpArray[i3_3];
                v4_0 = mItemHistory.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemHistory.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemHistory.mpArray));
    }
    mItemHistory.mpArray = nullptr;
    mItemHistory.mBufsiz = 0;
    mItemHistory.mLength = 0;
    mItemId = 0;
    mpItemParam = nullptr;
    mSelectNo = -1;
    mProceedsResult = -1;
}

void sBazaarManager::cBazaarItemInfoCtrl::finish() {
    if (mItemInfo.mLength != 0) {
        u32 v0_0 = mItemInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItemInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItemInfo.mpArray[i0_3];
                v1_0 = mItemInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemInfo.mpArray));
    }
    mItemInfo.mpArray = nullptr;
    mItemInfo.mBufsiz = 0;
    mItemInfo.mLength = 0;
    if (mItemHistory.mLength != 0) {
        u32 v3_0 = mItemHistory.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mItemHistory.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mItemHistory.mpArray[i3_3];
                v4_0 = mItemHistory.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemHistory.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemHistory.mpArray));
    }
    mItemHistory.mpArray = nullptr;
    mItemHistory.mBufsiz = 0;
    mItemHistory.mLength = 0;
}

void sBazaarManager::cBazaarItemInfoCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mItemInfo", static_cast<MtObject*>(&mItemInfo), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mItemHistory", static_cast<MtObject*>(&mItemHistory), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mItemId", &mItemId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpItemParam", reinterpret_cast<MtObject* *>(&mpItemParam), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSelectNo", &mSelectNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mProceedsResult", &mProceedsResult, 1u, 0u);
}

MtObject* sBazaarManager::cBazaarItemPrimLimit::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarItemPrimLimit;
}

void sBazaarManager::cBazaarItemPrimLimit::setItemIdPrivate(u32 NewValue) {
    mItemId_pri = NewValue;
}

void sBazaarManager::cBazaarItemPrimLimit::setLowPrivate(u32 NewValue) {
    mLow_pri = NewValue;
}

void sBazaarManager::cBazaarItemPrimLimit::setHighPrivate(u32 NewValue) {
    mHigh_pri = NewValue;
}

void sBazaarManager::cBazaarItemPrimLimit::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mItemId", reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemPrimLimit::getItemIdPrivate), reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemPrimLimit::setItemIdPrivate), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLow", reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemPrimLimit::getLowPrivate), reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemPrimLimit::setLowPrivate), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mHigh", reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemPrimLimit::getHighPrivate), reinterpret_cast<MT_MFUNC>(&::sBazaarManager::cBazaarItemPrimLimit::setHighPrivate), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 sBazaarManager::cBazaarItemPrimLimit::getItemIdPrivate() const {
    return mItemId_pri;
}

MtObject* sBazaarManager::cBazaarExhibitItemCtrl::MyDTI::newInstance() const {
    return new (16u) sBazaarManager::cBazaarExhibitItemCtrl;
}

void sBazaarManager::cBazaarExhibitItemCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBazaarId", &mBazaarId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResult", &mResult, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mErrorType", &mErrorType, 1u, 0u);
}

MtObject* sBazaarManager::MyDTI::newInstance() const {
    return new (16u) sBazaarManager;
}

void* sBazaarManager::operator new(size_t sz, u32 align) {
    return sBazaarManager::getAllocator()->memAlloc(sz, align, sBazaarManager::DTI.getID());
}

sBazaarManager::sBazaarManager() {
    sBazaarManager::mpInstance = this;
    mExhibitItemList.mAutoDelete = true;
    mGetAnExhibitItemList.mAutoDelete = true;
    mPurchaseItemList.mAutoDelete = true;
    finishBazaar();
    mBazaarCharListTaskRno = 0;
    mGetBazaarProceedsReqResult = 0;
    mBagType = 0;
    mExhibitItemPrice = 0;
    mPurchaseItemNum = 0;
    mPurchaseItemStorage = 0;
    mCancelExhibitReqResult = 0;
    mStartExhibitReqResult = 0;
    mReStartExhibitReqResult = 0;
    mGetAnExhibitItemProceedsReqResult = 0;
    mGetPrimLimitReqResult = 0;
    mGetAnExhibitItemInfoReqResult = 0;
    mGetAnExhibitItemHistoryReqResult = 0;
    mGetExhibitPossibleNumResult = 0;
    mGetAnExhibitItemReqResult = 0;
    mBazzarSearchSuccessionTime = 10;
    mBazzarSearchSuccessionCount = 10;
    mBazzarSearchSuccessionCautionTime = 10;
}

void sBazaarManager::startBazaar() {
    finishBazaar();
    mBazaarCharListTaskRno = 0;
    mGetBazaarProceedsReqResult = 0;
    mBagType = 0;
    mExhibitItemPrice = 0;
    mPurchaseItemNum = 0;
    mPurchaseItemStorage = 0;
    mCancelExhibitReqResult = 0;
    mStartExhibitReqResult = 0;
    mReStartExhibitReqResult = 0;
    mGetAnExhibitItemProceedsReqResult = 0;
    mGetPrimLimitReqResult = 0;
    mGetAnExhibitItemInfoReqResult = 0;
    mGetAnExhibitItemHistoryReqResult = 0;
    mGetExhibitPossibleNumResult = 0;
    mGetAnExhibitItemReqResult = 0;
}

sBazaarManager::~sBazaarManager() {
    sBazaarManager::finishBazaar();
}

void sBazaarManager::finishBazaar() {
    if (mExhibitItemList.mLength != 0) {
        u32 v0_0 = mExhibitItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mExhibitItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mExhibitItemList.mpArray[i0_3];
                v1_0 = mExhibitItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mExhibitItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mExhibitItemList.mpArray));
    }
    mExhibitItemList.mpArray = nullptr;
    mExhibitItemList.mBufsiz = 0;
    mExhibitItemList.mLength = 0;
    if (mGetAnExhibitItemList.mLength != 0) {
        u32 v3_0 = mGetAnExhibitItemList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mGetAnExhibitItemList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mGetAnExhibitItemList.mpArray[i3_3];
                v4_0 = mGetAnExhibitItemList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGetAnExhibitItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGetAnExhibitItemList.mpArray));
    }
    mGetAnExhibitItemList.mpArray = nullptr;
    mGetAnExhibitItemList.mBufsiz = 0;
    mGetAnExhibitItemList.mLength = 0;
    if (mPurchaseItemList.mLength != 0) {
        u32 v6_0 = mPurchaseItemList.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mPurchaseItemList.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mPurchaseItemList.mpArray[i6_3];
                v7_0 = mPurchaseItemList.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPurchaseItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPurchaseItemList.mpArray));
    }
    mPurchaseItemList.mpArray = nullptr;
    mPurchaseItemList.mBufsiz = 0;
    mPurchaseItemList.mLength = 0;
    if (mCharInfoCtrl.mData.mLength != 0) {
        u32 v9_0 = mCharInfoCtrl.mData.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mCharInfoCtrl.mData.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mCharInfoCtrl.mData.mpArray[i9_3];
                v10_0 = mCharInfoCtrl.mData.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCharInfoCtrl.mData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCharInfoCtrl.mData.mpArray));
    }
    mCharInfoCtrl.mData.mpArray = nullptr;
    mCharInfoCtrl.mData.mBufsiz = 0;
    mCharInfoCtrl.mData.mLength = 0;
    if (mItemListCtrl.mItemList.mLength != 0) {
        u32 v12_0 = mItemListCtrl.mItemList.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mItemListCtrl.mItemList.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mItemListCtrl.mItemList.mpArray[i12_3];
                v13_0 = mItemListCtrl.mItemList.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemListCtrl.mItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemListCtrl.mItemList.mpArray));
    }
    mItemListCtrl.mItemList.mpArray = nullptr;
    mItemListCtrl.mItemList.mBufsiz = 0;
    mItemListCtrl.mItemList.mLength = 0;
    mItemInfoCtrl.finish();
}

void sBazaarManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sBazaarManager::move() {
    moveBazaarCharList();
    moveGetAnExhibitItemList();
    moveGetAnExhibitItemInfo();
    moveGetAnExhibitItemHistory();
    moveGetAnExhibitItemProceeds();
    moveGetPrimLimit();
    moveExhibitItem();
    moveReExhibitItem();
    moveCancelExhibitItem();
    moveGetBazaarProceeds();
}

void sBazaarManager::reset() {
    finishBazaar();
}

void sBazaarManager::clearAnExhibitItemList() {
    if (mGetAnExhibitItemList.mLength != 0) {
        u32 v0_0 = mGetAnExhibitItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGetAnExhibitItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGetAnExhibitItemList.mpArray[i0_3];
                v1_0 = mGetAnExhibitItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGetAnExhibitItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGetAnExhibitItemList.mpArray));
    }
    mGetAnExhibitItemList.mpArray = nullptr;
    mGetAnExhibitItemList.mBufsiz = 0;
    mGetAnExhibitItemList.mLength = 0;
}

void sBazaarManager::setBazaarExhibitPossibleNumToServer(void* packet) {
    nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES*>(packet);
    if (pPacket->m_nResult == 0) {
        mCharInfoCtrl.setPossibleNum(pPacket->Num());
        mCharInfoCtrl.setPossibleAddNum(pPacket->Add());
        return;
    }
    mCharInfoCtrl.setPossibleNum(0);
    mCharInfoCtrl.setPossibleAddNum(0);
}

void sBazaarManager::reqBazaarCharList() {
    if (mBazaarCharListTaskRno == 0) {
        mBazaarCharListTaskRno = 1;
        if (mCharInfoCtrl.mData.mLength != 0) {
            u32 v0_0 = mCharInfoCtrl.mData.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mCharInfoCtrl.mData.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mCharInfoCtrl.mData.mpArray[i0_3];
                    v1_0 = mCharInfoCtrl.mData.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCharInfoCtrl.mData.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCharInfoCtrl.mData.mpArray));
        }
        mCharInfoCtrl.mData.mpArray = nullptr;
        mCharInfoCtrl.mData.mBufsiz = 0;
        mCharInfoCtrl.mData.mLength = 0;
        mCharInfoCtrl.mSelectNo = -1;
        mCharInfoCtrl.mUpdateCnt = 0;
        mCharInfoCtrl.mPossibleNum = 0;
        mCharInfoCtrl.mAddNum = 0;
    }
}

void sBazaarManager::setBazaarCharListToServer(void* packet) {
    cBazaarCharListCtrl* pCtrl = &mCharInfoCtrl;
    nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES*>(packet);
    const MtTypedArray<CDataBazaarCharacterInfo>* pList = &pPacket->m_BazaarList;
    const MtTime rTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
    for (u32 i = 0; i < pList->length(); i++) {
        CDataBazaarCharacterInfo* pInfo = pList->at(i);
        cBazaarCharListData* pData = new (16u) cBazaarCharListData;
        if (pData) {
            if (pInfo->m_ucState == 2) {
                if (rTime.getTime() < pInfo->m_llExpire) {
                    pData->setState(cBazaarCharListData::STATE_EXHIBIT);
                } else {
                    pData->setState(cBazaarCharListData::STATE_TIMEOVER);
                }
            } else if (pInfo->m_ucState == 3) {
                pData->setState(cBazaarCharListData::STATE_PROCEEDS);
            } else {
                if (rTime.getTime() < pInfo->m_llExpire) {
                    pData->setState(cBazaarCharListData::STATE_LOCK);
                } else {
                    pData->setState(cBazaarCharListData::STATE_NONE);
                }
            }
            pData->setItemId(pInfo->m_ItemInfo.m_ItemBaseInfo.m_unItemId);
            pData->setItemParam(sItemManager::getInstance()->getItemParam(pInfo->m_ItemInfo.m_ItemBaseInfo.m_unItemId));
            pData->setNum(pInfo->m_ItemInfo.m_ItemBaseInfo.m_usNum);
            pData->setPrice(pInfo->m_ItemInfo.m_ItemBaseInfo.m_unPrice);
            pData->setTime(pInfo->m_llExpire);
            pData->setProceeds(pInfo->m_unProceeds);
            pData->setBazaarId(pInfo->m_ItemInfo.m_ullBazaarId);
            pData->setSequence(pInfo->m_ItemInfo.m_usSequence);
            pCtrl->mData.add(pData);
        }
    }
    for (u32 i = pCtrl->mData.length(); i < pCtrl->getPossibleNum(); i++) {
        cBazaarCharListData* pData = new (16u) cBazaarCharListData;
        if (pData) {
            pData->setState(cBazaarCharListData::STATE_NONE);
            pCtrl->mData.add(pData);
        }
    }
    pCtrl->addUpdateCnt();
}

bool sBazaarManager::reqGetBazaarProceeds() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBazaarProceeds()) {
        mGetBazaarProceedsReqResult = 1;
        return true;
    } else {
        return false;
    }
}

void sBazaarManager::setBazaarProceedsToServer(void* packet) {
    sBazaarManager::cBazaarProceedsCtrl* pCtrl = &mProceedsCtrl;
    nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES*>(packet);
    pCtrl->setProceeds(pPacket->Proceeds());
}

__attribute__((weak)) bool sBazaarManager::createExhibitItemList(MT_CTSTR UID, u32 num) {
    DDON_STUB("sBazaarManager::createExhibitItemList")
    return {};
}

bool sBazaarManager::createAnExhibitItemList(u32 itemId) {
    CDataCommonU32* pList = new (16) CDataCommonU32(itemId);
    if (pList == nullptr) {
        return false;
    }
    mGetAnExhibitItemList.add(pList);
    return true;
}

u32 sBazaarManager::getAnExhibitItemListNum() {
    return mGetAnExhibitItemList.mLength;
}

bool sBazaarManager::reqGetAnExhibitItemList() {
    unsigned int v3_3;
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBazaarItemList(mGetAnExhibitItemList)) {
        v3_3 = 0;
    } else {
        unsigned int v2_3;
        if (mItemListCtrl.mItemList.mLength == 0) {
            v2_3 = 0;
        } else {
            u32 v0_0 = mItemListCtrl.mItemList.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mItemListCtrl.mItemList.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mItemListCtrl.mItemList.mpArray[i0_3];
                    v1_0 = mItemListCtrl.mItemList.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    v2_3 = i0_3 + 1u;
                    break;
                }
            }
        }
        if (mItemListCtrl.mItemList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemListCtrl.mItemList.mpArray));
        }
        mItemListCtrl.mItemList.mpArray = nullptr;
        mItemListCtrl.mItemList.mBufsiz = 0;
        mItemListCtrl.mItemList.mLength = 0;
        mItemListCtrl.mSelectNo = -1;
        mGetAnExhibitItemReqResult = 1;
        v3_3 = (v2_3 & 0xFFFFFF00u) | 1u;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_3));
}

void sBazaarManager::setBazaarGetAnExhibitItemListToServer(void* packet) {
    nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES*>(packet);
    if (pPacket->Result() != 0) {
        return;
    }
    cBazaarItemListCtrl* pCtrl = &mItemListCtrl;
    for (u32 i = 0; i < mGetAnExhibitItemList.length(); i++) {
        CDataCommonU32* pItemId = mGetAnExhibitItemList.at(i);
        if (pItemId != nullptr) {
            rItemList::rItemParam* prItemParam = sItemManager::getInstance()->getItemParam(pItemId->m_unvalue);
            if (prItemParam != nullptr) {
                cBazaarItemListData* pData = new (16u) cBazaarItemListData;
                if (pData != nullptr) {
                    pData->setItemId(pItemId->m_unvalue);
                    pData->setEventNum(0);
                    pData->setItemParam(prItemParam);
                    pCtrl->mItemList.add(pData);
                }
            }
        }
    }
    const MtTypedArray<CDataBazaarItemNumOfExhibitionInfo>* pList = &pPacket->ItemList();
    for (u32 i = 0; i < pList->length(); i++) {
        const CDataBazaarItemNumOfExhibitionInfo* pListData = pList->at(i);
        u32 itemId = pListData->m_unItemId;
        for (u32 j = 0; j < pCtrl->mItemList.length(); j++) {
            cBazaarItemListData* pData = pCtrl->mItemList.at(j);
            if (pData->getItemId() == itemId) {
                pData->setEventNum(pListData->m_usNum);
                break;
            }
        }
    }
}

bool sBazaarManager::reqGetAnExhibitItemInfo(u32 itemId) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBazaarItemInfo(itemId)) {
        mItemInfoCtrl.init();
        mGetAnExhibitItemInfoReqResult = 1;
        return true;
    } else {
        return false;
    }
}

void sBazaarManager::setBazaarGetAnExhibitItemInfoToServer(void* packet) {
    cBazaarItemInfoCtrl* pCtrl = &mItemInfoCtrl;
    nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES*>(packet);
    const MtTypedArray<CDataBazaarItemInfo>* pList = &pPacket->m_BazaarItemList;
    for (u32 i = 0; i < pList->length(); i++) {
        cBazaarItemInfoData* pData = new (16u) cBazaarItemInfoData;
        if (pData != nullptr) {
            CDataBazaarItemInfo* pListData = pList->at(i);
            u32 itemId = pListData->m_ItemBaseInfo.m_unItemId;
            pData->setItemId(itemId);
            pData->setItemParam(sItemManager::getInstance()->getItemParam(itemId));
            pData->setBazaarId(pListData->m_ullBazaarId);
            pData->setSequence(pListData->m_usSequence);
            pData->setNum(pListData->m_ItemBaseInfo.m_usNum);
            pData->setPrice(pListData->m_ItemBaseInfo.m_unPrice);
            pData->setTime(pListData->m_llExhibitionTime);
            pCtrl->mItemInfo.add(pData);
        }
    }
}

bool sBazaarManager::reqGetAnExhibitItemHistory(u32 itemId) {
    unsigned int v3_3;
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBazaarItemHistory(itemId)) {
        v3_3 = 0;
    } else {
        unsigned int v2_3;
        if (mItemInfoCtrl.mItemHistory.mLength == 0) {
            v2_3 = 0;
        } else {
            u32 v0_0 = mItemInfoCtrl.mItemHistory.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mItemInfoCtrl.mItemHistory.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mItemInfoCtrl.mItemHistory.mpArray[i0_3];
                    v1_0 = mItemInfoCtrl.mItemHistory.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    v2_3 = i0_3 + 1u;
                    break;
                }
            }
        }
        if (mItemInfoCtrl.mItemHistory.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemInfoCtrl.mItemHistory.mpArray));
        }
        mItemInfoCtrl.mItemHistory.mpArray = nullptr;
        mItemInfoCtrl.mItemHistory.mBufsiz = 0;
        mItemInfoCtrl.mItemHistory.mLength = 0;
        mGetAnExhibitItemHistoryReqResult = 1;
        v3_3 = (v2_3 & 0xFFFFFF00u) | 1u;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_3));
}

void sBazaarManager::setBazaarGetAnExhibitItemHistoryToServer(void* packet) {
    cBazaarItemInfoCtrl* pCtrl = &mItemInfoCtrl;
    nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES*>(packet);
    const MtTypedArray<CDataBazaarItemHistoryInfo>* pList = &pPacket->m_BazaarItemHistoryList;
    for (u32 i = 0; i < pList->length(); i++) {
        cBazaarItemHistoryData* pData = new (16) cBazaarItemHistoryData;
        if (pData != nullptr) {
            CDataBazaarItemHistoryInfo* pListData = pList->at(i);
            u32 itemId = pListData->m_ItemBaseInfo.m_unItemId;
            pData->setItemId(itemId);
            pData->setItemParam(sItemManager::getInstance()->getItemParam(itemId));
            pData->setNum(pListData->m_ItemBaseInfo.m_usNum);
            pData->setPrice(pListData->m_ItemBaseInfo.m_unPrice);
            pData->setCreated(pListData->m_llBitDate);
            pCtrl->mItemHistory.add(pData);
        }
    }
}

bool sBazaarManager::createAnExhibitItemProceedsList(u32 itemNum, u8 storageType) {
    if (changeAnExhibitItemProceedsList(itemNum, storageType)) {
        return true;
    }
    u8 netStorageType = nItem::STORAGE_TYPE_GROUP_BAG;
    if (storageType != 1) {
        netStorageType = nItem::STORAGE_TYPE_GROUP_STORAGE;
    }
    CDataItemStorageIndicateNum* pData = new (16u) CDataItemStorageIndicateNum(itemNum, netStorageType);
    if (pData != nullptr) {
        mPurchaseItemList.add(pData);
    }
    return true;
}

bool sBazaarManager::reqGetAnExhibitItemProceeds() {
    cBazaarItemInfoCtrl* pCtrl = &mItemInfoCtrl;
    if (pCtrl->getSelectNo() < 0) {
        return false;
    }
    if (pCtrl->mItemInfo.length() <= static_cast<u32>(pCtrl->getSelectNo())) {
        return false;
    }
    cBazaarItemInfoData* pData = pCtrl->mItemInfo.at(pCtrl->getSelectNo());
    if (pData == nullptr) {
        return false;
    }
    if (!checkAnExhibitItemProceedsList()) {
        return false;
    }
    bool result = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->purchaseBazaarItem(pData->getBazaarId(), pData->getItemId(), pData->getSequence(), mPurchaseItemList);
    if (!result) {
        return false;
    }
    u32 itemNo = pData->getItemId();
    pCtrl->setItemId(itemNo);
    pCtrl->setItemParam(sItemManager::getInstance()->getItemParam(itemNo));
    mGetAnExhibitItemProceedsReqResult = GET_ANEXHIBIT_ITEM_PROCEEDS_REQ_RESULT_WAIT;
    return true;
}

void sBazaarManager::setBazaarGetAnExhibitItemProceedsToServer(void* packet) {
    cBazaarItemInfoCtrl* pCtrl = &mItemInfoCtrl;
    nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES*>(packet);
    pCtrl->setProceedsResult(pPacket->Result());
}

bool sBazaarManager::reqGetPrimLimit(u32 itemId) {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBazaarItemPrimLimit(itemId)) {
        mGetPrimLimitReqResult = 1;
        return true;
    } else {
        return false;
    }
}

void sBazaarManager::setBazaarGetPrimLimitToServer(void* packet) {
    sBazaarManager::cBazaarItemPrimLimit* pCtrl = &mItemPrimCtrl;
    nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES*>(packet);
    pCtrl->setItemId(pPacket->ItemId());
    pCtrl->setLow(pPacket->Low());
    pCtrl->setHigh(pPacket->High());
    pCtrl->setNumLimit(pPacket->m_usNum);
}

bool sBazaarManager::reqStartExhibitItem() {
    cBazaarItemPrimLimit* pCtrl = &mItemPrimCtrl;
    bool result = false;
    if (mExhibitItemList.length() == 0) {
        return result;
    }
    u8 serverStorageType;
    switch (mBagType) {
    case nCharacterData::ITEM_BAG_TYPE_STORAGE:
        serverStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
        break;
    case nCharacterData::ITEM_BAG_TYPE_EX_STORAGE:
        serverStorageType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
        break;
    default:
        serverStorageType = nItem::STORAGE_TYPE_BAG_MATERIAL;
        break;
    }
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(mBagType));
    if (pBag == nullptr) {
        return result;
    }
    for (u32 i = 0; i < mExhibitItemList.length(); i++) {
        CDataItemUIDList* pList = mExhibitItemList.at(i);
        u32 index = 0;
        if (!pBag->searchItemUID(pList->m_wstrUID, &index)) {
            return result;
        }
        cItemParam* pItemParam = pBag->getItemParam(index);
        if (pItemParam == nullptr) {
            return result;
        }
        if (pList->m_unNum > pCtrl->getNumLimit()) {
            return result;
        }
        if (pItemParam->getItemNo() != pCtrl->getItemId()) {
            return result;
        }
        if (pCtrl->getLow() > mExhibitItemPrice || pCtrl->getHigh() < mExhibitItemPrice) {
            return result;
        }
    }
    mExhibitItemCtrl.init();
    mExhibitItemCtrl.setItemId(pCtrl->getItemId());
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startBazaarExhibit(serverStorageType, mExhibitItemList, mExhibitItemPrice)) {
        return result;
    }
    mStartExhibitReqResult = START_EXHIBIT_RESULT_WAIT;
    return true;
}

void sBazaarManager::setBazaarExhibitItemToServer(void* packet) {
    sBazaarManager::cBazaarExhibitItemCtrl* pCtrl = &mExhibitItemCtrl;
    nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES*>(packet);
    pCtrl->setBazaarId(pPacket->BazaarId());
    pCtrl->setResult(pPacket->Result());
    pCtrl->setErrorType(pPacket->Error());
    if (pPacket->Result() == 0) {
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 134u), 20, nullptr, true, nullptr, nullptr, pCtrl->getItemId(), 0, 0u, 0u, nullptr, nullptr, nullptr, 0);
    }
}

bool sBazaarManager::reqReStartExhibitItem() {
    if (mCharInfoCtrl.mData.mLength != 0) {
        if (mCharInfoCtrl.getSelectNo() > -1) {
            if (static_cast<unsigned int>(mCharInfoCtrl.getSelectNo()) < mCharInfoCtrl.mData.mLength) {
                if (mCharInfoCtrl.mData.mpArray[static_cast<unsigned int>(mCharInfoCtrl.getSelectNo())] != nullptr) {
                    if (static_cast<sBazaarManager::cBazaarCharListData*>(mCharInfoCtrl.mData.mpArray[static_cast<unsigned int>(mCharInfoCtrl.getSelectNo())])->getItemId() != 0) {
                        if (static_cast<sBazaarManager::cBazaarCharListData*>(mCharInfoCtrl.mData.mpArray[static_cast<unsigned int>(mCharInfoCtrl.getSelectNo())])->getItemId() == mItemPrimCtrl.mItemId_pri) {
                            if (mExhibitItemPrice < mItemPrimCtrl.mLow_pri) {
                            } else {
                                if (mItemPrimCtrl.mHigh_pri < mExhibitItemPrice) {
                                } else {
                                    mExhibitItemCtrl.mBazaarId = 0;
                                    mExhibitItemCtrl.mResult = 0;
                                    mExhibitItemCtrl.mErrorType = 0;
                                    mExhibitItemCtrl.mItemId = 0;
                                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->restartBazaarExhibit(static_cast<sBazaarManager::cBazaarCharListData*>(mCharInfoCtrl.mData.mpArray[static_cast<unsigned int>(mCharInfoCtrl.getSelectNo())])->getBazaarId(), mExhibitItemPrice)) {
                                        mReStartExhibitReqResult = 1;
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

void sBazaarManager::setBazaarReExhibitItemToServer(void* packet) {
    cBazaarExhibitItemCtrl* pCtrl = &mExhibitItemCtrl;
    nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES*>(packet);
    pCtrl->setBazaarId(pPacket->BazaarId());
    pCtrl->setResult(pPacket->Result());
    pCtrl->setErrorType(pPacket->Error());
    cBazaarCharListCtrl* pListCtrl = &mCharInfoCtrl;
    if (pListCtrl->mData.length() != 0) {
        s32 selectIdx = pListCtrl->getSelectNo();
        if (selectIdx >= 0 && pListCtrl->mData.length() > static_cast<u32>(selectIdx)) {
            cBazaarCharListData* pData = pListCtrl->mData.at(selectIdx);
            if (pPacket->Result() == 0) {
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 135u), 20, nullptr, true, nullptr, nullptr, pData->getItemId(), 0, 0u, 0u, nullptr, nullptr, nullptr, 0);
            }
        }
    }
}

void sBazaarManager::setExhibitItemPrice(u32 price) {
    cBazaarItemPrimLimit* pCtrl = &mItemPrimCtrl;
    if (pCtrl->getLow() > price) {
        mExhibitItemPrice = pCtrl->getHigh();
    } else if (pCtrl->getHigh() < price) {
        mExhibitItemPrice = pCtrl->getHigh();
    }
    mExhibitItemPrice = price;
}

bool sBazaarManager::reqCancelExhibitItem() {
    bool result = false;
    cBazaarCharListCtrl* pCtrl = &mCharInfoCtrl;
    if (pCtrl->mData.length() == 0) {
        return result;
    }
    s32 selectIdx = pCtrl->getSelectNo();
    if (selectIdx < 0 || pCtrl->mData.length() <= static_cast<u32>(selectIdx)) {
        return result;
    }
    cBazaarCharListData* pData = pCtrl->mData.at(selectIdx);
    if (pData->getState() != cBazaarCharListData::STATE_EXHIBIT && pData->getState() != cBazaarCharListData::STATE_TIMEOVER) {
        return result;
    }
    mExhibitItemCtrl.init();
    mExhibitItemCtrl.setItemId(pData->getItemId());
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cancelBazaarExhibit(pData->getBazaarId())) {
        return result;
    }
    mCancelExhibitReqResult = CANCEL_EXHIBIT_RESULT_WAIT;
    return true;
}

void sBazaarManager::setBazaarCancelExhibitItemToServer(void* packet) {
    sBazaarManager::cBazaarExhibitItemCtrl* pCtrl = &mExhibitItemCtrl;
    nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES* pPacket = static_cast<nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES*>(packet);
    pCtrl->setBazaarId(pPacket->BazaarId());
    pCtrl->setResult(pPacket->Result());
    pCtrl->setErrorType(pPacket->Error());
    if (pPacket->Result() == 0) {
        sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 136u), 20, nullptr, true, nullptr, nullptr, pCtrl->getItemId(), 0, 0u, 0u, nullptr, nullptr, nullptr, 0);
    }
}

const MtDTI& sBazaarManager::cBazaarItemHistoryData::getDTI() const {
    return sBazaarManager::cBazaarItemHistoryData::DTI;
}

const MtDTI& sBazaarManager::cBazaarCharListData::getDTI() const {
    return sBazaarManager::cBazaarCharListData::DTI;
}

const MtDTI& sBazaarManager::cBazaarCharListCtrl::getDTI() const {
    return sBazaarManager::cBazaarCharListCtrl::DTI;
}

const MtDTI& sBazaarManager::cBazaarProceedsCtrl::getDTI() const {
    return sBazaarManager::cBazaarProceedsCtrl::DTI;
}

const MtDTI& sBazaarManager::cBazaarItemListData::getDTI() const {
    return sBazaarManager::cBazaarItemListData::DTI;
}

const MtDTI& sBazaarManager::cBazaarItemListCtrl::getDTI() const {
    return sBazaarManager::cBazaarItemListCtrl::DTI;
}

const MtDTI& sBazaarManager::cBazaarItemInfoData::getDTI() const {
    return sBazaarManager::cBazaarItemInfoData::DTI;
}

const MtDTI& sBazaarManager::cBazaarItemInfoCtrl::getDTI() const {
    return sBazaarManager::cBazaarItemInfoCtrl::DTI;
}

const MtDTI& sBazaarManager::cBazaarItemPrimLimit::getDTI() const {
    return sBazaarManager::cBazaarItemPrimLimit::DTI;
}

const MtDTI& sBazaarManager::cBazaarExhibitItemCtrl::getDTI() const {
    return sBazaarManager::cBazaarExhibitItemCtrl::DTI;
}

const MtDTI& sBazaarManager::getDTI() const {
    return sBazaarManager::DTI;
}

inline sBazaarManager::cBazaarCharListData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarCharListData::MyDTI sBazaarManager::cBazaarCharListData::DTI("sBazaarManager::cBazaarCharListData", &::MtObject::DTI, 88ul, 0u, 0u);

inline sBazaarManager::cBazaarCharListCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarCharListCtrl::MyDTI sBazaarManager::cBazaarCharListCtrl::DTI("sBazaarManager::cBazaarCharListCtrl", &::MtObject::DTI, 64ul, 0u, 0u);

inline sBazaarManager::cBazaarProceedsCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarProceedsCtrl::MyDTI sBazaarManager::cBazaarProceedsCtrl::DTI("sBazaarManager::cBazaarProceedsCtrl", &::MtObject::DTI, 16ul, 0u, 0u);

inline sBazaarManager::cBazaarItemListData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarItemListData::MyDTI sBazaarManager::cBazaarItemListData::DTI("sBazaarManager::cBazaarItemListData", &::MtObject::DTI, 32ul, 0u, 0u);

inline sBazaarManager::cBazaarItemListCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarItemListCtrl::MyDTI sBazaarManager::cBazaarItemListCtrl::DTI("sBazaarManager::cBazaarItemListCtrl", &::MtObject::DTI, 48ul, 0u, 0u);

inline sBazaarManager::cBazaarItemInfoData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarItemInfoData::MyDTI sBazaarManager::cBazaarItemInfoData::DTI("sBazaarManager::cBazaarItemInfoData", &::MtObject::DTI, 56ul, 0u, 0u);

inline sBazaarManager::cBazaarItemHistoryData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarItemHistoryData::MyDTI sBazaarManager::cBazaarItemHistoryData::DTI("sBazaarManager::cBazaarItemHistoryData", &::MtObject::DTI, 40ul, 0u, 0u);

inline sBazaarManager::cBazaarItemInfoCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarItemInfoCtrl::MyDTI sBazaarManager::cBazaarItemInfoCtrl::DTI("sBazaarManager::cBazaarItemInfoCtrl", &::MtObject::DTI, 96ul, 0u, 0u);

inline sBazaarManager::cBazaarItemPrimLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarItemPrimLimit::MyDTI sBazaarManager::cBazaarItemPrimLimit::DTI("sBazaarManager::cBazaarItemPrimLimit", &::MtObject::DTI, 24ul, 0u, 0u);

inline sBazaarManager::cBazaarExhibitItemCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::cBazaarExhibitItemCtrl::MyDTI sBazaarManager::cBazaarExhibitItemCtrl::DTI("sBazaarManager::cBazaarExhibitItemCtrl", &::MtObject::DTI, 32ul, 0u, 0u);

inline sBazaarManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sBazaarManager::MyDTI sBazaarManager::DTI("sBazaarManager", &::cSystem::DTI, 472ul, 0u, 0u);

template MtTypedArray<sBazaarManager::cBazaarCharListData>::~MtTypedArray();

template MtTypedArray<sBazaarManager::cBazaarItemListData>::~MtTypedArray();

template MtTypedArray<sBazaarManager::cBazaarItemHistoryData>::~MtTypedArray();

template MtTypedArray<sBazaarManager::cBazaarItemInfoData>::~MtTypedArray();

