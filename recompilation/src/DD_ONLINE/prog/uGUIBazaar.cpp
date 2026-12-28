// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBazaar.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIAnnounce.h"
#include "uGUIBase.h"
#include "uGUIBazaarDealSheet.h"
#include "uGUIBazaarHistory.h"
#include "uGUIBazaarItemSearch.h"
#include "uGUIBazaarPopBuy.h"
#include "uGUIBazaarPopInfo.h"
#include "uGUIBazaarPopItemList.h"
#include "uGUIBazaarPopPriceSetting.h"
#include "uGUIItem01.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopTopSel.h"
#include "uGUISystemMsg.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBazaar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaar::MyDTI uGUIBazaar::DTI("uGUIBazaar", &::uGUIBase::DTI, 2528ul, 0u, 0u);

MtObject* uGUIBazaar::MyDTI::newInstance() const {
    return new (16u) uGUIBazaar;
}

uGUIBazaar::~uGUIBazaar() {
    if (mpTopSel != nullptr) {
        mpTopSel->kill();
        mpTopSel = nullptr;
    }
    if (mpItemSearch != nullptr) {
        mpItemSearch->kill();
        mpItemSearch = nullptr;
    }
    if (mpDealSheet != nullptr) {
        mpDealSheet->kill();
        mpDealSheet = nullptr;
    }
    if (mpInfo != nullptr) {
        mpInfo->kill();
        mpInfo = nullptr;
    }
    if (mpPopItemList != nullptr) {
        mpPopItemList->kill();
        mpPopItemList = nullptr;
    }
    if (mpPopPriceSetting != nullptr) {
        mpPopPriceSetting->kill();
        mpPopPriceSetting = nullptr;
    }
    if (mpPopBuy != nullptr) {
        mpPopBuy->kill();
        mpPopBuy = nullptr;
    }
    if (mpPopCmd != nullptr) {
        mpPopCmd->kill();
        mpPopCmd = nullptr;
    }
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    if (mpHistory != nullptr) {
        mpHistory->kill();
        mpHistory = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
}

void uGUIBazaar::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIBazaar::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZZAR_POS_GUI"), 129u, 1423703258l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_BAZAAR_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaar::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    mpInstDealSheet = getInstance(2, false);
    mpInstItemSearch = getInstance(3, false);
    mpInstHistory = getInstance(4, false);
    mpInstItemList = getInstance(5, false);
    mpInstPriceSetting = getInstance(6, false);
    mpInstItemBox = getInstance(11, false);
    mpInstItemDetail = getInstance(7, false);
    mpInstSystemMsg = getInstance(8, false);
    mpInstAnnounce = getInstance(9, false);
    mpInstBuy = getInstance(12, false);
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlayingFlow(getFlow(FLOW_ITEM_SEARCH_LIST), true);
    play(0.0f);
    mpTopSel = new (16u) uGUIPopTopSel(false, 0);
    if (mpTopSel) {
        mpTopSel->setMode(uGUIPopTopSel::MODE_BAZAAR_1);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpTopSel, getUnitGroup());
    }
    mpPopBuy = new (16u) uGUIBazaarPopBuy();
    if (mpPopBuy) {
        MtVector4 pos = getInstancePositionRoot(mpInstBuy, nullptr);
        mpPopBuy->setPos(MtVector3(pos.x, pos.y, pos.z));
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopBuy, getUnitGroup());
    }
    mpPopItemList = new (16u) uGUIBazaarPopItemList();
    if (mpPopItemList) {
        MtVector4 pos = getInstancePositionRoot(mpInstItemList, nullptr);
        mpPopItemList->setPos(MtVector3(pos.x, pos.y, pos.z));
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopItemList, getUnitGroup());
    }
    mpItemSearch = new (16u) uGUIBazaarItemSearch();
    if (mpItemSearch) {
        MtVector4 pos = getInstancePositionRoot(mpInstItemSearch, nullptr);
        mpItemSearch->setPos(MtVector3(pos.x, pos.y, pos.z));
        pos = getInstancePositionRoot(mpInstItemDetail, nullptr);
        MtVector3 detailPos;
        detailPos.x = pos.x;
        detailPos.y = pos.y;
        detailPos.z = pos.z;
        mpItemSearch->setDetailPos(detailPos);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpItemSearch, getUnitGroup());
    }
    mpDealSheet = new (16u) uGUIBazaarDealSheet();
    if (mpDealSheet) {
        MtVector4 pos = getInstancePositionRoot(mpInstDealSheet, nullptr);
        mpDealSheet->setPos(MtVector3(pos.x, pos.y, pos.z));
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpDealSheet, getUnitGroup());
    }
    mpInfo = new (16u) uGUIBazaarPopInfo();
    if (mpInfo) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpInfo, getUnitGroup());
    }
    mpPopPriceSetting = new (16u) uGUIBazaarPopPriceSetting();
    if (mpPopPriceSetting) {
        MtVector4 pos = getInstancePositionRoot(mpInstPriceSetting, nullptr);
        mpPopPriceSetting->setPos(MtVector3(pos.x, pos.y, pos.z));
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopPriceSetting, getUnitGroup());
    }
    mpHistory = new (16u) uGUIBazaarHistory();
    if (mpHistory) {
        MtVector4 pos = getInstancePositionRoot(mpInstHistory, nullptr);
        mpHistory->setPos(MtVector3(pos.x, pos.y, pos.z));
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpHistory, getUnitGroup());
    }
    setNextFunc(&uGUIBazaar::updateInit);
}

void uGUIBazaar::updateInit() {
    mDetectionMasterTimer = 30.0f * static_cast<float>(sBazaarManager::getInstance()->mBazzarSearchSuccessionTime);
    mInvocationMasterTimer = 30.0f * static_cast<float>(sBazaarManager::getInstance()->mBazzarSearchSuccessionCautionTime);
    mDetectionTimer = 0.0f;
    mDetectionCountLimit = sBazaarManager::getInstance()->GetBazzarSearchSuccessionCount();
    mDetectionCount = 0;
    mInvocationTimer = 0.0f;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
}

void uGUIBazaar::moveInput() {
    switch (mFlowNow) {
    case FLOW_TOP:
    case FLOW_SELECT_STORAGE:
        if (mpTopSel != nullptr) {
            if (mpTopSel->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpTopSel->isDecide()) {
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
            }
        }
        break;
    case FLOW_ITEM_SEARCH:
    case FLOW_ITEM_SEARCH_LIST:
        if (mpItemSearch != nullptr) {
            if (mpItemSearch->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpItemSearch->isDecide()) {
                if (isCautionTime()) {
                    setFlowId(FLOW_ITEM_CAUTION);
                } else {
                    setInputEvent(INPUTEVENT_SMENU_DECIDE);
                }
            }
        }
        break;
    case FLOW_ITEM_LIST:
        if (mpPopItemList != nullptr) {
            if (mpPopItemList->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpPopItemList->isDecide()) {
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
            }
        }
        break;
    case FLOW_ITEM_BUY_DISTRIBUTION:
        if (mpPopBuy != nullptr) {
            if (mpPopBuy->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpPopBuy->isDecide()) {
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
            }
        }
        break;
    case FLOW_ITEM_BUY_CONFIRM:
    case FLOW_EXHIBIT_CANCEL:
    case FLOW_RE_EXHIBIT:
        movePriceSetConfirm();
        break;
    case FLOW_ITEM_CAUTION:
        moveCaution();
        break;
    case FLOW_ITEM_SELECT:
        if (mpPopItemBox != nullptr) {
            if (mpPopItemBox->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpPopItemBox->isDecide()) {
                nGUIItem::cItem* pItemData = mpPopItemBox->getSelectItem();
                if (pItemData != nullptr && pItemData->getItemNo() != 0) {
                    setInputEvent(INPUTEVENT_SMENU_DECIDE);
                } else {
                    setInputEvent(INPUT_EVENT_DECIDE);
                }
            }
        }
        break;
    case FLOW_PRICE_SETTING:
    case FLOW_RE_PRICE_SETTING:
        if (mpPopPriceSetting != nullptr) {
            if (mpPopPriceSetting->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpPopPriceSetting->isDecide()) {
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
            }
        }
        break;
    case FLOW_PRICE_SET_CONFIRM:
        movePriceSetConfirm();
        if (mInputEventId == INPUTEVENT_SMENU_DECIDE) {
            if (mpTopSel != nullptr) {
                u32 select = mpTopSel->getSelectPos();
                nCharacterData::ITEM_BAG_TYPE bagType = nCharacterData::ITEM_BAG_TYPE_PL;
                if (select == uGUIPopTopSel::BAZAAR_2_STORAGE) {
                    bagType = mpPopItemBox->getStorageType();
                }
                sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bagType);
                if (pBag != nullptr) {
                    nGUIItem::cItem* pItemData = mpPopItemBox->getSelectItem();
                    s32 itemNum = 0;
                    if (pItemData != nullptr && pItemData->getItemNo() != 0) {
                        if (pItemData->getItemParam() != nullptr) {
                            break;
                        }
                    }
                }
            }
            mSMENUdecide = false;
            setInputEvent(INPUTEVENT_SMENU_CANCEL);
        }
        break;
    case FLOW_RE_PRICE_SET_CONFIRM:
        movePriceSetConfirm();
        if (mInputEventId == INPUTEVENT_SMENU_DECIDE) {
            if (mpPopPriceSetting == nullptr) {
                mSMENUdecide = false;
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            }
        }
        break;
    case FLOW_GET_PRICEEDS_SUCCESS:
    case FLOW_GET_PRICEEDS_ERROR:
        moveMessage();
        break;
    case FLOW_EXHIBIT_AFTER_LIST_END:
        mpPopItemBox->setMouseTouchCtrl(true);
        break;
    case FLOW_ITEM_BUY_SUCCESS:
    case FLOW_ITEM_BUY_ERROR:
    case FLOW_EXHIBIT_SUCCESS:
    case FLOW_EXHIBIT_ERROR:
    case FLOW_CANCEL_EXHIBIT_SUCCESS:
    case FLOW_CANCEL_EXHIBIT_ERROR:
        moveAnnounce(false);
        break;
    case FLOW_EXHIBIT_CANNOT_SELECT:
        if (mTimer >= 0.0f) {
            mTimer -= sMain::getInstance()->getDeltaTime();
        } else {
            setInputEvent(INPUTEVENT_SMENU_DECIDE);
        }
        break;
    case FLOW_EXHIBIT_CANCEL_FAIL:
        moveAnnounce(true);
        break;
    case FLOW_DEAL_SHEET:
        if (mpDealSheet != nullptr) {
            if (mpDealSheet->isSMenuShortCut()) {
                setInputEvent(INPUT_EVENT_SHORTCUT);
            } else if (mpDealSheet->isCancel()) {
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
            } else if (mpDealSheet->isDecide()) {
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
            }
        }
        break;
    case FLOW_EXHIBIT_COMMAND_SELECT:
        updateSelectCommnad();
        if (mInputEventId == INPUTEVENT_SMENU_DECIDE) {
            if (mpPopPriceSetting != nullptr && mpDealSheet != nullptr) {
                s32 listNo = mpDealSheet->getSelectBazaarListIdx();
                if (listNo >= 0) {
                    sBazaarManager::cBazaarCharListData* pData = sBazaarManager::getInstance()->getBazaarCharListCtrl()->getBazaarCharListData(listNo);
                    if (pData != nullptr && pData->getItemParam() != nullptr) {
                        break;
                    }
                }
            }
            mSMENUdecide = false;
            setInputEvent(INPUTEVENT_SMENU_CANCEL);
        }
        break;
    default:
        break;
    }
}

__attribute__((weak)) void uGUIBazaar::setFlowId(u32 flowId) {
    DDON_STUB("uGUIBazaar::setFlowId")
    /* stub */
}

void uGUIBazaar::movePriceSetConfirm() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mResult == RESULT_EXIT) {
            if (mpGUISystemMsg->getChoicePos(-1) != 0) {
                setInputEvent(5u);
            } else {
                setInputEvent(4u);
            }
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->mEndType = 0;
                mpGUISystemMsg->end();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        }
    } else {
        setInputEvent(5u);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
    }
}

void uGUIBazaar::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() != 4) {
            if (getInputEvent() == 5) {
                eventCancel();
            }
        } else {
            eventDecide();
        }
    } else {
        if (getInputEvent() != 68) {
            if (getInputEvent() == 67) {
                eventCancel();
            } else {
                if (getInputEvent() == 66) {
                    eventDecide();
                }
            }
        } else {
            mIsShortCut = false;
            if (mFlowNow == 21) {
                mIsShortCut = true;
                if (mpDealSheet != nullptr) {
                    mpDealSheet->hide();
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIBazaar::eventDecide() {
    DDON_STUB("uGUIBazaar::eventDecide")
    /* stub */
}

void uGUIBazaar::eventCancel() {
    switch (mFlowNow - 2u) {
        case 0:
        {
            if (mpItemSearch != nullptr) {
                mpItemSearch->hide();
            }
            break;
        }
        case 1:
        {
            if (mpItemSearch != nullptr) {
                mpItemSearch->hide();
            }
            break;
        }
        case 2:
        {
            if (mpPopItemList != nullptr) {
                mpPopItemList->hide();
                if (mpHistory != nullptr) {
                    mpHistory->mItemNo = mSelectItemNo;
                    mpHistory->hide();
                }
            } else {
                if (mpHistory != nullptr) {
                    mpHistory->mItemNo = mSelectItemNo;
                    mpHistory->hide();
                }
            }
            break;
        }
        case 3:
        {
            if (mpPopBuy != nullptr) {
                mpPopBuy->hide();
            }
            break;
        }
        case 8:
        {
            if (mpTopSel != nullptr) {
                mpTopSel->hide();
            }
            break;
        }
        case 9:
        {
            if (mpPopItemBox != nullptr) {
                mpPopItemBox->kill();
                mpPopItemBox = nullptr;
            }
            break;
        }
        case 10:
        {
            if (mpPopPriceSetting != nullptr) {
                mpPopPriceSetting->hide();
                if (mpHistory != nullptr) {
                    mpHistory->hide();
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                } else {
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                }
            } else {
                if (mpHistory != nullptr) {
                    mpHistory->hide();
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                } else {
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                }
            }
            break;
        }
        case 11:
        {
            if (mpPopPriceSetting != nullptr) {
                mpPopPriceSetting->hide();
                if (mpHistory != nullptr) {
                    mpHistory->hide();
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                } else {
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                }
            } else {
                if (mpHistory != nullptr) {
                    mpHistory->hide();
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                } else {
                    if (mpPopItemBox != nullptr) {
                        mpPopItemBox->setDetailVisible(true);
                        mpPopItemBox->setMouseTouchCtrl(true);
                    }
                }
            }
            break;
        }
        case 14:
        {
            if (mpPopItemBox != nullptr) {
                mpPopItemBox->refresh();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            }
            break;
        }
        case 15:
        {
            if (mpPopItemBox != nullptr) {
                mpPopItemBox->refresh();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            }
            break;
        }
        case 18:
        {
            if (mpPopItemBox != nullptr) {
                mpPopItemBox->kill();
                mpPopItemBox = nullptr;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            }
            break;
        }
        case 19:
        {
            if (mpDealSheet != nullptr) {
                mpDealSheet->hide();
            }
            break;
        }
        case 22:
        {
            if (mpDealSheet != nullptr) {
                mpDealSheet->begin();
            }
            break;
        }
        case 23:
        {
            if (mpDealSheet != nullptr) {
                mpDealSheet->begin();
            }
            break;
        }
        case 24:
        {
            if (mpDealSheet != nullptr) {
                mpDealSheet->begin();
            }
            break;
        }
        case 26:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            break;
        }
        case 27:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaar::updateMove);
            break;
        }
        case 29:
        {
            if (mpDealSheet != nullptr) {
                mpDealSheet->begin();
            }
            break;
        }
        case 30:
        {
            if (mpDealSheet != nullptr) {
                mpDealSheet->begin();
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIBazaar::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    setInstanceScale(mpInstNullBase, fScaleRate);
    if (mpPopCmd != nullptr) {
        MtVector3 posOfs;
        posOfs.x = mCmdOfs.x * fScaleRate;
        posOfs.y = (mCmdOfs.y + (getDealSheetHSize() * getDealSheetSelectNo())) * fScaleRate;
        posOfs.z = mCmdOfs.z * fScaleRate;
        mpPopCmd->setPosReserve(posOfs);
    }
}

void uGUIBazaar::updateMove() {
    if (mInvocationTimer > 0.0f) {
        mInvocationTimer = mInvocationTimer - mDeltaTime;
        if (0.0f >= mInvocationTimer) {
            mInvocationTimer = 0.0f;
            mDetectionTimer = 0.0f;
            mDetectionCount = 0;
        }
    } else {
        if (mDetectionTimer > 0.0f) {
            mDetectionTimer = mDetectionTimer - mDeltaTime;
            if (0.0f >= mDetectionTimer) {
                mDetectionTimer = 0.0f;
                mDetectionCount = 0;
            }
        }
    }
}

void uGUIBazaar::kill() {
    if (mpTopSel != nullptr) {
        mpTopSel->kill();
        mpTopSel = nullptr;
    }
    if (mpItemSearch != nullptr) {
        mpItemSearch->kill();
        mpItemSearch = nullptr;
    }
    if (mpDealSheet != nullptr) {
        mpDealSheet->kill();
        mpDealSheet = nullptr;
    }
    if (mpInfo != nullptr) {
        mpInfo->kill();
        mpInfo = nullptr;
    }
    if (mpPopItemList != nullptr) {
        mpPopItemList->kill();
        mpPopItemList = nullptr;
    }
    if (mpPopPriceSetting != nullptr) {
        mpPopPriceSetting->kill();
        mpPopPriceSetting = nullptr;
    }
    if (mpPopItemBox != nullptr) {
        mpPopItemBox->kill();
        mpPopItemBox = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpPopCmd != nullptr) {
        mpPopCmd->kill();
        mpPopCmd = nullptr;
    }
    if (mpAnnounce != nullptr) {
        mpAnnounce->kill();
        mpAnnounce = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIBazaar::updatePtr() {
    if (mpTopSel != nullptr) {
        if (!mpTopSel->cUnit::isEnable()) {
            mpTopSel = nullptr;
        }
    }
    if (mpItemSearch != nullptr) {
        if (!mpItemSearch->isEnable()) {
            mpItemSearch = nullptr;
        }
    }
    if (mpDealSheet != nullptr) {
        if (!mpDealSheet->isEnable()) {
            mpDealSheet = nullptr;
        }
    }
    if (mpInfo != nullptr) {
        if (!mpInfo->isEnable()) {
            mpInfo = nullptr;
        }
    }
    if (mpPopItemList != nullptr) {
        if (!mpPopItemList->isEnable()) {
            mpPopItemList = nullptr;
        }
    }
    if (mpPopPriceSetting != nullptr) {
        if (!mpPopPriceSetting->isEnable()) {
            mpPopPriceSetting = nullptr;
        }
    }
    if (mpPopCmd != nullptr) {
        if (!mpPopCmd->isEnable()) {
            mpPopCmd = nullptr;
        }
    }
    if (mpAnnounce != nullptr) {
        if (!mpAnnounce->isEnable()) {
            mpAnnounce = nullptr;
        }
    }
}

void uGUIBazaar::move() {
    this->uGUIBase::move();
    if (!mIsEndLoadResource) {
        return;
    }
    if (mFlowNow != 1) {
        return;
    }
    dispCheckBazaarIcon(false);
}

void uGUIBazaar::dispCheckBazaarIcon(bool isUpdate) {
    sBazaarManager::cBazaarCharListCtrl* pCtrl = sBazaarManager::getInstance()->getBazaarCharListCtrl();
    if (pCtrl->isUpdate() || isUpdate) {
        bool isTimeOver = false;
        bool isProceeds = false;
        for (u32 i = 0; i < pCtrl->mData.length(); i++) {
            sBazaarManager::cBazaarCharListData* pData = pCtrl->getBazaarCharListData(i);
            if (pData != nullptr) {
                u8 state = pData->mState;
                if (state == sBazaarManager::cBazaarCharListData::STATE_TIMEOVER) {
                    isTimeOver = true;
                } else if (state == sBazaarManager::cBazaarCharListData::STATE_PROCEEDS) {
                    isProceeds = true;
                }
            }
        }
        for (u32 i = 0; i < 2; i++) {
            if (isProceeds) {
                mpTopSel->setBazaarIcon(i, 1);
                isProceeds = false;
            } else if (isTimeOver) {
                mpTopSel->setBazaarIcon(i, 2);
                isTimeOver = false;
            } else {
                mpTopSel->setBazaarIcon(i, 0);
            }
        }
    }
}

void uGUIBazaar::setBazaar2TopSel() {
    const nCharacterData::ITEM_BAG_TYPE tbl[3] = {
        nCharacterData::ITEM_BAG_TYPE_STORAGE,
        nCharacterData::ITEM_BAG_TYPE_EX_STORAGE,
        nCharacterData::ITEM_BAG_TYPE_PL,
    };
    const u32 tbl2[2] = {
        uGUIPopTopSel::BAZAAR_2_STORAGE,
        uGUIPopTopSel::BAZAAR_2_BAG,
    };
    if (mpTopSel != nullptr) {
        mpTopSel->setMode(uGUIPopTopSel::MODE_BAZAAR_2);
        sBazaarManager::cBazaarCharListCtrl* pCtrl = sBazaarManager::getInstance()->getBazaarCharListCtrl();
        u32 slotNum = pCtrl->getItemSlot();
        mpTopSel->setCmnNumeratorNum(slotNum);
        mpTopSel->setCmnDenominatorNum(sBazaarManager::getInstance()->getBazaarCharListCtrl()->getPossibleNum());
        bool isEnableStorage[2] = { false, false };
        u32 storageMsg[2] = { 86, 86 };
        if (slotNum != 0) {
            bool storageEnable[nCharacterData::ITEM_BAG_TYPE_MAX];
            for (u32 storageType = 0; storageType < 3; storageType++) {
                bool isEnable = false;
                sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(tbl[storageType]);
                if (pBag != nullptr) {
                    isEnable = pBag->isBazaarExhibitItem();
                }
                storageEnable[tbl[storageType]] = isEnable;
            }
            storageMsg[0] = 90;
            storageMsg[1] = 90;
            if (storageEnable[nCharacterData::ITEM_BAG_TYPE_STORAGE] || storageEnable[nCharacterData::ITEM_BAG_TYPE_EX_STORAGE]) {
                isEnableStorage[0] = true;
            }
            if (storageEnable[nCharacterData::ITEM_BAG_TYPE_PL]) {
                isEnableStorage[1] = true;
            }
        }
        for (u32 i = 0; i < 2; i++) {
            mpTopSel->setEnable(tbl2[i], isEnableStorage[i]);
            if (!isEnableStorage[i]) {
                mpTopSel->setEnableMsg(tbl2[i], getMsg(storageMsg[i]), 0, nullptr, nullptr);
            }
        }
        mpTopSel->begin();
    }
}

void uGUIBazaar::createBuyConfirm() {
    s32 listNum = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.mLength;
    s32 selectNo = sBazaarManager::getInstance()->mItemInfoCtrl.getSelectNo();
    if (listNum > 0) {
        if (selectNo < listNum) {
            sBazaarManager::cBazaarItemInfoData* pData = static_cast<sBazaarManager::cBazaarItemInfoData*>(sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.mpArray[static_cast<unsigned int>(selectNo)]);
            if (pData != nullptr) {
                if (pData->mpItemParam != nullptr) {
                    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                    if ((mpGUISystemMsg = t0) != nullptr) {
                        rItemList::rItemParam* prItemParam = pData->getItemParam();
                        if (prItemParam != nullptr) {
                            t0->setMsgAnalyzerWork(0u, static_cast<s32>(prItemParam->getItemId()));
                            mpGUISystemMsg->setMsgAnalyzerWork(1u, pData->mNum);
                            mpGUISystemMsg->setMsgAnalyzerWork(2u, static_cast<s32>(pData->mNum * pData->mPrice));
                            MT_CTSTR pStr = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u);
                            MT_CTSTR pYes = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                            MT_CTSTR pNo = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
                            uGUISystemMsg* pGUI = mpGUISystemMsg;
                            pGUI->setText(pStr, -1);
                            if (pYes != nullptr) {
                                pGUI->addChoiceInfo(pYes, 0u, nHuman::JOB_ID_NONE, -1, true);
                                if (pNo != nullptr) {
                                    pGUI->addChoiceInfo(pNo, 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpGUISystemMsg->mMode = 2;
                                    mpGUISystemMsg->setDefaultChoicePos(0, -1);
                                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                                    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                    f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                    f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                    mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                    mpGUISystemMsg->mPos.y = t1;
                                    mpGUISystemMsg->mPos.z = t2;
                                    mpGUISystemMsg->mPos.pad_ = 0.0f;
                                    sUnit* t3 = sUnit::getInstance();
                                    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                } else {
                                    mpGUISystemMsg->mMode = 2;
                                    mpGUISystemMsg->setDefaultChoicePos(0, -1);
                                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                                    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                    f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                    f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                    mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                    mpGUISystemMsg->mPos.y = t1;
                                    mpGUISystemMsg->mPos.z = t2;
                                    mpGUISystemMsg->mPos.pad_ = 0.0f;
                                    sUnit* t3 = sUnit::getInstance();
                                    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                }
                            } else {
                                mpGUISystemMsg->mMode = 2;
                                mpGUISystemMsg->setDefaultChoicePos(0, -1);
                                mpGUISystemMsg->setCancelChoicePos(1, -1);
                                mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                mpGUISystemMsg->mPos.y = t1;
                                mpGUISystemMsg->mPos.z = t2;
                                mpGUISystemMsg->mPos.pad_ = 0.0f;
                                sUnit* t3 = sUnit::getInstance();
                                t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            }
                        }
                    }
                }
            }
        }
    }
}

void uGUIBazaar::createCaution() {
    uGUISystemMsg* pGUI = new (16u) uGUISystemMsg(0u, 0u, false);
    mpGUISystemMsg = pGUI;
    if (pGUI != nullptr) {
        pGUI->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 94u), -1);
    
        const cGUIInstNull* t1 = static_cast<const cGUIInstNull*>(mpInstSystemMsg);
        MtVector3 pos{t1->getPositionX(), t1->getPositionY(), t1->getPositionZ()};
        mpGUISystemMsg->mPos = pos;
    
        sUnit* t2 = sUnit::getInstance();
        t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(mMoveLine)), mpGUISystemMsg, getUnitGroup());
    }
}

void uGUIBazaar::createItemBox() {
    if (mpPopItemBox != nullptr) {
        mpPopItemBox->setFocus(true);
        mpPopItemBox->setCancel(false);
        mpPopItemBox->setDecide(false);
    } else if (mpTopSel != nullptr) {
        u32 select = mpTopSel->getSelectPos();
        if (select == uGUIPopTopSel::BAZAAR_2_BAG) {
            mpPopItemBox = new (16u) uGUIBazaarItem;
        } else {
            mpPopItemBox = new (16u) uGUIBazaarStorage;
        }
        if (mpPopItemBox != nullptr) {
            if (mpTopSel != nullptr) {
                u32 select = mpTopSel->getSelectPos();
                nCharacterData::ITEM_BAG_TYPE bagType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
                if (select == uGUIPopTopSel::BAZAAR_2_BAG) {
                    bagType = nCharacterData::ITEM_BAG_TYPE_PL;
                }
                mpPopItemBox->setStorageType(bagType);
            }
            MtVector4 pos = getInstancePositionRoot(mpInstItemBox, nullptr);
                    mpPopItemBox->setPos(MtVector3(pos.x, pos.y, pos.z));
            pos = getInstancePositionRoot(mpInstItemDetail, nullptr);
            MtVector3 detailPos;
            detailPos.x = pos.x;
            detailPos.y = pos.y;
            detailPos.z = pos.z;
            mpPopItemBox->setDetailPos(detailPos);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopItemBox, getUnitGroup());
        }
    }
}

void uGUIBazaar::createPriceSetConfirm() {
    if (mpPopPriceSetting == nullptr) {
        return;
    }
    u32 itemNo = mpPopPriceSetting->getItemNo();
    if (itemNo == 0) {
        return;
    }
    s32 itemNum = mpPopPriceSetting->getItemNum();
    if (itemNum > 0) {
        s32 itemPrice = mpPopPriceSetting->getItemPrice();
        if ((mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false)) != nullptr) {
            rItemList::rItemParam* prItemParam = sItemManager::getInstance()->getItemParam(itemNo);
            if (prItemParam != nullptr) {
                prItemParam->getItemName();
                mpGUISystemMsg->setMsgAnalyzerWork(0u, static_cast<s32>(itemNo));
                mpGUISystemMsg->setMsgAnalyzerWork(1u, itemNum);
                mpGUISystemMsg->setMsgAnalyzerWork(2u, itemNum * itemPrice);
                mpGUISystemMsg->setMsgAnalyzerWork(3u, 5);
                mpGUISystemMsg->setMsgAnalyzerWork(4u, static_cast<s32>(static_cast<unsigned int>((itemNum * itemPrice) * 5) / 100));
                MT_CTSTR pStr = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 59u);
                MT_CTSTR pYes = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                MT_CTSTR pNo = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
                uGUISystemMsg* pGUI = mpGUISystemMsg;
                pGUI->setText(pStr, -1);
                if (pYes != nullptr) {
                    pGUI->addChoiceInfo(pYes, 0u, nHuman::JOB_ID_NONE, -1, true);
                    if (pNo != nullptr) {
                        pGUI->addChoiceInfo(pNo, 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpGUISystemMsg->mMode = 2;
                        mpGUISystemMsg->setDefaultChoicePos(0, -1);
                        mpGUISystemMsg->setCancelChoicePos(1, -1);
                        mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                        f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                        f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                        mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                        mpGUISystemMsg->mPos.y = t1;
                        mpGUISystemMsg->mPos.z = t2;
                        mpGUISystemMsg->mPos.pad_ = 0.0f;
                        sUnit* t3 = sUnit::getInstance();
                        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                    } else {
                        mpGUISystemMsg->mMode = 2;
                        mpGUISystemMsg->setDefaultChoicePos(0, -1);
                        mpGUISystemMsg->setCancelChoicePos(1, -1);
                        mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                        f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                        f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                        mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                        mpGUISystemMsg->mPos.y = t1;
                        mpGUISystemMsg->mPos.z = t2;
                        mpGUISystemMsg->mPos.pad_ = 0.0f;
                        sUnit* t3 = sUnit::getInstance();
                        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                    }
                } else {
                    mpGUISystemMsg->mMode = 2;
                    mpGUISystemMsg->setDefaultChoicePos(0, -1);
                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                    f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                    f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                    mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                    mpGUISystemMsg->mPos.y = t1;
                    mpGUISystemMsg->mPos.z = t2;
                    mpGUISystemMsg->mPos.pad_ = 0.0f;
                    sUnit* t3 = sUnit::getInstance();
                    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                }
            }
        }
    }
}

void uGUIBazaar::createExhibitCancelConfirm() {
    if (mpDealSheet != nullptr) {
        s32 listNo = mpDealSheet->getSelectBazaarListIdx();
        if (listNo > -1) {
            sBazaarManager::cBazaarCharListData* pData = sBazaarManager::getInstance()->mCharInfoCtrl.getBazaarCharListData(static_cast<u32>(listNo));
            if (pData != nullptr) {
                u32 itemNo = pData->getItemId();
                if (itemNo != 0) {
                    if (isBoxFull(itemNo, pData->mNum)) {
                        if ((mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false)) != nullptr) {
                            rItemList::rItemParam* prItemParam = sItemManager::getInstance()->getItemParam(itemNo);
                            if (prItemParam != nullptr) {
                                prItemParam->getItemName();
                                mpGUISystemMsg->setMsgAnalyzerWork(0u, static_cast<s32>(itemNo));
                                mpGUISystemMsg->setMsgAnalyzerWork(1u, pData->mNum);
                                mpGUISystemMsg->setMsgAnalyzerWork(2u, static_cast<s32>(pData->getPrice()));
                                MT_CTSTR pStr = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 74u);
                                MT_CTSTR pYes = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                                MT_CTSTR pNo = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
                                uGUISystemMsg* pGUI = mpGUISystemMsg;
                                pGUI->setText(pStr, -1);
                                if (pYes != nullptr) {
                                    pGUI->addChoiceInfo(pYes, 0u, nHuman::JOB_ID_NONE, -1, true);
                                    if (pNo != nullptr) {
                                        pGUI->addChoiceInfo(pNo, 0u, nHuman::JOB_ID_NONE, -1, true);
                                        mpGUISystemMsg->mMode = 2;
                                        mpGUISystemMsg->setDefaultChoicePos(1, -1);
                                        mpGUISystemMsg->setCancelChoicePos(1, -1);
                                        mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                        f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                        f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                        mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                        mpGUISystemMsg->mPos.y = t1;
                                        mpGUISystemMsg->mPos.z = t2;
                                        mpGUISystemMsg->mPos.pad_ = 0.0f;
                                        sUnit* t3 = sUnit::getInstance();
                                        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                    } else {
                                        mpGUISystemMsg->mMode = 2;
                                        mpGUISystemMsg->setDefaultChoicePos(1, -1);
                                        mpGUISystemMsg->setCancelChoicePos(1, -1);
                                        mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                        f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                        f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                        mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                        mpGUISystemMsg->mPos.y = t1;
                                        mpGUISystemMsg->mPos.z = t2;
                                        mpGUISystemMsg->mPos.pad_ = 0.0f;
                                        sUnit* t3 = sUnit::getInstance();
                                        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                    }
                                } else {
                                    mpGUISystemMsg->mMode = 2;
                                    mpGUISystemMsg->setDefaultChoicePos(1, -1);
                                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                                    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                    f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                    f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                    mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                    mpGUISystemMsg->mPos.y = t1;
                                    mpGUISystemMsg->mPos.z = t2;
                                    mpGUISystemMsg->mPos.pad_ = 0.0f;
                                    sUnit* t3 = sUnit::getInstance();
                                    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                }
                            } else {
                                setInputEvent(67u);
                            }
                        } else {
                            setInputEvent(67u);
                        }
                    } else {
                        MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 88u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(t4, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        setFlowId(25u);
                        setInputEvent(67u);
                    }
                } else {
                    setInputEvent(67u);
                }
            } else {
                setInputEvent(67u);
            }
        } else {
            setInputEvent(67u);
        }
    } else {
        setInputEvent(67u);
    }
}

void uGUIBazaar::createExhibitCancelAnnounce(bool isSuccess) {
    s32 listNo = mpDealSheet->getSelectBazaarListIdx();
    if (listNo > -1) {
        sBazaarManager::cBazaarCharListData* pData = sBazaarManager::getInstance()->mCharInfoCtrl.getBazaarCharListData(static_cast<u32>(listNo));
        if (pData != nullptr) {
            u32 itemNo = pData->getItemId();
            if (itemNo != 0) {
                rItemList::rItemParam* prItemParam = sItemManager::getInstance()->getItemParam(itemNo);
                if (prItemParam != nullptr) {
                    if (isSuccess) {
                        MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 75u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(t0, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), itemNo, 0u, true);
                    } else {
                        MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 84u);
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(t1, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), itemNo, 0u, true);
                    }
                }
            }
        }
    }
}

void uGUIBazaar::createReExhibitConfirm() {
    if (mpDealSheet != nullptr) {
        s32 listNo = mpDealSheet->getSelectBazaarListIdx();
        if (listNo > -1) {
            sBazaarManager::cBazaarCharListData* pData = sBazaarManager::getInstance()->mCharInfoCtrl.getBazaarCharListData(static_cast<u32>(listNo));
            if (pData != nullptr) {
                u32 itemNo = pData->getItemId();
                if (itemNo != 0) {
                    s32 itemPrice = mpPopPriceSetting->getItemPrice();
                    s32 itemNum = mpPopPriceSetting->getItemNum();
                    if ((mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false)) != nullptr) {
                        rItemList::rItemParam* prItemParam = sItemManager::getInstance()->getItemParam(itemNo);
                        if (prItemParam != nullptr) {
                            prItemParam->getItemName();
                            mpGUISystemMsg->setMsgAnalyzerWork(0u, static_cast<s32>(itemNo));
                            mpGUISystemMsg->setMsgAnalyzerWork(1u, itemNum);
                            mpGUISystemMsg->setMsgAnalyzerWork(2u, itemPrice * itemNum);
                            mpGUISystemMsg->setMsgAnalyzerWork(3u, 5);
                            mpGUISystemMsg->setMsgAnalyzerWork(4u, static_cast<s32>(static_cast<unsigned int>((itemPrice * itemNum) * 5) / 100));
                            MT_CTSTR pStr = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 77u);
                            MT_CTSTR pYes = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                            MT_CTSTR pNo = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
                            uGUISystemMsg* pGUI = mpGUISystemMsg;
                            pGUI->setText(pStr, -1);
                            if (pYes != nullptr) {
                                pGUI->addChoiceInfo(pYes, 0u, nHuman::JOB_ID_NONE, -1, true);
                                if (pNo != nullptr) {
                                    pGUI->addChoiceInfo(pNo, 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpGUISystemMsg->mMode = 2;
                                    mpGUISystemMsg->setDefaultChoicePos(1, -1);
                                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                                    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                    f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                    f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                    mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                    mpGUISystemMsg->mPos.y = t1;
                                    mpGUISystemMsg->mPos.z = t2;
                                    mpGUISystemMsg->mPos.pad_ = 0.0f;
                                    sUnit* t3 = sUnit::getInstance();
                                    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                } else {
                                    mpGUISystemMsg->mMode = 2;
                                    mpGUISystemMsg->setDefaultChoicePos(1, -1);
                                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                                    mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                    f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                    f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                    mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                    mpGUISystemMsg->mPos.y = t1;
                                    mpGUISystemMsg->mPos.z = t2;
                                    mpGUISystemMsg->mPos.pad_ = 0.0f;
                                    sUnit* t3 = sUnit::getInstance();
                                    t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                                }
                            } else {
                                mpGUISystemMsg->mMode = 2;
                                mpGUISystemMsg->setDefaultChoicePos(1, -1);
                                mpGUISystemMsg->setCancelChoicePos(1, -1);
                                mpGUISystemMsg->mMsgAnalyzeAutoClear = false;
                                f32 t1 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.y;
                                f32 t2 = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.z;
                                mpGUISystemMsg->mPos.x = static_cast<cGUIInstNull*>(mpInstSystemMsg)->mPosition.x;
                                mpGUISystemMsg->mPos.y = t1;
                                mpGUISystemMsg->mPos.z = t2;
                                mpGUISystemMsg->mPos.pad_ = 0.0f;
                                sUnit* t3 = sUnit::getInstance();
                                t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                            }
                        } else {
                            setInputEvent(67u);
                        }
                    } else {
                        setInputEvent(67u);
                    }
                } else {
                    setInputEvent(67u);
                }
            } else {
                setInputEvent(67u);
            }
        } else {
            setInputEvent(67u);
        }
    } else {
        setInputEvent(67u);
    }
}

static auto ddon_emit_0x01adfa50 __attribute__((used)) = &uGUIBazaar::callbackCmd00;

static auto ddon_emit_0x01adfa60 __attribute__((used)) = &uGUIBazaar::callbackCmd01;

static auto ddon_emit_0x01adfa70 __attribute__((used)) = &uGUIBazaar::callbackCmdCancel;

bool uGUIBazaar::isBoxFull(u32 itemNo, u32 Num) {
    bool isEmpty = false;
    MtTypedArray<sItemManager::cItemList> list00;
    MtTypedArray<sItemManager::cItemList> list01;
    list00.setAutoDelete(true);
    list01.setAutoDelete(true);
    sItemManager::cItemList* pItem = new (16u) sItemManager::cItemList();
    if (pItem != nullptr) {
        pItem->setItemNo(itemNo);
        pItem->setItemNum(Num);
        list00.add(pItem);
    }
    isEmpty = sItemManager::getInstance()->isEmptyItemAdd(nCharacterData::ITEM_BAG_TYPE_STORAGE, list00, list01);
    return isEmpty;
}

s32 uGUIBazaar::getSMenuCursorY() {
    switch (mFlowNow) {
    case 1:
        switch (getTopMenuPos()) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        default:
            break;
        }
        break;
    case 21:
        if (getDealSheetSelectTag() == 10) {
            return 0;
        }
        return getDealSheetSelectTag() + 1;
    case 23:
        switch (getDealSheetCommandSelNo()) {
        case 1:
            return 51;
        case 2:
            return 60;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return DISABLE_IDX;
}

const MtDTI& uGUIBazaar::getDTI() const {
    return uGUIBazaar::DTI;
}

