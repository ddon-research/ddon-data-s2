// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <system_error>
#include "cItemParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cNetGameServer.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "rItemList.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cItemParam::MyDTI::newInstance() const {
    return new (16u) cItemParam;
}

void* cItemParam::operator new(size_t sz, u32 align) {
    return cItemParam::getAllocator()->memAlloc(sz, align, cItemParam::DTI.getID());
}

cItemParam::cItemParam() {
    init(0u);
}

void cItemParam::init(u32 key) {
    mItemParam.mItemNo = 0;
    mItemParam.mItemNum_Guard = 0;
    mItemParam.mFlag = 0;
    mItemParam.mKey = static_cast<unsigned short>(key);
    if (mWstrUID.value != nullptr) {
        if ("" != mWstrUID.ptr()) {
            if (sceAtomicAdd32Relaxed(&mWstrUID.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mWstrUID.value));
            }
            mWstrUID.value = nullptr;
        }
    }
    mCraftParam.mCraftPlusParam = 0;
    mCraftParam.mCraftElementItemNo[2] = 0;
    mCraftParam.mCraftElementItemNo[3] = 0;
    mCraftParam.mCraftElementItemNo[0] = 0;
    mCraftParam.mCraftElementItemNo[1] = 0;
    mpItemResParam = nullptr;
    mSlotType = 0;
    mCustomSort = 0;
    mEquipCharID = 0;
    mEquipPoint = 0;
    mEquipCharType = 0;
    mColorNo = 0;
    mCraftParam.mpElementParam[3] = nullptr;
    mCraftParam.mpElementParam[2] = nullptr;
    mCraftParam.mpElementParam[1] = nullptr;
    mCraftParam.mpElementParam[0] = nullptr;
}

void cItemParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "アイテムID", &mItemParam.mItemNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CSTRING, "アイテム名", reinterpret_cast<MT_MFUNC>(&::cItemParam::getItemName), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "個数", reinterpret_cast<MT_MFUNC>(&::cItemParam::getItemNum), reinterpret_cast<MT_MFUNC>(&::cItemParam::setItemNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mWstrUID", &mWstrUID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "カラー", &mColorNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "強化度", &mEquipPoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "装備枠", &mSlotType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "アイテムパラメータ", reinterpret_cast<MtObject* *>(&mpItemResParam), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "クラフト", static_cast<MtObject*>(&mCraftParam), 0u, 0u);
}

MT_CTSTR cItemParam::getItemName() {
    if ((mpItemResParam == nullptr) && ((mpItemResParam = sItemManager::getInstance()->getItemParam(mItemParam.mItemNo)) == nullptr)) {
        return "";
    }
    return mpItemResParam->getItemName();
}

static auto ddon_emit_0x0196fd50 __attribute__((used)) = &cItemParam::getItemNum;

static auto ddon_emit_0x0196fd60 __attribute__((used)) = &cItemParam::setItemNum;

void cCraftParam::init() {
    mCraftPlusParam = 0;
    mCraftElementItemNo[2] = 0;
    mCraftElementItemNo[3] = 0;
    mCraftElementItemNo[0] = 0;
    mCraftElementItemNo[1] = 0;
    mpElementParam[3] = nullptr;
    mpElementParam[2] = nullptr;
    mpElementParam[1] = nullptr;
    mpElementParam[0] = nullptr;
}

void cItemParam::copyParam(const cItemParam* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    memcpy(&mItemParam, &pSrc->mItemParam, sizeof(mItemParam));
    mWstrUID = pSrc->mWstrUID;
    mEquipCharID = pSrc->mEquipCharID;
    mEquipPoint = pSrc->mEquipPoint;
    mEquipCharType = pSrc->mEquipCharType;
    mColorNo = pSrc->mColorNo;
    mSlotType = pSrc->mSlotType;
    mCustomSort = pSrc->mCustomSort;
    mpItemResParam = sItemManager::getInstance()->getItemParam(pSrc->getItemNo());
    mCraftParam.copyParam(&pSrc->mCraftParam, mpItemResParam);
}

void cCraftParam::copyParam(const cCraftParam* pSrc, rItemList::rItemParam* pItemParam) {
    if (pSrc == nullptr) {
        return;
    }
    if (pItemParam == nullptr) {
        return;
    }
    const unsigned int t0 = pSrc->mCraftElementItemNo[0];
    mCraftElementItemNo[0] = t0;
    mpElementParam[0] = sItemManager::getInstance()->getItemParam(t0);
    const unsigned int t1 = pSrc->mCraftElementItemNo[1];
    mCraftElementItemNo[1] = t1;
    mpElementParam[1] = sItemManager::getInstance()->getItemParam(t1);
    const unsigned int t2 = pSrc->mCraftElementItemNo[2];
    mCraftElementItemNo[2] = t2;
    mpElementParam[2] = sItemManager::getInstance()->getItemParam(t2);
    const unsigned int t3 = pSrc->mCraftElementItemNo[3];
    mCraftElementItemNo[3] = t3;
    mpElementParam[3] = sItemManager::getInstance()->getItemParam(t3);
    mCraftPlusParam = pSrc->mCraftPlusParam;
}

bool cItemParam::isPlayerEquip() const {
    if (mEquipCharID != 0) {
        if ((mEquipCharType == 1) && (mEquipCharID == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId)) {
            return true;
        }
    }
    return false;
}

bool cItemParam::isPawnEquip() const {
    if (mEquipCharID != 0) {
        if ((mEquipCharType == 2) && (mEquipCharID != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId)) {
            return true;
        }
    }
    return false;
}

rItemList::ITEM_CATEGORY cItemParam::getItemCategory() {
    if ((mpItemResParam == nullptr) && ((mpItemResParam = sItemManager::getInstance()->getItemParam(mItemParam.mItemNo)) == nullptr)) {
        return rItemList::CATEGORY_NONE;
    }
    return mpItemResParam->getItemCategory();
}

u64 cItemParam::getItemPrice() {
    if ((mpItemResParam == nullptr) && ((mpItemResParam = sItemManager::getInstance()->getItemParam(mItemParam.mItemNo)) == nullptr)) {
        return 0;
    }
    return mpItemResParam->getPrice();
}

u8 cItemParam::getElementSlot() {
    if (mpItemResParam == nullptr) {
        rItemList::rItemParam* t0 = sItemManager::getInstance()->getItemParam(mItemParam.mItemNo);
        if ((mpItemResParam = t0) != nullptr) {
            u8 elementSlotNum = t0->getEleSlot();
            return static_cast<unsigned char>(mCraftParam.mCraftPlusParam + elementSlotNum);
        } else {
            return 0;
        }
    } else {
        u8 elementSlotNum = mpItemResParam->getEleSlot();
        return static_cast<unsigned char>(mCraftParam.mCraftPlusParam + elementSlotNum);
    }
}

u8 cItemParam::getColorSortNo() const {
    static const u8 color_sort_tbl[9] = {
        0,
        7,
        7,
        1,
        5,
        4,
        3,
        2,
        6,
    };
    if (mColorNo <= 8) {
        return color_sort_tbl[mColorNo];
    } else {
        return 7;
    }
}

MtObject* cCraftParam::MyDTI::newInstance() const {
    return new (16u) cCraftParam;
}

cCraftParam::cCraftParam() {
    init();
}

cCraftParam::~cCraftParam() {
}

void cCraftParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "エレメントID", &mCraftElementItemNo[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "強化素材", &mCraftPlusParam, 0u, 0u);
}

void cCraftParam::setPlusParam(u8 plus, rItemList::rItemParam* pItemParam) {
    if (pItemParam == nullptr) {
        return;
    }
    mCraftPlusParam = plus;
}

void cCraftParam::setElementItemNo(u32 no, u32 itemNo) {
    if (no <= 3u) {
        mCraftElementItemNo[no] = itemNo;
        mpElementParam[no] = sItemManager::getInstance()->getItemParam(itemNo);
    }
}

u32 cCraftParam::getElementItemNo(u32 no) const {
    if (no <= 3u) {
        return mCraftElementItemNo[no];
    } else {
        return 0;
    }
}

void cCraftParam::setElementItemParam(u32 no, u32 itemNo) {
    if (no <= 3u) {
        mpElementParam[no] = sItemManager::getInstance()->getItemParam(itemNo);
    }
}

rItemList::rItemParam* cCraftParam::getElementParam(u32 no) {
    if (no <= 3u) {
        return mpElementParam[no];
    } else {
        return nullptr;
    }
}

u32 cCraftParam::getElementEquipNum() const {
    return static_cast<u32>(((((mCraftElementItemNo[0] != 0) - (mCraftElementItemNo[1] <= 0u)) - (mCraftElementItemNo[2] <= 0u)) - (mCraftElementItemNo[3] <= 0u)) + 3);
}

const MtDTI& cCraftParam::getDTI() const {
    return cCraftParam::DTI;
}

const MtDTI& cItemParam::getDTI() const {
    return cItemParam::DTI;
}

inline cItemParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cItemParam::MyDTI cItemParam::DTI("cItemParam", &::MtObject::DTI, 120ul, 0u, 0u);

inline cCraftParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCraftParam::MyDTI cCraftParam::DTI("cCraftParam", &::MtObject::DTI, 64ul, 0u, 0u);

