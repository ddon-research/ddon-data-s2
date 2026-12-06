// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nGUIItem.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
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

__attribute__((noinline)) uGUIPopDetail01::~uGUIPopDetail01() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIPopDetail01::setContext(cContextInstHm* pContext, bool isSetupEquip) {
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

__attribute__((weak)) void uGUIPopDetail01::initMockUp() {
    DDON_STUB("uGUIPopDetail01::initMockUp")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::refreshMockUp() {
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

__attribute__((weak)) void uGUIPopDetail01::setCraftMode(bool b) {
    DDON_STUB("uGUIPopDetail01::setCraftMode")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::resetPageType() {
    DDON_STUB("uGUIPopDetail01::resetPageType")
    /* stub */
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

__attribute__((weak)) void uGUIPopDetail01::setupParam(u32& idx, bool isCompere, MT_CTSTR name, MT_CTSTR param1, MT_CTSTR param2, const MtColor& col) {
    DDON_STUB("uGUIPopDetail01::setupParam")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::setupParamSt(u32& idx, MT_CTSTR name, MT_CTSTR param1, MT_CTSTR param2, const MtColor& col) {
    DDON_STUB("uGUIPopDetail01::setupParamSt")
    /* stub */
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

__attribute__((weak)) void uGUIPopDetail01::createPartsItemGrade() {
    DDON_STUB("uGUIPopDetail01::createPartsItemGrade")
    /* stub */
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

__attribute__((weak)) void uGUIPopDetail01::createPartsFooter() {
    DDON_STUB("uGUIPopDetail01::createPartsFooter")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsJob() {
    DDON_STUB("uGUIPopDetail01::createPartsJob")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createEquipIcon() {
    DDON_STUB("uGUIPopDetail01::createEquipIcon")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsCrest() {
    DDON_STUB("uGUIPopDetail01::createPartsCrest")
    /* stub */
}

__attribute__((weak)) void uGUIPopDetail01::createPartsPoint() {
    DDON_STUB("uGUIPopDetail01::createPartsPoint")
    /* stub */
}

__attribute__((weak)) u32 uGUIPopDetail01::evCtrlTop(cControl::Message* msg) {
    DDON_STUB("uGUIPopDetail01::evCtrlTop")
    return {};
}

inline uGUIPopDetail01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::MyDTI uGUIPopDetail01::DTI("uGUIPopDetail01", &::uGUIPopBase::DTI, 19648ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopDetail01::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIPopDetail01::cDupParam::getDTI() const {
    return uGUIPopDetail01::cDupParam::DTI;
}

inline uGUIPopDetail01::cDupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cDupParam::MyDTI uGUIPopDetail01::cDupParam::DTI("uGUIPopDetail01::cDupParam", &::MtObject::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cDupParam::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopDetail01::cDupParam::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIPopDetail01::cDupCraftParam::getDTI() const {
    return uGUIPopDetail01::cDupCraftParam::DTI;
}

inline uGUIPopDetail01::cDupCraftParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cDupCraftParam::MyDTI uGUIPopDetail01::cDupCraftParam::DTI("uGUIPopDetail01::cDupCraftParam", &::MtObject::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cDupCraftParam::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopDetail01::cDupCraftParam::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIPopDetail01::cPartsBase::getDTI() const {
    return uGUIPopDetail01::cPartsBase::DTI;
}

inline uGUIPopDetail01::cPartsBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsBase::MyDTI uGUIPopDetail01::cPartsBase::DTI("uGUIPopDetail01::cPartsBase", &::MtObject::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsBase::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopDetail01::cPartsBase::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIPopDetail01::cPartsCraft::getDTI() const {
    return uGUIPopDetail01::cPartsCraft::DTI;
}

inline uGUIPopDetail01::cPartsCraft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsCraft::MyDTI uGUIPopDetail01::cPartsCraft::DTI("uGUIPopDetail01::cPartsCraft", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsCraft::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsCraft* t1 = static_cast<uGUIPopDetail01::cPartsCraft*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsCraft::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsCraft), 16u, uGUIPopDetail01::cPartsCraft::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsCraft(*t1);
}

const MtDTI& uGUIPopDetail01::cPartsParam::getDTI() const {
    return uGUIPopDetail01::cPartsParam::DTI;
}

inline uGUIPopDetail01::cPartsParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsParam::MyDTI uGUIPopDetail01::cPartsParam::DTI("uGUIPopDetail01::cPartsParam", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsParam::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsParam* t1 = static_cast<uGUIPopDetail01::cPartsParam*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsParam::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsParam), 16u, uGUIPopDetail01::cPartsParam::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsParam(*t1);
}

const MtDTI& uGUIPopDetail01::cPartsItemRank::getDTI() const {
    return uGUIPopDetail01::cPartsItemRank::DTI;
}

inline uGUIPopDetail01::cPartsItemRank::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsItemRank::MyDTI uGUIPopDetail01::cPartsItemRank::DTI("uGUIPopDetail01::cPartsItemRank", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsItemRank::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsItemRank* t1 = static_cast<uGUIPopDetail01::cPartsItemRank*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsItemRank::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsItemRank), 16u, uGUIPopDetail01::cPartsItemRank::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsItemRank(*t1);
}

const MtDTI& uGUIPopDetail01::cPartsStatus::getDTI() const {
    return uGUIPopDetail01::cPartsStatus::DTI;
}

inline uGUIPopDetail01::cPartsStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsStatus::MyDTI uGUIPopDetail01::cPartsStatus::DTI("uGUIPopDetail01::cPartsStatus", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsStatus::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsStatus* t1 = static_cast<uGUIPopDetail01::cPartsStatus*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsStatus::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsStatus), 16u, uGUIPopDetail01::cPartsStatus::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsStatus(*t1);
}

const MtDTI& uGUIPopDetail01::cPartsCaption::getDTI() const {
    return uGUIPopDetail01::cPartsCaption::DTI;
}

inline uGUIPopDetail01::cPartsCaption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsCaption::MyDTI uGUIPopDetail01::cPartsCaption::DTI("uGUIPopDetail01::cPartsCaption", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsCaption::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsCaption* t1 = static_cast<uGUIPopDetail01::cPartsCaption*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsCaption::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsCaption), 16u, uGUIPopDetail01::cPartsCaption::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsCaption(*t1);
}

const MtDTI& uGUIPopDetail01::cPartsFooter::getDTI() const {
    return uGUIPopDetail01::cPartsFooter::DTI;
}

inline uGUIPopDetail01::cPartsFooter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsFooter::MyDTI uGUIPopDetail01::cPartsFooter::DTI("uGUIPopDetail01::cPartsFooter", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsFooter::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsFooter* t1 = static_cast<uGUIPopDetail01::cPartsFooter*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsFooter::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsFooter), 16u, uGUIPopDetail01::cPartsFooter::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsFooter(*t1);
}

const MtDTI& uGUIPopDetail01::cPartsJob::getDTI() const {
    return uGUIPopDetail01::cPartsJob::DTI;
}

inline uGUIPopDetail01::cPartsJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopDetail01::cPartsJob::MyDTI uGUIPopDetail01::cPartsJob::DTI("uGUIPopDetail01::cPartsJob", &::uGUIPopDetail01::cPartsBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopDetail01::cPartsJob::MyDTI::newInstance() const {
    uGUIPopDetail01::cPartsJob* t1 = static_cast<uGUIPopDetail01::cPartsJob*>(MtMemoryAllocator::getAllocator(uGUIPopDetail01::cPartsJob::DTI)->memAlloc(sizeof(uGUIPopDetail01::cPartsJob), 16u, uGUIPopDetail01::cPartsJob::DTI.getID()));
    new (&t1->mInst) uGUIBase::cSupportBase();
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[1] = nullptr;
    reinterpret_cast<cGUIInstNull**>(static_cast<uGUIBase::cSupportBase*>(&t1->mInst) + 1)[0] = nullptr;
    return new (t1) uGUIPopDetail01::cPartsJob(*t1);
}

template MtTypedArray<uGUIPopDetail01::cDupCraftParam>::~MtTypedArray();

template MtTypedArray<uGUIPopDetail01::cDupParam>::~MtTypedArray();

template MtTypedArray<uGUIPopDetail01::cPartsBase>::~MtTypedArray();

