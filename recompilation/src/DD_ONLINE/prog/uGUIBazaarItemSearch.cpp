// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "uGUIBazaarItemSearch.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFunctionReplacement.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopBase.h"
#include "uGUIPopDetail01.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(4) unsigned char uGUIBazaarItemSearch_mCategoryTag_bytes[8] __asm__("_ZN20uGUIBazaarItemSearch12mCategoryTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIBazaarItemSearch_mMenuTag_bytes[20] __asm__("_ZN20uGUIBazaarItemSearch8mMenuTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag1None_bytes[5] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag1NoneE") = {0x02, 0x01, 0x03, 0x0d, 0x13};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag2None_bytes[3] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag2NoneE") = {0x0e, 0x11, 0x12};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag3None_bytes[6] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag3NoneE") = {0x07, 0x08, 0x09, 0x0a, 0x0c, 0x16};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag4None_bytes[3] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag4NoneE") = {0x04, 0x05, 0x06};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag5None_bytes[5] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag5NoneE") = {0x14, 0x17, 0x1d, 0x1e, 0x1c};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag6None_bytes[2] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag6NoneE") = {0x18, 0x19};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag7None_bytes[2] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag7NoneE") = {0x1a, 0x1b};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTag8None_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTag8NoneE") = {0x1e};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagStone_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagStoneE") = {0x02};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagMetal_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagMetalE") = {0x01};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagSand_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagSandE") = {0x03};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagJewel_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagJewelE") = {0x0d};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagLiquid_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch14mMenuTagLiquidE") = {0x13};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagGrass_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagGrassE") = {0x0e};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagMushroom_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch16mMenuTagMushroomE") = {0x11};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagWoodchip_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch16mMenuTagWoodchipE") = {0x12};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagBark_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagBarkE") = {0x07};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagBone_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagBoneE") = {0x08};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagFang_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagFangE") = {0x09};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagHorn_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagHornE") = {0x0a};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagWing_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagWingE") = {0x0c};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagMeat_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagMeatE") = {0x16};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagCloth_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagClothE") = {0x04};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagThread_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch14mMenuTagThreadE") = {0x05};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagWool_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch12mMenuTagWoolE") = {0x06};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagBanderole_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch17mMenuTagBanderoleE") = {0x14};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagOther_bytes[3] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagOtherE") = {0x17, 0x1d, 0x1e};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagColor_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch13mMenuTagColorE") = {0x1c};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagElementWep_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch18mMenuTagElementWepE") = {0x18};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagElementArmor_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch20mMenuTagElementArmorE") = {0x19};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagSpecialWep_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch18mMenuTagSpecialWepE") = {0x1a};

alignas(1) unsigned char uGUIBazaarItemSearch_mMenuTagSpecialArmor_bytes[1] __asm__("_ZN20uGUIBazaarItemSearch20mMenuTagSpecialArmorE") = {0x1b};

alignas(4) unsigned char uGUIBazaarItemSearch_mBigCategoryMenuList_bytes[32] __asm__("_ZN20uGUIBazaarItemSearch20mBigCategoryMenuListE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00};

MtObject* uGUIBazaarItemSearch::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarItemSearch;
}

void* uGUIBazaarItemSearch::operator new(size_t sz, u32 align) {
    return uGUIBazaarItemSearch::getAllocator()->memAlloc(sz, align, uGUIBazaarItemSearch::DTI.getID());
}

MtObject* uGUIBazaarItemSearch::cCategoryData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(uGUIBazaarItemSearch::cCategoryData::DTI)->memAlloc(sizeof(uGUIBazaarItemSearch::cCategoryData), 16u, uGUIBazaarItemSearch::cCategoryData::DTI.getID())) uGUIBazaarItemSearch::cCategoryData;
}

MtObject* uGUIBazaarItemSearch::cCategoryBigData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarItemSearch::cCategoryBigData;
}

MtObject* uGUIBazaarItemSearch::cItemData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarItemSearch::cItemData;
}

MtObject* uGUIBazaarItemSearch::cSearchItemData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarItemSearch::cSearchItemData;
}

uGUIBazaarItemSearch::cCategoryBigData::~cCategoryBigData() {
    mData.deleteAll(true);
}

uGUIBazaarItemSearch::uGUIBazaarItemSearch() : uGUIBase(5u, false) {
    orBaseF(BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    mpObjMsgSearchNumTxt = nullptr;
    mpObjMsgSearchNum = nullptr;
    mpObjMsgSearchAnnounce = nullptr;
    mpObjMsgNumTxt = nullptr;
    mpObjMsgSubHeader01 = nullptr;
    mpObjMsgSubHeader00 = nullptr;
    mpObjMsgSearchHeader01 = nullptr;
    mpObjMsgSearchHeader00 = nullptr;
    mpObjMsgTitleSub = nullptr;
    mpObjMsgTitle = nullptr;
    mpGMDRes = nullptr;
    mpGUIRes = nullptr;
    mpItemDetail = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mpItemListResultMsg = nullptr;
    mBigPullDownSelOld = 0;
    mStay = false;
    mIsBegin = false;
    mFocus = false;
    mpHnumboxCtrl = nullptr;
    mpPageCtrl = nullptr;
    mpItemListCtrl = nullptr;
    mpMenuCtrl = nullptr;
    mpCategoryCtrl = nullptr;
    mListTopOld = 0;
    mFreewordNum = 0u;
    for (u32 i = 0; i < 16; i++) {
        mKeyword[i].key = nullptr;
        mKeyword[i].bNot = false;
        mKeyword[i].bOr = false;
    }
    mIsCancel = false;
    mIsDecide = false;
    for (u32 i = 0; i < BIS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    mPointerOfs = MtVector2(0.0f, 0.0f);
    mIsSearchOver = false;
    mMainCategoryIdx = 0u;
    mSubCategoryIdx = 0u;
}

uGUIBazaarItemSearch::~uGUIBazaarItemSearch() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIBazaarItemSearch::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "開始", static_cast<MT_MFUNC>(&::uGUIBazaarItemSearch::begin), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarItemSearch::hide), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_STRING, "Filter", reinterpret_cast<MT_MFUNC>(&::uGUIBazaarItemSearch::getKeyword), reinterpret_cast<MT_MFUNC>(&::uGUIBazaarItemSearch::setKeyword), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void uGUIBazaarItemSearch::begin() {
    replacePriority(11u);
    if (mFreeword.value != nullptr) {
        if ("" != mFreeword.ptr()) {
            if (sceAtomicAdd32Relaxed(&mFreeword.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mFreeword.value));
            }
            mFreeword.value = nullptr;
        }
    }
    mIsBegin = true;
    mFocus = true;
    mStay = false;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarItemSearch::updateInit);
}

void uGUIBazaarItemSearch::hide() {
    mFocus = false;
    mpItemListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->setFocus(false);
    }
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->setFocus(false);
        setWindowActive(false);
        mMainCategoryIdx = static_cast<u32>(mCateBigPullDown.getIdx());
        mSubCategoryIdx = static_cast<u32>(mCateSmallPullDown.getIdx());
        mStay = false;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mIsBegin = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarItemSearch::updateWait);
    } else {
        setWindowActive(false);
        mMainCategoryIdx = static_cast<u32>(mCateBigPullDown.getIdx());
        mSubCategoryIdx = static_cast<u32>(mCateSmallPullDown.getIdx());
        mStay = false;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mIsBegin = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarItemSearch::updateWait);
    }
}

MT_CTSTR uGUIBazaarItemSearch::getKeyword() {
    return mFreeword.ptr();
}

void uGUIBazaarItemSearch::setKeyword(MtString& keyword) {
    mFreeword = keyword;
}

bool uGUIBazaarItemSearch::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZZAR_ITEMSEARCH_GUI"), 129u, 1419397670l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarItemSearch::move() {
    mIsCancel = false;
    mIsDecide = false;
    this->uGUIBase::move();
}

void uGUIBazaarItemSearch::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    
    setPlay(true);
    setFlowAndInit(6, false);
    setDraw(false);
    
    cGUIInstance* pInst = getInstance(6, false);
    applyCast(mpObjMsgTitle, getObjectFromId(pInst, 2));
    applyCast(mpObjMsgTitleSub, getObjectFromId(pInst, 3));
    
    applyCast(mpObjMsgSearchHeader00, getObjectFromId(getInstance(9, false), 3));
    applyCast(mpObjMsgSearchHeader01, getObjectFromId(getInstance(0x28, false), 3));
    
    applyCast(mpObjMsgSubHeader00, getObjectFromId(getInstance(0xa, false), 3));
    applyCast(mpObjMsgSubHeader01, getObjectFromId(getInstance(0x22, false), 3));
    
    applyCast(mpObjMsgNumTxt, getObjectFromId(getInstance(0x25, false), 2));
    applyCast(mpObjMsgSearchAnnounce, getObjectFromId(getInstance(0x7a, false), 2));
    
    applyCast(mpObjMsgSearchNumTxt, getObjectFromId(getInstance(0x65, false), 2));
    applyCast(mpObjMsgSearchNum, getObjectFromId(getInstance(0x65, false), 3));
    
    const f32 selCursorW = static_cast<f32>(getVariableInitParamS32FromId(3));
    const f32 selCursorH = static_cast<f32>(getVariableInitParamS32FromId(4));
    const f32 ofsY = static_cast<f32>(getVariableInitParamS32FromId(13));
    const MtFloat2 selCursorSize(selCursorW, selCursorH);
    pInst = getInstance(0x50, false);
    mPointerOfs = MtVector2(-30.0f, 16.0f);
    mItemSelCursor.setPointerPosOfs(mPointerOfs);
    mItemSelCursor.setup(this, pInst, selCursorSize, ofsY);
    mItemSelCursor.setVisible(false);
    
    pInst = getInstance(0x23, false);
    mCateSearchBtn.setup(this, pInst, getMsg(7), -1.0f);
    pInst = getInstance(0x41, false);
    mFreeSearchBtn.setup(this, pInst, getMsg(7), -1.0f);
    
    pInst = getInstance(0x6c, false);
    mNumPageBtn.setup(this, pInst, 0, 0, 0);
    mNumPageBtn.addMouseWheelTouchListInstAnimation(0x48);
    mNumPageBtn.setVisible(false);
    
    cGUIInstance* pPulldown = getInstance(0xb, false);
    cGUIInstance* pMaskPulldown = getInstance(0xf, false);
    cGUIInstance* pWindow = getInstance(0xd, false);
    cGUIInstance* pCursor = getInstance(0x16, false);
    cGUIInstance* pMaskPulldownList = getInstance(0xe, false);
    cGUIInstance* pMsgList = getInstance(0x7d, false);
    cGUIInstance* pNullPullScrollId = getInstance(0x11, false);
    cGUIInstance* pNullScroll01Id = getInstance(0x13, false);
    cGUIInstance* pScrbar = getInstance(0x15, false);
    f32 uiWidth = static_cast<f32>(getVariableInitParamS32FromId(5));
    s32 visibleSize = 8;
    mCateBigPullDown.setup(this, pPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, pMsgList, pNullPullScrollId, pNullScroll01Id, pScrbar, uiWidth, visibleSize);
    mBigPullDownSelOld = 0;
    
    pPulldown = getInstance(0x18, false);
    pMaskPulldown = getInstance(0x19, false);
    pWindow = getInstance(0x1b, false);
    pCursor = getInstance(0x1c, false);
    pMaskPulldownList = getInstance(0x1e, false);
    pMsgList = getInstance(0x7e, false);
    pNullPullScrollId = getInstance(0x1a, false);
    pNullScroll01Id = getInstance(0x1f, false);
    pScrbar = getInstance(0x1d, false);
    uiWidth = static_cast<f32>(getVariableInitParamS32FromId(5));
    visibleSize = 10;
    mCateSmallPullDown.setup(this, pPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, pMsgList, pNullPullScrollId, pNullScroll01Id, pScrbar, uiWidth, visibleSize);
    
    cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(0x24, false));
    s32 rankMin = 1;
    s32 rankMax = 99;
    s32 rankDefault = 1;
    mNumBoxBtn.setup(this, pInstAnim, rankMin, rankMax, rankDefault);
    
    const f32 texBoxW = static_cast<f32>(getVariableInitParamS32FromId(6));
    const f32 texBoxH = static_cast<f32>(getVariableInitParamS32FromId(7));
    const MtFloat2 texBoxSize(texBoxW, texBoxH);
    pInst = getInstance(0x44, false);
    mTextBox.setup(this, pInst, texBoxSize, "", 16, true);
    
    mCloseButton.setup(this, getInstance(0x45, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIBazaarItemSearch::evCtrlCancelMenu));
    
    cGUIInstance* pInstOrg = getInstance(0x4a, false);
    for (s32 i = 0; i < ITEM_LIST_NUM; i++) {
        cItemData* pItemData = &mItemData[i];
        pItemData->mpInstItemData = ManageDuplicateAuto(getInstance(0x4a, false));
        copyInstanceExecuteTree(getInstance(0x4a, false), pItemData->mpInstItemData);
        setInstanceVisibleTree(pItemData->mpInstItemData, false);
        static_cast<cGUIInstNull*>(pItemData->mpInstItemData)->setPositionY(static_cast<cGUIInstNull*>(pInstOrg)->mPosition.y + selCursorH * static_cast<f32>(i));
        applyCast(pItemData->mpInstAnimMsgList, static_cast<cGUIInstAnimation*>(pItemData->mpInstItemData->getDuplicateInstanceFromId(0x47)));
        applyCast(pItemData->mpObjMsgItemName, pItemData->mpInstAnimMsgList->getObjectFromId(2));
        applyCast(pItemData->mpObjMsgItemNum, pItemData->mpInstAnimMsgList->getObjectFromId(3));
        applyCast(pItemData->mpObjMouseOver, pItemData->mpInstAnimMsgList->getObjectFromId(10));
        cGUIInstance* pInstItemIcon = pItemData->mpInstItemData->getDuplicateInstanceFromId(0x4c);
        cGUIInstance* pInstFixIconBase = pItemData->mpInstItemData->getDuplicateInstanceFromId(0x4d);
        cGUIInstance* pInstFixIconInfo = pItemData->mpInstItemData->getDuplicateInstanceFromId(0x4e);
        pItemData->mItemIcon.setup(this, pInstItemIcon, pInstFixIconBase, pInstFixIconInfo);
        pItemData->mItemIcon.setSize(static_cast<uGUIBase::cReferenceUIIconItem::SIZE>(0x26));
    }
    setInstanceVisibleTree(pInstOrg, false);
    setInstanceExecuteTree(pInstOrg, false);
    
    pInst = getInstance(0x7b, false);
    mBtnGuide.setup(this, pInst, 0.0f);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblBISGuide[1] = {
        uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM
    };
    for (u32 i = 0; i < BIS_BIT_MAX; i++) {
        mTblGuide[i].copy(tblBISGuide[i]);
    }
    mBtnGuide.setGuideTable(mTblGuide);
    
    mpCategoryCtrl = createControl<uGUIBase::cHorizontalList>(CATEGORY_TAG_NUM, mCategoryTag, CATEGORY_TAG_NUM);
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->setUsePresetSE(true);
        mpCategoryCtrl->setPresetSE(4, 0);
        mpCategoryCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectCategory, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
        mpCategoryCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectCategory, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
        mpCategoryCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlDecideCategory, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
        mpCategoryCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlDecideCategory, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpCategoryCtrl->setFocus(false);
        mpCategoryCtrl->addMouseTouchList(mCateBigPullDown.getInstance(), mCateBigPullDown.getMouseOverObject(), 0, nullptr, 1, 1, -1);
        mpCategoryCtrl->addMouseTouchList(mCateSmallPullDown.getInstance(), mCateSmallPullDown.getMouseOverObject(), 1, nullptr, 1, 1, -1);
    }
    
    mpMenuCtrl = createControl<uGUIBase::cVerticalList>(MENU_TAG_NUM, mMenuTag, MENU_TAG_NUM);
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->setUsePresetSE(true);
        mpMenuCtrl->setPresetSE(4, 0);
        mpMenuCtrl->setPresetSE(5, 5);
        mpMenuCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectMenu, static_cast<nGUIExt::MSG_REASON>(0), nullptr);
        mpMenuCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectMenu, static_cast<nGUIExt::MSG_REASON>(1), nullptr);
        mpMenuCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlDecideMenu, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
        mpMenuCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlCancelMenu, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
        mpMenuCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlStartMenu, static_cast<nGUIExt::MSG_REASON>(8), nullptr);
        mpMenuCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlDecideMenu, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpMenuCtrl->addMouseTouchList(mNumBoxBtn.getInstance(), mNumBoxBtn.getMouseOverObject(), 1, nullptr, 1, 1, -1);
        mpMenuCtrl->addMouseTouchList(mCateSearchBtn.getInstance(), mCateSearchBtn.getMouseOverObject(), 2, nullptr, 1, 1, -1);
        mpMenuCtrl->addMouseTouchList(mTextBox.getInstance(), mTextBox.getMouseOverObject(), 3, nullptr, 1, 1, -1);
        mpMenuCtrl->addMouseTouchList(mFreeSearchBtn.getInstance(), mFreeSearchBtn.getMouseOverObject(), 4, nullptr, 1, 1, -1);
        mpMenuCtrl->setFocus(false);
    }
    
    mpItemListCtrl = createControl<uGUIBase::cVerticalList>(ITEM_LIST_NUM, nullptr, ITEM_LIST_NUM);
    if (mpItemListCtrl != nullptr) {
        mpItemListCtrl->setUsePresetSE(true);
        mpItemListCtrl->setPresetSE(4, 0);
        mpItemListCtrl->setPresetSE(5, 0);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectList, static_cast<nGUIExt::MSG_REASON>(0), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectList, static_cast<nGUIExt::MSG_REASON>(1), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlDecideList, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlCancelList, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlDecideList, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectList, static_cast<nGUIExt::MSG_REASON>(38), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectList, static_cast<nGUIExt::MSG_REASON>(36), nullptr);
        mpItemListCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectList, static_cast<nGUIExt::MSG_REASON>(35), nullptr);
        mpItemListCtrl->setFocus(false);
    }
    
    mpPageCtrl = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setUsePresetSE(true);
        mpPageCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectPage, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
        mpPageCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectPage, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
        mpPageCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlSelectPage, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpPageCtrl->setFocus(false);
        mNumPageBtn.setOwnerCtrl(mpPageCtrl);
    }
    
    mpHnumboxCtrl = createControl<uGUIBase::cHorizontalList>(mNumBoxBtn.getMax(), nullptr, 1);
    if (mpHnumboxCtrl != nullptr) {
        mpHnumboxCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlLRSelectMenu, static_cast<nGUIExt::MSG_REASON>(2), nullptr);
        mpHnumboxCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlLRSelectMenu, static_cast<nGUIExt::MSG_REASON>(3), nullptr);
        mpHnumboxCtrl->setMessageEvent(&uGUIBazaarItemSearch::evCtrlLRSelectMenu, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpHnumboxCtrl->setLoop(true);
        mpHnumboxCtrl->setFocus(false);
        mNumBoxBtn.addMouseTouchList(mpHnumboxCtrl, 0);
    }
    
    for (u32 tag = 0; tag < CATEGORY_BIG_TAG_NUM; tag++) {
        cCategoryBigData* pBigData = &mCategoryList[tag];
        const CATEGORY_BIG_DATA* pBigTable = nullptr;
        for (u32 bigCateIdx = 0; bigCateIdx < CATEGORY_BIG_TAG_NUM; bigCateIdx++) {
            if (tag == mBigPulldownMsg[bigCateIdx].mTag) {
                pBigTable = &mBigPulldownMsg[bigCateIdx];
                break;
            }
        }
        pBigData->mStr = getMsg(pBigTable->mGmdIdx);
        pBigData->mTag = pBigTable->mTag;
        const CATEGORY_DATA* pSmall = pBigTable->mpTable;
        for (s32 j = 0; j < pBigTable->mTableNum; j++) {
            const CATEGORY_DATA* pSmallTmp = &pSmall[j];
            cCategoryData* pData = new (16u) cCategoryData();
            if (pData != nullptr) {
                pData->mStr = getMsg(pSmallTmp->mGmdIdx);
            }
            pBigData->mData.add(pData);
        }
    }
    
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlayingFlow(getFlow(6), true);
    play(0.0f);
    setNextFunc(&uGUIBazaarItemSearch::updateInit);
}

u32 uGUIBazaarItemSearch::evCtrlCancelMenu(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlSelectCategory(cControl::Message* msg) {
    setInputEvent(68u);
    switch (msg->pSender->getCurrentTag()) {
    case CATEGORY_TAG_BIG:
        mCateSmallPullDown.setFocus(false);
        mCateBigPullDown.setFocus(true);
        break;
    case CATEGORY_TAG_SMALL:
        mCateBigPullDown.setFocus(false);
        mCateSmallPullDown.setFocus(true);
        break;
    }
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlDecideCategory(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        if (msg->mouse_hit_id < 0) {
            return 0;
        }
        if (mpItemListCtrl->getFocus()) {
            evCtrlCancelList(msg);
        }
    }
    setInputEvent(68u);
    switch (msg->pSender->getCurrentTag()) {
    case CATEGORY_TAG_BIG:
        referenceFocusAllOff();
        mCateBigPullDown.setFocus(true);
        mCateBigPullDown.wakeup();
        mpCategoryCtrl->setFocus(false);
        mpMenuCtrl->setFocus(false);
        mpHnumboxCtrl->setFocus(false);
        break;
    case CATEGORY_TAG_SMALL:
        referenceFocusAllOff();
        mCateSmallPullDown.setFocus(true);
        mCateSmallPullDown.wakeup();
        mpCategoryCtrl->setFocus(false);
        mpMenuCtrl->setFocus(false);
        mpHnumboxCtrl->setFocus(false);
        break;
    }
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlSelectMenu(cControl::Message* msg) {
    setInputEvent(0x44);
    switch (msg->pSender->getCurrentTag()) {
        case 0: {
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->clrCtrlF(8);
            }
            bool isBigPull = false;
            bool isSmallPull = false;
            if (mpMenuCtrl->getCurrentTag() == 0 && mpCategoryCtrl->getCurrentTag() == 0) {
                isBigPull = true;
            } else {
                isSmallPull = true;
            }
            if (isBigPull) {
                mCateBigPullDown.setFocus(true);
            } else {
                mCateBigPullDown.setFocus(false);
            }
            if (isSmallPull) {
                mCateSmallPullDown.setFocus(true);
            } else {
                mCateSmallPullDown.setFocus(false);
            }
            mNumBoxBtn.setFocus(false);
            mCateSearchBtn.setFocus(false);
            mFreeSearchBtn.setFocus(false);
            mTextBox.setFocus(false);
            break;
        }
        case 1:
    switch (msg->reason) {
                case 2:
                    setInputEvent(0x47);
                    break;
                case 3:
                    setInputEvent(0x48);
                    break;
                default:
                    setInputEvent(0x49);
                    break;
            }
            break;
        case 2:
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mCateSmallPullDown.setFocus(false);
            mCateBigPullDown.setFocus(false);
            mNumBoxBtn.setFocus(false);
            mCateSearchBtn.setFocus(true);
            mFreeSearchBtn.setFocus(false);
            mTextBox.setFocus(false);
            break;
        case 3:
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mCateSmallPullDown.setFocus(false);
            mCateBigPullDown.setFocus(false);
            mNumBoxBtn.setFocus(false);
            mCateSearchBtn.setFocus(false);
            mFreeSearchBtn.setFocus(false);
            mTextBox.setFocus(true);
            break;
        case 4:
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mCateSmallPullDown.setFocus(false);
            mCateBigPullDown.setFocus(false);
            mNumBoxBtn.setFocus(false);
            mCateSearchBtn.setFocus(false);
            mFreeSearchBtn.setFocus(true);
            mTextBox.setFocus(false);
            break;
    }
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlDecideMenu(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_DECIDE) {
        if (msg->mouse_hit_id < 0) {
            return 0;
        }
        if (mpItemListCtrl->getFocus()) {
            evCtrlCancelList(msg);
        }
    }
    setInputEvent(68u);
    switch (msg->pSender->getCurrentTag()) {
        case MENU_TAG_CATEGORY:
            mNumBoxBtn.setFocus(false);
            mCateSearchBtn.setFocus(false);
            mFreeSearchBtn.setFocus(false);
            mTextBox.setFocus(false);
            break;
        case MENU_TAG_RANK:
            referenceFocusAllOff();
            mNumBoxBtn.setFocus(true);
            break;
        case MENU_TAG_FREEWORD:
            referenceFocusAllOff();
            mTextBox.setFocus(true);
            mTextBox.wakeupKeyboard();
            mpMenuCtrl->setFocus(false);
            mpCategoryCtrl->setFocus(false);
            mpHnumboxCtrl->setFocus(false);
            setNextFunc(&uGUIBazaarItemSearch::updateFreeWordWait);
            break;
        case MENU_TAG_CATEGORY_SEARCH:
        case MENU_TAG_FREEWORD_SEARCH:
            if (msg->reason == nGUIExt::MOUSE_DECIDE) {
                evCtrlSelectMenu(msg);
            }
            setInputEvent(70u);
            break;
        default:
            break;
    }
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlStartMenu(cControl::Message* msg) {
    if (mpMenuCtrl->getCurrentTag() == MENU_TAG_RANK) {
        setInputEvent(75u);
    }
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlSelectList(cControl::Message* msg) {
    setInputEvent(74u);
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlDecideList(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlCancelList(cControl::Message* msg) {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    cGUIObjMessage* t0 = mpObjMsgSearchAnnounce;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 80u), 0u, false);
    retSearchToMove();
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlSelectPage(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIBazaarItemSearch::evCtrlLRSelectMenu(cControl::Message* msg) {
    bool isSelect = false;
    if (msg->reason == nGUIExt::TRG_LEFT) {
        setInputEvent(INPUT_EVENT_SELECT_RANK_LEFT);
        isSelect = true;
    }
    if (msg->reason == nGUIExt::TRG_RIGHT) {
        setInputEvent(INPUT_EVENT_SELECT_RANK_RIGHT);
        isSelect = true;
    }
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        mpMenuCtrl->setCurrentPos(1, false);
        if (msg->click_vol == 0) {
            setInputEvent(INPUT_EVENT_SELECT_RANK_LEFT);
        } else if (msg->click_vol == 1) {
            setInputEvent(INPUT_EVENT_SELECT_RANK_RIGHT);
        } else {
            setInputEvent(76);
        }
        if (mpItemListCtrl->getFocus()) {
            evCtrlCancelList(msg);
        }
        isSelect = true;
    }
    if (isSelect) {
        referenceFocusAllOff();
        mNumBoxBtn.setFocus(true);
    }
    return 0;
}

void uGUIBazaarItemSearch::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(6), true);
        play(0.0f);
        initialize();
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIBazaarItemSearch::updateMove);
    }
}

void uGUIBazaarItemSearch::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIBazaarItemSearch::moveInput() {
    if (!isDraw() || mStay) {
        return;
    }
    const bool is_busy_numbox = mNumBoxBtn.getMode() == uGUIBase::cReferenceUINumBox::MODE_EDIT;
    const bool is_busy_textbox = mTextBox.isWakeupKeyboard();
    mNumBoxBtn.moveInput();
    mTextBox.execute();
    if (mpCategoryCtrl != nullptr && mpCategoryCtrl->getFocus()) {
        mpCategoryCtrl->execute();
    }
    if (mpMenuCtrl != nullptr && mpMenuCtrl->getFocus()) {
        mpMenuCtrl->execute();
    }
    if (mpItemListCtrl != nullptr && mpItemListCtrl->getFocus()) {
        mpItemListCtrl->execute();
    }
    if (mpPageCtrl != nullptr && mpPageCtrl->getFocus()) {
        mNumPageBtn.execute();
        mpPageCtrl->execute();
    }
    if (mpHnumboxCtrl != nullptr && mpHnumboxCtrl->getFocus()) {
        mpHnumboxCtrl->execute();
    }
    mCateBigPullDown.execute();
    mCateSmallPullDown.execute();
    if (!is_busy_numbox && !is_busy_textbox) {
        mCloseButton.execute();
    }
}

void uGUIBazaarItemSearch::moveEvent() {
    if (!mCateBigPullDown.moveEvent() && !mCateSmallPullDown.moveEvent()) {
        switch (getInputEvent() - 52u) {
        case 0:
        case 1:
        case 17:
            evSelectPage();
            break;
        case 14: {
            mItemSelCursor.setCtrlPos(mpItemListCtrl->getCurrentPos(), false);
            u32 selectList = mListTopOld + mpItemListCtrl->getCurrentPos();
            sBazaarManager::getInstance()->getBazaarItemListCtrl()->setSelectNo(selectList);
            if (sBazaarManager::getInstance()->getBazaarItemListCtrl()->mItemList.length() > selectList) {
                sBazaarManager::cBazaarItemListData* pData = sBazaarManager::getInstance()->getBazaarItemListCtrl()->mItemList.at(selectList);
                if (pData != nullptr) {
                    mIsDecide = true;
                    u32 reqSe = 4;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
                    if (mpItemDetail != nullptr) {
                        mpItemDetail->kill();
                        mpItemDetail = nullptr;
                    }
                }
            }
            break;
        }
        case 15:
            if (mpItemListCtrl->getFocus()) {
                setObjectMessage(mpObjMsgSearchAnnounce, getMsg(80), 0, false);
                retSearchToMove();
            }
            mIsCancel = true;
            break;
        case 18: {
            referenceFocusAllOff();
            if (mpMenuCtrl != nullptr) {
                mpMenuCtrl->orCtrlF(8);
            }
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            createSearchItemList();
            if (mIsSearchOver) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(92), 1, nullptr, nullptr, 0, 0, true);
                mIsSearchOver = false;
            }
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->setCurrentPos(0, false);
            }
            mpItemListCtrl->setCurrentPos(0, false);
            mItemSelCursor.setCtrlPos(0, false);
            u32 reqSe = 4;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
            setNextFunc(&uGUIBazaarItemSearch::updateSearch);
            break;
        }
        case 19:
        case 20:
        case 21:
            eventSelectRank();
            break;
        case 22:
            mItemSelCursor.setCtrlPos(mpItemListCtrl->getCurrentPos(), false);
            break;
        case 24:
            eventSelectRank();
        case 23:
            eventRankDirect();
            break;
        default:
            break;
        }
    }
    mNumBoxBtn.moveEvent();
}

void uGUIBazaarItemSearch::retSearchToMove() {
    referenceFocusAllOff();
    mpMenuCtrl->setFocus(true);
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->clrCtrlF(8);
    }
    switch (mpMenuCtrl->getCurrentTag()) {
        case 0:
            if (mpCategoryCtrl->getCurrentTag() == 0) {
                mCateBigPullDown.setFocus(true);
            } else {
                mCateSmallPullDown.setFocus(true);
            }
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->clrCtrlF(8);
            }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            break;
        case 1:
            mNumBoxBtn.setFocus(true);
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->clrCtrlF(8);
            }
            break;
        case 2:
            mCateSearchBtn.setFocus(true);
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            break;
        case 3:
            mTextBox.setFocus(true);
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            break;
        case 4:
            mFreeSearchBtn.setFocus(true);
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl != nullptr) {
                mpCategoryCtrl->orCtrlF(8);
            }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl != nullptr) {
                mpHnumboxCtrl->orCtrlF(8);
            }
            break;
    }
    clearItemList();
    mpItemListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    mItemSelCursor.setVisible(false);
    mpObjMsgSearchAnnounce->setVisible(true);
    mNumPageBtn.setVisible(false);
    setObjectMessage(mpObjMsgSearchNum, "0", 0, false);
    setNextFunc(&uGUIBazaarItemSearch::updateMove);
}

void uGUIBazaarItemSearch::evSelectPage() {
    sBazaarManager::cBazaarItemListCtrl* pCtrl = sBazaarManager::getInstance()->getBazaarItemListCtrl();
    s32 listNum = pCtrl->getListNum();
    listNum -= mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() * ITEM_LIST_NUM : 0;
    if (listNum >= ITEM_LIST_NUM) {
        resetItemListNum(ITEM_LIST_NUM, mpItemListCtrl->getCurrentPos());
        mItemSelCursor.setCtrlPos(mpItemListCtrl->getCurrentPos(), false);
    } else {
        s32 currentPos = mpItemListCtrl->getCurrentPos();
        if (currentPos >= listNum) {
            currentPos = listNum - 1;
            if (currentPos < 0) {
                currentPos = 0;
            }
        }
        resetItemListNum(listNum, currentPos);
        mItemSelCursor.setCtrlPos(mpItemListCtrl->getCurrentPos(), false);
    }
}

__attribute__((weak)) bool uGUIBazaarItemSearch::createSearchItemList() {
    DDON_STUB("uGUIBazaarItemSearch::createSearchItemList")
    return {};
}

void uGUIBazaarItemSearch::updateSearch() {
    if (!mpItemListCtrl->getFocus()) {
        switch (sBazaarManager::getInstance()->getResultGetAnExhibitItem()) {
        case sBazaarManager::GET_ANEXHIBIT_ITEM_REQ_RESULT_NONE:
            if (sBazaarManager::getInstance()->getAnExhibitItemListNum() == 0 || !sBazaarManager::getInstance()->reqGetAnExhibitItemList()) {
                setObjectMessage(mpObjMsgSearchAnnounce, getMsg(81), 0, false);
                retSearchToMove();
            }
            break;
        case sBazaarManager::GET_ANEXHIBIT_ITEM_REQ_RESULT_WAIT:
            break;
        case sBazaarManager::GET_ANEXHIBIT_ITEM_REQ_RESULT_SUCCESS:
        case sBazaarManager::GET_ANEXHIBIT_ITEM_REQ_RESULT_ERROR: {
            s32 listNum = createItemList();
            MtString strNum;
            strNum.format("%d", listNum);
            setObjectMessage(mpObjMsgSearchNum, strNum.ptr(), 0, false);
            if (listNum > 0) {
                mpObjMsgSearchAnnounce->setVisible(false);
                u32 pageNum = listNum / ITEM_LIST_NUM;
                if (listNum % ITEM_LIST_NUM != 0) { pageNum++; }
                mNumPageBtn.setVisible(true);
                mpPageCtrl->resetItemNum(pageNum, nullptr, mpPageCtrl ? mpPageCtrl->getCurrentPos() : 0);
                mNumPageBtn.setOwnerCtrl(mpPageCtrl);
                if (pageNum > 1) { mpPageCtrl->setFocus(true); }
                if (static_cast<u32>(listNum) > ITEM_LIST_NUM) {
                    listNum -= (mpPageCtrl ? mpPageCtrl->getCurrentPos() : 0) * ITEM_LIST_NUM;
                    if (static_cast<u32>(listNum) > ITEM_LIST_NUM) {
                        resetItemListNum(ITEM_LIST_NUM, mpItemListCtrl->getCurrentPos());
                    } else {
                        resetItemListNum(listNum, mpItemListCtrl->getCurrentPos());
                    }
                } else {
                    resetItemListNum(listNum, mpItemListCtrl->getCurrentPos());
                }
                mItemSelCursor.setCtrlPos(mpItemListCtrl->getCurrentPos(), false);
                mpItemListCtrl->setFocus(true);
                mItemSelCursor.setVisible(true);
                createItemDetail();
                mListTopOld = -1;
            } else {
                setObjectMessage(mpObjMsgSearchAnnounce, getMsg(81), 0, false);
                retSearchToMove();
            }
            break;
        }
        }
    }
    mCateBigPullDown.update();
    mCateBigPullDown.execute();
    mCateSmallPullDown.update();
    mCateSmallPullDown.execute();
    mCateSearchBtn.update();
    mFreeSearchBtn.update();
    mItemSelCursor.update();
    mNumBoxBtn.update();
    mNumPageBtn.update();
    mTextBox.update();
    mCloseButton.update();
    updateItemIcon();
    setItemDetail();
}

void uGUIBazaarItemSearch::eventSelectRank() {
    if (mpHnumboxCtrl != nullptr) {
        mpHnumboxCtrl->mCtrlF = mpHnumboxCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->mCtrlF = mpCategoryCtrl->mCtrlF | 8u;
    }
    mCateSmallPullDown.uGUIBase::cReferenceUIPullDown::setFocus(false);
    mCateBigPullDown.uGUIBase::cReferenceUIPullDown::setFocus(false);
    if (getInputEvent() == 71) {
        mNumBoxBtn.pushLArrow(-1);
    }
    if (getInputEvent() == 72) {
        mNumBoxBtn.pushRArrow(1);
    }
    mNumBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(true);
    mCateSearchBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mFreeSearchBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mTextBox.uGUIBase::cReferenceUITextBox::setFocus(false);
}

void uGUIBazaarItemSearch::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    cGUIInstNull* t0 = mpInstNullBase;
    if (t0 != nullptr) {
        t0->setScaleX(fScaleRate);
        t0->setScaleY(fScaleRate);
        t0->setScaleZ(fScaleRate);
    }
    MtVector2 pointerOfs;
    pointerOfs.x = mPointerOfs.x * fScaleRate;
    pointerOfs.y = mPointerOfs.y * fScaleRate;
    mItemSelCursor.setPointerPosOfs(pointerOfs);
}

void uGUIBazaarItemSearch::updatePtr() {
    if (mpItemDetail == nullptr) {
        return;
    }
    if (mpItemDetail->isEnable()) {
        return;
    }
    mpItemDetail = nullptr;
}

void uGUIBazaarItemSearch::initialize() {
    setObjectMessage(mpObjMsgTitle, getMsg(0), 0, false);
    setObjectMessage(mpObjMsgTitleSub, getMsg(1), 0, false);
    setObjectMessage(mpObjMsgSearchHeader00, getMsg(2), 0, false);
    setObjectMessage(mpObjMsgSearchHeader01, getMsg(8), 0, false);
    setObjectMessage(mpObjMsgSubHeader00, getMsg(3), 0, false);
    setObjectMessage(mpObjMsgSubHeader01, getMsg(5), 0, false);
    setObjectMessage(mpObjMsgNumTxt, getMsg(6), 0, false);
    setObjectMessage(mpObjMsgSearchAnnounce, getMsg(80), 0, false);
    setObjectMessage(mpObjMsgSearchNum, "0", 0, false);
    setObjectMessage(mpObjMsgSearchNumTxt, getMsg(12), 0, false);
    mItemSelCursor.setVisible(false);
    clearItemList();
    if (mpMenuCtrl != nullptr && mpCategoryCtrl != nullptr) {
        mpMenuCtrl->setFocus(true);
        mpMenuCtrl->setCurrentPos(0, false);
        mpHnumboxCtrl->setFocus(true);
        if (mpHnumboxCtrl != nullptr) {
            mpHnumboxCtrl->orCtrlF(nGUIExt::TRG_START);
        }
        mpCategoryCtrl->setFocus(true);
        mpCategoryCtrl->setCurrentPos(0, false);
        mpItemListCtrl->setFocus(false);
        mpPageCtrl->setFocus(false);
        bool isBigPull = false;
        bool isSmallPull = false;
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_CATEGORY && mpCategoryCtrl->getCurrentTag() == CATEGORY_TAG_BIG) {
            isBigPull = true;
        } else {
            isSmallPull = true;
        }
        mCateBigPullDown.deleteMsgList();
        for (u32 i = 0; i < CATEGORY_BIG_TAG_NUM; i++) {
            u8 tag = i;
            mCateBigPullDown.addMessage(mCategoryList[tag].mStr.ptr(), true);
        }
        if (isBigPull) {
            mCateBigPullDown.setFocus(true);
        } else {
            mCateBigPullDown.setFocus(false);
        }
        mCateBigPullDown.setIdx(mMainCategoryIdx);
        mCateSmallPullDown.deleteMsgList();
        setSmallCateMessage();
        if (isSmallPull) {
            mCateSmallPullDown.setFocus(true);
        } else {
            mCateSmallPullDown.setFocus(false);
        }
        mCateSmallPullDown.setIdx(mSubCategoryIdx);
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_RANK) {
            mNumBoxBtn.setFocus(true);
        } else {
            mNumBoxBtn.setFocus(false);
        }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_CATEGORY_SEARCH) {
            mCateSearchBtn.setFocus(true);
        } else {
            mCateSearchBtn.setFocus(false);
        }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_FREEWORD_SEARCH) {
            mFreeSearchBtn.setFocus(true);
        } else {
            mFreeSearchBtn.setFocus(false);
        }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_FREEWORD) {
            mTextBox.setFocus(true);
        } else {
            mTextBox.setFocus(false);
        }
    }
}

void uGUIBazaarItemSearch::updateMove() {
    u32 dispBit = 0;
    if (mCateBigPullDown.isFocus()) {
        if (mCateBigPullDown.getState() == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl) { mpCategoryCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            mpMenuCtrl->setFocus(true);
            if (mpMenuCtrl) { mpMenuCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl) { mpHnumboxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
            if (mBigPullDownSelOld != mCateBigPullDown.getIdx()) {
                mBigPullDownSelOld = mCateBigPullDown.getIdx();
                mCateSmallPullDown.deleteMsgList();
                setSmallCateMessage();
            }
        }
    } else if (mCateSmallPullDown.isFocus()) {
        if (mCateSmallPullDown.getState() == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl) { mpCategoryCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            mpMenuCtrl->setFocus(true);
            if (mpMenuCtrl) { mpMenuCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl) { mpHnumboxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        }
    } else if (mNumBoxBtn.isFocus()) {
        dispBit = 1;
        if (mNumBoxBtn.getMode() == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpMenuCtrl->setFocus(true);
            if (mpMenuCtrl) { mpMenuCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            mpCategoryCtrl->setFocus(true);
            if (mpCategoryCtrl) { mpCategoryCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
            mpHnumboxCtrl->setFocus(true);
            if (mpHnumboxCtrl) { mpHnumboxCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        }
    }
    mBtnGuide.setDispBit(dispBit);
    mCateBigPullDown.update();
    mCateSmallPullDown.update();
    mCateSearchBtn.update();
    mFreeSearchBtn.update();
    mNumBoxBtn.update();
    mNumPageBtn.update();
    mTextBox.update();
    mCloseButton.update();
}

__attribute__((weak)) void uGUIBazaarItemSearch::updateFreeWordWait() {
    DDON_STUB("uGUIBazaarItemSearch::updateFreeWordWait")
    /* stub */
}

void uGUIBazaarItemSearch::setFreeword(MtString& str) {
    mFreeword = str;
    strncpy(mFreewordStr, str, 15);
    mFreewordStr[15] = 0;
    MT_STR pSrc = mFreewordStr;
    mFreewordNum = 0;
    while (*pSrc != 0) {
        KEYWORD* pFilter = &mKeyword[mFreewordNum];
        pFilter->bOr = false;
        pFilter->bNot = false;
        pFilter->key = pSrc;
        while (*pSrc != 0) {
            if (*pSrc == ' ') {
                *pSrc = 0;
                pSrc++;
                break;
            }
            pSrc++;
        }
        if (*pFilter->key != 0) {
            MtReplaceFunc::detail::_strupr(const_cast<MT_STR>(pFilter->key));
            mFreewordNum++;
        }
    }
}

bool uGUIBazaarItemSearch::sortByID(const uGUIBazaarItemSearch::cSearchItemData* src, const uGUIBazaarItemSearch::cSearchItemData* dst, u32 param) {
    u32 priSrc = src->mSortNo;
    u32 priDst = dst->mSortNo;
    if (param == INC_DIR) {
        if (priSrc > priDst) {
            return true;
        }
    } else {
        if (priSrc < priDst) {
            return true;
        }
    }
    return false;
}

void uGUIBazaarItemSearch::createItemDetail() {
    if (mpItemDetail != nullptr) {
        mpItemDetail->kill();
        mpItemDetail = nullptr;
    }
    
    mpItemDetail = new (16u) uGUIPopDetail01(this, false);
    if (mpItemDetail == nullptr) {
        return;
    }
    
    mpItemDetail->mPos = mDetailPos;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(mpItemDetail) + 0x958) = 11u;
    
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine())), mpItemDetail, getUnitGroup());
    
    if (mpItemDetail == nullptr || mpItemListCtrl == nullptr || mpPageCtrl == nullptr) {
        return;
    }
    
    sBazaarManager* t2 = sBazaarManager::getInstance();
    u32 t3 = mpPageCtrl->getCurrentPos() * ITEM_LIST_NUM;
    t3 += mpItemListCtrl->getDetailPos();
    if (t2->mItemListCtrl.getListNum() <= t3) {
        return;
    }
    auto* t4 = static_cast<const MtTypedArray<sBazaarManager::cBazaarItemListData>&>(t2->mItemListCtrl.mItemList)[t3];
    // workaround
    mpItemDetail->setItemParam(nullptr, *reinterpret_cast<rItemList::rItemParam**>(reinterpret_cast<u8*>(t4) + 0x10),
                               nCharacterData::EQUIP_SLOT_TYPE());
}

void uGUIBazaarItemSearch::updateItemIcon() {
    s32 listTop = 0;
    if (mpPageCtrl) {
        listTop = mpPageCtrl->getCurrentPos();
    }
    if (listTop > 0) {
        listTop *= 10;
    }
    s32 currentPos = 0;
    if (mpItemListCtrl) {
        currentPos = mpItemListCtrl->getCurrentPos();
    }
    if (mListTopOld == listTop) {
        for (u32 i = 0; i < 10; i++) {
            cItemData& item_data = mItemData[i];
            if (i == currentPos) {
                item_data.mpInstAnimMsgList->setSequenceId(4);
            } else {
                item_data.mpInstAnimMsgList->setSequenceId(1);
            }
            item_data.mItemIcon.update();
        }
    } else {
        mListTopOld = listTop;
        for (u32 i = 0; i < 10; i++) {
            u32 listMax = sBazaarManager::getInstance()->getBazaarItemListCtrl()->getListNum();
            sBazaarManager::cBazaarItemListData* pData = nullptr;
            if (listTop + i < listMax) {
                pData = sBazaarManager::getInstance()->getBazaarItemListCtrl()->mItemList.at(listTop + i);
            }
            rItemList::rItemParam* prItemParam = nullptr;
            if (pData && (prItemParam = pData->getItemParam())) {
            setInstanceVisible(mItemData[i].mpInstItemData, true);
            setInstanceExecute(mItemData[i].mpInstItemData, true);
            setObjectMessage(mItemData[i].mpObjMsgItemName, prItemParam->getItemName(), 0, false);
            MtString strNum;
            strNum.format("%d", pData->mEventNum);
            setObjectMessage(mItemData[i].mpObjMsgItemNum, strNum.ptr(), 0, false);
            if (i == currentPos) {
                mItemData[i].mpInstAnimMsgList->setSequenceId(4);
            } else {
                mItemData[i].mpInstAnimMsgList->setSequenceId(1);
            }
            mItemData[i].mItemIcon.setIconFromParam(prItemParam);
            mItemData[i].mItemIcon.setVisible(true);
            mItemData[i].mItemIcon.update();
            } else {
                setInstanceVisible(mItemData[i].mpInstItemData, false);
                setInstanceExecute(mItemData[i].mpInstItemData, false);
            }
        }
    }
}

void uGUIBazaarItemSearch::updateWait() {
    mItemSelCursor.uGUIBase::cReferenceUIVlCursor::update();
}

void uGUIBazaarItemSearch::clearItemList() {
    sBazaarManager::cBazaarItemListCtrl* pCtrl = sBazaarManager::getInstance()->getBazaarItemListCtrl();
    u32 listNum = pCtrl->getListNum();
    if (listNum > ITEM_LIST_NUM) {
    listNum = ITEM_LIST_NUM;
    }
    for (u32 i = 0; i < listNum; i++) {
        sBazaarManager::cBazaarItemListData* pListData = pCtrl->mItemList.at(i);
        clearItem(i, pListData);
    }
    if (mpItemDetail != nullptr) {
        mpItemDetail->kill();
        mpItemDetail = nullptr;
    }
}

void uGUIBazaarItemSearch::stay() {
    mFocus = false;
    mpItemListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    setWindowActive(false);
    mpMenuCtrl->setFocus(false);
    mpHnumboxCtrl->setFocus(false);
    mpCategoryCtrl->setFocus(false);
    mpItemListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    mStay = true;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarItemSearch::updateWait);
}

void uGUIBazaarItemSearch::beginList() {
    replacePriority(11u);
    setWindowActive(true);
    mpMenuCtrl->setFocus(true);
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->mCtrlF = mpMenuCtrl->mCtrlF | 8u;
    }
    mpHnumboxCtrl->setFocus(true);
    if (mpHnumboxCtrl != nullptr) {
        mpHnumboxCtrl->mCtrlF = mpHnumboxCtrl->mCtrlF | 8u;
    }
    mpCategoryCtrl->setFocus(true);
    if (mpCategoryCtrl != nullptr) {
        mpCategoryCtrl->mCtrlF = mpCategoryCtrl->mCtrlF | 8u;
    }
    mpItemListCtrl->setFocus(true);
    mpPageCtrl->setFocus(true);
    mFocus = false;
    mpItemListCtrl->setFocus(false);
    mpPageCtrl->setFocus(false);
    mStay = false;
    mIsBegin = true;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarItemSearch::updateSearch);
}

void uGUIBazaarItemSearch::setItem(u32 index, sBazaarManager::cBazaarItemListData* pListData) {
    // workaround
    rItemList::rItemParam* prItemParam = *reinterpret_cast<rItemList::rItemParam**>(reinterpret_cast<u8*>(pListData) + 0x10);
    if (prItemParam) {
        setObjectMessage(mItemData[index].mpObjMsgItemName, prItemParam->getItemName(), 0u, false);
    
        MtString rStr;
        // workaround
        rStr.format("%d", *reinterpret_cast<u16*>(reinterpret_cast<u8*>(pListData) + 0x18));
        setObjectMessage(mItemData[index].mpObjMsgItemNum, rStr.ptr(), 0u, false);
    
        setInstanceVisibleTree(mItemData[index].mpInstItemData, true);
        mItemData[index].mItemIcon.cReferenceUIIconItem::setIconFromParam(prItemParam);
    
        // workaround
        auto** t1 = reinterpret_cast<cGUIInstAnimation**>(reinterpret_cast<u8*>(&mItemData[index].mItemIcon) + 0x58);
        if (auto* t2 = t1[cReferenceUIIconItem::TYPE_ICON]) {
            t2->setVisible(true);
        }
        if (auto* t2 = t1[cReferenceUIIconItem::TYPE_BG]) {
            t2->setVisible(true);
        }
        if (auto* t2 = t1[cReferenceUIIconItem::TYPE_INFO]) {
            t2->setVisible(true);
        }
    }
}

void uGUIBazaarItemSearch::setDetailPos(MtVector3& pos) {
    mDetailPos = pos;
}

const MtDTI& uGUIBazaarItemSearch::cCategoryBigData::getDTI() const {
    return uGUIBazaarItemSearch::cCategoryBigData::DTI;
}

const MtDTI& uGUIBazaarItemSearch::getDTI() const {
    return uGUIBazaarItemSearch::DTI;
}

const MtDTI& uGUIBazaarItemSearch::cSearchItemData::getDTI() const {
    return uGUIBazaarItemSearch::cSearchItemData::DTI;
}

const MtDTI& uGUIBazaarItemSearch::cItemData::getDTI() const {
    return uGUIBazaarItemSearch::cItemData::DTI;
}

const MtDTI& uGUIBazaarItemSearch::cCategoryData::getDTI() const {
    return uGUIBazaarItemSearch::cCategoryData::DTI;
}

inline uGUIBazaarItemSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItemSearch::MyDTI uGUIBazaarItemSearch::DTI("uGUIBazaarItemSearch", &::uGUIBase::DTI, 12880ul, 0u, 0u);

inline uGUIBazaarItemSearch::cCategoryData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItemSearch::cCategoryData::MyDTI uGUIBazaarItemSearch::cCategoryData::DTI("uGUIBazaarItemSearch::cCategoryData", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUIBazaarItemSearch::cCategoryBigData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItemSearch::cCategoryBigData::MyDTI uGUIBazaarItemSearch::cCategoryBigData::DTI("uGUIBazaarItemSearch::cCategoryBigData", &::MtObject::DTI, 56ul, 0u, 0u);

inline uGUIBazaarItemSearch::cItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItemSearch::cItemData::MyDTI uGUIBazaarItemSearch::cItemData::DTI("uGUIBazaarItemSearch::cItemData", &::MtObject::DTI, 448ul, 0u, 0u);

inline uGUIBazaarItemSearch::cSearchItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItemSearch::cSearchItemData::MyDTI uGUIBazaarItemSearch::cSearchItemData::DTI("uGUIBazaarItemSearch::cSearchItemData", &::MtObject::DTI, 16ul, 0u, 0u);

template MtTypedArray<uGUIBazaarItemSearch::cCategoryData>::~MtTypedArray();

template MtTypedArray<uGUIBazaarItemSearch::cSearchItemData>::~MtTypedArray();

