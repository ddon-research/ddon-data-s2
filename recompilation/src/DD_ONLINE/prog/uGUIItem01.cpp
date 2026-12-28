// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIItem01.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIGPShop.h"
#include "uGUIPointer.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopListDialog.h"
#include "uGUIPopNumber01.h"
#include "uGUIShopBuy.h"
#include "uGUIStorage.h"
#include "uGUISystemMsg.h"
#include "uGUIUseItemBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIItemBase01::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIItemBase01::cGUIItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemBase01::cGUIItem;
}

uGUIItemBase01::uGUIItemBase01(u32 initFlags) : uGUIUseItemBase(initFlags) {
    mpGUIRes = nullptr;
    mCtrlFocusOld = CF_ITEM;
    mMatrixSelPos = 0;
    mCtrlFocus = CF_ITEM;
    mpCtrlTab = nullptr;
    mpCtrlMatrix = nullptr;
    mpCtrlH = nullptr;
    mpCtrlV = nullptr;
    mpCtrlButton = nullptr;
    mpUnitIcon = nullptr;
    mIsCatchMode = false;
    mIsDetailCreate = true;
    mIsDetailVisibleFirst = false;
    mIsMouseOverPermit = true;
    mIsMouseOver = false;
    mIsOnlineShopStart = false;
    mItemSpaceSize = MtSize::Zero;
    mRow = 0;
    mPageTabNo = 0;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
    mServerStorageType = nItem::STORAGE_TYPE_INVALID;
    mServerStorageTypeOld = nItem::STORAGE_TYPE_INVALID;
    clearZero(mData);
    mGUIItems.setAutoDelete(true);
    mCheckMode = false;
    setEndType(ENDTYPE_EXIT);
    mTicket = sArchiveManager::INVALID_TICKET;
    mSwitch = SW_ITEM;
    mVAR_sw = 2u;
    mVAR_change_flow = 1u;
    setArcTag(rArchiveListArray::convTagId("uGUIItem01"), 0u, false);
}

__attribute__((noinline)) uGUIItemBase01::~uGUIItemBase01() {
    DDON_STUB("uGUIItemBase01::~uGUIItemBase01")
    /* stub */
}

bool uGUIItemBase01::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ITEM01_GUI"), 129u, 1470964587l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_ITEM_STRAGE_BOX_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_PARAMETER_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_ITEM_STRAGE_BOX_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_PARAMETER_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUIItemBase01::setup() {
    DDON_STUB("uGUIItemBase01::setup")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::setupItem(uGUIItemBase01::cGUIItem* pItem, cGUIInstNull* pInst) {
    DDON_STUB("uGUIItemBase01::setupItem")
    /* stub */
}

u32 uGUIItemBase01::evCtrlDrag(cControl::Message* msg) {
    if (!isCatchMode() && msg != nullptr) {
        if (msg->mouse_hit_id != -1) {
            mMatrixSelPos = msg->mouse_hit_id;
            mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
            mIsMouseOver = true;
            return evCtrlCatch(msg);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlDrop(cControl::Message* msg) {
    if (isCatchMode() && msg != nullptr) {
        if (msg->mouse_hit_id != -1) {
            mMatrixSelPos = msg->mouse_hit_id;
            mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
            mIsMouseOver = true;
            return evCtrlCatch(msg);
        }
    }
    return 0;
}

nGUIItem::cItem* uGUIItemBase01::getSelectItem() {
    return mItemList.getItem(getTab2Category(), getSelectIdx());
}

void uGUIItemBase01::moveInput() {
    mIsCatchTrg = false;
    this->uGUIBase::moveInput();
    if (mIsExeCtrl) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 != 2) {
            executeCtrl();
        }
    } else {
        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpCtrlTab->getCurrentPos()), true, true);
    }
}

void uGUIItemBase01::moveEvent() {
    this->uGUIBase::moveEvent();
    switch (getInputEvent() - 67u) {
        case 0:
        {
            evCtrlCancel(static_cast<cControl::Message*>(nullptr));
            break;
        }
        case 1:
        {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                    evSubMenu(static_cast<cControl::Message*>(nullptr));
                } else {
                    evSubMenu(static_cast<cControl::Message*>(nullptr));
                }
            } else {
                evSubMenu(static_cast<cControl::Message*>(nullptr));
            }
            break;
        }
        case 2:
        {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                    evCheckMode(static_cast<cControl::Message*>(nullptr));
                } else {
                    evCheckMode(static_cast<cControl::Message*>(nullptr));
                }
            } else {
                evCheckMode(static_cast<cControl::Message*>(nullptr));
            }
            break;
        }
        case 3:
        {
            evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            break;
        }
        case 4:
        {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                if (pUnit->isCheckMode()) {
                    pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
                    evCheckModeAll(static_cast<cControl::Message*>(nullptr));
                } else {
                    evCheckModeAll(static_cast<cControl::Message*>(nullptr));
                }
            } else {
                evCheckModeAll(static_cast<cControl::Message*>(nullptr));
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

bool uGUIItemBase01::isUpdateItemCBF() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(8) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(4) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(2) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(1) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(2048) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(4096) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(8192) == sGUIExt::RET_ITEMCBF_OFF) {
        return true;
    }
    return false;
}

void uGUIItemBase01::kill() {
    this->uGUIUseItemBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIItemBase01::move() {
    mIsCatchMode = isCatchMode();
    bool update = mIsForceUpdate || isUpdateItemCBF();
    if (update) {
        refresh();
        mIsForceUpdate = false;
    }
    if (mpShareUnit) {
        u32 num = 0;
        for (u32 i = 0; i < mItemList.size(getTab2Category()); i++) {
            nGUIItem::cItem* pItem = mItemList.getItem(getTab2Category(), i);
            if (pItem) {
                num += pItem->isSelect();
            }
        }
        mpShareUnit->setSendCount(num);
    }
    updateDetail();
    if (mpDetail) {
        mpDetail->setVisible(mDetailVisible);
    }
    for (u32 i = 0; i < mGUIItems.size(); i++) {
        cGUIItem* p = mGUIItems[i];
        if (p) {
            p->mIcon.update();
        }
    }
    uGUIUseItemBase::move();
    if (isFocus()) {
        if (mpCtrlV && mpCtrlV->isDiifPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
        }
        if (mpCtrlH && mpCtrlH->isDiifPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
        }
    }
}

void uGUIItemBase01::adjustScale() {
    MtVector3 pop_number_pos(getInstancePositionRoot(mData.mpINST_Null_popnumber, nullptr));
    setPopupPos(POPUP_NUMBER, pop_number_pos + mPos);
    uGUIUseItemBase::adjustScale();
    if (mpUnitPopBuy != nullptr) {
        MtVector3 pos(getInstancePositionRoot(mData.mpINST_Null_popsell, nullptr));
        pos += mPos;
        mpUnitPopBuy->setPos(pos);
    }
}

void uGUIItemBase01::setRow(s32 idx) {
    if (idx != 0) {
        if (mData.mpINST_fix_window != nullptr) {
            mData.mpINST_fix_window->setCurrentFrame(static_cast<float>(idx - 1), true);
        }
        if (mData.mpINST_fix_item_frame != nullptr) {
            mData.mpINST_fix_item_frame->setCurrentFrame(static_cast<float>(idx - 1), true);
        }
        if (mData.mpINST_window_frame == nullptr) {
            s32 offset = getVariableInitParamS32FromId(4u);
            if (mData.mpINST_Null_under != nullptr) {
                mData.mpINST_Null_under->setPositionY(mDefaultUnderPos.y + static_cast<float>(offset * (idx - 1)));
            }
            mRow = idx;
            if (mpCtrlMatrix != nullptr) {
                if (mpCtrlMatrix->mRow == idx) {
                    if (mpCtrlMatrix->mColumn != 5) {
                        mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                        mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                    }
                } else {
                    mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                    mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                }
            }
        } else {
            mData.mpINST_window_frame->setCurrentFrame(static_cast<float>(idx - 1), true);
            s32 offset = getVariableInitParamS32FromId(4u);
            if (mData.mpINST_Null_under != nullptr) {
                mData.mpINST_Null_under->setPositionY(mDefaultUnderPos.y + static_cast<float>(offset * (idx - 1)));
            }
            mRow = idx;
            if (mpCtrlMatrix != nullptr) {
                if (mpCtrlMatrix->mRow == idx) {
                    if (mpCtrlMatrix->mColumn != 5) {
                        mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                        mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                    }
                } else {
                    mpCtrlMatrix->resetItemNum(idx * 5, 5, static_cast<const u32*>(nullptr), mpCtrlMatrix->getCurrentPos(), 0u);
                    mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                }
            }
        }
    }
}

void uGUIItemBase01::setTitleCore(MT_CTSTR title1, MT_CTSTR title2) {
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), title1, 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), title2, 0u, false);
    if (mData.mpOBJ_msg_top_m_top00 == nullptr) {
        return;
    }
    if (mData.mpOBJ_msg_top_m_top01 == nullptr) {
        return;
    }
    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
}

void uGUIItemBase01::execCatchFunc() {
    nGUIItem::cItem* pItem = getSelectItem();
    nGUIItem::cItem& tmpItem = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItem();
    tmpItem.copy(static_cast<sGUIExt*>(sGUI::getInstance())->getPickItem());
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getSendItemUnit() == mpShareUnit && isShareDti(uGUIItemBase01::DTI)) {
        uGUIItemBase01* pBase = static_cast<uGUIItemBase01*>(mpShareUnit);
        if (pBase != nullptr) {
            bool isExChange = exchangeStorageCatchItem();
            if (isExChange) {
                tmpItem.setToSlotNo(pItem->getItemParam()->getSlotNo());
                evSend(nullptr, &tmpItem);
            }
        }
    } else if (pItem != nullptr && tmpItem.getUID() == pItem->getUID() && !isCatchMode()) {
        if (mpShareUnit == nullptr) {
            if (tmpItem.isThrowItem()) {
                evThrow(this, &tmpItem);
            } else if (tmpItem.isUse()) {
                evUse(this, &tmpItem);
            }
        }
    } else if (mCtrlFocus == 0) {
        nItem::E_STORAGE_TYPE uTargetType = nItem::STORAGE_TYPE_INVALID;
        nItem::E_STORAGE_TYPE uBaseType = nItem::STORAGE_TYPE_INVALID;
        bool isExChange = exchangeCatchItem(&uTargetType, &uBaseType);
        if (isExChange) {
            nGUIItem::cItemList& tmpItemList = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItemList();
            tmpItemList.setBagType(sItemManager::getInstance()->getItemBagGroupeType(tmpItem.getBagType()));
            MoveItemUIDFromToVec& list = tmpItemList.getItemList();
            list.deleteAll(-1);
            CDataMoveItemUIDFromTo* pObj = new (16u) CDataMoveItemUIDFromTo;
            if (pObj != nullptr && pItem != nullptr) {
                pObj->m_wstrUID = tmpItem.getUID();
                pObj->m_unNum = tmpItem.getNum();
                pObj->m_ucSrcStorageType = static_cast<u8>(uBaseType);
                pObj->m_ucDstStorageType = static_cast<u8>(uTargetType);
                pObj->m_usSlotNo = pItem->getItemParam()->getSlotNo();
                list.add(pObj);
            }
            evExChange(this, &tmpItemList);
        }
    }
}

u32 uGUIItemBase01::evThrow(MtObject* pCaller, MtObject* pData) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        if (sArea::getInstance()->mpArea[2] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 350)) == 0) {
                callbackThrowItem(static_cast<MtObject*>(this), pData);
                mBaseF = mBaseF | 4u;
            }
        }
    }
    releaseGlobalItem(false);
    return 0;
}

u32 uGUIItemBase01::evUse(MtObject* pCaller, MtObject* pData) {
    callbackUseItem(static_cast<MtObject*>(this), pData);
    releaseGlobalItem(false);
    setFlowId(8u);
    return 0;
}

bool uGUIItemBase01::exchangeStorageCatchItem() {
    const MtDTI& t0 = getDTI();
    if (t0.getID() == uGUIItem01::DTI.mID) {
        sGUI* t1 = sGUI::getInstance();
        static_cast<sGUIExt*>(t1)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, static_cast<sGUIExt*>(t1)->mSendItemParam.mTmpItem.getResourceParam());
        return true;
    } else {
        const MtDTI& t2 = getDTI();
        if (t2.getID() == uGUIStorage::DTI.mID) {
            if (mStorageType != nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01) {
                if (mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE) {
                    sGUI* t3 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t3)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_FREE, static_cast<sGUIExt*>(t3)->mSendItemParam.mTmpItem.getResourceParam());
                    return true;
                } else {
                    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                        if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
                            sGUI* t5 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t5)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_STORAGE_EX1_ALL, static_cast<sGUIExt*>(t5)->mSendItemParam.mTmpItem.getResourceParam());
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        sGUI* t6 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t6)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_STORAGE, static_cast<sGUIExt*>(t6)->mSendItemParam.mTmpItem.getResourceParam());
                        return true;
                    }
                }
            } else {
                if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_BAGGAGE_RENTAL01)) {
                    sGUI* t4 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t4)->mSendItemParam.mTmpItem.mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_RENTAL01, static_cast<sGUIExt*>(t4)->mSendItemParam.mTmpItem.getResourceParam());
                    return true;
                } else {
                    return false;
                }
            }
        } else {
            return true;
        }
    }
}

bool uGUIItemBase01::exchangeCatchItem(nItem::E_STORAGE_TYPE* pTargetType, nItem::E_STORAGE_TYPE* pBaseType) {
    if (pTargetType != nullptr) {
        if (pBaseType != nullptr) {
            const MtDTI& t0 = getDTI();
            if (t0.getID() == uGUIItem01::DTI.mID) {
                sItemManager* t1 = sItemManager::getInstance();
                nItem::E_STORAGE_TYPE t2 = t1->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                *pTargetType = t1->getItemNetStorageType(t2, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                sItemManager* t3 = sItemManager::getInstance();
                nItem::E_STORAGE_TYPE t4 = t3->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                *pBaseType = t3->getItemNetStorageType(t4, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                return true;
            } else {
                const MtDTI& t5 = getDTI();
                if (t5.getID() == uGUIStorage::DTI.mID) {
                    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE) {
                        *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_FREE, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                        sItemManager* t6 = sItemManager::getInstance();
                        nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                        *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                        return true;
                    } else {
                        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                            *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_STORAGE_EX1_ALL, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                            sItemManager* t6 = sItemManager::getInstance();
                            nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                            *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                            return true;
                        } else {
                            if (mStorageType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01) {
                                *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_BAGGAGE_RENTAL01, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                sItemManager* t6 = sItemManager::getInstance();
                                nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                                *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                return true;
                            } else {
                                *pTargetType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_STORAGE, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                sItemManager* t6 = sItemManager::getInstance();
                                nItem::E_STORAGE_TYPE t7 = t6->getItemBagGroupeType(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getBagType());
                                *pBaseType = t6->getItemNetStorageType(t7, static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mTmpItem.getResourceParam());
                                return true;
                            }
                        }
                    }
                } else {
                    return true;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uGUIItemBase01::createVlistCtrl() {
    mpCtrlV = createControl<uGUIBase::cVerticalList>(2, nullptr, 1);
    mpCtrlV->setFocus(true);
}

void uGUIItemBase01::updateInit() {
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    setFlowId(2u);
}

void uGUIItemBase01::updateWait() {
    if (!mIsDetailVisibleFirst) {
        mIsDetailVisibleFirst = true;
        mDetailVisible = true;
    }
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateWaitServer() {
    settingItem(false, false);
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & mItemList.mWaitFlag) != 0) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mpEquipList == nullptr) {
        mItemList.mWaitFlag = 0;
        mIsForceUpdate = true;
        if (mpDetail != nullptr) {
            mpDetail->reqRefresh();
        }
        evCheckModeClear(static_cast<cControl::Message*>(nullptr));
        setFlowId(2u);
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit != nullptr) {
                pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
            releaseGlobalItem(false);
            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
        } else {
            releaseGlobalItem(false);
            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
        }
    }
}

void uGUIItemBase01::updateWaitSort() {
    settingItem(false, true);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mpEquipList == nullptr) {
        mItemList.mWaitFlag = 0;
        mIsForceUpdate = true;
        if (mpDetail != nullptr) {
            mpDetail->reqRefresh();
        }
        setFlowId(2u);
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
        }
        releaseGlobalItem(false);
        mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    }
}

void uGUIItemBase01::updateMoveItem() {
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateWaitPopup() {
    this->uGUIUseItemBase::updateWaitPopup();
    if (isEndPopup()) {
        if (isUpdateItemCBF()) {
            releaseGlobalItem(false);
        } else {
            settingItem(false, true);
            setFlowId(2u);
            if (mpDetail != nullptr) {
                mpDetail->reqRefresh();
            } else {
                if (mpShareUnit->getPopDetail() != nullptr) {
                    mpShareUnit->getPopDetail()->reqRefresh();
                }
            }
        }
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
        }
    }
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateShareWaitPopup() {
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIItemBase01::updateOnlineShop() {
    if (!isEndPopup()) {
        return;
    }
    uGUISystemMsg* pUnit = getPopSystemMsg();
    if (pUnit != nullptr) {
        if (pUnit->getChoicePos(-1) == 0) {
            uGUIGPShop* t0 = new (16u) uGUIGPShop;
            if ((mpWaitPopBase = static_cast<uGUIBase*>(t0)) != nullptr) {
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                static_cast<uGUIGPShop*>(mpWaitPopBase)->setStartType(uGUIGPShop::SHOPMENU_CHARGE);
                mpWaitPopBase->mEndType = 0;
            }
            setFlowId(5u);
        } else {
            setFlowId(5u);
        }
    } else {
        setFlowId(5u);
    }
}

void uGUIItemBase01::updateOnlineShopWait() {
    if (mpWaitPopBase != nullptr) {
        if (mpWaitPopBase->mResult == RESULT_EXIT) {
            setFlowId(2u);
            setExchangeCtrl(true);
            if (mpShareUnit != nullptr) {
                mpShareUnit->setExchangeCtrl(true);
                mpShareUnit->execOneFrameWait();
            }
        }
    } else {
        setFlowId(2u);
        setExchangeCtrl(true);
        if (mpShareUnit != nullptr) {
            mpShareUnit->setExchangeCtrl(true);
            mpShareUnit->execOneFrameWait();
        }
    }
}

void uGUIItemBase01::settingItemInit() {
    sItemManager::cItemBag::ITEM_CATEGORY cat = getTab2Category();
    for (u32 i = 0; i < mGUIItems.length(); i++) {
        if (mGUIItems[i] == nullptr) {
            continue;
        }
        u32 st = getStartIndex();
        s32 idx = st + i;
        nGUIItem::cItem* pItem = mItemList.getItem(cat, idx);
        uGUIItemBase01::cGUIItem* pGUIItem = mGUIItems[i];
        bool in = i < getItemDrawNum();
        bool waku = i < getItemMaxDrawNum();
        if (in && pItem != nullptr && pItem->isEnableData()) {
            pGUIItem->mIcon.setNum(pItem->getNum());
            pGUIItem->mIcon.setItem(pItem);
            bool isCatchItem = isCatchMode() && pItem->isSamePtr(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mItem);
            bool isThrow = static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->getUID());
            bool isItemSeal = isDisablePlStatusCore(pItem);
            if (isCatchItem) {
                pGUIItem->mIcon.setVisible(!pItem->isSamePtr(static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mItem));
                pGUIItem->mIcon.setEmpty();
                pGUIItem->mInst.getInsDupli()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
            } else {
                pGUIItem->mIcon.setVisible(true);
                if (!pItem->isPut()) {
                    pGUIItem->mInst.getInsDupli()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 0.1f));
                } else if (isThrow || isItemSeal) {
                    if (pItem->isCheckMode() && !isThrow) {
                        pGUIItem->mInst.getInsDupli()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
                    } else {
                        pGUIItem->mInst.getInsDupli()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 0.1f));
                    }
                } else {
                    pGUIItem->mInst.getInsDupli()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
                }
            }
            if (pItem->isCheckMode()) {
                pGUIItem->mIcon.setCheck(true);
            } else {
                pGUIItem->mIcon.setCheck(false);
            }
        } else {
            pGUIItem->mIcon.setEmpty();
            pGUIItem->mInst.getInsDupli()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
        }
        pGUIItem->mInst.setRefPositionX(static_cast<f32>((i % 5) * mItemSpaceSize.w));
        pGUIItem->mInst.setRefPositionY(static_cast<f32>((i / 5) * mItemSpaceSize.h));
        pGUIItem->mInst.setVisible(waku);
        pGUIItem->mIcon.setVisibleBG(waku);
        pGUIItem->mIcon.setFocus(false);
        cGUIUtility::setVisible(pGUIItem->mpINST_icon_shortcut, false);
    }
}

void uGUIItemBase01::settingItem(bool isEnableGuide, bool isSetting) {
    if (mpCtrlMatrix == nullptr) {
        return;
    }
    if (mpCtrlV == nullptr) {
        return;
    }
    if (mpCtrlH == nullptr) {
        return;
    }
    if (isSetting) {
        settingItemInit();
    }
    sItemManager::cItemBag::ITEM_CATEGORY cat = getTab2Category();
    for (u32 i = 0; i < mGUIItems.length(); i++) {
        if (mGUIItems[i] == nullptr) {
            continue;
        }
        u32 st = getStartIndex();
        nGUIItem::cItem* pItem = mItemList.getItem(cat, st + i);
        uGUIItemBase01::cGUIItem* pGUIItem = mGUIItems[i];
        if (pGUIItem == nullptr) {
            continue;
        }
        bool select = i == mMatrixSelPos;
        bool in = i < getItemDrawNum();
        bool waku = i < getItemMaxDrawNum();
        pGUIItem->mInst.setRefPriority(select);
        if (mFocus && select) {
            if (mCtrlFocus == 0) {
                bool isMove = true;
                if (isCatchMode() && !mIsWindowActive) {
                    isMove = !mIsCatchTrg;
                }
                setPointerPosReqIgnoreZeroPos(pGUIItem->mIcon.getPointerPos(), getBasePointerPriority(), isMove);
            }
        }
    }
    mpCtrlV->resetItemNum(1, nullptr, mpCtrlV->getCurrentPos());
    moveMousePointerCtrl(isEnableGuide);
    if (isFocus()) {
        nGUIItem::cItem* pItem = getSelectItem();
        if (!isCatchMode() && pItem != nullptr) {
            if (pItem->getName() != nullptr && mCtrlFocus == 0) {
                uGUIItemBase01::cGUIItem* pGUIItem = mGUIItems[mMatrixSelPos];
                pGUIItem->mIcon.setFocus(true);
            }
        }
    }
}

void uGUIItemBase01::moveMousePointerCtrl(bool isEnableGuide) {
    nGUIItem::cItem* pTargetItem;
    u32 Prio;
    if (isFocus()) {
        pTargetItem = getSelectItem();
        Prio = 1;
    } else if (isMouseMode() && getDTI().getID() != uGUIShopItem::DTI.getID() && getDTI().getID() != uGUIBazaarItem::DTI.getID() && getDTI().getID() != uGUIBazaarStorage::DTI.getID()) {
        pTargetItem = getSelectItem();
        Prio = 0;
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_CLEAR, 2, getBasePointerPriority(), "", nKeyCustom::KEY_CUSTOM_NOTHING);
        return;
    }
    if (pTargetItem != nullptr) {
        if (isCatchMode()) {
            bool isMouseOn = true;
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse()) {
                isMouseOn = mIsMouseOver;
            }
            if (pTargetItem->isPut() && isMouseOn) {
                nGUIItem::cItem& catchItem = static_cast<sGUIExt*>(sGUI::getInstance())->getPickItem();
                if (strcmp(catchItem.getUID(), pTargetItem->getUID()) == 0 || !isEnableGuide) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_CLEAR, Prio, getBasePointerPriority(), "", nKeyCustom::KEY_CUSTOM_NOTHING);
                } else {
                    if (catchItem.getItemNo() == pTargetItem->getItemNo() && catchItem.getCategory() != rItemList::CATEGORY_ARMS) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_SET, Prio, getBasePointerPriority(), getGMDMsg(30, 0), nKeyCustom::KEY_CUSTOM_NOTHING);
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_SET, Prio, getBasePointerPriority(), getGMDMsg(31, 0), nKeyCustom::KEY_CUSTOM_NOTHING);
                    }
                }
            } else if (isMouseOn) {
                static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_SET, Prio, getBasePointerPriority(), getGMDMsg(32, 0), nKeyCustom::KEY_CUSTOM_NOTHING);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_CLEAR, Prio, getBasePointerPriority(), "", nKeyCustom::KEY_CUSTOM_NOTHING);
            }
        } else if (mCtrlFocus == 0) {
            MT_CTSTR name = pTargetItem->getName();
            Prio = !isFocus();
            if (name != nullptr && isEnableGuide) {
                if (*name != '\0') {
                    static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_SET, Prio, getBasePointerPriority(), pTargetItem->getName(), nKeyCustom::KEY_CUSTOM_NOTHING);
                    return;
                }
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->pointerGuideReq(this, sGUIExt::REQ_POINTER_GUIDE_TYPE_CLEAR, Prio, getBasePointerPriority(), "", nKeyCustom::KEY_CUSTOM_NOTHING);
        }
    }
}

void uGUIItemBase01::updateDetail() {
    if (mpDetail == nullptr) {
        return;
    }
    sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
    if (mpCtrlMatrix != nullptr) {
        s32 t1 = mMatrixSelPos;
        if (t1 < static_cast<int>(getItemDrawNum())) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, t1 + (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))));
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, static_cast<u32>(t1));
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            const MtDTI& t2 = getDTI();
            if (t2.getID() == uGUIShopItem::DTI.mID) {
                if (isFocus()) {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                if (mPopupInfos.elems[2].mPosEnable) {
                    mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                    mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                    mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                    mpDetail->mPos.pad_ = 0.0f;
                }
            }
        }
    } else {
        if (static_cast<int>(getItemDrawNum()) > 0) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)));
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, 0u);
                const MtDTI& t2 = getDTI();
                if (t2.getID() == uGUIShopItem::DTI.mID) {
                    if (isFocus()) {
                        mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                        if (mPopupInfos.elems[2].mPosEnable) {
                            mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                            mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                            mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                            mpDetail->mPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            const MtDTI& t2 = getDTI();
            if (t2.getID() == uGUIShopItem::DTI.mID) {
                if (isFocus()) {
                    mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                    if (mPopupInfos.elems[2].mPosEnable) {
                        mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                        mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                        mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                        mpDetail->mPos.pad_ = 0.0f;
                    }
                }
            } else {
                mpDetail->setItemParam(pItem, nCharacterData::EQUIP_SLOT_TYPE_START);
                if (mPopupInfos.elems[2].mPosEnable) {
                    mpDetail->mPos.x = mPopupInfos.elems[2].mPos.x;
                    mpDetail->mPos.y = mPopupInfos.elems[2].mPos.y;
                    mpDetail->mPos.z = mPopupInfos.elems[2].mPos.z;
                    mpDetail->mPos.pad_ = 0.0f;
                }
            }
        }
    }
}

void uGUIItemBase01::executeCtrl() {
    if (!mIsMouseOverPermit || !mpCtrlV || !mpCtrlH || !mpCtrlMatrix) {
        return;
    }
    if (!mFocus) {
        if (mpCtrlTab) {
            mpCtrlTab->orCtrlF(cControl::CTRLF_DISABLEKEY);
            mpCtrlTab->execute();
            mTab.setFocus(mpCtrlTab->getCurrentPos(), true, true);
        }
        if (mpCtrlButton) {
            mpCtrlButton->orCtrlF(cControl::CTRLF_DISABLEKEY);
            mpCtrlButton->execute();
        }
        if (mCtrlFocus == mCtrlFocusOld) {
            if (mCtrlFocus == 1) {
                if (mpCtrlV) { mpCtrlV->orCtrlF(cControl::CTRLF_DISABLEKEY); }
                if (mpCtrlMatrix) { mpCtrlMatrix->orCtrlF(cControl::CTRLF_DISABLEKEY); }
                mpCtrlV->execute();
                mpCtrlMatrix->execute();
            } else if (mCtrlFocus == 0) {
                if (mpCtrlV) { mpCtrlV->orCtrlF(cControl::CTRLF_DISABLEKEY); }
                if (mpCtrlMatrix) { mpCtrlMatrix->orCtrlF(cControl::CTRLF_DISABLEKEY); }
                mpCtrlV->execute();
                mpCtrlMatrix->execute();
            }
        }
    } else {
        if (!isCatchMode()) {
            mCloseButton.execute();
        }
        if (mpCtrlButton) {
            mpCtrlButton->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            mpCtrlButton->execute();
        }
        mpCtrlMatrix->setTrgLoopX(!mpShareUnit);
        mpCtrlMatrix->setTrgLoopY(!isMatrixHeightLimitOver());
        if (mCtrlFocus == mCtrlFocusOld) {
            if (mCtrlFocus == 0) {
                if (mpCtrlTab) {
                    mpCtrlTab->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                    mpCtrlTab->execute();
                    mTab.setFocus(mpCtrlTab->getCurrentPos(), true, true);
                }
                if (mpCtrlV) { mpCtrlV->orCtrlF(cControl::CTRLF_DISABLEKEY); }
                if (mpCtrlMatrix) { mpCtrlMatrix->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
                mpCtrlV->execute();
                mpCtrlMatrix->execute();
            } else if (mCtrlFocus == 1) {
                if (mpCtrlTab) {
                    mpCtrlTab->orCtrlF(cControl::CTRLF_DISABLEKEY);
                    mpCtrlTab->execute();
                    mTab.setFocus(mpCtrlTab->getCurrentPos(), true, true);
                }
                if (mpCtrlV) { mpCtrlV->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
                if (mpCtrlMatrix) { mpCtrlMatrix->orCtrlF(cControl::CTRLF_DISABLEKEY); }
                mpCtrlV->execute();
                mpCtrlMatrix->execute();
            }
        }
        if (mpCtrlTab && mpCtrlTab->isDiifPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3);
        }
    }
    mCtrlFocusOld = mCtrlFocus;
}

void uGUIItemBase01::setStopAllContol(bool b) {
}

void uGUIItemBase01::setTabIdx(s32 idx) {
    if (mpCtrlTab != nullptr) {
        mpCtrlTab->setCurrentPos(idx, false);
        mServerStorageTypeOld = mServerStorageType;
        mServerStorageType = sItemManager::getInstance()->getItemNetStorageType(mStorageType, getTab2Category());
    }
    if (static_cast<u32>(getItemDrawNum()) > static_cast<u32>(mMatrixSelPos)) {
        mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
    } else {
        mpCtrlMatrix->setCurrentPos(0, false);
        mMatrixSelPos = 0;
    }
    mPageTabNo = 0;
    settingItem(true, true);
}

s32 uGUIItemBase01::getSelectIdx() {
    s32 ret = 0;
    if (mpCtrlMatrix != nullptr) {
        ret = mMatrixSelPos;
    }
    if (ret < static_cast<s32>(getItemDrawNum())) {
        ret += getStartIndex();
    } else {
        ret = -1;
    }
    return ret;
}

void uGUIItemBase01::refresh() {
    mItemList.deleteAll();
    loadItem();
    settingItemInit();
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIItemBase01::getTab2Category() {
    switch (getTabIdx()) {
    case 0:
        return sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM;
    case 1:
        return sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM;
    case 2:
        return sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM;
    case 3:
        return sItemManager::cItemBag::ITEM_CATEGORY_JOB_ITEM;
    }
    return sItemManager::cItemBag::ITEM_CATEGORY_USE_ITEM;
}

s32 uGUIItemBase01::getCategory2TabIdx(sItemManager::cItemBag::ITEM_CATEGORY category) {
    switch (static_cast<unsigned int>(category - 1)) {
        case 0:
        {
            return 0;
        }
        case 1:
        {
            return 1;
        }
        case 2:
        {
            return 2;
        }
        case 4:
        {
            return 3;
        }
        default:
        {
            return 0;
        }
    }
}

u32 uGUIItemBase01::getItemDrawNum() {
    if (mItemList.getBagType(getTab2Category()) != nItem::STORAGE_TYPE_INVALID) {
        sItemManager* t0 = sItemManager::getInstance();
        sItemManager::cItemBag* pItemBag = t0->setLinkItem(t0->getItemBagType(mItemList.getBagType(getTab2Category())));
        if (pItemBag != nullptr) {
            sItemManager::cItemBag::ITEM_CATEGORY t1 = getTab2Category();
            switch (static_cast<unsigned int>(t1 - 1)) {
                case 0:
                {
                    return pItemBag->getUseItemSlotNum();
                }
                case 1:
                {
                    return pItemBag->getMaterialItemSlotNum();
                }
                case 2:
                {
                    return pItemBag->getArmItemSlotNum();
                }
                case 4:
                {
                    return pItemBag->getJobItemSlotNum();
                }
                case 8:
                {
                    return pItemBag->getAllItemSlotNum();
                }
                default:
                {
                    return 0;
                }
            }
        } else {
            return getRowNum() * 5u;
        }
    } else {
        return getRowNum() * 5u;
    }
}

u32 uGUIItemBase01::getRowNum() {
    return static_cast<u32>(mRow);
}

__attribute__((weak)) void uGUIItemBase01::setPutItem(nGUIItem::cItem* pCatchItem, bool isTogle) {
    DDON_STUB("uGUIItemBase01::setPutItem")
    /* stub */
}

void uGUIItemBase01::setPutItemCore(nGUIItem::cItem* pCatchItem, u32 checkBit) {
    resetPutItem();
    cItemParam* pCatchItemParam = pCatchItem->getItemParam();
    if (pCatchItemParam == nullptr) {
        sItemManager::cItemBag::ITEM_CATEGORY cat = getTab2Category();
        for (u32 i = 0; i < mItemList.size(cat); i++) {
            nGUIItem::cItem* pItem = mItemList.getItem(cat, i);
            pItem->setPut(false);
        }
        return;
    }
    
    rItemList::ITEM_CATEGORY CatchItemCate = pCatchItemParam->getItemCategory();
    sItemManager::cItemBag::ITEM_CATEGORY cat = getTab2Category();
    for (u32 i = 0; i < mItemList.size(cat); i++) {
        nGUIItem::cItem* pItem = mItemList.getItem(cat, i);
        cItemParam* pItemParam = pItem->getItemParam();
        if (pItemParam == nullptr) {
            continue;
        }
        if (pItemParam->getUID()[0] != '\0') {
            if (checkBit & (1 << PUT_CHECK_BIT_SPACE)) {
                pItem->setPut(false);
            }
            if (checkBit & (1 << PUT_CHECK_BIT_CATEGORY)) {
                if (pItemParam->getItemCategory() != CatchItemCate) {
                    pItem->setPut(false);
                }
            }
            if ((checkBit & (1 << PUT_CHECK_BIT_WEAPON)) && CatchItemCate == rItemList::CATEGORY_ARMS) {
                pItem->setPut(false);
            }
            if (checkBit & (1 << PUT_CHECK_BIT_NUM)) {
                if (pItemParam->getItemNo() == pCatchItemParam->getItemNo()) {
                    if (strcmp(pItemParam->getUID(), pCatchItemParam->getUID()) != 0) {
                        if (CatchItemCate == rItemList::CATEGORY_ARMS) {
                            bool isDiffCraftParam = false;
                            bool isDiffElement = true;
                            if (pItemParam->mEquipPoint != pCatchItemParam->mEquipPoint) {
                                isDiffCraftParam = true;
                            } else if (pItemParam->mCraftParam.mCraftPlusParam != pCatchItemParam->mCraftParam.mCraftPlusParam) {
                                isDiffCraftParam = true;
                            } else if (pItemParam->mColorNo != pCatchItemParam->mColorNo) {
                                isDiffCraftParam = true;
                            } else {
                                cCraftParam* pCraftParam = pItemParam->getCraftParam();
                                cCraftParam* pCatchCraftParam = pCatchItemParam->getCraftParam();
                                isDiffElement = false;
                                for (u32 j = 0; j < 4; j++) {
                                    if (pCraftParam->getElementItemNo(j) != pCatchCraftParam->getElementItemNo(j)) {
                                        isDiffElement = true;
                                        break;
                                    }
                                }
                            }
                            if (!isDiffCraftParam && !isDiffElement) {
                                pItem->setPut(false);
                            }
                        } else {
                            u32 max = 0;
                            rItemList::rItemParam* prParam = pItemParam->getItemParam();
                            if (prParam != nullptr) {
                                nCharacterData::ITEM_BAG_TYPE bagType = sItemManager::getInstance()->getItemBagType(mItemList.getBagType(prParam->getItemCategory()));
                                max = prParam->getStackMax(bagType);
                                if (pItemParam->getItemNum() + pCatchItemParam->getItemNum() > max) {
                                    pItem->setPut(false);
                                }
                            }
                        }
                    }
                } else {
                    if (checkBit & (1 << PUT_CHECK_BIT_SAME)) {
                        pItem->setPut(false);
                    } else {
                        rItemList::rItemParam* prParam = pCatchItemParam->getItemParam();
                        if (prParam != nullptr) {
                            nCharacterData::ITEM_BAG_TYPE bagType = sItemManager::getInstance()->getItemBagType(mItemList.getBagType(prParam->getItemCategory()));
                            if (pCatchItemParam->getItemNum() > prParam->getStackMax(bagType)) {
                                pItem->setPut(false);
                            }
                        }
                        prParam = pItemParam->getItemParam();
                        if (prParam != nullptr) {
                            if (pItemParam->getItemNum() > prParam->getStackMax(pCatchItem->getItemBagType())) {
                                pItem->setPut(false);
                            }
                        }
                    }
                }
            }
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItemParam->getUID())) {
                pItem->setPut(false);
            }
        } else {
            rItemList::rItemParam* prParam = pCatchItemParam->getItemParam();
            if (prParam != nullptr) {
                nCharacterData::ITEM_BAG_TYPE bagType = sItemManager::getInstance()->getItemBagType(mItemList.getBagType(prParam->getItemCategory()));
                if (pCatchItemParam->getItemNum() > prParam->getStackMax(bagType)) {
                    pItem->setPut(false);
                }
            }
        }
        if (getStorageCourse(mItemList.getBagType()) == STORAGE_COURSE_STATE_UNUSE) {
            pItem->setPut(false);
        }
        if (mItemList.getBagType() == nItem::STORAGE_TYPE_POST) {
            pItem->setPut(false);
        }
    }
}

void uGUIItemBase01::catchCancel(bool isSe) {
    releaseGlobalItem(false);
    resetPutItem();
    uGUIItemBase01* pBase = static_cast<uGUIItemBase01*>(mpShareUnit);
    if (pBase != nullptr) {
        pBase->resetPutItem();
    }
    if (isSe) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    }
}

void uGUIItemBase01::checkAddStackNum(nCharacterData::ITEM_BAG_TYPE type, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg, s32* pSlotNo) {
    *pMsg = -1;
    *pSlotNo = -1;
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(type);
    *pMsg = -1;
    *pSlotNo = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    *pAddNum = pBag->getItemMaxStackSlotNo(pItem->getItemParam()->getItemNo(), pSlotNo);
    if ((*pAddNum) != 0) {
        return;
    }
    if (pBag->getEmptySlotNum(pBag->getStorageCategotyToItemCategory(pItem->getItemParam()->getItemCategory())) != 0) {
        *pAddNum = pItem->getResourceParam()->getStackMax(type);
        *pSlotNo = 0;
    } else {
        *pMsg = 272;
    }
}

void uGUIItemBase01::checkAddStackNum(nItem::E_STORAGE_TYPE serverStorage, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg, s32* pSlotNo) {
    *pMsg = -1;
    *pSlotNo = -1;
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(serverStorage);
    nCharacterData::ITEM_BAG_TYPE type = sItemManager::getInstance()->getItemBagTypeToServer(serverStorage);
    *pMsg = -1;
    *pSlotNo = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    *pAddNum = pBag->getItemMaxStackSlotNo(pItem->getItemParam()->getItemNo(), pSlotNo);
    if ((*pAddNum) != 0) {
        return;
    }
    if (pBag->getEmptySlotNum(pBag->getStorageCategotyToItemCategory(pItem->getItemParam()->getItemCategory())) != 0) {
        *pAddNum = pItem->getResourceParam()->getStackMax(type);
        *pSlotNo = 0;
    } else {
        *pMsg = 272;
    }
}

void uGUIItemBase01::checkAddMaxNum(nCharacterData::ITEM_BAG_TYPE type, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg) {
    sItemManager* t0 = sItemManager::getInstance();
    sItemManager::cItemBag* pBag = t0->setLinkItem(type);
    *pMsg = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    cItemParam* t2 = pItem->getItemParam();
    u32 t3 = t2->getItemNo();
    u32 t4 = pBag->getItemAddMaxNum(t3);
    *pAddNum = t4;
    cItemParam* t6 = pItem->getItemParam();
    u16 t7 = t6->mItemParam.mItemNum_Guard;
    if ((*pAddNum) < t7) {
        if ((*pAddNum) != 0) {
            *pMsg = 273;
        } else {
            *pMsg = 272;
        }
    }
}

void uGUIItemBase01::checkAddMaxNum(nItem::E_STORAGE_TYPE type, nGUIItem::cItem* pItem, u32* pAddNum, s32* pMsg) {
    sItemManager* t0 = sItemManager::getInstance();
    sItemManager::cItemBag* pBag = t0->setLinkItem(type);
    *pMsg = -1;
    if (pBag == nullptr) {
        return;
    }
    if (pItem == nullptr) {
        return;
    }
    cItemParam* t2 = pItem->getItemParam();
    u32 t3 = t2->getItemNo();
    u32 t4 = pBag->getItemAddMaxNum(t3);
    *pAddNum = t4;
    cItemParam* t6 = pItem->getItemParam();
    u16 t7 = t6->mItemParam.mItemNum_Guard;
    if ((*pAddNum) < t7) {
        if ((*pAddNum) != 0) {
            *pMsg = 273;
        } else {
            *pMsg = 272;
        }
    }
}

void uGUIItemBase01::checkAddListMaxNumCore(sItemManager::cItemBag* pBag, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    *pMsg = -1;
    if (pItemList == nullptr || pItemList->length() == 0 || pBag == nullptr) {
        return;
    }
    MtTypedArray<sItemManager::cItemList> list;
    list.setAutoDelete(true);
    for (u32 i = 0; i < pItemList->length(); i++) {
        bool isAdd = true;
        nGUIItem::cItem* pItem = pItemList->at(i);
        for (u32 j = 0; j < list.size(); j++) {
            if (pItem->getItemNo() == list.at(j)->getItemNo()) {
                u32 num = list.at(j)->getItemNum();
                num += pItem->getNum();
                list.at(j)->setItemNum(num);
                isAdd = false;
                break;
            }
        }
        if (isAdd) {
            sItemManager::cItemList* pData = new (16u) sItemManager::cItemList;
            if (pData == nullptr) {
                return;
            }
            pData->setItemNo(pItem->getItemNo());
            pData->setItemNum(pItem->getNum());
            list.add(pData);
        }
    }
    bool isEmpty = pBag->isEmptySlotItemAdd(list);
    if (!isEmpty) {
        *pMsg = 0x110;
    }
}

void uGUIItemBase01::checkAddListMaxNum(nCharacterData::ITEM_BAG_TYPE type, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    checkAddListMaxNumCore(sItemManager::getInstance()->setLinkItem(type), pItemList, pMsg);
}

void uGUIItemBase01::checkAddListMaxNum(nItem::E_STORAGE_TYPE serverStorage, MtTypedArray<nGUIItem::cItem>* pItemList, s32* pMsg) {
    checkAddListMaxNumCore(sItemManager::getInstance()->setLinkItem(serverStorage), pItemList, pMsg);
}

void uGUIItemBase01::setFlowId(u32 flowId) {
    this->uGUIUseItemBase::setFlowId(flowId);
    switch (flowId - 1u) {
        case 0:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateInit);
            break;
        }
        case 1:
        {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWait);
            break;
        }
        case 3:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateOneFrameWait);
            break;
        }
        case 4:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWaitPopup);
            break;
        }
        case 5:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateShareWaitPopup);
            break;
        }
        case 6:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWaitPopup);
            break;
        }
        case 7:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateWaitServer);
            break;
        }
        case 8:
        {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateMoveItem);
            break;
        }
        case 9:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIUseItemBase::updateExit);
            break;
        }
        case 10:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateOnlineShop);
            break;
        }
        case 11:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemBase01::updateOnlineShopWait);
            break;
        }
        default:
        {
            break;
        }
    }
}

u32 uGUIItemBase01::evSortBest(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_ID, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSortSellName(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_NAME, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSortMaterialPri(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_MATERIAL_PRI, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSortWeaponPri(MtObject* pCaller, MtObject* pData) {
    mItemList.execSort(getTab2Category(), sItemManager::cSortParam::SORT_TYPE_WEAPON_PRI, sItemManager::cSortParam::SORT_DIR_INC);
    mIsForceUpdate = true;
    setFlowId(7u);
    return 0;
}

u32 uGUIItemBase01::evSell(MtObject* pCaller, MtObject* pData) {
    u32 retType = 0;
    if (pData->isKindOf(nGUIItem::cItem::DTI)) {
        retType = callbackSellItem(this, pData);
    } else if (pData->isKindOf(nGUIItem::cItemList::DTI)) {
        retType = callbackPopSellItemList(this, pData);
        if (retType == 0) {
            uGUIPopListDialog* pUnit = getPopListDialog();
            if (pUnit != nullptr) {
                u32 money = 0;
                nGUIItem::cItemList* p = nullptr;
                kindCast(p, pData);
                if (p != nullptr) {
                    for (u32 i = 0; i < p->getCheckItemList().length(); i++) {
                        nGUIItem::cItem* pItem = p->getCheckItemList().at(i);
                        if (pItem != nullptr) {
                            money += pItem->getItemParam()->getItemPrice() * pItem->getNum();
                        }
                    }
                }
                pUnit->setText(getGMDMsg(41, 0), nullptr, money, nullptr, 0);
            }
        }
    }
    setExchangeCtrl(false);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(false);
    }
    return retType;
}

u32 uGUIItemBase01::evSellsFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    return evSell(pCaller, pData);
}

u32 uGUIItemBase01::evSellsFromBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    return evSell(pCaller, pData);
}

u32 uGUIItemBase01::evSellsFromExBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    return evSell(pCaller, pData);
}

u32 uGUIItemBase01::evDiscard(MtObject* pCaller, MtObject* pData) {
    const MtDTI& t0 = pData->getDTI();
    MT_CTSTR v0_1 = nGUIItem::cItem::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v1_0;
    MT_CTSTR v1_1;
    for (;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                const MtDTI& t1 = pData->getDTI();
                v1_1 = nGUIItem::cItemList::DTI.mName;
                v1_0 = &t1;
                break;
            }
        } else {
            callbackPopDiscardItemNum(static_cast<MtObject*>(this), pData);
            if (mpUnitPopNumber != nullptr) {
                releaseGlobalItem(false);
            }
            setExchangeCtrl(false);
            if (mpShareUnit != nullptr) {
                mpShareUnit->setExchangeCtrl(false);
            }
            return 0;
        }
    }
    for (;;) {
        if (v1_1 != v1_0->mName) {
            if (v1_0->mpParent != nullptr) {
                v1_0 = v1_0->mpParent;
            } else {
                break;
            }
        } else {
            if (callbackPopDiscardItemList(static_cast<MtObject*>(this), pData) == 0) {
                uGUIPopListDialog* t2 = getPopListDialog();
                if (t2 != nullptr) {
                    t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 40u), static_cast<MT_CTSTR>(nullptr), 0, static_cast<MT_CTSTR>(nullptr), 0);
                }
            }
            break;
        }
    }
    setExchangeCtrl(false);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(false);
    }
    return 0;
}

u32 uGUIItemBase01::evDiscardsFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    evDiscard(pCaller, pData);
    return 0;
}

u32 uGUIItemBase01::evDiscardsFromBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    evDiscard(pCaller, pData);
    return 0;
}

u32 uGUIItemBase01::evDiscardsFromExBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    evDiscard(pCaller, pData);
    return 0;
}

u32 uGUIItemBase01::evCatch(MtObject* pCaller, MtObject* pData) {
    if (mpCtrlMatrix == nullptr || !isFocus()) {
        return 0;
    }
    nGUIItem::cItem* pItem = getSelectItem();
    if (!isExecuteDecide()) {
        return 0;
    }
    bool isCatch = isCatchMode();
    if (!isCatch) {
        if (pItem == nullptr) {
            return 0;
        }
        if (!pItem->isEnableData()) {
            return 0;
        }
        if (mpShareUnit != nullptr) {
            uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
            if (pUnit->isCheckMode()) {
                pUnit->evCheckModeClear(nullptr);
            }
        }
        if (isCheckMode()) {
            evCheckModeClear(nullptr);
        }
    } else {
        if (pItem != nullptr) {
            if (!pItem->isPut()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20);
                return 0;
            }
            nGUIItem::cItem& catchItem = static_cast<sGUIExt*>(sGUI::getInstance())->mSendItemParam.mItem;
            if (strcmp(catchItem.getUID(), pItem->getUID()) == 0) {
                catchCancel(true);
                setFlowId(FLOW_WAIT);
                return 0;
            }
        }
        execCatchFunc();
        return 0;
    }
    if (mCtrlFocus != 0) {
        return 0;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer()->pickItem(pItem->getItemParam(), getBasePointerPriority());
        static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer()->setVisibleIcon(true);
        mIsCatchTrg = true;
    }
    pItem->setGlobalItem(this);
    setPutItem(pItem, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4);
    setExchangeCtrl(true);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(true);
        mpShareUnit->execOneFrameWait();
    }
    setFlowId(FLOW_MOVE_ITEM);
    return 0;
}

u32 uGUIItemBase01::_evSend(MtObject* pCaller, MtObject* pData, bool isUseNumBox, bool isAllNum) {
    u32 retType = 0;
    if (pData->isKindOf(nGUIItem::cItem::DTI)) {
        retType = callbackGetItem(this, pData, isUseNumBox, isAllNum);
    } else if (pData->isKindOf(nGUIItem::cItemList::DTI)) {
        retType = callbackGetItems(this, pData);
    }
    if (getPopNumber() != nullptr) {
        releaseGlobalItem(false);
    }
    setExchangeCtrl(false);
    if (mpShareUnit != nullptr) {
        mpShareUnit->setExchangeCtrl(false);
    }
    if (retType != 3) {
        mpWaitPopBase = getPopNumber();
        setFlowId(5);
    }
    return 0;
}

u32 uGUIItemBase01::evSendBag(MtObject* pCaller, MtObject* pData) {
    if (pData != nullptr) {
        if (pData->isKindOf(nGUIItem::cItem::DTI)) {
            u32 addLimit = 0;
            s32 errMsg = -1;
            s32 slotNo = -1;
            checkAddStackNum(nCharacterData::ITEM_BAG_TYPE_PL, static_cast<nGUIItem::cItem*>(pData), &addLimit, &errMsg, &slotNo);
            u32 t1 = addLimit;
            if (t1 != 0) {
                sItemManager* t2 = sItemManager::getInstance();
                nGUIItem::cItem* p = static_cast<nGUIItem::cItem*>(pData);
                rItemList::rItemParam* t3 = p->getResourceParam();
                nItem::E_STORAGE_TYPE t4 = t2->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, t3);
                p->mToBagType = t4;
                s32 t6 = slotNo;
                p->mLimitNum3 = t1;
                p->mToSlotNo = (t6 <= 0) ? (-1) : t6;
                MtObject* t7 = pCaller;
                _evSend(t7, pData, false, false);
                return 0;
            }
        }
    }
    return 1;
}

u32 uGUIItemBase01::evSendsBag(MtObject* pCaller, MtObject* pData) {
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBagFromBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBagFromExBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBag(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = sItemManager::getInstance()->getItemNetStorageType(nItem::STORAGE_TYPE_GROUP_BAG, p->getResourceParam());
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendBox(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_ALL;
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBox(MtObject* pCaller, MtObject* pData) {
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBoxFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBoxFromExBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
    mToBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBox(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_ALL;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendEx(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsExFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsExFromBox(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_STORAGE;
    mToBagGroup = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumEx(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendBaggage(MtObject* pCaller, MtObject* pData) {
    nGUIItem::cItem* p = nullptr;
    kindCast(p, pData);
    if (p == nullptr) {
        return 1;
    }
    nCharacterData::ITEM_BAG_TYPE targetType = nCharacterData::ITEM_BAG_TYPE_MAX;
    uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
    if (pUnit != nullptr) {
        targetType = pUnit->getStorageType();
    }
    if (targetType == nCharacterData::ITEM_BAG_TYPE_MAX) {
        return 1;
    }
    if (targetType == nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE) {
        p->setToBagType(nItem::STORAGE_TYPE_BAGGAGE_FREE);
    } else {
        p->setToBagType(nItem::STORAGE_TYPE_BAGGAGE_RENTAL01);
    }
    _evSend(pCaller, p, false, true);
    return 0;
}

u32 uGUIItemBase01::evSendsBaggageFreeFromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_BAGGAGE_FREE;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendsBaggageRental00FromBag(MtObject* pCaller, MtObject* pData) {
    mFromBagGroup = nItem::STORAGE_TYPE_GROUP_BAG;
    mToBagGroup = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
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
                _evSend(pCaller, pData, false, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBaggageFree(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = nItem::STORAGE_TYPE_BAGGAGE_FREE;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSendNumBaggageRental00(MtObject* pCaller, MtObject* pData) {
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
                p->mToBagType = nItem::STORAGE_TYPE_BAGGAGE_RENTAL01;
                _evSend(pCaller, pData, true, true);
                b2_7 = 0;
                return b2_7;
            }
        }
        b2_7 = 1;
    }
    return b2_7;
}

u32 uGUIItemBase01::evSortMenu(MtObject* pCaller, MtObject* pData) {
    callbackSortMenu(this, pData);
    if (mpUnitPopCmd2 != nullptr) {
        cGUIItem* pGUIItem = mGUIItems[mMatrixSelPos];
        if (pGUIItem != nullptr) {
            MtVector2 vPos = getObjectScreenPos(pGUIItem->mIcon.getObjPointer(), MtVector3::Zero);
            vPos.x += mPos.x;
            vPos.y += mPos.y;
            mpUnitPopCmd2->setPosReserve(MtVector3(vPos, 0.0f));
        }
        if (mpShareUnit != nullptr) {
            setExchangeCtrl(false);
            mpShareUnit->setExchangeCtrl(false);
            mpShareUnit->setFlowId(6);
        }
        switch (mServerStorageType) {
        case nItem::STORAGE_TYPE_INVALID:
        case nItem::STORAGE_TYPE_BAG_USE:
        case nItem::STORAGE_TYPE_BAG_MATERIAL:
        case nItem::STORAGE_TYPE_BAG_EQUIP:
        case nItem::STORAGE_TYPE_KEY:
        case nItem::STORAGE_TYPE_BAG_JOB:
        case nItem::STORAGE_TYPE_GROUP_BAG:
            mpUnitPopCmd2->addItem(this, getGMDMsg(13, 0), &uGUIItemBase01::evSortBest, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
            break;
        default:
            mpUnitPopCmd2->addItem(this, getGMDMsg(13, 0), &uGUIItemBase01::evSortBest, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
            mpUnitPopCmd2->addItem(this, getGMDMsg(15, 0), &uGUIItemBase01::evSortMaterialPri, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
            mpUnitPopCmd2->addItem(this, getGMDMsg(14, 0), &uGUIItemBase01::evSortWeaponPri, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
            break;
        }
        mpUnitPopCmd2->addItem(this, getGMDMsg(12, 0), &uGUIItemBase01::evSortSellName, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
        mpWaitPopBase = mpUnitPopCmd2;
        setFlowId(5);
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer() != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->getGUIPointer()->setVisibleIcon(false);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evOnlineShop(MtObject* pCaller, MtObject* pData) {
    u32 retType = callbackOnlineShopDialog(pCaller, pData);
    if (retType != 1) {
        uGUISystemMsg* pUnit = getPopSystemMsg();
        if (pUnit != nullptr) {
            pUnit->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 49u), -1);
            pUnit->mMode = 2;
            pUnit->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            pUnit->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            pUnit->setDefaultChoicePos(1, -1);
            pUnit->setCancelChoicePos(1, -1);
        }
        if (mpShareUnit != nullptr) {
            setExchangeCtrl(false);
            mpShareUnit->setExchangeCtrl(false);
            mpShareUnit->setFlowId(6u);
        }
        setFlowId(11u);
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIItemBase01::evCtrlMove(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpCtrlMatrix != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            if (msg->reason == nGUIExt::MOUSE_OVER) {
                s32 t0 = msg->mouse_hit_id;
                mMatrixSelPos = t0;
                mpCtrlMatrix->setCurrentPos(t0, false);
                mIsMouseOver = true;
                setInputEvent(72u);
                return 0;
            }
            mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
            setGuideBtn();
            setInputEvent(72u);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlMouseOut(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpCtrlMatrix != nullptr) {
            if (msg->reason == nGUIExt::MOUSE_START) {
                mIsMouseOver = false;
            }
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlLBRB(cControl::Message* msg) {
    s32 j0;
    if (msg != nullptr) {
        if (mpCtrlH != nullptr) {
            if (mpCtrlTab != nullptr) {
                const MtDTI& t0 = getDTI();
                if (t0.getID() == uGUIItem01::DTI.mID) {
                    catchCancel(false);
                    setFlowId(2u);
                }
                sItemManager::cItemBag::ITEM_CATEGORY cat = getTab2Category();
                if (cat == sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM) {
                    if (mpCtrlTab != nullptr) {
                        j0 = mpCtrlTab->getCurrentPos();
                    } else {
                        j0 = 0;
                    }
                    mPageTabNo = j0;
                } else {
                    mPageTabNo = 0;
                }
                mServerStorageTypeOld = mServerStorageType;
                mServerStorageType = sItemManager::getInstance()->getItemNetStorageType(mStorageType, cat);
                if (mpCtrlMatrix != nullptr) {
                    u32 t1 = getItemDrawNum();
                    if (static_cast<unsigned int>(mMatrixSelPos) < t1) {
                        mpCtrlMatrix->setCurrentPos(mMatrixSelPos, false);
                    } else {
                        mpCtrlMatrix->setCurrentPos(0, false);
                        mMatrixSelPos = 0;
                    }
                }
                settingItemInit();
            }
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlSubWindow(cControl::Message* msg) {
    if (mpCtrlMatrix == nullptr || isCatchMode()) {
        return 0;
    }
    uGUIPopCmd01* p = createPopCmd01(false);
    if (p == nullptr) {
        return 0;
    }
    cGUIItem* pGUIItem = mGUIItems[mMatrixSelPos];
    if (pGUIItem != nullptr) {
        MtVector2 vPos = getObjectScreenPos(pGUIItem->mIcon.getObjPointer(), MtVector3::Zero);
        vPos.x += mPos.x;
        vPos.y += mPos.y;
        p->setPosReserve(MtVector3(vPos, 0.0f));
    }
    if (mpShareUnit != nullptr) {
        setExchangeCtrl(false);
        mpShareUnit->setExchangeCtrl(false);
        mpShareUnit->setFlowId(6);
    }
    bool isStorage = getDTI().getID() == uGUIStorage::DTI.getID();
    if (isStorage) {
        p->addItem(this, getGMDMsg(13, 0), &uGUIItemBase01::evSortBest, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
        p->addItem(this, getGMDMsg(15, 0), &uGUIItemBase01::evSortMaterialPri, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
        p->addItem(this, getGMDMsg(14, 0), &uGUIItemBase01::evSortWeaponPri, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
        p->addItem(this, getGMDMsg(12, 0), &uGUIItemBase01::evSortSellName, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
    } else {
        p->addItem(this, getGMDMsg(13, 0), &uGUIItemBase01::evSortBest, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
        p->addItem(this, getGMDMsg(12, 0), &uGUIItemBase01::evSortSellName, nullptr, uGUIPopBase::MODE_DEFAULT, -1);
    }
    mpWaitPopBase = p;
    setFlowId(5);
    return 0;
}

u32 uGUIItemBase01::evCtrlCheckMode(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_MCLICK) {
        mCtrlFocus = 0;
        evCtrlChangeBoxCore(msg, nGUIExt::MOUSE_MCLICK);
        uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
        if (pUnit != nullptr) {
            if (pUnit->isCheckMode()) {
                pUnit->evCheckModeClear(static_cast<cControl::Message*>(nullptr));
            }
        }
        setInputEvent(69u);
        return 0;
    } else {
        setInputEvent(69u);
        return 0;
    }
}

u32 uGUIItemBase01::evCtrlCatch(cControl::Message* msg) {
    switch (msg->reason) {
    case nGUIExt::MOUSE_SELECT:
    case nGUIExt::MOUSE_LDRAG:
    case nGUIExt::MOUSE_LDROP:
        mCtrlFocus = 0;
        evCtrlChangeBoxCore(msg, msg->reason);
        break;
    default:
        break;
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlDecide(cControl::Message* msg) {
    if (mInputEventId < INPUTEVENT_START) {
        if (isCatchMode()) {
            evCatch(nullptr, nullptr);
        } else {
            setInputEvent(INPUT_EVENT_BASE_SUBMENU);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlCancel(cControl::Message* msg) {
    if (isFocus()) {
        if (isCheckMode()) {
            setInputEvent(70u);
        } else {
            if (isCatchMode()) {
                catchCancel(true);
                setFlowId(2u);
            } else {
                evCancelFunc(msg);
            }
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlChangeBox(cControl::Message* msg) {
    if (msg != nullptr) {
        if (isCheckMode() && (msg->reason == nGUIExt::TRG_START)) {
            setInputEvent(71u);
            return 0;
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuCreate(static_cast<uGUIBase*>(this))) {
            if (isFocus()) {
                if (!isCatchMode()) {
                    setFlowId(10u);
                }
            }
            return 0;
        } else {
            u32 result = this->uGUIUseItemBase::evCtrlChangeBox(msg);
            if (!mFocus) {
                mIsMouseOver = false;
            }
            return result;
        }
    } else {
        u32 result = this->uGUIUseItemBase::evCtrlChangeBox(static_cast<cControl::Message*>(nullptr));
        if (!mFocus) {
            mIsMouseOver = false;
        }
        return result;
    }
}

u32 uGUIItemBase01::evCtrlStart(cControl::Message* msg) {
    if (isFocus()) {
        if (!isCatchMode()) {
            setFlowId(10u);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlMoveFocusCtrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mCtrlFocus == 0) {
            if (mpCtrlMatrix != nullptr) {
                bool bUpOut = false;
                bool bDownOut = false;
                bool bLeftOut = false;
                bool bRightOut = false;
                if (mpCtrlMatrix->getCurrentRow() == 0 && msg->reason == 0) {
                    bUpOut = true;
                } else if (mpCtrlMatrix->getCurrentRow() == mpCtrlMatrix->getRow() - 1 && msg->reason == 1) {
                    bDownOut = true;
                } else if (mpCtrlMatrix->getCurrentColumn() == 0 && msg->reason == 2) {
                    bLeftOut = true;
                } else if (mpCtrlMatrix->getCurrentColumn() == mpCtrlMatrix->getColumn() - 1 && msg->reason == 3) {
                    bRightOut = true;
                }
                if ((bLeftOut || bRightOut) && isShareDti(uGUIItemBase01::DTI)) {
                    uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
                    if (pUnit != nullptr) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
                        evCtrlChangeBox(nullptr);
                        if (pUnit->mpCtrlMatrix != nullptr) {
                            if (bLeftOut) {
                                pUnit->mpCtrlMatrix->setCurrentColumn(pUnit->mpCtrlMatrix->getColumn() - 1);
                            } else if (bRightOut) {
                                pUnit->mpCtrlMatrix->setCurrentColumn(0);
                            }
                            s32 sSetRow = mpCtrlMatrix->getCurrentRow() < pUnit->mpCtrlMatrix->getRow() ? mpCtrlMatrix->getCurrentRow() : pUnit->mpCtrlMatrix->getRow() - 1;
                            pUnit->mpCtrlMatrix->setCurrentRow(sSetRow);
                            pUnit->mMatrixSelPos = pUnit->mpCtrlMatrix->getCurrentPos();
                        }
                        pUnit->mpCtrlV->setCurrentPos(1, false);
                        pUnit->setCtrlFocus(0);
                    }
                } else if ((bUpOut || bDownOut) && isMatrixHeightLimitOver()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
                    if (bUpOut) {
                        mpCtrlV->setCurrentPos(mpCtrlV->getItemNum() - 1, false);
                    } else if (bDownOut) {
                        mpCtrlV->setCurrentPos(0, false);
                    }
                    setCtrlFocus(1);
                }
            }
        } else if (mCtrlFocus == 1) {
            bool bUpOut = false;
            bool bDownOut = false;
            bool bLeftOut = false;
            bool bRightOut = false;
            if (mpCtrlV->getCurrentPos() == 0 && msg->reason == 0) {
                bUpOut = true;
            } else if (mpCtrlV->getCurrentPos() == mpCtrlV->getItemNum() - 1 && msg->reason == 1) {
                bDownOut = true;
            } else if (msg->reason == 2) {
                bLeftOut = true;
            } else if (msg->reason == 3) {
                bRightOut = true;
            }
            if (bUpOut || bDownOut) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
                if (bUpOut) {
                    mpCtrlMatrix->setCurrentRow(mpCtrlMatrix->getRow() - 1);
                } else if (bDownOut) {
                    mpCtrlMatrix->setCurrentRow(0);
                }
                mMatrixSelPos = mpCtrlMatrix->getCurrentPos();
                setCtrlFocus(0);
            } else if ((bLeftOut || bRightOut) && isShareDti(uGUIItemBase01::DTI) && getVListChange()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2);
                uGUIItemBase01* pUnit = static_cast<uGUIItemBase01*>(mpShareUnit);
                if (pUnit != nullptr) {
                    pUnit->mpCtrlV->setCurrentPos(0, false);
                    pUnit->setCtrlFocus(1);
                }
                evCtrlChangeBox(nullptr);
            }
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCtrlRelease(cControl::Message* msg) {
    if (isCatchMode()) {
        setInputEvent(67u);
    }
    return 0;
}

u32 uGUIItemBase01::evSubMenu(cControl::Message* msg) {
    bool isSpace = true;
    nGUIItem::cItem* pItem = getSelectItem();
    if (mCheckMode) {
        isSpace = false;
    } else if (pItem != nullptr && pItem->isEnableData()) {
        isSpace = static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->getUID());
    }
    mCtrlFocus = CF_ITEM;
    uGUIPopCmd01* p = createPopCmd01(false);
    if (p != nullptr) {
        cGUIItem* pGUIItem = mGUIItems[mMatrixSelPos];
        if (pGUIItem != nullptr) {
            MtVector2 vPos = getObjectScreenPos(pGUIItem->mIcon.getObjPointer(), MtVector3::Zero);
            vPos.x += mPos.x;
            vPos.y += mPos.y;
            p->setPosReserve(MtVector3(vPos.x, vPos.y, 0.0f));
        }
        bool isSetting = false;
        if (isSpace) {
            isSetting |= subMenuItemSpaceSetting(p);
        } else if (!mCheckMode) {
            isSetting |= subMenuItemSetting(p);
        } else {
            isSetting |= subMenuItemsSetting(p);
        }
        if (isSetting == false) {
            p->kill();
        } else {
            mpWaitPopBase = p;
            setFlowId(FLOW_WAIT_POPUP);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCheckMode(cControl::Message* msg) {
    nGUIItem::cItem* pItem = getSelectItem();
    if (pItem != nullptr && pItem->isEnableData() && !static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->getUID()) && !isCatchMode()) {
        if (!pItem->isCheckMode()) {
            pItem->setCheckMode(true);
            mItemList.getCheckItemList().add(pItem);
        } else {
            pItem->setCheckMode(false);
            mItemList.getCheckItemList().erase(pItem);
        }
        if (mItemList.getCheckItemList().length() > 0) {
            setCheckMode(true);
        } else {
            setCheckMode(false);
        }
    }
    return 0;
}

u32 uGUIItemBase01::evCheckModeAll(cControl::Message* msg) {
    u32 numMax = getItemDrawNum();
    u32 pageMax = getRowNum() * 5;
    u32 num = numMax;
    if (num > pageMax) {
        num = pageMax;
    }
    num += getStartIndex();
    CHECK_MODE_STATE state = isCheckModeAllCore(getStartIndex(), num);
    for (u32 i = getStartIndex(); i < num; i++) {
        nGUIItem::cItem* pItem = mItemList.getItem(getTab2Category(), i);
        if (pItem && pItem->isEnableData() && !static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->getUID()) && !isCatchMode()) {
            if (state == CHECK_MODE_STATE_ALL) {
                if (!pItem->isCheckMode()) {
                    pItem->setCheckMode(true);
                    mItemList.getCheckItemList().add(pItem);
                }
            } else if (state == CHECK_MODE_STATE_ALL_CLEAR) {
                if (pItem->isCheckMode()) {
                    pItem->setCheckMode(false);
                    mItemList.getCheckItemList().erase(pItem);
                }
            }
        }
    }
    setCheckMode(mItemList.getCheckItemList().length() != 0);
    return 0;
}

uGUIItemBase01::CHECK_MODE_STATE uGUIItemBase01::isCheckModeAllCore(u32 start, u32 num) {
    uGUIItemBase01::CHECK_MODE_STATE state = CHECK_MODE_STATE_ALL_CLEAR;
    u32 nonSpace = 0;
    for (u32 i = start; i < num; i++) {
        nGUIItem::cItem* pItem = mItemList.getItem(getTab2Category(), i);
        if (pItem == nullptr || !pItem->isEnableData()) {
            continue;
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->getUID())) {
            continue;
        }
        if (isCatchMode()) {
            continue;
        }
        nonSpace++;
        if (!pItem->isCheckMode()) {
            state = CHECK_MODE_STATE_ALL;
            break;
        }
    }
    if (nonSpace == 0) {
        state = CHECK_MODE_STATE_NONE;
    }
    return state;
}

u32 uGUIItemBase01::evCheckModeClear(cControl::Message* msg) {
    setCheckMode(false);
    for (u32 i = 0; i < mItemList.mCheckList.size(); i++) {
        nGUIItem::cItem* pItem = mItemList.mCheckList.at(i);
        if (pItem != nullptr) {
            pItem->setCheckMode(false);
        }
    }
    mItemList.mCheckList.clear(false);
    return 0;
}

void uGUIItemBase01::evCancelFunc(cControl::Message* msg) {
    setInputEvent(73u);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    setFlowId(10u);
}

void uGUIItemBase01::setExchangeCtrl(bool b) {
    if (mpCtrlButton == nullptr) {
        return;
    }
    mpCtrlButton->setFocus(b);
}

void uGUIItemBase01::setExeCtrl(bool b) {
    mIsExeCtrl = b;
}

__attribute__((weak)) bool uGUIItemBase01::subMenuItemSetting(MtObject* p) {
    DDON_STUB("uGUIItemBase01::subMenuItemSetting")
    return {};
}

bool uGUIItemBase01::subMenuItemsSetting(MtObject* p) {
    uGUIPopCmd01* pSubMenu;
    kindCast(pSubMenu, p);
    if (pSubMenu == nullptr) {
        return false;
    }
    nGUIItem::cItem* pItem = getSelectItem();
    nGUIItem::cItem& tmpItem = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItem();
    nGUIItem::cItemList& tmpItemList = getItemList();
    if (mpShareUnit != nullptr) {
        tmpItem.copy(*pItem);
        tmpItem.setToSlotNo(-1);
        tmpItem.setLimitNumToStorage(0);
        tmpItem.setLimitNumToBag(0);
        setExchangeCtrl(false);
        mpShareUnit->setExchangeCtrl(false);
        mpShareUnit->setFlowId(FLOW_WAIT_SHARE_POPUP);
        if (getDTI().getID() == uGUIItem01::DTI.getID()) {
            if (mpShareUnit->getDTI().getID() == uGUIStorage::DTI.getID()) {
                subMenuItemStorageBagSetting(pSubMenu, true, &tmpItemList);
                subMenuItemExBoxSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_PL);
                pSubMenu->addItem(this, getGMDMsg(16, 0), &uGUIItemBase01::evSellsFromBag, &tmpItemList, uGUIPopBase::MODE_DEFAULT, -1);
            }
        } else if (getDTI().getID() == uGUIStorage::DTI.getID()) {
            if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                subMenuItemStorageBoxSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
                subMenuItemStorageExBoxSetting(pSubMenu, true, &tmpItemList);
                pSubMenu->addItem(this, getGMDMsg(16, 0), &uGUIItemBase01::evSellsFromExBox, &tmpItemList, uGUIPopBase::MODE_DEFAULT, -1);
            } else {
                subMenuItemStorageBoxSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_STORAGE);
                subMenuItemExBoxSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_STORAGE);
                if (mStorageType != nCharacterData::ITEM_BAG_TYPE_BAGGAGE_FREE && mStorageType != nCharacterData::ITEM_BAG_TYPE_BAGGAGE_RENTAL01) {
                    pSubMenu->addItem(this, getGMDMsg(16, 0), &uGUIItemBase01::evSellsFromBox, &tmpItemList, uGUIPopBase::MODE_DEFAULT, -1);
                }
            }
        }
    } else {
        pItem = getSelectItem();
        if (pItem != nullptr) {
            if (getDTI().getID() == uGUIItem01::DTI.getID()) {
                subMenuItemBagSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_PL);
            } else if (getDTI().getID() == uGUIStorage::DTI.getID()) {
                if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                    subMenuItemBagSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
                } else {
                    subMenuItemBagSetting(pSubMenu, true, &tmpItemList, nCharacterData::ITEM_BAG_TYPE_STORAGE);
                }
            }
        }
    }
    return true;
}

bool uGUIItemBase01::subMenuItemSpaceSetting(MtObject* p) {
    if (p != nullptr) {
        if (!p->isKindOf(uGUIPopCmd01::DTI)) {
            return false;
        } else {
            if (mpShareUnit != nullptr) {
                setExchangeCtrl(false);
                mpShareUnit->setExchangeCtrl(false);
                mpShareUnit->setFlowId(6u);
                const MtDTI& t0 = getDTI();
                if (t0.getID() == uGUIItem01::DTI.mID) {
                    static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                    return true;
                } else {
                    const MtDTI& t1 = getDTI();
                    if (t1.getID() == uGUIStorage::DTI.mID) {
                        static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                    }
                    return true;
                }
            } else {
                static_cast<uGUIPopCmd01*>(p)->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUIItemBase01::evSortMenu), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                return true;
            }
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemStorageBagSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::subMenuItemStorageBagSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemStorageBoxSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE type) {
    DDON_STUB("uGUIItemBase01::subMenuItemStorageBoxSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemStorageExBoxSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData) {
    DDON_STUB("uGUIItemBase01::subMenuItemStorageExBoxSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemExBoxSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE type) {
    DDON_STUB("uGUIItemBase01::subMenuItemExBoxSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemBagSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE type) {
    DDON_STUB("uGUIItemBase01::subMenuItemBagSetting")
    /* stub */
}

__attribute__((weak)) void uGUIItemBase01::subMenuItemBaggageSetting(uGUIPopCmd01* pSubMenu, bool isList, MtObject* pData, nCharacterData::ITEM_BAG_TYPE targetType) {
    DDON_STUB("uGUIItemBase01::subMenuItemBaggageSetting")
    /* stub */
}

uGUIItemBase01::CHECK_MODE_STATE uGUIItemBase01::isCheckModeAll() {
    CHECK_MODE_STATE state = CHECK_MODE_STATE_NONE;
    if (isCheckMode()) {
        u32 numMax = getItemDrawNum();
        u32 pageMax = getRowNum() * DEFAULT_COL;
        u32 num = numMax;
        if (num > pageMax) {
            num = pageMax;
        }
        state = isCheckModeAllCore(getStartIndex(), getStartIndex() + num);
    }
    return state;
}

MtObject* uGUIItem01::MyDTI::newInstance() const {
    return new (16u) uGUIItem01(0u);
}

void* uGUIItem01::operator new(size_t sz, u32 align) {
    return uGUIItem01::getAllocator()->memAlloc(sz, align, uGUIItem01::DTI.getID());
}

uGUIItem01::uGUIItem01(u32 initFlags) : uGUIItemBase01(initFlags), mIsSetDetailPos(true) {
    memset(mTblGuide, 0, sizeof(mTblGuide));
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setOpenSE(33u);
    mStorageType = nCharacterData::ITEM_BAG_TYPE_PL;
    mServerStorageType = mServerStorageTypeOld = nItem::STORAGE_TYPE_GROUP_BAG;
}

uGUIItem01::~uGUIItem01() {
}

void uGUIItem01::setup() {
    uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    mTab.setup(this, getInstance(24, false), 4, getVariableInitParamS32FromId(11), uGUIBase::cReferenceUITab::ALIGN_CENTER);
    mTab.setTabMessage(0, getGMDParam(104));
    mTab.setTabMessage(1, getGMDParam(105));
    mTab.setTabMessage(2, getGMDParam(106));
    mTab.setTabMessage(3, getGMDParam(108));
    setTitle();
    if (mpCtrlTab != nullptr) {
        mpCtrlTab->resetItemNum(mTab.getTabNum(), nullptr, 0);
        mTab.setupMouseTouchList(mpCtrlTab, -1);
        s32 rowNum = getItemDrawNum() / DEFAULT_COL;
        setRow(rowNum + (getItemDrawNum() % DEFAULT_COL != 0 ? 1 : 0));
    }
    if (isShareDti(uGUIStorage::DTI)) {
        setWindowActive(false);
        mCloseButton.setEnable(false);
    }
    setupGuideBtn();
}

void uGUIItem01::updateDetail() {
    this->uGUIItemBase01::updateDetail();
    setGuideBtn();
}

void uGUIItem01::updateExit() {
    mIsEndShareUnitUse = true;
    endShareUnit();
    end();
    sItemManager::getInstance()->sendSortData(false);
}

void uGUIItem01::setupGuideBtn() {
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemBaggageGuide[7] = {
        { nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(45, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_GRAB_ITEM, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 71), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 103), nGUIExt::ICONTAGKB_2WAY },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_R2 },
    };
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemGuide[7] = {
        { nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(37, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY },
        { nKeyCustom::KEY_CUSTOM_UI_GRAB_ITEM, false, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 71), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 103), nGUIExt::ICONTAGKB_2WAY },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU },
        { uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_SCM_R2 },
    };
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData* pGuideTbl = tblItemGuide;
    for (u32 i = 0; i < 7; i++) {
        mTblGuide[i].copy(pGuideTbl[i]);
    }
    mButtonGuide.setGuideTable(mTblGuide);
    f32 windowsize = 0.0f;
    cGUIInstance* pInst = getInstance(4, false);
    if (pInst != nullptr) {
        cGUIObjPolygon* pObjL = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 3));
        cGUIObjPolygon* pObjC = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 4));
        cGUIObjPolygon* pObjR = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 5));
        if (pObjL != nullptr && pObjC != nullptr && pObjR != nullptr) {
            windowsize = pObjL->mSize.x + pObjC->mSize.x + pObjR->mSize.x;
        }
    }
    mButtonGuide.setWidth(windowsize);
}

void uGUIItem01::setGuideBtn() {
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
            bit &= ~ITM_CHECK;
        }
        if (mpShareUnit != nullptr) {
            if (isCheckMode()) {
                CHECK_MODE_STATE state = isCheckModeAll();
                switch (state) {
                case CHECK_MODE_STATE_ALL_CLEAR:
                    bit |= ITM_CHECK_ALL_CLEAR;
                    break;
                case CHECK_MODE_STATE_ALL:
                    bit |= ITM_CHECK_ALL;
                    break;
                }
            } else {
                bit |= ITM_TRANS;
            }
            uGUIPopDetail01* pDetail = mpShareUnit->getPopDetail();
            if (pDetail != nullptr && pDetail->isVisible()) {
                if (pDetail->getMaxPageNum() > 1) {
                    bit |= ITM_CHG_INF;
                }
            }
        } else {
            if (mpDetail != nullptr && mpDetail->isVisible()) {
                if (mpDetail->getMaxPageNum() > 1) {
                    bit |= ITM_CHG_INF;
                }
            }
            if (isCheckMode()) {
                CHECK_MODE_STATE state = isCheckModeAll();
                switch (state) {
                case CHECK_MODE_STATE_ALL_CLEAR:
                    bit |= ITM_CHECK_ALL_CLEAR;
                    break;
                case CHECK_MODE_STATE_ALL:
                    bit |= ITM_CHECK_ALL;
                    break;
                }
            }
            if (getDTI().getID() == uGUIItem01::DTI.getID()) {
                nGUIItem::cItem* pItem = getSelectItem();
                bool isUsable = pItem != nullptr && pItem->getItemNo() != 0 && pItem->isEnableData()
                    && pItem->getCategory() == rItemList::CATEGORY_USE_ITEM
                    && (pItem->getUseType() == rItemList::USE_CATEGORY_NONE || pItem->getUseType() == rItemList::USE_CATEGORY_THROW)
                    && getFlowId() == FLOW_WAIT && static_cast<sGUIExt*>(sGUI::getInstance())->getSCMModeEdit() == 1
                    && sInputManager::getInstance()->getInputMode() != 1;
                if (isUsable) {
                    bit |= ITM_SCM;
                }
            }
        }
    }
    mButtonGuide.setDispBit(bit);
}

void uGUIItem01::setWindowMouseOver() {
    if (mpShareUnit != nullptr) {
        const MtDTI& t0 = mpShareUnit->getDTI();
        MT_CTSTR v0_1 = uGUIStorage::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                cControl* t1 = mpCtrlButton;
                t1->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

void uGUIItem01::move() {
    uGUIItemBase01::move();
    static_cast<sGUIExt*>(sGUI::getInstance())->reqGUITmpFlag(sGUIExt::GUITMP_FLAG_CAMERA_ZRESET_OFF);
    if (mpDetail != nullptr && mIsSetDetailPos) {
        mpDetail->setPos(cGUIUtility::toVector3(getInstanceScreenPos(mData.mpINST_Null_detail01, MtVector3::Zero)));
    }
    if (!isCatchMode() && getDTI().getID() == uGUIItem01::DTI.getID() && mpShareUnit == nullptr) {
        nGUIItem::cItem* pItem = getSelectItem();
        if (mpCtrlMatrix != nullptr) {
            bool isUsable = pItem != nullptr && pItem->getItemNo() != 0 && pItem->isEnableData()
                && pItem->getCategory() == rItemList::CATEGORY_USE_ITEM
                && (pItem->getUseType() == rItemList::USE_CATEGORY_NONE || pItem->getUseType() == rItemList::USE_CATEGORY_THROW)
                && getFlowId() == FLOW_WAIT;
            if (isUsable && mCtrlFocus == CF_ITEM) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getSCMModeEdit() == 0) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(1);
                }
            } else {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getSCMModeEdit() != 0) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(0);
                }
            }
            if (mCtrlFocus == CF_ITEM && static_cast<sGUIExt*>(sGUI::getInstance())->getSCMModeEdit() == 1 && isUsable) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setSCMCurrentSCMEditData(2, 0xFFFFFFFF, pItem->getItemNo(), 0.0f);
            }
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(0);
    }
    if (mpCtrlTab != nullptr) {
        s32 rowNum = getItemDrawNum() / DEFAULT_COL;
        setRow(rowNum + (getItemDrawNum() % DEFAULT_COL != 0 ? 1 : 0));
    }
}

void uGUIItem01::adjustScale() {
    this->uGUIItemBase01::adjustScale();
}

void uGUIItem01::loadItem() {
    nItem::E_STORAGE_TYPE targetStorage = nItem::STORAGE_TYPE_INVALID;
    nItem::E_STORAGE_TYPE changeStorage = nItem::STORAGE_TYPE_INVALID;
    if (sItemManager::getInstance()->isSwitchStorage()) {
        targetStorage = sItemManager::getInstance()->getSwitchTargetStorage();
        changeStorage = sItemManager::getInstance()->getSwitchChangeStorage();
    }
    mItemList.loadList(nCharacterData::ITEM_BAG_TYPE_PL, nGUIItem::DEFAULT_CATEGORY, nGUIItem::cLoadOption(true, true, false, false), nGUIItem::cSwitchStorage(targetStorage, changeStorage));
}

void uGUIItem01::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t0, 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t1, 0u, false);
    if (mData.mpOBJ_msg_top_m_top00 == nullptr) {
        return;
    }
    if (mData.mpOBJ_msg_top_m_top01 == nullptr) {
        return;
    }
    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
}

bool uGUIItem01::isExecuteDecide() {
    sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
    if (mpCtrlMatrix != nullptr) {
        s32 t1 = mMatrixSelPos;
        if (t1 < static_cast<int>(getItemDrawNum())) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, t1 + (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))));
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, static_cast<u32>(t1));
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            if (pItem != nullptr) {
                if (pItem->mpParam != nullptr) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                        return false;
                    }
                } else {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                        return false;
                    }
                }
            }
            return true;
        }
    } else {
        if (static_cast<int>(getItemDrawNum()) > 0) {
            if (mPageTabNo > 0) {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)));
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            } else {
                nGUIItem::cItem* pItem = mItemList.getItem(t0, 0u);
                if (pItem != nullptr) {
                    if (pItem->mpParam != nullptr) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                            return false;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                            return false;
                        }
                    }
                }
                return true;
            }
        } else {
            nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
            if (pItem != nullptr) {
                if (pItem->mpParam != nullptr) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItem->mpParam->mWstrUID.ptr())) {
                        return false;
                    }
                } else {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(static_cast<MT_CTSTR>(nullptr))) {
                        return false;
                    }
                }
            }
            return true;
        }
    }
}

u32 uGUIItem01::evCtrlCatch(cControl::Message* msg) {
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
        nGUIItem::cItem& tmpItem = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpItem();
        if (mpShareUnit != nullptr) {
            if (getDTI().getID() == uGUIStorage::DTI.getID()) {
                tmpItem.copy(*pItem);
                sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(1));
                uGUIItemBase01* pUnit;
                kindCast(pUnit, mpShareUnit);
                if (pItemBag != nullptr && pUnit != nullptr) {
                    if (pUnit->getDTI() == uGUIItem01::DTI) {
                        pUnit->setTabIdx(getCategory2TabIdx(pItemBag->getStorageCategotyToItemCategory(tmpItem.getItemParam()->getItemCategory())));
                    }
                }
            }
        }
    }
    uGUIItemBase01::evCatch(nullptr, nullptr);
    return 0;
}

u32 uGUIItem01::evCtrlStart(cControl::Message* msg) {
    if (isFocus()) {
        if (!isCatchMode()) {
            setFlowId(10u);
        }
    }
    return 0;
}

MtObject* uGUIItemKeyItem01::MyDTI::newInstance() const {
    return new (16u) uGUIItemKeyItem01;
}

uGUIItemKeyItem01::~uGUIItemKeyItem01() {
}

void uGUIItemKeyItem01::setup() {
    uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setTitle();
    if (mpCtrlButton != nullptr) {
        mpCtrlButton->setMessageEvent(&uGUIItemKeyItem01::evCtrlStart, nGUIExt::TRG_START, nullptr);
    }
    s32 rowNum = getItemDrawNum() / 5;
    setRow(rowNum + (getItemDrawNum() % 5 != 0));
}

void uGUIItemKeyItem01::loadItem() {
    nGUIItem::cLoadCategory cat;
    cat.fill(false);
    cat.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_KEY_ITEM, true);
    mItemList.loadList(nCharacterData::ITEM_BAG_TYPE_PL, cat, nGUIItem::cLoadOption(true, true, false, false), nGUIItem::cSwitchStorage(static_cast<nItem::E_STORAGE_TYPE>(0), static_cast<nItem::E_STORAGE_TYPE>(0)));
}

void uGUIItemKeyItem01::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 36u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t0, 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t1, 0u, false);
    if (mData.mpOBJ_msg_top_m_top00 == nullptr) {
        return;
    }
    if (mData.mpOBJ_msg_top_m_top01 == nullptr) {
        return;
    }
    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
}

void uGUIItemKeyItem01::move() {
    this->uGUIItemBase01::move();
    uGUIPopDetail01* t1 = mpDetail;
    if (t1 == nullptr) {
        return;
    }
    cGUIInstNull* t2 = mData.mpINST_Null_detail01;
    MtVector2 frame48(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t2), MtVector3::Zero));
    f32 t3 = frame48.x;
    f32 t4 = frame48.y;
    t1->mPos.x = t3;
    t1->mPos.y = t4;
    t1->mPos.z = 0.0f;
    t1->mPos.pad_ = 0.0f;
}

u32 uGUIItemKeyItem01::evCtrlDecide(cControl::Message* msg) {
    return 0;
}

u32 uGUIItemKeyItem01::evCtrlStart(cControl::Message* msg) {
    if (isFocus()) {
        if (!isCatchMode()) {
            setFlowId(10u);
        }
    }
    return 0;
}

u32 uGUIItemKeyItem01::evCtrlCheckMode(cControl::Message* msg) {
    return 0;
}

MtObject* uGUIShopItem::MyDTI::newInstance() const {
    return new (16u) uGUIShopItem;
}

void* uGUIShopItem::operator new(size_t sz, u32 align) {
    return uGUIShopItem::getAllocator()->memAlloc(sz, align, uGUIShopItem::DTI.getID());
}

uGUIShopItem::uGUIShopItem() : uGUIItem01(4u), mFlag(0u) {
    mIsDetailCreate = true;
    mIsSetDetailPos = false;
    mDetailPos = MtVector3::Zero;
    mIsSellWindowWakeup = false;
    onFlag(FLAG_CHANGE_BOX_OK);
}

void uGUIShopItem::onFlag(u32 flag) {
    mFlag |= 1 << flag;
    if (flag == FLAG_CHANGE_BOX_OK) {
        setMouseTouchCtrl(true);
    }
}

uGUIShopItem::~uGUIShopItem() {
    // Approximate from the ELF
}

void uGUIShopItem::setup() {
    this->uGUIItem01::setup();
    setTitle();
    cControl* t0 = mpCtrlButton;
    if (t0 != nullptr) {
        t0->messageEvent[8] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIShopItem::evCtrlCheckModeAll);
        t0->mpMessageEventData[8] = nullptr;
        t0->mAutoDispatch = true;
    }
    setPopupPos(POPUP_DETAIL, mDetailPos);
    if (mpDetail != nullptr) {
        mpDetail->mIsDraw = false;
    }
    setupGuideBtn();
    setFocus(false);
    mCloseButton.mEnable = false;
}

u32 uGUIShopItem::evCtrlCheckModeAll(cControl::Message* msg) {
    if (isCheckMode()) {
        setInputEvent(71u);
    } else {
        evCtrlCancel(static_cast<cControl::Message*>(nullptr));
    }
    return 0;
}

void uGUIShopItem::setDetailVisible(bool isVisible) {
    if (mpDetail == nullptr) {
        return;
    }
    mpDetail->mIsDraw = isVisible;
    if (!isVisible) {
        return;
    }
    mpDetail->reqRefresh();
    mIsSellWindowWakeup = false;
}

void uGUIShopItem::updateWait() {
    if (!mIsDetailVisibleFirst) {
        mIsDetailVisibleFirst = true;
        mDetailVisible = true;
    }
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    setGuideBtn();
    mFlag = mFlag & 0xFFFFFFFDu;
}

void uGUIShopItem::offFlag(u32 flag) {
    mFlag &= ~(1 << flag);
    if (flag == FLAG_CHANGE_BOX_OK) {
        setMouseTouchCtrl(false);
    }
}

void uGUIShopItem::adjustScale() {
    this->uGUIItemBase01::adjustScale();
}

u32 uGUIShopItem::evCtrlDecide(cControl::Message* msg) {
    if (mpCtrlMatrix != nullptr) {
        if (isFocus()) {
            if (mCheckMode) {
                evSellsFromBag(this, &mItemList);
                onFlag(FLAG_OPEN_DIALOG);
            } else {
                nGUIItem::cItem* pItem = getSelectItem();
                if (pItem != nullptr && pItem->isEnableData()) {
                    cItemParam* pItemParam = pItem->getItemParam();
                    if (pItemParam != nullptr) {
                        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(pItemParam->getUID())) {
                            onFlag(FLAG_OPEN_DIALOG);
                            nGUIItem::cItem* pSelectItem = getSelectItem();
                            if (pSelectItem != nullptr) {
                                evSell(this, pSelectItem);
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIShopItem::evCtrlCancel(cControl::Message* msg) {
    if (isCheckMode()) {
        setInputEvent(70u);
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 6u);
        setFocus(false);
        if (mpDetail != nullptr) {
            mpDetail->mIsDraw = false;
        }
        mIsSellWindowWakeup = false;
    }
    return 0;
}

u32 uGUIShopItem::evCtrlCatch(cControl::Message* msg) {
    return 0;
}

u32 uGUIShopItem::evCtrlCheckMode(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_MCLICK) {
        evCtrlChangeBox(static_cast<cControl::Message*>(nullptr));
        if ((mFlag & 1u) != 0) {
            setInputEvent(69u);
        }
    } else {
        setInputEvent(69u);
    }
    return 0;
}

bool uGUIShopItem::isFlag(u32 flag) {
    return ((mFlag >> (flag & 31u)) & 1u) != 0;
}

u32 uGUIShopItem::evCtrlChangeBox(cControl::Message* msg) {
    if ((mFlag & 1u) != 0) {
        setFocus(true);
        mIsSellWindowWakeup = true;
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
    }
    return 0;
}

u32 uGUIShopItem::evCtrlSubWindow(cControl::Message* msg) {
    if (mpCtrlMatrix != nullptr) {
        isCatchMode();
    }
    return 0;
}

void uGUIShopItem::setDetailPos(const MtVector3& pos) {
    mDetailPos = pos;
    setPopupPos(POPUP_DETAIL, mDetailPos);
}

void uGUIShopItem::setTitle() {
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 35u);
    MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 16u);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t0, 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t1, 0u, false);
    if (mData.mpOBJ_msg_top_m_top00 == nullptr) {
        return;
    }
    if (mData.mpOBJ_msg_top_m_top01 == nullptr) {
        return;
    }
    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
}

void uGUIShopItem::setupGuideBtn() {
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblItemGuide[5] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, getGMDMsg(39, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(38, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(46, 0), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_START, false, getGMDMsg(47, 0), "", nGUIExt::ICONTAGKB_2WAY)
    };
    for (u32 i = 0; i < 5; ++i) {
        mTblGuide[i].copy(tblItemGuide[i]);
    }
    mButtonGuide.setGuideTable(mTblGuide);
    mButtonGuide.setWidth(0.0f);
}

void uGUIShopItem::setGuideBtn() {
    u32 bit = 0;
    if (isWindowActive()) {
        if (isFocus()) {
            nGUIItem::cItem* pItem = getSelectItem();
            if (pItem != nullptr && pItem->getItemNo() != 0) {
                bit |= SHOP_ITM_CHECK;
            }
            if (isCheckMode()) {
                CHECK_MODE_STATE state = isCheckModeAll();
                if (state == CHECK_MODE_STATE_ALL_CLEAR) {
                    bit |= SHOP_ITM_CHECK_ALL_CLEAR;
                } else if (state == CHECK_MODE_STATE_ALL) {
                    bit |= SHOP_ITM_CHECK_ALL;
                }
            } else {
                bit |= SHOP_ITM_TRANS;
            }
        }
        if (mpDetail != nullptr && mpDetail->isVisible()) {
            if (mpDetail->getMaxPageNum() > 1) {
                bit |= SHOP_ITM_Detail;
            }
        }
    }
    mButtonGuide.setDispBit(bit);
}

void uGUIShopItem::setWindowMouseOver() {
    cControl* t0 = mpCtrlButton;
    t0->addMouseTouchList(getInstance(4u, false), 0, 0u, 1u);
}

MtObject* uGUIBazaarItem::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarItem;
}

void* uGUIBazaarItem::operator new(size_t sz, u32 align) {
    return uGUIBazaarItem::getAllocator()->memAlloc(sz, align, uGUIBazaarItem::DTI.getID());
}

uGUIBazaarItem::uGUIBazaarItem() : uGUIItemBase01(0u) {
    mIsDetailCreate = true;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_PL;
    mServerStorageType = mServerStorageTypeOld = nItem::STORAGE_TYPE_GROUP_BAG;
    mIsCancel = false;
    mIsDecide = false;
    mDetailPos = MtVector3::Zero;
    mIsResetTab = false;
    memset(&mTblGuide[0], 0, sizeof(mTblGuide));
    orBaseF(BASEF_WINDOW);
}

uGUIBazaarItem::~uGUIBazaarItem() {
}

void uGUIBazaarItem::setup() {
    if (mStorageType != nCharacterData::ITEM_BAG_TYPE_PL) {
        mPageTabNo = 0;
        mSwitch = 2;
    } else {
        mSwitch = 1;
    }
    this->uGUIItemBase01::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    nCharacterData::ITEM_BAG_TYPE t0 = mStorageType;
    cGUIInstance* t1 = getInstance(24u, false);
    if (t0 == nCharacterData::ITEM_BAG_TYPE_PL) {
        mTab.setup(static_cast<uGUIBase*>(this), t1, 1u, static_cast<float>(getVariableInitParamS32FromId(11u)), uGUIBase::cReferenceUITab::ALIGN_CENTER);
        mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 105u));
        mTab.setVisible(false);
    } else {
        mTab.setup(static_cast<uGUIBase*>(this), t1, 10u, static_cast<float>(getVariableInitParamS32FromId(6u) * 10), uGUIBase::cReferenceUITab::ALIGN_LEFT);
        MT_CHAR temp_text[32];
        snprintf(temp_text, 32ul, "%d", 1);
        mTab.setTabMessage(0u, temp_text);
        snprintf(temp_text, 32ul, "%d", 2);
        mTab.setTabMessage(1u, temp_text);
        snprintf(temp_text, 32ul, "%d", 3);
        mTab.setTabMessage(2u, temp_text);
        snprintf(temp_text, 32ul, "%d", 4);
        mTab.setTabMessage(3u, temp_text);
        snprintf(temp_text, 32ul, "%d", 5);
        mTab.setTabMessage(4u, temp_text);
        snprintf(temp_text, 32ul, "%d", 6);
        mTab.setTabMessage(5u, temp_text);
        snprintf(temp_text, 32ul, "%d", 7);
        mTab.setTabMessage(6u, temp_text);
        snprintf(temp_text, 32ul, "%d", 8);
        mTab.setTabMessage(7u, temp_text);
        snprintf(temp_text, 32ul, "%d", 9);
        mTab.setTabMessage(8u, temp_text);
        snprintf(temp_text, 32ul, "%d", 10);
        mTab.setTabMessage(9u, temp_text);
        mTab.setVisibleTabMax(getItemDrawNum() / 40u);
    }
    setTitle();
    cGUIInstance* t2 = getInstance(61u, false);
    mRefToggle.setup(static_cast<uGUIBase*>(this), t2, static_cast<u8>(0), static_cast<u8>(2), static_cast<u8>(2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 80u));
    if (mpCtrlTab != nullptr) {
        mpCtrlTab->resetItemNum(static_cast<s32>(mTab.getVisibleNum()), static_cast<const u32*>(nullptr), 0);
        mTab.setupMouseTouchList(static_cast<cControl*>(mpCtrlTab), -1);
        setRow(8);
    }
    mpDetail->mOutsidePriorty = 11;
    if (mpDetail != nullptr) {
        mpDetail->mIsDraw = false;
    }
    mIsResetTab = false;
    setupGuideBtn();
    setPopupPos(POPUP_DETAIL, mDetailPos);
}

void uGUIBazaarItem::setDetailVisible(bool isVisible) {
    if (mpDetail == nullptr) {
        return;
    }
    mpDetail->mIsDraw = isVisible;
}

void uGUIBazaarItem::updateWait() {
    if (!mIsDetailVisibleFirst) {
        mIsDetailVisibleFirst = true;
        mDetailVisible = true;
    }
    settingItem(true, true);
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    if (mpDetail == nullptr) {
        return;
    }
    mpDetail->mIsDraw = true;
}

void uGUIBazaarItem::moveInput() {
    mIsCatchTrg = false;
    this->uGUIBase::moveInput();
    if (mIsExeCtrl) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 != 2) {
            executeCtrl();
        }
    } else {
        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpCtrlTab->getCurrentPos()), true, true);
    }
    if (!mIsMouseOverPermit) {
        return;
    }
    mRefToggle.uGUIBase::cReferenceUIToggleBtn::setFocus(mCtrlFocus == 1);
    mRefToggle.uGUIBase::cReferenceUIToggleBtn::update();
    mRefToggle.execute();
}

void uGUIBazaarItem::moveEvent() {
    this->uGUIItemBase01::moveEvent();
    if (!mRefToggle.isSwitch()) {
        return;
    }
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
        mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
        mServerStorageTypeOld = mServerStorageType;
        mServerStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
        mRefToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 80u));
    } else {
        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
            mStorageType = nCharacterData::ITEM_BAG_TYPE_EX_STORAGE;
            mServerStorageTypeOld = mServerStorageType;
            mServerStorageType = nItem::STORAGE_TYPE_STORAGE_EX1_ALL;
            mRefToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 79u));
        }
    }
    mIsResetTab = true;
    mIsForceUpdate = true;
}

void uGUIBazaarItem::move() {
    if (mpCtrlV != nullptr) {
        mRefToggle.uGUIBase::cReferenceUIToggleBtn::setFocus(mCtrlFocus == 1);
        setGuideBtn();
    }
    this->uGUIItemBase01::move();
}

void uGUIBazaarItem::loadItem() {
    alignas(u64) nDDOUtility::cArray<bool, 7> t1 = {};
    // workaround
    nGUIItem::cLoadCategory& cat = reinterpret_cast<nGUIItem::cLoadCategory&>(t1);
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        cat.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM, true);
    } else {
        cat.setEnableCategory(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM, true);
    }
    alignas(u64) volatile bool t2[sizeof(nGUIItem::cLoadOption)];
    u64 t3;
    // workaround
    mItemList.loadList(mStorageType, cat,
                       (t2[0] = true, t2[1] = true, t2[2] = true, t2[3] = false,
                        *reinterpret_cast<const nGUIItem::cLoadOption*>(const_cast<const bool*>(t2))),
                       (t3 = nItem::STORAGE_TYPE_INVALID,
                        *reinterpret_cast<const nGUIItem::cSwitchStorage*>(&t3)));
    if (mIsResetTab) {
        s32 tabNum = getItemDrawNum() / 40u;
        mTab.setVisibleTabMax(tabNum);
        mpCtrlTab->resetItemNum(mTab.getVisibleNum(), nullptr, 0);
        mTab.setupMouseTouchList(mpCtrlTab, -1);
        mIsResetTab = false;
        mPageTabNo = 0;
    }
}

void uGUIBazaarItem::setTitle() {
    if (mStorageType == nCharacterData::ITEM_BAG_TYPE_PL) {
        MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u);
        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
        setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t0, 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t2, 0u, false);
        if (mData.mpOBJ_msg_top_m_top00 != nullptr) {
            if (mData.mpOBJ_msg_top_m_top01 != nullptr) {
                mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
            }
        }
    } else {
        if (mStorageType == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 34u);
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u);
            setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top00), t1, 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(mData.mpOBJ_msg_top_m_top01), t2, 0u, false);
            if (mData.mpOBJ_msg_top_m_top00 != nullptr) {
                if (mData.mpOBJ_msg_top_m_top01 != nullptr) {
                    mData.mpOBJ_msg_top_m_top01->setPositionX(mData.mpOBJ_msg_top_m_top00->getMessageWidth() + 20.0f);
                }
            }
        }
    }
}

void uGUIBazaarItem::setupGuideBtn() {
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mButtonGuide.mpGuideDataPtr = &mTblGuide[0];
    mButtonGuide.mWidth = 0.0f;
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIBazaarItem::getTab2Category() {
    if (mStorageType != nCharacterData::ITEM_BAG_TYPE_PL) {
        return sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
    } else {
        return sItemManager::cItemBag::ITEM_CATEGORY_MATERIAL_ITEM;
    }
}

u32 uGUIBazaarItem::evCtrlCatch(cControl::Message* msg) {
    if (static_cast<unsigned int>(msg->reason) <= 42) {
        if (((0x54000000000ul >> (msg->reason & 63)) & 1ul) != 0) {
            mCtrlFocus = 0;
            evCtrlChangeBoxCore(msg, msg->reason);
        }
    }
    return 0;
}

u32 uGUIBazaarItem::evCtrlDecide(cControl::Message* msg) {
    if (mpCtrlMatrix != nullptr) {
        if (isFocus()) {
            sItemManager::cItemBag::ITEM_CATEGORY t0 = getTab2Category();
            if (mpCtrlMatrix != nullptr) {
                s32 t1 = mMatrixSelPos;
                if (t1 < static_cast<int>(getItemDrawNum())) {
                    if (mPageTabNo > 0) {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, t1 + (mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5))));
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    } else {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, static_cast<u32>(t1));
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    }
                } else {
                    nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
                    if (pItem != nullptr) {
                        if (pItem->isEnableData()) {
                            setMouseTouchCtrl(false);
                            mIsDecide = true;
                        }
                    }
                    return 0;
                }
            } else {
                if (static_cast<int>(getItemDrawNum()) > 0) {
                    if (mPageTabNo > 0) {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, mRow * ((mPageTabNo <= 1) ? 5u : static_cast<unsigned int>(mPageTabNo * 5)));
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    } else {
                        nGUIItem::cItem* pItem = mItemList.getItem(t0, 0u);
                        if (pItem != nullptr) {
                            if (pItem->isEnableData()) {
                                setMouseTouchCtrl(false);
                                mIsDecide = true;
                            }
                        }
                        return 0;
                    }
                } else {
                    nGUIItem::cItem* pItem = mItemList.getItem(t0, 0xFFFFFFFFu);
                    if (pItem != nullptr) {
                        if (pItem->isEnableData()) {
                            setMouseTouchCtrl(false);
                            mIsDecide = true;
                        }
                    }
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIBazaarItem::evCtrlCancel(cControl::Message* msg) {
    if (isFocus()) {
        mIsCancel = true;
        mBaseF = mBaseF | 4u;
        setFlowId(10u);
    }
    return 0;
}

u32 uGUIBazaarItem::evCtrlSubWindow(cControl::Message* msg) {
    return 0;
}

u32 uGUIBazaarItem::evCtrlCheckMode(cControl::Message* msg) {
    return 0;
}

void uGUIBazaarItem::setDetailPos(MtVector3& pos) {
    mDetailPos = pos;
}

MtObject* uGUIBazaarStorage::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarStorage;
}

void* uGUIBazaarStorage::operator new(size_t sz, u32 align) {
    return uGUIBazaarStorage::getAllocator()->memAlloc(sz, align, uGUIBazaarStorage::DTI.getID());
}

uGUIBazaarStorage::uGUIBazaarStorage() {
    mStorageType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
    mServerStorageType = nItem::STORAGE_TYPE_STORAGE_ALL;
    mServerStorageTypeOld = nItem::STORAGE_TYPE_STORAGE_ALL;
}

uGUIBazaarStorage::~uGUIBazaarStorage() {
}

void uGUIBazaarStorage::setupGuideBtn() {
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mButtonGuide.mpGuideDataPtr = &mTblGuide[0];
    mButtonGuide.mWidth = 0.0f;
}

void uGUIBazaarStorage::setGuideBtn() {
    if (isWindowActive()) {
        if (mRefToggle.mFocus) {
            mButtonGuide.setDispBit(mRefToggle.mIsEnable);
        } else {
            mButtonGuide.setDispBit(0u);
        }
    } else {
        mButtonGuide.setDispBit(0u);
    }
}

const MtDTI& uGUIItemBase01::getDTI() const {
    return uGUIItemBase01::DTI;
}

nItem::E_STORAGE_TYPE uGUIItemBase01::getServerStorageType() {
    return mServerStorageType;
}

void uGUIItemBase01::setMouseTouchCtrl(bool b) {
    mIsMouseOverPermit = b;
}

bool uGUIItemBase01::isMatrixHeightLimitOver() {
    return false;
}

bool uGUIItemBase01::isExecuteDecide() {
    return true;
}

u32 uGUIItemBase01::getItemMaxDrawNum() {
    return getRowNum() * 5u;
}

bool uGUIItemBase01::getVListChange() {
    return false;
}

const MtDTI& uGUIShopItem::getDTI() const {
    return uGUIShopItem::DTI;
}

void uGUIShopItem::setFocus(bool b) {
    mFocus = b;
    setWindowActive(b);
}

const MtDTI& uGUIItem01::getDTI() const {
    return uGUIItem01::DTI;
}

const MtDTI& uGUIItemKeyItem01::getDTI() const {
    return uGUIItemKeyItem01::DTI;
}

bool uGUIItemKeyItem01::isExecuteDecide() {
    return false;
}

sItemManager::cItemBag::ITEM_CATEGORY uGUIItemKeyItem01::getTab2Category() {
    return sItemManager::cItemBag::ITEM_CATEGORY_KEY_ITEM;
}

u32 uGUIItemKeyItem01::getItemDrawNum() {
    return 20;
}

const MtDTI& uGUIBazaarItem::getDTI() const {
    return uGUIBazaarItem::DTI;
}

bool uGUIBazaarItem::isMatrixHeightLimitOver() {
    return false;
}

const MtDTI& uGUIBazaarStorage::getDTI() const {
    return uGUIBazaarStorage::DTI;
}

bool uGUIBazaarStorage::isMatrixHeightLimitOver() {
    return true;
}

const MtDTI& uGUIItemBase01::cGUIItem::getDTI() const {
    return uGUIItemBase01::cGUIItem::DTI;
}

inline uGUIItemBase01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBase01::MyDTI uGUIItemBase01::DTI("uGUIItemBase01", &::uGUIUseItemBase::DTI, 4000ul, 0u, 1u);

inline uGUIItemBase01::cGUIItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemBase01::cGUIItem::MyDTI uGUIItemBase01::cGUIItem::DTI("uGUIItemBase01::cGUIItem", &::MtObject::DTI, 448ul, 0u, 0u);

inline uGUIItem01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItem01::MyDTI uGUIItem01::DTI("uGUIItem01", &::uGUIItemBase01::DTI, 4272ul, 0u, 0u);

inline uGUIItemKeyItem01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemKeyItem01::MyDTI uGUIItemKeyItem01::DTI("uGUIItemKeyItem01", &::uGUIItemBase01::DTI, 4000ul, 0u, 0u);

inline uGUIShopItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShopItem::MyDTI uGUIShopItem::DTI("uGUIShopItem", &::uGUIItem01::DTI, 4304ul, 0u, 0u);

inline uGUIBazaarItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarItem::MyDTI uGUIBazaarItem::DTI("uGUIBazaarItem", &::uGUIItemBase01::DTI, 4256ul, 0u, 0u);

inline uGUIBazaarStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarStorage::MyDTI uGUIBazaarStorage::DTI("uGUIBazaarStorage", &::uGUIBazaarItem::DTI, 4256ul, 0u, 0u);

template MtTypedArray<uGUIItemBase01::cGUIItem>::~MtTypedArray();

