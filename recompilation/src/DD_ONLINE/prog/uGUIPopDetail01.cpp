// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopDetail01.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopBase.h"
#include "uGUIPopCraftDetail.h"
#include "uUIMockUp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopDetail01::getDTI() const {
    return uGUIPopDetail01::DTI;
}

void* uGUIPopDetail01::operator new(size_t sz, u32 align) {
    return uGUIPopDetail01::getAllocator()->memAlloc(sz, align, uGUIPopDetail01::DTI.getID());
}

uGUIPopDetail01::uGUIPopDetail01(uGUIBase* owner, bool isChatSubMenu) : uGUIPopBase(2u, isChatSubMenu) {
    mDupParamArray.setAutoDelete(true);
    mDupCraftParamArray.setAutoDelete(true);
    mpGUIRes = nullptr;
    mpOwner = owner;
    clearZero(mDataInst);
    clearZero(mDataObj);
    mTarget = nGUIExt::TARGET_PLAYER;
    mTargetId = 0u;
    mpMockUp = nullptr;
    mpContext = nullptr;
    mPartsArray.setAutoDelete(true);
    mEquipSlotType = nCharacterData::EQUIP_SLOT_TYPE_START;
    mpCtrl = nullptr;
    mIsDraw = true;
    mIsVisibleMockup = false;
    mSpacing = 0;
    mPage = 0;
    mCraftUpgradeGaugeHeight = 0;
    mRequestRefresh = REFRESH_MODE_NONE;
    mPartsY = 0;
    mProc = PR_DETAIL;
    mMockupModel = MOCKUP_MODEL_PLAYER;
    mRegistMax = 0u;
    mVisibleRegistNum = 0u;
    mRegistRow = 0u;
    mpCraftDetail = nullptr;
    mItemType = ITEM_TYPE_UNKNOWN;
    setPageType(PAGE_TYPE_ITEM);
    mOutsidePriorty = 11u;
    mIssueIdx = 400u;
    mNowIssueIdx = 400u;
    if (sContextManager::getInstance() != nullptr && sItemManager::getInstance() != nullptr) {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (pContext != nullptr) {
            setCompereEquipData(cContextInterface::getContextEquip(pContext));
        }
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIPopDetail01"), 0u, false);
    mVAR_sw = 10u;
    mVAR_change_flow = 11u;
}

uGUIPopDetail01::~uGUIPopDetail01() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpMockUp != nullptr) {
        mpMockUp->kill();
        mpMockUp = nullptr;
    }
}

bool uGUIPopDetail01::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_DETAIL01_GUI"), 129u, 1460101462l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_POPDETAIL01_RES_GMD", 0u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_PARAMETER_GMD", 1u)) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_ITEM_WORK_GMD", 2u)) {
                        return loadGMDarc(getArcTag(0u), "RES_ID_JEWELRY_CTGR_GMD", 3u);
                    }
                }
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_POPDETAIL01_RES_GMD", 0u)) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_PARAMETER_GMD", 1u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_ITEM_WORK_GMD", 2u)) {
                    return loadGMDarc(getArcTag(0u), "RES_ID_JEWELRY_CTGR_GMD", 3u);
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIPopDetail01::setup() {
    DDON_STUB("uGUIPopDetail01::setup")
    /* stub */
}

void uGUIPopDetail01::kill() {
    this->uGUIBase::kill();
    updatePtr();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopDetail01::updatePtr() {
    this->uGUIPopBase::updatePtr();
    if (mpOwner != nullptr) {
        if (!mpOwner->isEnable()) {
            mpOwner = nullptr;
        }
    }
    if (mpCraftDetail != nullptr) {
        if (!mpCraftDetail->isEnable()) {
            mpCraftDetail = nullptr;
        }
    }
    if (mpMockUp == nullptr) {
        return;
    }
    if (mpMockUp->isEnable()) {
        return;
    }
    mpMockUp = nullptr;
}

__attribute__((weak)) void uGUIPopDetail01::move() {
    DDON_STUB("uGUIPopDetail01::move")
    /* stub */
}

void uGUIPopDetail01::setItemParam(nGUIItem::cItem* p, nCharacterData::EQUIP_SLOT_TYPE equipSlotType) {
    mEquipSlotType = equipSlotType;
    if (p != nullptr) {
        if (mItem.isSameData(*p)) {
            u32 t0 = mItem.getNum();
            if (t0 != p->getNum()) {
                mItem.copy(*p);
                mItemParam.init(0u);
                cItemParam* const item_param = p->getItemParam();
                if (item_param != nullptr) {
                    mItemParam.copyParam(item_param);
                    mItem.setItemParam(&mItemParam);
                } else {
                    mItem.setItemParam(static_cast<cItemParam*>(nullptr));
                }
                updateEquipData();
                mRequestRefresh = REFRESH_MODE_FORCE;
            }
        } else {
            mItem.copy(*p);
            mItemParam.init(0u);
            cItemParam* const item_param = p->getItemParam();
            if (item_param != nullptr) {
                mItemParam.copyParam(item_param);
                mItem.setItemParam(&mItemParam);
            } else {
                mItem.setItemParam(static_cast<cItemParam*>(nullptr));
            }
            updateEquipData();
            mRequestRefresh = REFRESH_MODE_FORCE;
        }
    } else {
        mItem.init();
        mRequestRefresh = REFRESH_MODE_FORCE;
    }
}

void uGUIPopDetail01::setItemParam(cItemParam* pItemParam, rItemList::rItemParam* prItemParam, nCharacterData::EQUIP_SLOT_TYPE equipSlotType) {
    mEquipSlotType = equipSlotType;
    if (mItem.isSameData(pItemParam, prItemParam)) {
        if (pItemParam != nullptr) {
            u16 t0 = pItemParam->mItemParam.mItemNum_Guard;
            if (t0 != mItem.getNum()) {
                mItem.init();
                mItemParam.init(0u);
                mItemParam.copyParam(pItemParam);
                mItem.setItemParam(&mItemParam);
                mItem.setResourceParam(prItemParam);
                updateEquipData();
                mRequestRefresh = REFRESH_MODE_FORCE;
            }
        } else {
            if (mItem.getNum() != 0) {
                mItem.init();
                mItemParam.init(0u);
                mItem.setItemParam(static_cast<cItemParam*>(nullptr));
                mItem.setResourceParam(prItemParam);
                updateEquipData();
                mRequestRefresh = REFRESH_MODE_FORCE;
            }
        }
    } else {
        mItem.init();
        mItemParam.init(0u);
        if (pItemParam != nullptr) {
            mItemParam.copyParam(pItemParam);
            mItem.setItemParam(&mItemParam);
        } else {
            mItem.setItemParam(static_cast<cItemParam*>(nullptr));
        }
        mItem.setResourceParam(prItemParam);
        updateEquipData();
        mRequestRefresh = REFRESH_MODE_FORCE;
    }
}

void uGUIPopDetail01::reqRefresh() {
    mRequestRefresh = REFRESH_MODE_FORCE;
}

void uGUIPopDetail01::setCompereEquipData(cEquipData& source) {
    mEquipData = source;
}

void uGUIPopDetail01::setContext(cContextInstHm* pContext, bool isSetupEquip) {
    mpContext = pContext;
    if (mpContext) {
        if (isSetupEquip) {
            mEquipData.init();
            mEquipData.copyEquipData(const_cast<cEquipData*>(&cContextInterface::getContextEquipConst(mpContext)));
        }
        if (cContextInterface::getHumanType(mpContext)) {
            mMockupModel = MOCKUP_MODEL_PAWN_CONTEXT;
            return;
        }
    }
    mMockupModel = MOCKUP_MODEL_PLAYER;
}

void uGUIPopDetail01::initMockUp() {
    if (mpMockUp != nullptr) {
        mpMockUp->kill();
        mpMockUp = nullptr;
    }
    if (mFlag.check(FLAG_UNUSE_MOCKUP)) {
        return;
    }
    mpMockUp = new (16u) uUIMockUp;
    if (mpMockUp != nullptr) {
        sUnit* t0 = sUnit::getInstance();
        t0->addBottom(static_cast<MOVE_LINE>(t0->getNextMoveLineId(getMoveLine())), mpMockUp, getUnitGroup());
        if (getResource() != nullptr) {
            nGUI::TEXTURE* ptex = getResource()->getTextureFromId(24u);
            if (ptex != nullptr) {
                mpMockUp->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(ptex->pTexture));
            }
        }
        mpMockUp->setCamYOfsDef(105.0f);
        mpMockUp->setHideEnable(true);
    }
}

void uGUIPopDetail01::refreshMockUp() {
    // workaround
    if (*reinterpret_cast<const u32*>(&reinterpret_cast<const u8*>(&mRefPageDot)[0x70]) !=
        *reinterpret_cast<const u32*>(&reinterpret_cast<const u8*>(&mRefPageDot)[0x74]) - 1) {
        return;
    }
    
    if (!mpMockUp) {
        initMockUp();
    }
    
    if (mpMockUp) {
        u32 itemNo = 0;
        s8 colorNo = -1;
        if (mItem.getItemParam()) {
            itemNo = mItem.getItemParam()->getItemNo();
            colorNo = static_cast<s8>(mItem.getItemParam()->mColorNo);
        } else {
            rItemList::rItemParam* pParam = mItem.getResourceParam();
            if (pParam) {
                itemNo = pParam->getItemId();
            }
        }
    
        switch (mMockupModel) {
        case MOCKUP_MODEL_MANNEQUIN:
            mpMockUp->setMannequinEquip(nullptr, itemNo, colorNo, mItem.getItemParam());
            break;
        case MOCKUP_MODEL_PLAYER:
        case MOCKUP_MODEL_PAWN_CONTEXT:
            if (mpMockUp->isEquipEnable(mpContext, itemNo)) {
                mpMockUp->endMannequinMode();
                if (mMockupModel == MOCKUP_MODEL_PLAYER) {
                    mpMockUp->setupMyPlayerModel();
                } else {
                    mpMockUp->setupPawnModelContext(mpContext);
                }
                mpMockUp->changeEquip(itemNo, colorNo, mItem.getItemParam());
            } else {
                mpMockUp->setMannequinEquip(mpContext, itemNo, colorNo, mItem.getItemParam());
            }
            break;
        }
    
        if (mpMockUp->isComplete()) {
            return;
        }
        if (mDataInst.msg_loadicon) {
            mDataInst.msg_loadicon->setVisible(true);
        }
    } else {
        if (mDataInst.mockup) {
            mDataInst.mockup->setVisible(true);
        }
    }
    
    if (mDataObj.mockup00) {
        mDataObj.mockup00->setVisible(false);
    }
}

void uGUIPopDetail01::setTargetChara(nGUIExt::TARGET target, u32 id, bool isRequestServer) {
    if (target == nGUIExt::TARGET_PAWN) {
        if (isRequestServer) {
            if (mTarget != nGUIExt::TARGET_PAWN) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
            }
        }
    }
    mTarget = target;
    mTargetId = id;
}

void uGUIPopDetail01::setCraftMode(bool b) {
    if (!mFlag.check(FLAG_FIRST_USE_CRAFT)) {
        if (b) {
            mFlag.onoff(FLAG_FIRST_USE_CRAFT, true);
            mPageType = PAGE_TYPE_CRAFT;
        } else {
            mPageType = PAGE_TYPE_ITEM;
        }
    }
    mFlag.onoff(FLAG_USE_CRAFT, b);
}

void uGUIPopDetail01::resetPageType() {
    mFlag.onoff(FLAG_FIRST_USE_CRAFT, false);
    mPageType = mFlag.check(FLAG_USE_CRAFT) ? PAGE_TYPE_CRAFT : PAGE_TYPE_ITEM;
}

__attribute__((weak)) void uGUIPopDetail01::updateInit() {
    DDON_STUB("uGUIPopDetail01::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::updateWait() {
    DDON_STUB("uGUIPopDetail01::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::buildParts() {
    DDON_STUB("uGUIPopDetail01::buildParts")
    /* stub */
}

void uGUIPopDetail01::setupParam(u32& idx, bool isCompere, MT_CTSTR name, MT_CTSTR param1, MT_CTSTR param2, const MtColor& col) {
    if ((idx) >= mDupParamArray.mLength) {
    } else {
        if (static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpInst_msg_fix_effect != nullptr) {
            static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpInst_msg_fix_effect->setCurrentFrame(static_cast<float>(static_cast<int>(isCompere)), true);
        }
        MtObject* v0_0 = mDupParamArray.getBuffer()[static_cast<int>(idx)];
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 56);
        setObjectMessage(reinterpret_cast<cGUIObject*>(t0), name, 0u, false);
        setMessageColor(reinterpret_cast<cGUIObject*>(t0), sGUIExt::FONT_COLOR_DEFAULT);
        cGUIObjMessage* t1 = static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpMsgParams.elems[0];
        const MtColor* v1_2;
        cGUIObjMessage* v1_3;
        if (isCompere) {
            setObjectMessage(static_cast<cGUIObject*>(t1), param1, 0u, false);
            cGUIObjMessage* t2 = static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpMsgParams.elems[1];
            setObjectMessage(static_cast<cGUIObject*>(t2), param2, 0u, false);
            v1_2 = &col;
            v1_3 = t2;
        } else {
            setObjectMessage(static_cast<cGUIObject*>(t1), param2, 0u, false);
            v1_2 = &sGUIExt::FONT_COLOR_DEFAULT;
            v1_3 = t1;
        }
        setMessageColor(static_cast<cGUIObject*>(v1_3), *v1_2);
        idx = (idx) + 1u;
    }
}

void uGUIPopDetail01::setupParamSt(u32& idx, MT_CTSTR name, MT_CTSTR param1, MT_CTSTR param2, const MtColor& col) {
    if ((idx) >= mDupParamArray.mLength) {
    } else {
        cGUIInstAnimation* v0_1 = static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpInst_msg_fix_effect;
        MtObject* v1_0;
        if (v0_1 == nullptr) {
            v1_0 = mDupParamArray.getBuffer()[static_cast<int>(idx)];
        } else {
            float v0_2;
            if (param2 == nullptr) {
                v0_2 = 0.0f;
            } else {
                v0_2 = 1.0f;
            }
            v0_1->setCurrentFrame(v0_2, true);
            v1_0 = mDupParamArray.getBuffer()[static_cast<int>(idx)];
        }
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_0) + 56);
        setObjectMessage(reinterpret_cast<cGUIObject*>(t0), name, 0u, false);
        setMessageColor(reinterpret_cast<cGUIObject*>(t0), col);
        cGUIObjMessage* t1 = static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpMsgParams.elems[0];
        setObjectMessage(static_cast<cGUIObject*>(t1), param1, 0u, false);
        setMessageColor(static_cast<cGUIObject*>(t1), col);
        setObjectMessage(static_cast<cGUIObject*>(static_cast<cDupParam*>(mDupParamArray.getBuffer()[static_cast<int>(idx)])->mpMsgParams.elems[1]), param2, 0u, false);
        idx = (idx) + 1u;
    }
}

__attribute__((weak)) void uGUIPopDetail01::setupParamStatus(u32& idx, u32 start, u32 end, MT_CTSTR name, MT_CTSTR val, bool isUse) {
    DDON_STUB("uGUIPopDetail01::setupParamStatus")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::setupParamWepItem2(u32& idx, u32 start, u32 end, MT_CTSTR name, s32 param1, s32 param2, const MtColor& col, bool isUse) {
    DDON_STUB("uGUIPopDetail01::setupParamWepItem2")
    /* stub */
}

__attribute__((weak)) u32 uGUIPopDetail01::setupParamRegist(u32 startIdx, u32 page, bool isUse) {
    DDON_STUB("uGUIPopDetail01::setupParamRegist")
    return {};
}

__attribute__((weak)) u32 uGUIPopDetail01::setupParamWeapon(u32 startIdx, u32 page, bool isUse) {
    DDON_STUB("uGUIPopDetail01::setupParamWeapon")
    return {};
}

__attribute__((weak)) void uGUIPopDetail01::setupEquipMainParam(s32 paramDisp, s32 paramBase, cGUIObjNull* objNullCompare, cGUIObjMessage* objMsgNumDisp, cGUIObjMessage* objMsgNumBase, cGUIObjTexture* objTexArrow) {
    DDON_STUB("uGUIPopDetail01::setupEquipMainParam")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::setupEquipElementParam(s32 frameDisp, s32 frameBase, cGUIObjNull* objNullElement, cGUIObjNull* objNullCompare, cGUIObjTexture* objTexDisp, cGUIObjTexture* objTexBase, cGUIObjTexture* objTexArrow) {
    DDON_STUB("uGUIPopDetail01::setupEquipElementParam")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::refresh(bool isChangeItem) {
    DDON_STUB("uGUIPopDetail01::refresh")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::updatePageDotNum() {
    DDON_STUB("uGUIPopDetail01::updatePageDotNum")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::updateEquipData() {
    DDON_STUB("uGUIPopDetail01::updateEquipData")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsCraft() {
    DDON_STUB("uGUIPopDetail01::createPartsCraft")
    /* stub */
}

void uGUIPopDetail01::createPartsItemGrade() {
    setInstanceVisible(mDataInst.Null_rarity, true);
    cGUIInstAnimation* pGradeInst[4] = {
        mDataInst.fix_rarity03,
        mDataInst.fix_rarity02,
        mDataInst.fix_rarity01,
        mDataInst.fix_rarity,
    };
    for (u32 i = 0; i < 4; i++) {
        if (i < getGrade()) {
            cGUIUtility::setVisible(pGradeInst[i], true);
        } else {
            cGUIUtility::setVisible(pGradeInst[i], false);
        }
        cGUIUtility::setCurrentFrame(pGradeInst[i], i < getGrade() ? 1.0f : 0.0f, true);
    }
}

__attribute__((weak)) void uGUIPopDetail01::createPartsItemNum(rItemList::rItemParam* pParam) {
    DDON_STUB("uGUIPopDetail01::createPartsItemNum")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsSpItemNum(const uGUIPopDetail01::SP_ITEM* pSp) {
    DDON_STUB("uGUIPopDetail01::createPartsSpItemNum")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsStatus() {
    DDON_STUB("uGUIPopDetail01::createPartsStatus")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsRegist() {
    DDON_STUB("uGUIPopDetail01::createPartsRegist")
    /* stub */
}

void uGUIPopDetail01::createPartsFooter() {
    rItemList::rItemParam* pParam = mItem.getResourceParam();
    if (pParam != nullptr) {
        setInstanceVisible(mDataInst.Null_footer, true);
        cGUIUtility::setPosY(mDataInst.Null_footer, mPartsY);
        cGUIObjTexture* pTex = static_cast<cGUIObjTexture*>(getObjectFromId(0xf0u, 5u));
        setObjectMessage(mDataObj.msg_sell_m_ok, pParam->isBazaar() ? getMsgParam(0xc9u) : getMsgParam(0xcau), 0, false);
        if (mPartsY % 2 == 1) {
            mPartsY++;
        }
        s32 texSize = cGUIUtility::getSize(pTex).y;
        s32 pos = cGUIUtility::getPos(mDataInst.Null_pagedot).y + cGUIUtility::getPos(mDataInst.pagebase).y;
        mPartsY += pos + texSize - 4;
    }
}

void uGUIPopDetail01::createPartsJob() {
    rItemList::rItemParam* pParam = mItem.getResourceParam();
    if (pParam == nullptr) {
        return;
    }
    setInstanceVisible(mDataInst.Null_job, true);
    cGUIUtility::setPosY(mDataInst.Null_job, mPartsY);
    setupEquipEnableJobIcon(mRefIconJob, pParam->getItemId());
    setObjectMessage(mDataObj.msg_joblimit_m_num, cGUIUtility::getNumberString(mTmpStrs[0], pParam->getUseLv()), 0, false);
    MT_CTSTR gender_limit = nullptr;
    if (mItemType == ITEM_TYPE_WEAPON || mItemType == ITEM_TYPE_ARMOR) {
        switch (pParam->getSex()) {
        case rItemList::SEX_TYPE_MAN:
            gender_limit = getMsgParam(204);
            break;
        case rItemList::SEX_TYPE_WOMAN:
            gender_limit = getMsgParam(205);
            break;
        }
    }
    setObjectMessage(mDataObj.msg_joblimit_m_gender, gender_limit, 0, false);
    mPartsY += 41;
}

__attribute__((weak)) void uGUIPopDetail01::createEquipIcon() {
    DDON_STUB("uGUIPopDetail01::createEquipIcon")
    /* stub */
}

void uGUIPopDetail01::createPartsCrest() {
    if (mItemType == ITEM_TYPE_MATERIAL) {
        rItemList::rItemParam* const item_param = mItem.getResourceParam();
        if (item_param != nullptr) {
            const rItemList::MATERIAL_CATEGORY material_category = item_param->getMaterialCategory();
            if (material_category == rItemList::MATERIAL_CATEGORY_ELEMENT_WEP || material_category == rItemList::MATERIAL_CATEGORY_ELEMENT_ARMOR) {
                const u32 element_num = item_param->getItemInstructionNum();
                if (element_num != 0) {
                    const bool is_title = mVisibleRegistNum == 0;
                    const u32 param_index_start = mRegistMax;
                    const u32 param_index_end = param_index_start + element_num;
                    u32 param_index = param_index_start;
                    MtStringEx<128> formatted_str;
                    u32 line_num = 0;
                    for (u32 i = 0; i < element_num; i++) {
                        if (cGUIUtility::getCrestElementParamMsg(item_param, i, getGMD(1), formatted_str)) {
                            setupParamStatus(param_index, param_index_start, param_index_end, formatted_str.ptr(), static_cast<MT_CTSTR>(nullptr), true);
                            line_num++;
                        }
                    }
                    if (line_num != 0) {
                        if (is_title) {
                            setInstanceVisible(mDataInst.Null_status, true);
                            cGUIUtility::setPosY(mDataInst.Null_status, mPartsY);
                            mPartsY += cGUIUtility::getPosY(mDataInst.Null_effect00_dup) - cGUIUtility::getPosY(mDataInst.msg_header);
                        }
                        for (u32 i = 0; i < mDupParamArray.size(); i++) {
                            mDupParamArray[i]->mInst.setVisible(i < mVisibleRegistNum);
                        }
                        mRegistMax = param_index;
                        mPartsY += line_num * mSpacing;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIPopDetail01::createPartsPoint() {
    DDON_STUB("uGUIPopDetail01::createPartsPoint")
    /* stub */
}

__attribute__((weak)) u32 uGUIPopDetail01::evCtrlTop(cControl::Message* msg) {
    DDON_STUB("uGUIPopDetail01::evCtrlTop")
    return {};
}

MtObject* uGUIPopDetail01::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01(static_cast<uGUIBase*>(nullptr), false);
}

const MtDTI& uGUIPopDetail01::cDupParam::getDTI() const {
    return uGUIPopDetail01::cDupParam::DTI;
}

MtObject* uGUIPopDetail01::cDupParam::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cDupParam;
}

const MtDTI& uGUIPopDetail01::cDupCraftParam::getDTI() const {
    return uGUIPopDetail01::cDupCraftParam::DTI;
}

MtObject* uGUIPopDetail01::cDupCraftParam::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cDupCraftParam;
}

const MtDTI& uGUIPopDetail01::cPartsBase::getDTI() const {
    return uGUIPopDetail01::cPartsBase::DTI;
}

MtObject* uGUIPopDetail01::cPartsBase::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsBase;
}

const MtDTI& uGUIPopDetail01::cPartsCraft::getDTI() const {
    return uGUIPopDetail01::cPartsCraft::DTI;
}

MtObject* uGUIPopDetail01::cPartsCraft::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsCraft;
}

const MtDTI& uGUIPopDetail01::cPartsParam::getDTI() const {
    return uGUIPopDetail01::cPartsParam::DTI;
}

MtObject* uGUIPopDetail01::cPartsParam::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsParam;
}

const MtDTI& uGUIPopDetail01::cPartsItemRank::getDTI() const {
    return uGUIPopDetail01::cPartsItemRank::DTI;
}

MtObject* uGUIPopDetail01::cPartsItemRank::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsItemRank;
}

const MtDTI& uGUIPopDetail01::cPartsStatus::getDTI() const {
    return uGUIPopDetail01::cPartsStatus::DTI;
}

MtObject* uGUIPopDetail01::cPartsStatus::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsStatus;
}

const MtDTI& uGUIPopDetail01::cPartsCaption::getDTI() const {
    return uGUIPopDetail01::cPartsCaption::DTI;
}

MtObject* uGUIPopDetail01::cPartsCaption::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsCaption;
}

const MtDTI& uGUIPopDetail01::cPartsFooter::getDTI() const {
    return uGUIPopDetail01::cPartsFooter::DTI;
}

MtObject* uGUIPopDetail01::cPartsFooter::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsFooter;
}

const MtDTI& uGUIPopDetail01::cPartsJob::getDTI() const {
    return uGUIPopDetail01::cPartsJob::DTI;
}

MtObject* uGUIPopDetail01::cPartsJob::MyDTI::newInstance() const {
    return new (16u) uGUIPopDetail01::cPartsJob;
}

inline uGUIPopDetail01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::MyDTI uGUIPopDetail01::DTI("uGUIPopDetail01", &::uGUIPopBase::DTI, 19648ul, 0u, 0u);

inline uGUIPopDetail01::cPartsBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsBase::MyDTI uGUIPopDetail01::cPartsBase::DTI("uGUIPopDetail01::cPartsBase", &::MtObject::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsCraft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsCraft::MyDTI uGUIPopDetail01::cPartsCraft::DTI("uGUIPopDetail01::cPartsCraft", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsParam::MyDTI uGUIPopDetail01::cPartsParam::DTI("uGUIPopDetail01::cPartsParam", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsItemRank::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsItemRank::MyDTI uGUIPopDetail01::cPartsItemRank::DTI("uGUIPopDetail01::cPartsItemRank", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsStatus::MyDTI uGUIPopDetail01::cPartsStatus::DTI("uGUIPopDetail01::cPartsStatus", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsCaption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsCaption::MyDTI uGUIPopDetail01::cPartsCaption::DTI("uGUIPopDetail01::cPartsCaption", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsFooter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsFooter::MyDTI uGUIPopDetail01::cPartsFooter::DTI("uGUIPopDetail01::cPartsFooter", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cPartsJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsJob::MyDTI uGUIPopDetail01::cPartsJob::DTI("uGUIPopDetail01::cPartsJob", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

inline uGUIPopDetail01::cDupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cDupParam::MyDTI uGUIPopDetail01::cDupParam::DTI("uGUIPopDetail01::cDupParam", &::MtObject::DTI, 80ul, 0u, 0u);

inline uGUIPopDetail01::cDupCraftParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cDupCraftParam::MyDTI uGUIPopDetail01::cDupCraftParam::DTI("uGUIPopDetail01::cDupCraftParam", &::MtObject::DTI, 64ul, 0u, 0u);

template MtTypedArray<uGUIPopDetail01::cDupCraftParam>::~MtTypedArray();

template MtTypedArray<uGUIPopDetail01::cDupParam>::~MtTypedArray();

template MtTypedArray<uGUIPopDetail01::cPartsBase>::~MtTypedArray();

