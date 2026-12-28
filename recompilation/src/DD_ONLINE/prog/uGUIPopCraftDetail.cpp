// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopCraftDetail.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCraftRecipe.h"
#include "cCraftSkill.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCraftElementExp.h"
#include "rCraftRecipe.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sCraftManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopCraftDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopCraftDetail::MyDTI uGUIPopCraftDetail::DTI("uGUIPopCraftDetail", &::uGUIBase::DTI, 5216ul, 0u, 0u);

MtObject* uGUIPopCraftDetail::MyDTI::newInstance() const {
    return new (16u) uGUIPopCraftDetail;
}

void* uGUIPopCraftDetail::operator new(size_t sz, u32 align) {
    return uGUIPopCraftDetail::getAllocator()->memAlloc(sz, align, uGUIPopCraftDetail::DTI.getID());
}

uGUIPopCraftDetail::uGUIPopCraftDetail() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpGMDParamRes(nullptr), mpGMDJewelryCtgr(nullptr), mpInstNull(nullptr), mIsEnoughGold(false), mIsEnoughMaterial(false) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPopCraftDetail"), 0u, false);
}

uGUIPopCraftDetail::~uGUIPopCraftDetail() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGMDParamRes != nullptr) {
        mpGMDParamRes->release();
        mpGMDParamRes = nullptr;
    }
    if (mpGMDJewelryCtgr == nullptr) {
        return;
    }
    mpGMDJewelryCtgr->release();
    mpGMDJewelryCtgr = nullptr;
}

void uGUIPopCraftDetail::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPopCraftDetail::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_CRAFT_DETAIL_GUI"), 129u, 1477041087l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDParamRes == nullptr) && ((mpGMDParamRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PARAMETER_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDJewelryCtgr == nullptr) && ((mpGMDJewelryCtgr = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JEWELRY_CTGR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPopCraftDetail::kill() {
    this->uGUIBase::kill();
}

void uGUIPopCraftDetail::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIPopCraftDetail::setup() {
    DDON_STUB("uGUIPopCraftDetail::setup")
    /* stub */
}

void uGUIPopCraftDetail::setupCrestResult(uGUIPopCraftDetail::stCrestResult& crest, cGUIInstance* pInstNull, cGUIInstance* pInstHeader, cGUIInstance* pInstResult) {
    crest.mpInstNull = static_cast<cGUIInstNull*>(pInstNull);
    crest.mpObjMsgName = static_cast<cGUIObjMessage*>(getObjectFromId(pInstHeader, 2u));
    crest.mpObjMsgExp = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 11u));
    crest.mpObjMsgExpVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 15u));
    crest.mpObjMsgExpUnit = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 14u));
    crest.mpObjNullCost = static_cast<cGUIObjNull*>(getObjectFromId(pInstResult, 19u));
    crest.mpObjMsgCost = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 20u));
    crest.mpObjMsgCostVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 34u));
    crest.mpObjNullCostRise = static_cast<cGUIObjNull*>(getObjectFromId(pInstResult, 47u));
    crest.mpObjMsgCostRiseVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 23u));
    crest.mpObjMsgCostUnit = static_cast<cGUIObjMessage*>(getObjectFromId(pInstResult, 22u));
}

void uGUIPopCraftDetail::updateInit() {
    mTop.mIcon.uGUIBase::cReferenceUIIconItem::update();
}

__attribute__((weak)) void uGUIPopCraftDetail::setupInfo(cItemParam* pParam, u32 type, u32 category, u32 recipe_index, u32 recipe_id) {
    DDON_STUB("uGUIPopCraftDetail::setupInfo")
    /* stub */
}

void uGUIPopCraftDetail::setupBasicInfo(cItemParam* pParam, rItemList::rItemParam* pItemParam) {
    if (pItemParam == nullptr) {
        return;
    }
    if (pParam != nullptr) {
        mTop.mIcon.setIconFromParam(pParam);
    } else {
        mTop.mIcon.setIconFromParam(pItemParam);
    }
    {
    nGUIExt::StringItemCategoryName category_name;
    switch (pItemParam->getItemCategory()) {
    case rItemList::CATEGORY_USE_ITEM:
        category_name = getParamMsg(194);
        break;
    case rItemList::CATEGORY_MATERIAL_ITEM:
        category_name = getParamMsg(105);
        break;
    case rItemList::CATEGORY_ARMS:
        cGUIUtility::GetItemEquipCategoryName(category_name, pItemParam, mpGMDParamRes, mpGMDJewelryCtgr);
        break;
    case rItemList::CATEGORY_KEY_ITEM:
        category_name = getParamMsg(164);
        break;
    case rItemList::CATEGORY_JOB_ITEM:
        category_name = getParamMsg(108);
        break;
    case rItemList::CATEGORY_FURNITURE:
        category_name = getParamMsg(216);
        break;
    }
    setObjectMessage(mTop.mpObjMsgCategory, category_name, 0, false);
    }
    MtString str;
    if (pParam != nullptr) {
        cGUIUtility::makeItemName(str, pParam);
    } else {
        cGUIUtility::makeItemName(str, pItemParam->getItemName(), 0);
    }
    setObjectMessage(mTop.mpObjMsgName, str, 0, false);
    setObjectMessage(mTop.mpObjMsgRank, getMsg(159), 0, false);
    mTempStr.format("%d", pItemParam->getRank());
    setObjectMessage(mTop.mpObjMsgRankVal, mTempStr, 0, false);
    cGUIUtility::setupGradeIcon(mTop.mpInstAnimGradeIcon, pItemParam);
    const bool isFurniture = pItemParam->getItemCategory() == rItemList::CATEGORY_FURNITURE;
    cGUIUtility::setVisible(mTop.mpObjTexEquipPlayer, !isFurniture);
    cGUIUtility::setVisible(mTop.mpObjTexEquipPawn, !isFurniture);
    cGUIUtility::setVisible(mTop.mpObjTexBag, !isFurniture);
    cGUIUtility::setVisible(mTop.mpObjTexBox, !isFurniture);
    if (isFurniture) {
        cGUIUtility::setVisible(mTop.mpObjTexEquip, false);
        setObjectMessage(mTop.mpObjMsgPlayerEquipVal, "", 0, false);
        setObjectMessage(mTop.mpObjMsgPawnEquipVal, "", 0, false);
        setObjectMessage(mTop.mpObjMsgBagVal, "", 0, false);
        setObjectMessage(mTop.mpObjMsgBoxVal, "", 0, false);
    } else {
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
        if (pBag != nullptr) {
            cItemParam itemParam;
            if (pParam != nullptr) {
                itemParam.setItemNo(pParam->getItemNo());
            } else {
                itemParam.setItemNo(pItemParam->getItemId());
            }
            const sItemManager::cItemBag::ITEM_CATEGORY category = sItemManager::cItemBag::ITEM_CATEGORY_EQUIP_ITEM;
            const u32 equip_num = pBag->getItemTotalNum(&itemParam, category);
            const u32 player_equip_num = pBag->getItemTotalNumMyPL(&itemParam, category);
            const u32 pawn_equip_num = equip_num > player_equip_num ? equip_num - player_equip_num : 0;
            cGUIUtility::setVisible(mTop.mpObjTexEquip, player_equip_num != 0);
            mTempStr.format("%lu", player_equip_num);
            setObjectMessage(mTop.mpObjMsgPlayerEquipVal, mTempStr, 0, false);
            mTempStr.format("%lu", pawn_equip_num);
            setObjectMessage(mTop.mpObjMsgPawnEquipVal, mTempStr, 0, false);
            mTempStr.format("%d", pBag->getItemTotalNum(pItemParam->getItemId()));
            setObjectMessage(mTop.mpObjMsgBagVal, mTempStr, 0, false);
        }
        sItemManager::cItemBag* pBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        sItemManager::cItemBag* pBoxEx = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
        if (pBox != nullptr && pBoxEx != nullptr) {
            const u32 num = pBox->getItemTotalNum(pItemParam->getItemId()) + pBoxEx->getItemTotalNum(pItemParam->getItemId());
            mTempStr.format("%d", num);
            setObjectMessage(mTop.mpObjMsgBoxVal, mTempStr, 0, false);
        }
    }
    setObjectMessage(mSell.mpObjMsgPrice, "", 0, false);
    setObjectMessage(mSell.mpObjMsgPriceUnit, "", 0, false);
    setObjectMessage(mSell.mpObjMsgPriceVal, "", 0, false);
    setObjectMessage(mSell.mpObjMsgBazaar, "", 0, false);
    setObjectMessage(mSell.mpObjMsgBazaarOk, "", 0, false);
    if (!isFurniture) {
        setObjectMessage(mSell.mpObjMsgPrice, getParamMsg(10), 0, false);
        setObjectMessage(mSell.mpObjMsgPriceUnit, getCmnMsg(10), 0, false);
        cGUIUtility::makeNumberString(str, pItemParam->getPrice(), false);
        setObjectMessage(mSell.mpObjMsgPriceVal, str.ptr(), 0, false);
        if (pItemParam->isBazaar()) {
            setObjectMessage(mSell.mpObjMsgBazaar, getMsg(161), 0, false);
            setObjectMessage(mSell.mpObjMsgBazaarOk, getCmnMsg(9), 0, false);
        }
    }
}

void uGUIPopCraftDetail::setExpVal(cGUIObjMessage* pObj, const u32 val) {
    const nGpCourse::E_GP_COURSE_EFFECT effect = nGpCourse::GP_COURSE_EFFECT_PAWN_CRAFT_EXP_UP;
    const bool isCharge = sGame::getInstance()->isChargeEffect(effect);
    const bool isDispCharge = isCharge && sGame::getInstance()->getCharData()->mCharData.mOption.mIsDispCharges;
    MtColor color = mResInfo.mExpDefColor;
    if (isCharge) {
        const u32 rate = sGame::getInstance()->getChargeEffectParam0(effect);
        const u32 total = val * rate / 100;
        mTempStr.format("%d", total);
        if (isDispCharge && total > val) {
            mTempStr += getMsg(208);
            setMsgAnalyzerWork(0, total - val);
            color = sGUIExt::FONT_COLOR_CHARGE_COURSE;
        }
    } else {
        mTempStr.format("%d", val);
    }
    setObjectMessageColor(pObj, mTempStr.ptr(), color, 0, false);
}

void uGUIPopCraftDetail::setupCrestInfo(cItemParam* pParam) {
    if (!mIsAttachedResource) {
        return;
    }
    if (pParam == nullptr) {
        setDraw(false);
        return;
    }
    
    setPlayingFlow(getFlow(12), true);
    play(0.0f);
    
    cGUIUtility::setVisible(mMaterial.mpInstNull, true);
    cGUIUtility::setVisible(mResInfo.mpInstAnim, true);
    
    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
    if (pItemParam != nullptr) {
        setupBasicInfo(pParam, pItemParam);
        const u32 slot_num = pParam->getElementSlot();
        for (u32 i = 0; i < 4; i++) {
            stMaterialItem& list = mMaterial.mList[i];
            const bool isVisible = i < slot_num;
            setInstanceVisible(list.mpInstAnim, isVisible);
            cGUIUtility::setCurrentFrame(list.mpInstAnim, cGUIUtility::getCrestIconFrame(pParam, i), true);
            if (isVisible) {
                const u32 item_id = cGUIUtility::getCrestItemId(pParam, i);
                if (item_id != 0) {
                    pItemParam = sItemManager::getInstance()->getItemParam(item_id);
                    if (pItemParam != nullptr) {
                        setObjectMessage(list.mpObjMsgName, pItemParam->getItemName(), 0, false);
                    }
                } else {
                    setObjectMessage(list.mpObjMsgName, getMsg(162), 0, false);
                }
            }
        }
    }
    
    setObjectMessage(mMaterial.mpObjMsgHeader, getMsg(80), 0, false);
    setObjectMessage(mCrestEquip.mpObjMsgName, getMsg(81), 0, false);
    
    u64 exp = 0;
    u32 price = 0;
    MtString str;
    
    pItemParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
    if (pItemParam != nullptr) {
        cCraftElementExpData* pData = sCraftManager::getInstance()->getCraftElementExpData(pItemParam->getRank());
        if (pData != nullptr) {
            exp = pData->getExp();
            price = pData->getPrice();
            u32 skillLv = sCraftManager::getInstance()->getCraftCtrl()->getPawnSkillLv(0, 4, true);
            u32 costRate = 1000;
            if (skillLv != 0) {
                --skillLv;
                costRate = static_cast<u32>(sCraftManager::getInstance()->getCraftSkill()->getCostRate(skillLv, 1) * 10.0f);
            }
            price *= costRate;
            price /= 1000;
        }
    }
    
    setObjectMessage(mCrestEquip.mpObjMsgCost, getMsg(41), 0, false);
    setObjectMessage(mCrestEquip.mpObjMsgCostUnit, getCmnMsg(10), 0, false);
    cGUIUtility::makeNumberString(str, price, false);
    setObjectMessage(mCrestEquip.mpObjMsgCostVal, str.ptr(), 0, false);
    cGUIUtility::setCurrentFrame(mCrestEquip.mpObjMsgCostVal, 0.0f, true);
    cGUIUtility::setVisible(mCrestEquip.mpObjNullCostRise, false);
    
    setObjectMessage(mCrestEquip.mpObjMsgExp, getMsg(43), 0, false);
    setObjectMessage(mCrestEquip.mpObjMsgExpUnit, getCmnMsg(14), 0, false);
    setExpVal(mCrestEquip.mpObjMsgExpVal, static_cast<u32>(exp));
}

__attribute__((weak)) void uGUIPopCraftDetail::setupColorInfo(cItemParam* pParam) {
    DDON_STUB("uGUIPopCraftDetail::setupColorInfo")
    /* stub */
}

const MtDTI& uGUIPopCraftDetail::getDTI() const {
    return uGUIPopCraftDetail::DTI;
}

