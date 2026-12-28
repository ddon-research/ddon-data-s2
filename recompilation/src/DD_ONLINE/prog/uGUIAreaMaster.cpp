// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIAreaMaster.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/UserSession/S2C.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rAreaMasterSpotData.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMarker.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGiveAndTake.h"
#include "uGUIMap.h"
#include "uGUIMapMini.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopTopSel.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIAreaMaster::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster;
}

void* uGUIAreaMaster::operator new(size_t sz, u32 align) {
    return uGUIAreaMaster::getAllocator()->memAlloc(sz, align, uGUIAreaMaster::DTI.getID());
}

MtObject* uGUIAreaMaster::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cListItem;
}

MtObject* uGUIAreaMaster::cPawnListItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cPawnListItem;
}

MtObject* uGUIAreaMaster::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cListInfo;
}

MtObject* uGUIAreaMaster::cPointItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cPointItem;
}

MtObject* uGUIAreaMaster::cPointInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cPointInfo;
}

MtObject* uGUIAreaMaster::cDetailInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cDetailInfo;
}

MtObject* uGUIAreaMaster::cSuppliesHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesHeaderItem;
}

MtObject* uGUIAreaMaster::cSuppliesHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesHeaderInfo;
}

MtObject* uGUIAreaMaster::cSuppliesItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesItem;
}

MtObject* uGUIAreaMaster::cSuppliesInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesInfo;
}

uGUIAreaMaster::cSpotTexLoader::~cSpotTexLoader() {
}

uGUIAreaMaster::uGUIAreaMaster() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpGMDQuestRes(nullptr), mpGMDRankRes(nullptr), mpGMDSpotNameRes(nullptr), mpGMDSpotInfoRes(nullptr), mpGMDSpotCategory(nullptr), mpSeRes(nullptr), mpRankRes(nullptr), mpSpotRes(nullptr), mpSpotDetailRes(nullptr), mpInstNull(nullptr), mMode(MODE_NORMAL), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mFlowIdBack(FLOW_NONE), mSubFlowId(FLOW_NONE), mRequestFlag(0u), mAreaId(0u), mScheduleId(nQuest::INVALID_SCHEDULE_ID), mSuppliesTalkNo(-1), mDrawItemId(0u), mSelectItemId(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpMapCtrl(nullptr), mpInfoLRCtrl(nullptr), mpTabCtrl(nullptr), mMiniMapPos(0.0f), mPos2CenterMapOld(0.0f, 0.0f), mpGUIPopTopSel(nullptr), mpGUIGiveAndTake(nullptr), mpGUISystemMsg(nullptr), mpGUIMap(nullptr), mpGUILargeMap(nullptr), mpGUIPopDetail(nullptr), mIsInit(false), mIsCreateList(false), mIsPawnExpeditionSally(false), mIsPawnExpeditionReqSuccess(true), mIsPawnExpeditionUseGP(false) {
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIAreaMaster"), 0u, false);
    if (sQuestManagerExt::getInstance() != nullptr) {
        mAreaId = sQuestManagerExt::getInstance()->getAreaId();
    }
}

uGUIAreaMaster::~uGUIAreaMaster() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(nullptr);
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setQuestFocus(0, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPosFocusEnable(false, false);
    if (mpGMDQuestRes != nullptr) {
        mpGMDQuestRes->release();
        mpGMDQuestRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpRankRes != nullptr) {
        mpRankRes->release();
        mpRankRes = nullptr;
    }
    if (mpSpotDetailRes != nullptr) {
        mpSpotDetailRes->release();
        mpSpotDetailRes = nullptr;
    }
    if (mpSpotRes != nullptr) {
        mpSpotRes->release();
        mpSpotRes = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGMDRankRes != nullptr) {
        mpGMDRankRes->release();
        mpGMDRankRes = nullptr;
    }
    if (mpGMDSpotCategory != nullptr) {
        mpGMDSpotCategory->release();
        mpGMDSpotCategory = nullptr;
    }
    if (mpGMDSpotInfoRes != nullptr) {
        mpGMDSpotInfoRes->release();
        mpGMDSpotInfoRes = nullptr;
    }
    if (mpGMDSpotNameRes != nullptr) {
        mpGMDSpotNameRes->release();
        mpGMDSpotNameRes = nullptr;
    }
}

void uGUIAreaMaster::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIAreaMaster::loadResource() {
    if (mpGUIRes == nullptr && (mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_AREAMASTER_GUI"), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0x57F5E9F9))) == nullptr) {
        return false;
    }
    if (mpGMDQuestRes == nullptr && (mpGMDQuestRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_QUEST_RES_GMD"), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
        return false;
    }
    if (mpGMDRes == nullptr && (mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_GMD"), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
        return false;
    }
    loadGMD("RES_ID_PAWN_EXPEDITION_GMD", 0);
    MtStringEx<128> searchId;
    if (mpRankRes == nullptr) {
        searchId.format("RES_ID_AM_RANK_%02d_AMR", mAreaId);
        if (mpRankRes == nullptr && (mpRankRes = static_cast<rAreaMasterRankData*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(searchId), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
            return false;
        }
    }
    if (mpSpotDetailRes == nullptr) {
        searchId.format("RES_ID_AM_SPOT_DETAIL_%02d_AMSD", mAreaId);
        if (mpSpotDetailRes == nullptr && (mpSpotDetailRes = static_cast<rAreaMasterSpotDetailData*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(searchId), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
            return false;
        }
    }
    if (mpSpotRes == nullptr) {
        searchId.format("RES_ID_AM_SPOT_%02d_AMS", mAreaId);
        if (mpSpotRes == nullptr && (mpSpotRes = static_cast<rAreaMasterSpotData*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(searchId), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
            return false;
        }
    }
    if (mpSeRes == nullptr && (mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_ID_MASTER_SRQR"), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
        return false;
    }
    if (mpGMDRankRes == nullptr) {
        searchId.format("RES_ID_AREA%d_RANK_REWARD_GMD", mAreaId);
        if (mpGMDRankRes == nullptr && (mpGMDRankRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(searchId), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
            return false;
        }
    }
    if (mpGMDSpotCategory == nullptr && (mpGMDSpotCategory = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId("RES_ID_SPOT_CATEGORY_GMD"), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
        return false;
    }
    if (mpGMDSpotInfoRes == nullptr) {
        searchId.format("RES_ID_AREA%d_SPOT_INFO_GMD", mAreaId);
        if (mpGMDSpotInfoRes == nullptr && (mpGMDSpotInfoRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(searchId), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
            return false;
        }
    }
    if (mpGMDSpotNameRes == nullptr) {
        searchId.format("RES_ID_AREA%d_SPOT_NAME_GMD", mAreaId);
        if (mpGMDSpotNameRes == nullptr && (mpGMDSpotNameRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0), rArchiveListArray::convSearchId(searchId), sResource::MODE_BLOCKING | sResource::MODE_NOLOAD, 0))) == nullptr) {
            return false;
        }
    }
    return true;
}

void uGUIAreaMaster::kill() {
    if (mpGUIPopTopSel != nullptr) {
        mpGUIPopTopSel->kill();
        mpGUIPopTopSel = nullptr;
    }
    if (mpGUIGiveAndTake != nullptr) {
        mpGUIGiveAndTake->kill();
        mpGUIGiveAndTake = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIMap != nullptr) {
        mpGUIMap->kill();
        mpGUIMap = nullptr;
    }
    if (mpGUILargeMap != nullptr) {
        mpGUILargeMap->kill();
        mpGUILargeMap = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    this->uGUIBase::kill();
}

void uGUIAreaMaster::move() {
    this->uGUIBase::move();
}

void uGUIAreaMaster::updatePtr() {
    if (mpGUIPopTopSel != nullptr) {
        if (!mpGUIPopTopSel->cUnit::isEnable()) {
            mpGUIPopTopSel = nullptr;
        }
    }
    if (mpGUIGiveAndTake != nullptr) {
        if (!mpGUIGiveAndTake->isEnable()) {
            mpGUIGiveAndTake = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIMap != nullptr) {
        if (!mpGUIMap->isEnable()) {
            mpGUIMap = nullptr;
        }
    }
    if (mpGUILargeMap != nullptr) {
        if (!mpGUILargeMap->isEnable()) {
            mpGUILargeMap = nullptr;
        }
    }
    if (mpGUIPopDetail != nullptr) {
        if (!mpGUIPopDetail->isEnable()) {
            mpGUIPopDetail = nullptr;
        }
    }
}

void uGUIAreaMaster::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    setInstanceScale(mpInstNullBase, fScaleRate);
    const MtSize screen = sRender::getInstance()->getScreenSize();
    const MtVector2 offset = getInstanceScreenPos(mMap.mpInstNullMiniMapOffset, getPos());
    const f32 pos_x = offset.x - screen.w + 220.0f * fScaleRate;
    mMiniMapPos.x = pos_x + 92.0f * fScaleRate;
    mMiniMapPos.y = offset.y + -16.0f * fScaleRate;
    cGUIUtility::setPosX(mMap.mpInstNull, pos_x / fScaleRate);
    if (mpGUIPopDetail != nullptr) {
        const MtVector2 pos = getInstanceScreenPos(getInstance(213, false), getPos());
        mpGUIPopDetail->setPos(MtVector3(pos.x, pos.y, 0.0f));
    }
    if (mpGUIMap != nullptr && mMap.mIsDrawMap) {
        mpGUIMap->setPos(mMiniMapPos);
    }
}

__attribute__((weak)) void uGUIAreaMaster::setup() {
    DDON_STUB("uGUIAreaMaster::setup")
    /* stub */
}

u32 uGUIAreaMaster::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) void uGUIAreaMaster::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIAreaMaster::setupListItem")
    /* stub */
}

void uGUIAreaMaster::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    switch (pItemBase->mItemType) {
        case 0:
        {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
            pItemBase->mpInstFocus = nullptr;
            cListItem* pItem = static_cast<cListItem*>(pItemBase);
            setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstAnimQuest), false);
            setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstAnimPrice), false);
            setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstAnimSpot), false);
            setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstAnimSpotIcon), false);
            setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstAnimDoor), false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgQuestTitle), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgQuestLv), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgQuestLvVal), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgSpotTitle), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgSpotLv), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgSpotLvVal), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgIR), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgIRVal), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPrice), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPriceUnit), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgBought), "", 0u, false);
            break;
        }
        case 1:
        {
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
            cPawnListItem* pItem = static_cast<cPawnListItem*>(pItemBase);
            if (pItem->mpInstAnimHotIcon != nullptr) {
                pItem->mpInstAnimHotIcon->cGUIInstance::setVisible(false);
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
            } else {
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
            }
            break;
        }
        case 2:
        {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
            cPointItem* pItem = static_cast<cPointItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgRank), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgRankVal), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgText), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPt), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPtVal), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTest), "", 0u, false);
            if (pItem->mQuestIcon.::uGUIBase::cSupportInstAnim::mpInstance != nullptr) {
                pItem->mQuestIcon.::uGUIBase::cSupportInstAnim::mpInstance->cGUIInstance::setVisible(false);
            }
            break;
        }
        case 3:
        {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
            cSuppliesHeaderItem* pItem = static_cast<cSuppliesHeaderItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
            break;
        }
        case 4:
        {
            setInstanceExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
            cSuppliesItem* pItem = static_cast<cSuppliesItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
            pItem->mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIAreaMaster::setupDetailItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cDetailInfo* pInfo = static_cast<cDetailInfo*>(pInfoBase);
    pItemBase->mpObjPointerTarget = pInfo->mpObjPointerTarget;
    pItemBase->mpInstPointerTarget = pInfo->mpInstPointerTarget;
}

void uGUIAreaMaster::hideDetailItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

u32 uGUIAreaMaster::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        switch (mFlowId - 3u) {
            case 0:
            {
                msg->changeSE = 4;
                setInputEvent(66u);
                return 1;
            }
            case 2:
            {
                if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                    cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
                    if (pInfo != nullptr) {
                        if (pInfo->::uGUIBase::cScrollListInfoBase::mItemType <= 1) {
                            if (!pInfo->mIsBought) {
                                if (mQuestInfo.mScrollCtrl.getCtrl() != nullptr) {
                                    if (mQuestInfo.mScrollCtrl.getCtrl()->mItemNum == (mQuestInfo.mScrollCtrl.getCtrl()->getCurrentPos() + 1)) {
                                        if (!pInfo->mIsBuyable) {
                                            msg->changeSE = 20;
                                            setInputEvent(2u);
                                            return 0;
                                        } else {
                                            msg->changeSE = 4;
                                            setInputEvent(66u);
                                            return 1;
                                        }
                                    } else {
                                        return 0;
                                    }
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
                break;
            }
            case 6:
            {
                msg->changeSE = 4;
                setInputEvent(66u);
                return 1;
            }
            case 7:
            {
                if (mMode != 4) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
                        if (mQuestInfo.mScrollCtrl.mListPos < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                            cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]);
                            if (pInfo != nullptr) {
                                if (pInfo->mIsSpotButton) {
                                    msg->changeSE = 4;
                                    setInputEvent(66u);
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->reqQuickPartyDisableAnnounce();
                        msg->changeSE = 20;
                        setInputEvent(2u);
                        return 0;
                    }
                } else {
                    if (mQuestInfo.mScrollCtrl.mListPos < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                        cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]);
                        if (pInfo != nullptr) {
                            if (pInfo->mIsSpotButton) {
                                msg->changeSE = 4;
                                setInputEvent(66u);
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                }
                break;
            }
            default:
            {
                return 0;
            }
        }
    } else {
        switch (mFlowId - 3u) {
            case 0:
            {
                setInputEvent(66u);
                return 1;
            }
            case 2:
            {
                if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                    cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
                    if (pInfo != nullptr) {
                        if (pInfo->::uGUIBase::cScrollListInfoBase::mItemType <= 1) {
                            if (!pInfo->mIsBought) {
                                if (mQuestInfo.mScrollCtrl.getCtrl() != nullptr) {
                                    if (mQuestInfo.mScrollCtrl.getCtrl()->mItemNum == (mQuestInfo.mScrollCtrl.getCtrl()->getCurrentPos() + 1)) {
                                        if (!pInfo->mIsBuyable) {
                                            setInputEvent(2u);
                                            return 0;
                                        } else {
                                            setInputEvent(66u);
                                            return 1;
                                        }
                                    } else {
                                        return 0;
                                    }
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
                break;
            }
            case 6:
            {
                setInputEvent(66u);
                return 1;
            }
            case 7:
            {
                if (mMode != 4) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
                        if (mQuestInfo.mScrollCtrl.mListPos < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                            cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]);
                            if (pInfo != nullptr) {
                                if (pInfo->mIsSpotButton) {
                                    setInputEvent(66u);
                                    return 1;
                                } else {
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->reqQuickPartyDisableAnnounce();
                        setInputEvent(2u);
                        return 0;
                    }
                } else {
                    if (mQuestInfo.mScrollCtrl.mListPos < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                        cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]);
                        if (pInfo != nullptr) {
                            if (pInfo->mIsSpotButton) {
                                setInputEvent(66u);
                                return 1;
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                }
                break;
            }
            default:
            {
                return 0;
            }
        }
    }
}

u32 uGUIAreaMaster::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

u32 uGUIAreaMaster::evCtrlCheck(cControl::Message* msg) {
    if ((mFlowId - 9u) <= 1u) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                if (pInfo->mItemType <= 1) {
                    if (mpSpotRes != nullptr) {
                        u32 v0_10 = pInfo->mId;
                        u32 v0_11 = mpSpotRes->getDataNum();
                        if (v0_11 == 0) {
                            return 0;
                        } else {
                            unsigned int i0_3 = 0;
                            const cAreaMasterSpotData* pSpotData;
                            for (;;) {
                                pSpotData = mpSpotRes->getData(i0_3);
                                if (pSpotData != nullptr) {
                                    if (pSpotData->mSpotId == v0_10) {
                                        break;
                                    }
                                }
                                if ((i0_3 + 1u) >= v0_11) {
                                    return 0;
                                } else {
                                    i0_3 += 1u;
                                }
                            }
                            if (pSpotData->mPosHide) {
                                return 0;
                            }
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(69u);
    return 0;
}

u32 uGUIAreaMaster::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(70u);
    return 0;
}

u32 uGUIAreaMaster::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

void uGUIAreaMaster::setDrawMap(bool isDraw) {
    if (mpGUIMap != nullptr) {
        mMap.mIsDrawMap = isDraw;
        setInstanceVisible(static_cast<cGUIInstance*>(mMap.mpInstNull), isDraw);
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIMap) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIMap) + 16) = !isDraw ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u);
        if ((t0 & 18439u) == 18434) {
            if (((!isDraw ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u)) & 18439u) != 18434) {
                mpGUIMap->callbackChangeVisibleTrueToFalse();
            }
        }
        if (isDraw) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(static_cast<uGUIMap*>(mpGUIMap));
            mpGUIMap->mPos.x = mMiniMapPos.x;
            mpGUIMap->mPos.y = mMiniMapPos.y;
            mpGUIMap->mPos.z = mMiniMapPos.z;
            mpGUIMap->mPos.pad_ = 0.0f;
            cGUIObjMessage* t1 = mMap.mpObjMsgTitle;
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 33u), 0u, false);
            mMap.mIsFirstDraw = true;
            calcMapPos(true);
        } else {
            mpGUIMap->mPos.x = 2000.0f;
            mpGUIMap->mPos.y = 0.0f;
            mpGUIMap->mPos.z = 0.0f;
            mpGUIMap->mPos.pad_ = 0.0f;
            if (mMap.mpObjMsgPosX != nullptr) {
                if (mMap.mpObjMsgPosY != nullptr) {
                    setObjectMessage(static_cast<cGUIObject*>(mMap.mpObjMsgPosX), "", 0u, false);
                    setObjectMessage(static_cast<cGUIObject*>(mMap.mpObjMsgPosY), "", 0u, false);
                }
            }
        }
    } else {
        setInstanceVisible(static_cast<cGUIInstance*>(mMap.mpInstNull), false);
    }
}

void uGUIAreaMaster::requestServer(u32 next_flow_id) {
    mFlowIdNext = next_flow_id;
    setNextFunc(&uGUIAreaMaster::updateWait);
    if (isRequest(REQ_FLAG_GET_AREA_MASTER_INFO)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestAreaMasterInfo);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_AREA_MASTER_INFO;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackAreaMasterInfo);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestAreaMasterInfo);
            mServerCommandStatus = cNetGameServer::COM_GET_AREA_MASTER_INFO;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackAreaMasterInfo);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_SUPPLY_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestGetSupplyList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_AREA_SUPPLY_INFO_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackGetSupplyList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestGetSupplyList);
            mServerCommandStatus = cNetGameServer::COM_GET_AREA_SUPPLY_INFO_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackGetSupplyList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_QUEST_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestGetQuestList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_AREA_QUEST_INFO_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackGetQuestList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestGetQuestList);
            mServerCommandStatus = cNetGameServer::COM_GET_AREA_QUEST_INFO_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackGetQuestList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_BUY_QUEST_INFO)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestBuyQuestInfo);
            mServerCommandStatusRsv = cNetGameServer::COM_BUY_AREA_QUEST_INFO;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackBuyQuestInfo);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestBuyQuestInfo);
            mServerCommandStatus = cNetGameServer::COM_BUY_AREA_QUEST_INFO;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackBuyQuestInfo);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_SPOT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestGetSpotInfoList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_SPOT_INFO_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackGetSpotInfoList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIAreaMaster::requestGetSpotInfoList);
            mServerCommandStatus = cNetGameServer::COM_GET_SPOT_INFO_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIAreaMaster::callbackGetSpotInfoList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setNextFunc(&uGUIAreaMaster::updateSetFlow);
    }
}

void uGUIAreaMaster::setupWindowActive() {
    switch (mFlowId) {
        case 0:
        {
            break;
        }
        case 1:
        {
            if (mpGUISystemMsg != nullptr) {
                if (!mpGUISystemMsg->mIsWindowActive) {
                    mpGUISystemMsg->setWindowActive(true);
                }
            }
            break;
        }
        case 2:
        {
            if (mpGUIPopTopSel != nullptr) {
                if (!mpGUIPopTopSel->mIsWindowActive) {
                    mpGUIPopTopSel->setWindowActive(true);
                }
            }
            break;
        }
        case 6:
        {
            if (mpGUISystemMsg != nullptr) {
                if (!mpGUISystemMsg->mIsWindowActive) {
                    mpGUISystemMsg->setWindowActive(true);
                }
            }
            break;
        }
        case 7:
        {
            if (mpGUISystemMsg != nullptr) {
                if (!mpGUISystemMsg->mIsWindowActive) {
                    mpGUISystemMsg->setWindowActive(true);
                }
            }
            break;
        }
        case 8:
        {
            if (mpGUILargeMap != nullptr) {
                if (!mpGUILargeMap->mIsWindowActive) {
                    mpGUILargeMap->setWindowActive(true);
                }
            }
            break;
        }
        case 11:
        {
            if (mpGUILargeMap != nullptr) {
                if (!mpGUILargeMap->mIsWindowActive) {
                    mpGUILargeMap->setWindowActive(true);
                }
            }
            break;
        }
        case 12:
        {
            break;
        }
        case 13:
        {
            break;
        }
        case 14:
        {
            break;
        }
        case 17:
        {
            break;
        }
        case 18:
        {
            if (mpGUIGiveAndTake != nullptr) {
                if (!mpGUIGiveAndTake->mIsWindowActive) {
                    mpGUIGiveAndTake->setWindowActive(true);
                }
            }
            break;
        }
        case 19:
        {
            if (mpGUIGiveAndTake != nullptr) {
                if (!mpGUIGiveAndTake->mIsWindowActive) {
                    mpGUIGiveAndTake->setWindowActive(true);
                }
            }
            break;
        }
        case 20:
        {
            break;
        }
        default:
        {
            setWindowActive(true);
            break;
        }
    }
}

void uGUIAreaMaster::updateSetFlow() {
    if (!mIsAttachedResource) {
        return;
    }
    if (mpGUIGiveAndTake != nullptr) {
        if (mpGUIGiveAndTake->isAttachedResource()) {
            if (!sQuestManagerExt::getInstance()->isUpdateIndexListForSetQuest(mAreaId)) {
                mIsCreateList = true;
                setFlowId(mFlowIdNext);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAreaMaster::updateMove);
            }
        }
    } else {
        if (!sQuestManagerExt::getInstance()->isUpdateIndexListForSetQuest(mAreaId)) {
            mIsCreateList = true;
            setFlowId(mFlowIdNext);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAreaMaster::updateMove);
        }
    }
}

__attribute__((weak)) void uGUIAreaMaster::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIAreaMaster::setFlowId")
    /* stub */
}

void uGUIAreaMaster::updateMove() {
    mCommon.mClose.update();
    const u32 flow_type = getFlowType(mFlowId);
    switch (flow_type) {
    case FLOW_TYPE_QUEST:
    case FLOW_TYPE_SPOT:
    case FLOW_TYPE_HISTORY:
        mList.mListCtrl.update(getDeltaTime());
        calcMapPos(false);
        break;
    default:
        break;
    }
    switch (flow_type) {
    case FLOW_TYPE_QUEST:
    case FLOW_TYPE_SPOT: {
            bool isDrawName = false;
            cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.getInfo(mQuestInfo.mRewardIndex));
            if (pInfo != nullptr && pInfo->mIsReward) {
                isDrawName = pInfo->mIsMouseCheck;
            }
            for (u32 i = 0; i < stQuestInfo::reward_num; ++i) {
                uGUIBase::cReferenceUIIconItem& icon = mQuestInfo.mReward[i].mIcon;
                icon.update();
                icon.setAutoDispName(isDrawName, true);
            }
            mQuestInfo.mScrollCtrl.update(getDeltaTime());
            updateDetail();
        break;
    }
    default:
        break;
    }
    if (flow_type == FLOW_TYPE_QUEST) {
        if (sMarker::getInstance()->hasChangedFieldAreaResource()) {
            updateQuestInfo();
            for (u32 i = 0; i < stQuestInfo::bonus_num; ++i) {
                mQuestInfo.mBonus[i].mCharge.update();
            }
        }
    } else if (flow_type == FLOW_TYPE_SPOT) {
        mQuestInfo.mTexLoader.update(getDeltaTime());
    }
    switch (mFlowId) {
    case FLOW_DIALOG:
        updateDialog();
        break;
    case FLOW_QUEST_INFO_WAIT:
        updateQuestInfoWait();
        break;
    case FLOW_QUICK_PARTY:
        updateQuickParty();
        break;
    case FLOW_QUICK_PARTY_CANCEL:
        updateQuickPartyCancel();
        break;
    case FLOW_PAWN_EXPEDITION:
        updatePawnExpedition();
        break;
    case FLOW_HISTORY: {
        cPointInfo* pInfo = getPointInfo();
        if (pInfo != nullptr) {
            if (mPointList.mIsRequestQuestName) {
                const nQuest::QUEST_ID quest_id(pInfo->mQuestId);
                if (sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(pInfo->mQuestId))) {
                    setObjectMessage(mPointList.mpObjMsgTip, sQuestManagerExt::getInstance()->getQuestName(quest_id), 0, false);
                    const f32 width = cGUIUtility::getMsgWidth(mPointList.mpObjMsgTip);
                    cGUIUtility::setSizeX(mPointList.mpObjTexTipCenter, width);
                    cGUIUtility::setPosX(mPointList.mpObjTexTipLeft, -width);
                    mPointList.mIsRequestQuestName = false;
                }
            }
            const bool is_visible = !mPointList.mIsRequestQuestName && pInfo->mpItem != nullptr && pInfo->mIsDispQuestName;
            cGUIUtility::setVisible(mPointList.mpInstAnimTip, is_visible);
            if (is_visible) {
                const f32 pos = cGUIUtility::getPosY(mList.mpInstAnimMask) + cGUIUtility::getPosY(mList.mpInstNullScroll) + mVar.mParam_size_bonuslist - mVar.mParam_tooltip_y;
                cGUIUtility::setPosY(mPointList.mpInstAnimTip, pos + mList.mListCtrl.getCursor()->getPosTarget().y);
            }
        }
        break;
    }
    case FLOW_SUPPLIES_LIST:
        for (u32 i = 0; i < stList::supplies_item_num; ++i) {
            mList.mSuppliesItem[i].mIcon.update();
        }
        break;
    case FLOW_SUPPLIES_TALK:
        updateSuppliesTalk();
        break;
    case FLOW_SUPPLIES_RECEIVE_WAIT:
        updateSuppliesReceiveWait();
        break;
    case FLOW_QUEST_MAP:
    case FLOW_SPOT_MAP:
        updateLargeMap();
        break;
    default:
        break;
    }
    if (mpMapCtrl != nullptr && !mpMapCtrl->isCtrlF(cControl::CTRLF_DISABLEKEY)) {
        mMap.mBtnGuide.setVisible(true);
    }
}

void uGUIAreaMaster::calcMapPos(bool in_force) {
    if (mpGUIMap == nullptr) {
        return;
    }
    if (!mMap.mIsFirstDraw) {
        return;
    }
    if (mMap.mFirstDraw == 0) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getRno0() < sGUIExt::cMap::RNO0_MOVE) {
            setObjectMessage(mMap.mpObjMsgPosX, "", 0, false);
            setObjectMessage(mMap.mpObjMsgPosY, "", 0, false);
        } else {
            bool force = in_force;
            if (mpGUIMap->getPos2CenterMapOld() != mPos2CenterMapOld) {
                force = true;
                mPos2CenterMapOld = mpGUIMap->getPos2CenterMapOld();
            }
            MtVector2 dummy, pos;
            if (mpGUIMap->calcMapPos(dummy, pos, force, true)) {
                mTempStr.format("%d", static_cast<s32>(pos.x));
                setObjectMessage(mMap.mpObjMsgPosX, mTempStr.ptr(), 0, false);
                mTempStr.format("%d", static_cast<s32>(pos.y));
                setObjectMessage(mMap.mpObjMsgPosY, mTempStr.ptr(), 0, false);
            }
        }
    } else if (!in_force) {
        mMap.mFirstDraw--;
    }
}

void uGUIAreaMaster::updateDetail() {
    bool isMouseOver = false;
    cControl* pCtrl = mQuestInfo.mScrollCtrl.getCtrl();
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        const s32 vol = pCtrl->getMouseOverClickVol();
        if (vol >= 0 && vol < sizeof(mQuestInfo.mReward) / sizeof(mQuestInfo.mReward[0])) {
            const u32 item_id = mQuestInfo.mReward[vol].mIcon.getItemId();
            if (item_id != mDrawItemId) {
                drawDetail(item_id);
            }
            isMouseOver = true;
        }
    }
    if (!isMouseOver) {
        if (mSelectItemId != 0) {
            if (mDrawItemId != mSelectItemId) {
                drawDetail(mSelectItemId);
            }
        } else {
            hideDetail();
        }
    }
}

void uGUIAreaMaster::updateQuestInfo() {
    if (mQuestInfo.mIsUpdate) {
        if (mQuestInfo.mUpdateTimer != 0.0f) {
            mQuestInfo.mUpdateTimer -= mDeltaTime;
            if (mQuestInfo.mUpdateTimer <= 0.0f) {
                mQuestInfo.mUpdateTimer = 0.0f;
            }
        }
        if (mQuestInfo.mUpdateTimer == 0.0f) {
            cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr) {
                sQuestManagerExt::QUEST_RET result = sQuestManagerExt::getInstance()->getQuestServerParam(pInfo->mIndexData.getScheduleId());
                if (result == sQuestManagerExt::RET_SUCCEEDED) {
                    setupQuestInfo();
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIAreaMaster::updatePawnExpedition() {
    DDON_STUB("uGUIAreaMaster::updatePawnExpedition")
    /* stub */
}

void uGUIAreaMaster::updateLargeMap() {
    if (mpGUILargeMap != nullptr) {
        if (mpGUILargeMap->mResult != RESULT_EXIT) {
            return;
        }
        mpGUILargeMap->kill();
        mpGUILargeMap = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPosFocusEnable(false, false);
    switch (mFlowId) {
    case FLOW_SPOT_MAP:
        setFlowId(mFlowIdBack);
        setDraw(true);
        break;
    case FLOW_QUEST_MAP: {
        setFlowId(mFlowIdBack);
        setDraw(true);
        uGUIAreaMaster::cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr && pInfo->mItemType <= 1 && pInfo->mIsBought) {
            setMapScheduleId(pInfo->mIndexData.getScheduleId().toU32());
        }
        break;
    }
    }
}

void uGUIAreaMaster::clearListHeader() {
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mHeader[0].mpInstAnim), false);
    if (mList.mHeader[0].mpObjTexIcon != nullptr) {
        mList.mHeader[0].mpObjTexIcon->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mList.mHeader[0].mpObjMsg), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mHeader[1].mpInstAnim), false);
    if (mList.mHeader[1].mpObjTexIcon != nullptr) {
        mList.mHeader[1].mpObjTexIcon->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mList.mHeader[1].mpObjMsg), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mHeader[2].mpInstAnim), false);
    if (mList.mHeader[2].mpObjTexIcon != nullptr) {
        mList.mHeader[2].mpObjTexIcon->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mList.mHeader[2].mpObjMsg), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mList.mHeader[3].mpInstAnim), false);
    if (mList.mHeader[3].mpObjTexIcon != nullptr) {
        mList.mHeader[3].mpObjTexIcon->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mList.mHeader[3].mpObjMsg), "", 0u, false);
}

void uGUIAreaMaster::initTop() {
    setProcess(14, true);
    const nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfoPacket();
    if (pData) {
        setObjectMessage(mCommon.mpObjMsgRank, getMsg(0), 0, false);
        mTempStr.format("%d", pData->Rank());
        setObjectMessage(mCommon.mpObjMsgRankVal, mTempStr, 0, false);
        setObjectMessage(mCommon.mpObjMsgAreaName, static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(mAreaId), 0, false);
        if (mpGUIPopTopSel) {
          {
            const bool isEnable = sQuestManagerExt::getInstance()->isEnableSetQuest() && sQuestManagerExt::getInstance()->getMoveQuestAreaMasterDataListNum(mAreaId) != 0;
            mpGUIPopTopSel->setEnable(uGUIPopTopSel::AREA_MASTER_QUEST, isEnable);
            const u32 error_msg = sQuestManagerExt::getInstance()->isEnableSetQuest() ? 364 : 227;
            mpGUIPopTopSel->setEnableMsg(uGUIPopTopSel::AREA_MASTER_QUEST, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), error_msg), 1, nullptr, nullptr);
          }
          {
            const bool isEnable = !sGame::getInstance()->isParty() || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader();
            mpGUIPopTopSel->setEnable(uGUIPopTopSel::AREA_MASTER_HISTORY, isEnable);
            mpGUIPopTopSel->setEnableMsg(uGUIPopTopSel::AREA_MASTER_HISTORY, getMsg(47), 1, nullptr, nullptr);
          }
          {
            const bool isEnable = pData->CanReciveSupply();
            mpGUIPopTopSel->setEnable(uGUIPopTopSel::AREA_MASTER_SUPPLIES, isEnable);
            mpGUIPopTopSel->setEnableMsg(uGUIPopTopSel::AREA_MASTER_SUPPLIES, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227), 1, nullptr, nullptr);
          }
        }
    }
    if (mpGUIPopTopSel) {
        mpGUIPopTopSel->begin();
    }
}

void uGUIAreaMaster::initQuest() {
    setProcess(FLOW_QUEST_LIST, true);
    mQuestInfo.mTab.setupMouseTouchList(mpTabCtrl, -1);
    setObjectMessage(mCommon.mpObjMsgTitle, getMsg(1), 0, false);
    setObjectMessage(mCommon.mpObjMsgTitleSub, getMsg(2), 0, false);
    setMessageHorizontalInterval(mCommon.mpObjMsgTitle, mCommon.mpObjMsgTitleSub, 8.0f, true);
    mQuestInfo.mTab.setTabMessage(TAB_DETAIL, getMsg(3));
    mQuestInfo.mTab.setTabMessage(TAB_REWARD, getMsg(4));
    setInstanceVisible(mQuestInfo.mpInstAnimEmblem, false);
    const MtFloat2 size(mVar.mParam_cr_list00_x, mVar.mParam_questlist);
    mList.mListCtrl.getCursor()->setSize(size, mVar.mParam_questlist);
    mScheduleId = nQuest::INVALID_SCHEDULE_ID;
    sQuestManagerExt::getInstance()->notifyOpenQuestBoard();
}

__attribute__((weak)) void uGUIAreaMaster::createQuestList() {
    DDON_STUB("uGUIAreaMaster::createQuestList")
    /* stub */
}

void uGUIAreaMaster::adjustQuestListCursor() {
    mList.mListCtrl.setVisibleCursor(false);
    mList.mListCtrl.setAutoDispCursorPointer(false);
    if (mpMapCtrl != nullptr) {
        mpMapCtrl->orCtrlF(8);
    }
    mList.mListCtrl.setListPos(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        mList.mListCtrl.getCursor()->setPosTargetY(pInfo->mBottomPos - mVar.mParam_questlist + mList.mQuestListCursorOffset, false);
        mList.mListCtrl.setVisibleCursor(true);
        mList.mListCtrl.setAutoDispCursorPointer(true);
        mScheduleId = pInfo->mIndexData.getScheduleId();
        setDrawMap(false);
        if (pInfo->mIsBought) {
            setMapScheduleId(mScheduleId.toU32());
        }
        mQuestInfo.mIsUpdate = true;
        if (mQuestInfo.mNowScheduleId != mScheduleId) {
            clearQuestInfo();
        } else {
            setMapScheduleId(mScheduleId.toU32());
        }
        mQuestInfo.mUpdateTimer = 0.0f;
    }
}

bool uGUIAreaMaster::setupQuestMap() {
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        if (pInfo->mIsBought && static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getQuestMarkerIndexFromSdlId(pInfo->mIndexData.getScheduleId()) < 0) {
            return false;
        }
        s32 sStageNo = getStageNoQuestMap(pInfo->mIndexData.getScheduleId());
        if (sStageNo > 0 && !static_cast<sAreaExt*>(sArea::getInstance())->isField(sStageNo)) {
            s32 num = sMarker::getInstance()->getDispFieldAreaNumFromStageNo(sStageNo);
            if (num < 0) {
                return false;
            }
            if (num < 2) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_FIELD, sStageNo);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_TGTSTG, sStageNo);
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_FIELD, 0);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setFollowPlPos(false);
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPosFocusEnable(false, false);
        if (mpGUIMap != nullptr) {
            mpGUIMap->clrFuncF();
            mpGUIMap->setLandType(sGame::getInstance()->getLandIdFromStage(sStageNo));
            mpGUIMap->changeLandType();
        }
        setDrawMap(pInfo->mIsBought);
    }
    if (mpMapCtrl != nullptr) {
        if (isDrawMap()) {
            mpMapCtrl->clrCtrlF(8);
        } else {
            mpMapCtrl->orCtrlF(8);
        }
    }
    return true;
}

void uGUIAreaMaster::adjustQuestInfoCursor() {
    hideDetail();
    for (u32 i = 0; i < 7; i++) {
        mQuestInfo.mReward[i].mIcon.setFocus(false);
    }
    mQuestInfo.mButton.setFocus(false);
    if (mpInfoLRCtrl != nullptr) {
        mpInfoLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    {
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            if (pInfo->mIsBought && mScheduleId != nQuest::INVALID_SCHEDULE_ID) {
                setMapScheduleId(mScheduleId.toU32());
            }
        }
    }
    if (mFlowId == FLOW_QUEST_INFO) {
        const s32 select = mQuestInfo.mScrollCtrl.getCtrl() != nullptr ? mQuestInfo.mScrollCtrl.getCtrl()->getCurrentPos() : 0;
        mQuestInfo.mScrollCtrl.setListPos(select, false);
        cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.getInfo(select));
        if (pInfo != nullptr) {
            if (pInfo->mIsReward) {
                const u32 lr_pos = mpInfoLRCtrl != nullptr ? mpInfoLRCtrl->getCurrentPos() : 0;
                if (lr_pos < 7) {
                    stRewardItem& reward = mQuestInfo.mReward[lr_pos];
                    reward.mIcon.setFocus(true);
                    pInfo->mpObjPointerTarget = reward.mIcon.getObjPointer();
                    if (pInfo->mpItem != nullptr) {
                        pInfo->mpItem->mpObjPointerTarget = reward.mIcon.getObjPointer();
                    }
                    mQuestInfo.mScrollCtrl.resetPointerPos();
                    mSelectItemId = reward.mIcon.getItemId();
                    drawDetail(mSelectItemId);
                }
                if (mpInfoLRCtrl != nullptr) {
                    mpInfoLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
            } else if (pInfo->mIsButton) {
                mQuestInfo.mButton.setFocus(true);
            }
        }
    }
}

void uGUIAreaMaster::setupQuestConfirm() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            if (pInfo->mItemType <= 1) {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->mEndType = 0;
                    mpGUISystemMsg->end();
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                    mpGUISystemMsg = t0;
                    t0->mMode = 2;
                    t0->mMsgAnalyzeAutoClear = false;
                    t0->setMsgAnalyzerWork(0u, static_cast<s32>(pInfo->mPrice));
                    uGUISystemMsg* t1 = mpGUISystemMsg;
                    t1->setMsgAnalyzerWork(1u, pInfo->mIndexData.getQuestName());
                    uGUISystemMsg* t2 = mpGUISystemMsg;
                    t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 12u), -1);
                    uGUISystemMsg* t3 = mpGUISystemMsg;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t4 = mpGUISystemMsg;
                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpGUISystemMsg->setDefaultChoicePos(1, -1);
                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                    sUnit* t5 = sUnit::getInstance();
                    t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                } else {
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
                    mpGUISystemMsg = t0;
                    t0->mMode = 2;
                    t0->mMsgAnalyzeAutoClear = false;
                    t0->setMsgAnalyzerWork(0u, static_cast<s32>(pInfo->mPrice));
                    uGUISystemMsg* t1 = mpGUISystemMsg;
                    t1->setMsgAnalyzerWork(1u, pInfo->mIndexData.getQuestName());
                    uGUISystemMsg* t2 = mpGUISystemMsg;
                    t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 12u), -1);
                    uGUISystemMsg* t3 = mpGUISystemMsg;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t4 = mpGUISystemMsg;
                    t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpGUISystemMsg->setDefaultChoicePos(1, -1);
                    mpGUISystemMsg->setCancelChoicePos(1, -1);
                    sUnit* t5 = sUnit::getInstance();
                    t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
                }
                mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            }
        }
    }
}

void uGUIAreaMaster::setupLargeMap() {
    mpGUILargeMap = new (16u) uGUIMap;
    if (mpGUILargeMap == nullptr) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_FIELD, 0);
    switch (mFlowId) {
    case FLOW_QUEST_MAP: {
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            nQuest::SCHEDULE_ID schedule_id = pInfo->mIndexData.getScheduleId();
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPosFocusEnable(false, false);
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setQuestFocus(schedule_id.toU32(), false);
            s32 sStageNo = getStageNoQuestMap(pInfo->mIndexData.getScheduleId());
            if (sStageNo > 0 && !static_cast<sAreaExt*>(sArea::getInstance())->isField(sStageNo)) {
                s32 num = sMarker::getInstance()->getDispFieldAreaNumFromStageNo(sStageNo);
                if (num > 1) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_TGTSTG, sStageNo);
                }
            }
            mpGUILargeMap->setLandType(sGame::getInstance()->getLandIdFromStage(sStageNo));
        }
        break;
    }
    case FLOW_SPOT_MAP: {
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            const cAreaMasterSpotData* pSpotData = getSpotData(pInfo->mId);
            if (pSpotData != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPosFocusEnable(true, false);
                static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setPosFocus(MtVector3(pSpotData->mPosX, pSpotData->mPosY, pSpotData->mPosZ));
                static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setQuestFocus(0, false);
                s32 sStageNo = pSpotData->mStageNoMap;
                if (sStageNo > 0 && !static_cast<sAreaExt*>(sArea::getInstance())->isField(sStageNo)) {
                    s32 num = sMarker::getInstance()->getDispFieldAreaNumFromStageNo(sStageNo);
                    if (num > 1) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_TGTSTG, sStageNo);
                    }
                }
                mpGUILargeMap->setLandType(sGame::getInstance()->getLandIdFromStage(sStageNo));
            }
        }
        break;
    }
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(mpGUILargeMap);
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setFollowPlPos(false);
    mpGUILargeMap->setCtrlType(uGUIMap::CTRLTYPE_AREAMASTER_LARGE);
    setDraw(false);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUILargeMap, getUnitGroup());
    mpGUILargeMap->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUIAreaMaster::initSpot() {
    setProcess(10, true);
    setObjectMessage(mCommon.mpObjMsgTitle, getMsg(13), 0, false);
    setObjectMessage(mCommon.mpObjMsgTitleSub, getMsg(14), 0, false);
    setMessageHorizontalInterval(mCommon.mpObjMsgTitle, mCommon.mpObjMsgTitleSub, 8.0f, true);
    if (mMode != 4) {
        cGUIUtility::setVisible(getInstance(467, false), false);
        cGUIUtility::setExecuteTree(getInstance(468, false), false);
        setObjectMessage(mCommon.mpObjMsgHead00, getMsg(56), 0, false);
        setObjectMessage(mCommon.mpObjMsgHead02, getMsg(57), 0, false);
        setObjectMessage(mCommon.mpObjMsgHead03, "", 0, false);
        setObjectMessage(mCommon.mpObjMsgHead01, getMsg(58), 0, false);
        setObjectMessage(mCommon.mpObjMsgHead04, "", 0, false);
    } else {
        cGUIUtility::setExecuteTree(getInstance(19, false), false);
        cGUIUtility::setSequenceId(mCommon.mpInstAnimListHeader, 0xf4251, true);
        setObjectMessage(mCommon.mpObjMsgHead02, getMsg(57), 0, false);
        setObjectMessage(mCommon.mpObjMsgHead04, getMsg(59), 0, false);
        setObjectMessage(mCommon.mpObjMsgHead01, getMsg(60), 0, false);
        setObjectMessage(mCommon.mpObjMsgHead00, "", 0, false);
        setObjectMessage(mCommon.mpObjMsgHead03, "", 0, false);
    }
    const MtFloat2 size(static_cast<f32>(mVar.mParam_cr_list00_x), static_cast<f32>(mVar.mParam_questlist));
    mList.mListCtrl.getCursor()->setSize(size, static_cast<f32>(mVar.mParam_questlist));
}

void uGUIAreaMaster::createSpotList() {
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    list_ctrl.clear();
    list_ctrl.clearInfo();
    const nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSpotInfoListPacket();
    if (pData != nullptr) {
        const MtTypedArray<CDataSpotInfo>& list = pData->SpotInfoList();
        const s32 list_offset = mVar.mParam_questlist;
        const s32 category_offset = mVar.mParam_questheader - list_offset;
        clearListHeader();
        s32 list_length = 0;
        bool isHead = true;
        for (u32 cate = 0; cate < SPOT_CATEGORY_NUM; cate++) {
            if (list_ctrl.length() > 0) {
                list_length += category_offset;
            }
            isHead = true;
            for (u32 i = 0; i < list.length(); i++) {
                const CDataSpotInfo* pSpotInfo = list[i];
                if (pSpotInfo == nullptr) {
                    continue;
                }
                const cAreaMasterSpotData* pSpotData = getSpotData(pSpotInfo->m_unSpotID);
                if (pSpotData != nullptr && pSpotData->mCategoryNo == cate + 1) {
                    cListInfo* pInfo = new (16u) cListInfo;
                    if (mMode == MODE_PAWN) {
                        pInfo->mItemType = ITEM_TYPE_PAWN;
                        pInfo->mListType = LIST_TYPE_SPOT;
                        pInfo->mId = pSpotInfo->m_unSpotID;
                        pInfo->mIsRelease = true;
                        pInfo->mIsHotSpot = isPawnHotSpot(pInfo->mId);
                        pInfo->mNum = getSallyNum(pInfo->mId);
                    } else {
                        pInfo->mListType = LIST_TYPE_SPOT;
                        pInfo->mId = pSpotInfo->m_unSpotID;
                        pInfo->mIsNew = pSpotInfo->m_bIsNew;
                        pInfo->mIsRelease = pSpotInfo->m_bIsRelease;
                        pInfo->mIsHotSpot = pSpotInfo->m_unQuickPartyPopularity != 0;
                        const cAreaMasterSpotDetailData* pSpotDetail = getSpotDetailData(pInfo->mId);
                        if (pSpotDetail != nullptr) {
                            const MtTypedArray<cSpotItemData>& item_list = pSpotDetail->mItemArray;
                            for (u32 i = 0; i < item_list.length(); i++) {
                                const cSpotItemData* pItem = item_list[i];
                                if (pItem != nullptr && pItem->mIsFeature) {
                                    rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pItem->mItemId);
                                    if (pItemParam != nullptr && pItemParam->getRank() > pInfo->mIR) {
                                        pInfo->mIR = pItemParam->getRank();
                                    }
                                }
                            }
                        }
                    }
                    s32 height = list_offset;
                    if (isHead) {
                        height += list_offset;
                        if (cate < SPOT_CATEGORY_NUM) {
                            stListHeader& header = mList.mHeader[cate];
                            cGUIUtility::setSequenceId(header.mpInstAnim, 1000011, false);
                            setInstanceVisible(header.mpInstAnim, true);
                            cGUIUtility::setPosY(header.mpInstAnim, list_length + mList.mHeaderOffset);
                            if (mpGMDSpotCategory != nullptr) {
                                setObjectMessage(header.mpObjMsg, mpGMDSpotCategory->getMessage(cate), 0, false);
                            }
                        }
                        isHead = false;
                    }
                    pInfo->mTopPos = list_length;
                    pInfo->mBottomPos = pInfo->mTopPos + height;
                    list_length += height;
                    list_ctrl.addInfo(pInfo);
                }
            }
        }
        list_ctrl.setupList(mList.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
        cControl* pCtrl = list_ctrl.getCtrl();
        if (pCtrl != nullptr) {
            pCtrl->setMessageEvent(&uGUIAreaMaster::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        }
    }
    forceUpdateMatrix();
}

void uGUIAreaMaster::adjustSpotListCursor() {
    mList.mListCtrl.setVisibleCursor(false);
    mList.mListCtrl.setAutoDispCursorPointer(false);
    mList.mListCtrl.setListPos(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
    
    uGUIAreaMaster::cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        mList.mListCtrl.getCursor()->setPosTargetY(pInfo->mBottomPos - static_cast<f32>(mVar.mParam_questlist) + mList.mQuestListCursorOffset, false);
        mList.mListCtrl.setVisibleCursor(true);
        mList.mListCtrl.setAutoDispCursorPointer(true);
        setupSpotInfo();
    }
}

void uGUIAreaMaster::setupSpotMap() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            if (pInfo->mItemType > 1) {
                return;
            } else {
                if (mpSpotRes != nullptr) {
                    unsigned int v0_11 = pInfo->mId;
                    u32 v0_12 = mpSpotRes->getDataNum();
                    if (v0_12 != 0) {
                        for (unsigned int i0_3 = 0;;) {
                            cAreaMasterSpotData* t0 = mpSpotRes->getData(i0_3);
                            if (t0 != nullptr) {
                                if (t0->mSpotId == v0_11) {
                                    if (!t0->mPosHide) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(1u, 0u);
                                        s32 t1 = t0->mStageNoMap;
                                        if (t1 > 0) {
                                            if (!static_cast<sAreaExt*>(sArea::getInstance())->isField(t1)) {
                                                if (static_cast<int>(sMarker::getInstance()->getDispFieldAreaNumFromStageNo(static_cast<u32>(t1))) > 1) {
                                                    static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(3u, static_cast<u32>(t1));
                                                }
                                            }
                                        }
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsFollowPlPos = false;
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsPosFocus = true;
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsKeepPosFocus = true;
                                        f32 t2 = t0->mPosY;
                                        f32 t3 = t0->mPosZ;
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPosFocus.x = t0->mPosX;
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPosFocus.y = t2;
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPosFocus.z = t3;
                                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mPosFocus.pad_ = 0.0f;
                                        uGUIMapMini* t4 = mpGUIMap;
                                        if (t4 != nullptr) {
                                            t4->mFuncF = t4->mFuncF | 4u;
                                            t4->mLandType = static_cast<s32>(sGame::getInstance()->getLandIdFromStage(t1));
                                            mpGUIMap->changeLandType();
                                        }
                                        setDrawMap(true);
                                        return;
                                    } else {
                                        break;
                                    }
                                }
                            }
                            if ((i0_3 + 1u) < v0_12) {
                                i0_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    setDrawMap(false);
}

void uGUIAreaMaster::adjustSpotInfoCursor() {
    hideDetail();
    const bool isLargeButtonEnable = mMode == MODE_PAWN || static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty();
    const f32 frame_offset = mMode == MODE_PAWN ? 10.0f : 0.0f;
    for (u32 i = 0; i < 7; i++) {
        mQuestInfo.mReward[i].mIcon.setFocus(false);
    }
    {
        const u32 frame = static_cast<u32>(frame_offset + (isLargeButtonEnable ? 0.0f : 2.0f));
        cGUIUtility::setCurrentFrame(mQuestInfo.mQuickParty.mpInstAnim, frame, true);
    }
    if (mpInfoLRCtrl != nullptr) {
        mpInfoLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    const s32 select = mQuestInfo.mScrollCtrl.getCtrl() != nullptr ? mQuestInfo.mScrollCtrl.getCtrl()->getCurrentPos() : 0;
    mQuestInfo.mScrollCtrl.setListPos(select, false);
    cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.getInfo(select));
    if (pInfo != nullptr) {
        if (pInfo->mIsReward) {
            const u32 lr_pos = mpInfoLRCtrl != nullptr ? mpInfoLRCtrl->getCurrentPos() : 0;
            if (lr_pos < 7) {
                stRewardItem& reward = mQuestInfo.mReward[lr_pos];
                reward.mIcon.setFocus(true);
                pInfo->mpObjPointerTarget = reward.mIcon.getObjPointer();
                if (pInfo->mpItem != nullptr) {
                    pInfo->mpItem->mpObjPointerTarget = reward.mIcon.getObjPointer();
                }
                mQuestInfo.mScrollCtrl.resetPointerPos();
                mSelectItemId = reward.mIcon.getItemId();
                drawDetail(mSelectItemId);
            }
            if (mpInfoLRCtrl != nullptr) {
                mpInfoLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        } else if (pInfo->mIsSpotButton) {
            const u32 frame = static_cast<u32>(frame_offset + (isLargeButtonEnable ? 1.0f : 3.0f));
            cGUIUtility::setCurrentFrame(mQuestInfo.mQuickParty.mpInstAnim, frame, true);
        }
    }
}

void uGUIAreaMaster::initHistory() {
    setProcess(11, true);
    mPointList.mTab.setupMouseTouchList(mpTabCtrl, -1);
    mPointList.mTab.setTabMessage(TAB_POINT, getMsg(50));
    mPointList.mTab.setTabMessage(TAB_SUPPLIES, getMsg(49));
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setCurrentPos(0, false);
    }
    mPointList.mTab.setFocus((mpTabCtrl != nullptr) ? mpTabCtrl->getCurrentPos() : 0, true, true);
    setObjectMessage(mCommon.mpObjMsgHead00, getMsg(0), 0, false);
    setObjectMessage(mCommon.mpObjMsgHead01, getMsg(29), 0, false);
    setObjectMessage(mCommon.mpObjMsgHead02, "", 0, false);
    setObjectMessage(mCommon.mpObjMsgHead03, "", 0, false);
    setObjectMessage(mCommon.mpObjMsgHead04, "", 0, false);
    setObjectMessage(mCommon.mpObjMsgTitle, getMsg(18), 0, false);
    setObjectMessage(mCommon.mpObjMsgTitleSub, getMsg(17), 0, false);
    setMessageHorizontalInterval(mCommon.mpObjMsgTitle, mCommon.mpObjMsgTitleSub, 8.0f, true);
    setInstanceVisible(mPointInfo.mpInstNull, true);
    const nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfoPacket();
    if (pData == nullptr) {
        return;
    }
    setObjectMessage(mPointList.mpObjMsgNext, getMsg(21), 0, false);
    setObjectMessage(mPointList.mpObjMsgNextUnit, getCmnMsg(17), 0, false);
    const u32 point = (pData->ToNextPoint() > pData->Point()) ? pData->ToNextPoint() - pData->Point() : 0;
    mTempStr.format("%d", point);
    setObjectMessage(mPointList.mpObjMsgNextVal, mTempStr, 0, false);
    setObjectMessage(mPointInfo.mpObjMsgTitle, getMsg(23), 0, false);
    setObjectMessage(mPointInfo.mpObjMsgPreWeek, getMsg(24), 0, false);
    setObjectMessage(mPointInfo.mpObjMsgPrePt, getCmnMsg(17), 0, false);
    mTempStr.format("%d", pData->LastWeekPoint());
    setObjectMessage(mPointInfo.mpObjMsgPrePtVal, mTempStr, 0, false);
    setObjectMessage(mPointInfo.mpObjMsgThisWeek, getMsg(25), 0, false);
    setObjectMessage(mPointInfo.mpObjMsgThisPt, getCmnMsg(17), 0, false);
    mTempStr.format("%d", pData->WeekPoint());
    setObjectMessage(mPointInfo.mpObjMsgThisPtVal, mTempStr, 0, false);
}

void uGUIAreaMaster::createHistoryList() {
    mList.mListCtrl.clearInfo();
    mList.mListCtrl.clear();
    u32 sum_point = 0;
    u32 prev_point = 0;
    u32 list_pos = static_cast<u32>(-1);
    const nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfoPacket();
    if (pData != nullptr && mpRankRes != nullptr) {
        const u32 list_num = mpRankRes->getDataNum();
        const cAreaMasterRankData* pRankData = nullptr;
        cGUIObjMessage* pObjMsg = mList.mPoint[0].mpObjMsgText;
        s32 list_top = 0;
        for (u32 i = 0; i < list_num; i++) {
            pRankData = mpRankRes->getData(i);
            if (pRankData == nullptr) {
                continue;
            }
            cPointInfo* pInfo = new (16u) cPointInfo;
            const u32 rank = i + 1;
            setObjectMessage(pObjMsg, getMsg(mpGMDRankRes, i), 0, false);
            const s32 height = mVar.mParam_size_bonuslist + mVar.mParam_ofst_bonuslist * cGUIUtility::getMsgLineNum(pObjMsg);
            pInfo->mTopPos = list_top;
            pInfo->mBottomPos = list_top + height;
            pInfo->mIsRelease = (rank <= pData->Rank());
            pInfo->mIndex = i;
            pInfo->mPoint = sum_point - prev_point;
            pInfo->mQuestId = getRankUpQuestId(rank, pData->AreaRankUpQuestInfoList());
            pInfo->mBonusType = pRankData->mBonusType;
            pInfo->mRank = rank;
            pInfo->mIsDispQuestName = !pInfo->mIsRelease && pInfo->mQuestId != 0;
            if (pInfo->mIsRelease) {
                list_pos = mList.mListCtrl.length();
            }
            if (pInfo->mIsDispQuestName) {
                static_cast<sQuestManagerExt*>(sQuestManagerExt::getInstance())->loadQuestResource(nQuest::QUEST_ID(pInfo->mQuestId));
            }
            mList.mListCtrl.addInfo(pInfo);
            list_top += height;
            prev_point = sum_point;
            sum_point += pRankData->mPoint;
        }
        if (list_pos + 1 < mList.mListCtrl.length()) {
            list_pos++;
        }
        if (list_pos == static_cast<u32>(-1)) {
            list_pos = 0;
        }
        const MtFloat2 size(mVar.mParam_cr_list01_x, mVar.mParam_ofst_bonuslist);
        mList.mListCtrl.getCursor()->setSize(size, size.y);
        mList.mListCtrl.setupList(mList.mpInstAnimMask, 4, 2, 3, list_pos, 0.0f, true);
        mList.mListCtrl.setupAllItem();
    }
    forceUpdateMatrix();
}

void uGUIAreaMaster::adjustHistoryCursor(bool isImmediate) {
    mList.mListCtrl.setAutoDispCursorPointer(false);
    cGUIUtility::setVisible(mPointList.mpInstAnimTip, false);
    mPointList.mIsRequestQuestName = false;
    
    uGUIAreaMaster::cPointInfo* pInfo = getPointInfo();
    if (pInfo != nullptr) {
        mList.mListCtrl.getCursor()->setPosTargetY(pInfo->mBottomPos - static_cast<f32>(mVar.mParam_ofst_bonuslist) + mList.mPointListCursorOffset, isImmediate);
        mList.mListCtrl.setAutoDispCursorPointer(true);
        if (pInfo->mIsDispQuestName) {
            mPointList.mIsRequestQuestName = true;
        }
    }
}

void uGUIAreaMaster::createSuppliesList() {
    mList.mListCtrl.clearInfo();
    mList.mListCtrl.clear();
    const nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfoPacket();
    if (pData == nullptr) {
        return;
    }
    s32 pos = 0;
    const MtTypedArray<CDataBorderSupplyItem>& list = pData->SupplyItemInfoList();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataBorderSupplyItem* pList = list[i];
        if (pList == nullptr) {
            continue;
        }
        cSuppliesHeaderInfo* pHeader = new (16u) cSuppliesHeaderInfo;
        pHeader->mTopPos = pos;
        pHeader->mBottomPos = pos + mVar.mParam_size_suppliesheader;
        pHeader->mPointLow = pList->m_unMinAreaPoint;
        if (i + 1 < list.length() && list[i + 1] != nullptr) {
            pHeader->mPointHigh = list[i + 1]->m_unMinAreaPoint - 1;
        }
        mList.mListCtrl.addVisualInfo(pHeader);
        const MtTypedArray<CDataSupplyItem>& item = pList->m_SupplyItemList;
        for (u32 j = 0; j < item.length(); j++) {
            const CDataSupplyItem* pItem = item[j];
            if (pItem == nullptr) {
                continue;
            }
            cSuppliesInfo* pInfo = new (16u) cSuppliesInfo;
            const bool isHead = (j == 0);
            const s32 height = isHead ? mVar.mParam_size_supplieslist + mVar.mParam_size_suppliesheader : mVar.mParam_size_supplieslist;
            pInfo->mTopPos = pos;
            pInfo->mBottomPos = pos + height;
            if (isHead) {
                pInfo->mMouseTopPos = pos + mVar.mParam_size_suppliesheader;
                pInfo->mMouseBottomPos = pInfo->mBottomPos;
            }
            pInfo->mItemId = pItem->m_unItemID;
            pInfo->mItemNum = pItem->m_usItemNum;
            mList.mListCtrl.addInfo(pInfo);
            pos += height;
        }
    }
    const MtFloat2 size(mVar.mParam_cr_list01_x, mVar.mParam_size_supplieslist);
    mList.mListCtrl.getCursor()->setSize(size, size.y);
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
}

void uGUIAreaMaster::adjustSuppliesListCursor(bool isImmediate) {
    mList.mListCtrl.setListPos(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
    
    uGUIAreaMaster::cSuppliesInfo* pInfo = static_cast<uGUIAreaMaster::cSuppliesInfo*>(mList.mListCtrl.getInfo(mList.mListCtrl.getListPos()));
    if (pInfo != nullptr) {
        uGUIBase::cReferenceUIVlCursor* pCursor = mList.mListCtrl.getCursor();
        if (pCursor != nullptr) {
            pCursor->setPosTargetY(pInfo->mBottomPos - static_cast<f32>(mVar.mParam_size_supplieslist), isImmediate);
        }
        drawDetail(pInfo->mItemId);
    }
}

void uGUIAreaMaster::initSuppliesReceive() {
    bool isSuccess = false;
    const nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES* pMasterInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfoPacket();
    if (pMasterInfo != nullptr && pMasterInfo->CanReciveSupply()) {
        nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES* pSupplyInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaSupplyInfoListPacket();
        if (pSupplyInfo != nullptr) {
            const auto& list = pSupplyInfo->m_RewardItemInfoList;
            const CDataRewardItemInfo* pParam = nullptr;
            const u32 list_num = list.size();
            if (mpGUIGiveAndTake != nullptr) {
                mpGUIGiveAndTake->resetItemInfo();
                for (u32 i = 0; i < list_num; i++) {
                    pParam = list[i];
                    if (pParam != nullptr) {
                        mpGUIGiveAndTake->addItemInfo(pParam->m_ulItemId, pParam->m_ucNum);
                    }
                }
                mpGUIGiveAndTake->setSleep(false);
                isSuccess = true;
            }
        }
    }
    if (!isSuccess) {
        cancelSuppliesReceive();
    }
}

void uGUIAreaMaster::setProcess(u32 flow_id, bool isInit) {
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
    if (!isInit) {
        return;
    }
    mList.mListCtrl.mCursor.mPosInit = *((mList.mListCtrl.mCursor.mpInstance == nullptr) ? (&MtVector4::Zero) : (&mList.mListCtrl.mCursor.mpInstance->mPosition));
    MtVector2 frame56;
    frame56.x = 0.0f;
    frame56.y = 0.0f;
    mList.mListCtrl.mCursor.setPointerPosOfs(frame56);
    mList.mListCtrl.mCursor.mPosTarget = mList.mListCtrl.mCursor.mPosInit;
    if (mList.mListCtrl.mCursor.mpInstance != nullptr) {
        mList.mListCtrl.mCursor.mpInstance->setPosition(mList.mListCtrl.mCursor.mPosInit);
        mList.mListCtrl.mCursor.mFrmMove = 0.0f;
        if (mList.mListCtrl.mCursor.mpInstance != nullptr) {
            const f32 cursor_pos = mList.mListCtrl.mCursor.getInstance()->mPosition.y;
            mList.mQuestListCursorOffset = cursor_pos - mList.mQuestListBasePos;
            mList.mPointListCursorOffset = cursor_pos;
        } else {
            mList.mQuestListCursorOffset = 0.0f - mList.mQuestListBasePos;
            mList.mPointListCursorOffset = 0.0f;
        }
    } else {
        mList.mListCtrl.mCursor.mFrmMove = 0.0f;
        mList.mQuestListCursorOffset = 0.0f - mList.mQuestListBasePos;
        mList.mPointListCursorOffset = 0.0f;
    }
}

void uGUIAreaMaster::setMenuMode(u32 area_id, u32 mode) {
    mAreaId = area_id;
    mMode = mode;
}

void uGUIAreaMaster::moveInput() {
    switch (mFlowId) {
    case FLOW_QUEST_LIST:
    case FLOW_QUEST_INFO_WAIT:
    case FLOW_QUEST_INFO:
    case FLOW_SPOT_LIST:
    case FLOW_SPOT_INFO:
    case FLOW_HISTORY:
    case FLOW_SUPPLIES_LIST:
        mCommon.mClose.execute();
        break;
    }
    switch (mFlowId) {
    case FLOW_TOP:
        inputTop();
        break;
    case FLOW_QUEST_LIST:
        mList.mListCtrl.executeCtrl();
        mQuestInfo.mScrollCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpMapCtrl != nullptr) {
            mpMapCtrl->execute();
        }
        break;
    case FLOW_QUEST_INFO:
        if (mpInfoLRCtrl != nullptr) {
            mpInfoLRCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        mQuestInfo.mScrollCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpMapCtrl != nullptr) {
            mpMapCtrl->execute();
        }
        break;
    case FLOW_QUEST_CONFIRM:
        updateQuestConfirm();
        break;
    case FLOW_SPOT_LIST:
        mList.mListCtrl.executeCtrl();
        mQuestInfo.mScrollCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpMapCtrl != nullptr) {
            mpMapCtrl->execute();
        }
        break;
    case FLOW_SPOT_INFO:
        if (mpInfoLRCtrl != nullptr) {
            mpInfoLRCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        mQuestInfo.mScrollCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpMapCtrl != nullptr) {
            mpMapCtrl->execute();
        }
        break;
    case FLOW_HISTORY:
    case FLOW_SUPPLIES_LIST:
        mList.mListCtrl.executeCtrl();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        break;
    case FLOW_SUPPLIES_RECEIVE:
        updateSuppliesReceive();
        break;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
}

void uGUIAreaMaster::moveEvent() {
    const u32 input_event = getInputEvent();
    if (mList.mListCtrl.moveEvent()) {
        eventAdjustCursor();
        if (mList.mListCtrl.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            if (mFlowId == FLOW_HISTORY) {
                adjustHistoryCursor(false);
            } else if (mFlowId == FLOW_SUPPLIES_LIST) {
                adjustSuppliesListCursor(false);
            }
        }
    } else if (mQuestInfo.mScrollCtrl.moveEvent()) {
        eventAdjustCursor();
    } else {
        switch (input_event) {
        case INPUTEVENT_DECIDE:
            eventDecide();
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_CLOSE:
            eventClose();
            break;
        case INPUTEVENT_CHECK:
            eventCheck();
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        case INPUTEVENT_ADJUST_TAB:
            eventAdjustTab();
            break;
        }
    }
}

void uGUIAreaMaster::eventAdjustCursor() {
    switch (mFlowId) {
        case FLOW_QUEST_LIST:
            adjustQuestListCursor();
            break;
        case FLOW_QUEST_INFO:
            adjustQuestInfoCursor();
            break;
        case FLOW_SPOT_LIST:
            adjustSpotListCursor();
            break;
        case FLOW_SPOT_INFO:
            adjustSpotInfoCursor();
            break;
        case FLOW_HISTORY:
            adjustHistoryCursor(false);
            break;
        case FLOW_SUPPLIES_LIST:
            adjustSuppliesListCursor(false);
            break;
    }
}

void uGUIAreaMaster::eventDecide() {
    switch (mFlowId - 2u) {
        case 0:
        {
            decideTop();
            break;
        }
        case 1:
        {
            setFlowId(4u);
            break;
        }
        case 3:
        {
            setFlowId(6u);
            break;
        }
        case 4:
        {
            setFlowId(7u);
            mRequestFlag = mRequestFlag | 8u;
            requestServer(3u);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 182u);
            break;
        }
        case 7:
        {
            setFlowId(10u);
            break;
        }
        case 8:
        {
            if (mMode == 4) {
                setFlowId(14u);
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                    setFlowId(13u);
                } else {
                    setFlowId(12u);
                }
            }
            break;
        }
        case 16:
        {
            decideSuppliesReceive();
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIAreaMaster::eventCancel() {
    switch (mFlowId - 2u) {
        case 0:
        {
            setFlowId(20u);
            break;
        }
        case 1:
        {
            setFlowId(2u);
            break;
        }
        case 2:
        {
            setFlowId(3u);
            break;
        }
        case 3:
        {
            setFlowId(3u);
            break;
        }
        case 4:
        {
            setFlowId(5u);
            break;
        }
        case 7:
        {
            if (mMode != 0) {
                setFlowId(20u);
            } else {
                setFlowId(2u);
            }
            break;
        }
        case 8:
        {
            setFlowId(9u);
            break;
        }
        case 13:
        {
            if (mMode != 0) {
                setFlowId(20u);
            } else {
                setFlowId(2u);
            }
            break;
        }
        case 14:
        {
            if (mMode != 0) {
                setFlowId(20u);
            } else {
                setFlowId(2u);
            }
            break;
        }
        case 16:
        {
            if (mpGUIGiveAndTake != nullptr) {
                mpGUIGiveAndTake->resetItemInfo();
                mpGUIGiveAndTake->mSleep = true;
                if (mMode != 0) {
                    setFlowId(20u);
                } else {
                    setFlowId(2u);
                }
            } else {
                if (mMode != 0) {
                    setFlowId(20u);
                } else {
                    setFlowId(2u);
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIAreaMaster::eventAdjustTab() {
    if ((mFlowId - 15u) <= 1u) {
        if (mpTabCtrl != nullptr) {
            mPointList.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
        } else {
            mPointList.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
        }
        if (mpTabCtrl != nullptr) {
            if (mpTabCtrl->mCurrentPos != 0) {
                setFlowId(16u);
            } else {
                setFlowId(15u);
            }
        } else {
            setFlowId(15u);
        }
    } else {
        if (mFlowId != 3) {
            if (mFlowId == 5) {
                if (mpTabCtrl != nullptr) {
                    mQuestInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                } else {
                    mQuestInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
                if (!mQuestInfo.mIsUpdate) {
                    setupQuestInfo();
                }
                adjustQuestInfoCursor();
            }
        } else {
            if (mpTabCtrl != nullptr) {
                mQuestInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
            } else {
                mQuestInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
            }
            if (!mQuestInfo.mIsUpdate) {
                setupQuestInfo();
            }
            adjustQuestInfoCursor();
        }
    }
}

void uGUIAreaMaster::decideTop() {
    if (mpGUIPopTopSel == nullptr) {
        return;
    }
    mIsInit = true;
    mIsCreateList = true;
    if (mpGUIPopTopSel->mpListCtrl != nullptr) {
        switch (mpGUIPopTopSel->mpListCtrl->mCurrentPos) {
            case 0:
            {
                clearInfoVisible();
                setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstAnimEmblem), false);
                setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mpObjMsgQuestTitle), "", 0u, false);
                setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mScrollCtrl.getInstNullScroll()), false);
                mQuestInfo.mNowScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
                setFlowId(3u);
                break;
            }
            case 1:
            {
                setFlowId(9u);
                break;
            }
            case 2:
            {
                setFlowId(15u);
                break;
            }
            case 3:
            {
                setFlowId(17u);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        clearInfoVisible();
        setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstAnimEmblem), false);
        setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mpObjMsgQuestTitle), "", 0u, false);
        setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mScrollCtrl.getInstNullScroll()), false);
        mQuestInfo.mNowScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
        setFlowId(3u);
    }
}

void uGUIAreaMaster::decideSuppliesReceive() {
    if (mpGUIGiveAndTake != nullptr) {
        u32 t0 = mpGUIGiveAndTake->mItemInfoList.mLength;
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(mpGUIGiveAndTake->mBagRefF == 1));
        if (pBag != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->mSupplyData.mAreaID = mAreaId;
            static_cast<sGUIExt*>(sGUI::getInstance())->mSupplyData.mIsCancel = t0 == 0;
            pBag->sItemManager::cItemBag::getAreaMasterSupplyReq<sGUIExt>(static_cast<sGUIExt*>(sGUI::getInstance())->mSupplyData, &::sGUIExt::callbackSuppliesReceive, static_cast<void*>(sGUI::getInstance()));
            static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sGUI::getInstance()) + 8792)) | 512u;
        }
        if (t0 != 0) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 1u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 230u);
        }
        mpGUIGiveAndTake->resetItemInfo();
        mpGUIGiveAndTake->mSleep = true;
        setFlowId(19u);
    } else {
        setFlowId(19u);
    }
}

__attribute__((weak)) void uGUIAreaMaster::setupQuestInfo() {
    DDON_STUB("uGUIAreaMaster::setupQuestInfo")
    /* stub */
}

u32 uGUIAreaMaster::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<int>(mFlowId) <= 15) {
            if ((mFlowId - 9u) <= 1u) {
                if (msg->pSender != mList.mListCtrl.getCtrl()) {
                    if (msg->pSender == mQuestInfo.mScrollCtrl.mpVCtrl) {
                        if (mFlowId == 9) {
                            setFlowId(10u);
                        }
                        if (static_cast<unsigned int>(msg->current) < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                            cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[msg->current]);
                            if (pInfo != nullptr) {
                                if (!pInfo->mIsReward) {
                                    if (!pInfo->mIsSpotButton) {
                                        return 0;
                                    } else {
                                        eventAdjustCursor();
                                        return evCtrlDecide(msg);
                                    }
                                } else {
                                    if (mpInfoLRCtrl != nullptr) {
                                        mpInfoLRCtrl->setCurrentPos(msg->click_vol, false);
                                    }
                                    msg->changeSE = 2;
                                    setInputEvent(70u);
                                    return 0;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    if (mFlowId != 9) {
                        if (mList.mListCtrl.getCtrl() != nullptr) {
                            if (mList.mListCtrl.getCtrl()->getCurrentPos() != mList.mListCtrl.getCtrl()->mOldPos) {
                                setFlowId(9u);
                                msg->changeSE = 2;
                                setInputEvent(70u);
                            }
                        }
                        return 0;
                    } else {
                        if ((mList.mListCtrl.getCtrl() != nullptr) && (mList.mListCtrl.getCtrl()->getCurrentPos() != mList.mListCtrl.getCtrl()->mOldPos)) {
                            msg->changeSE = 2;
                            setInputEvent(70u);
                            return 0;
                        }
                        return evCtrlDecide(msg);
                    }
                }
            } else {
                if (mFlowId != 3) {
                    if (mFlowId == 5) {
                        if (msg->pSender != mList.mListCtrl.getCtrl()) {
                            if (msg->pSender == mQuestInfo.mScrollCtrl.mpVCtrl) {
                                if (static_cast<unsigned int>(msg->current) < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                                    cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[msg->current]);
                                    if (pInfo != nullptr) {
                                        if (pInfo->mIsReward) {
                                            if (mpInfoLRCtrl != nullptr) {
                                                mpInfoLRCtrl->setCurrentPos(msg->click_vol, false);
                                            }
                                            msg->changeSE = 2;
                                            setInputEvent(70u);
                                        } else {
                                            if (pInfo->mIsButton) {
                                                eventAdjustCursor();
                                                return evCtrlDecide(msg);
                                            }
                                        }
                                    }
                                    return 0;
                                }
                            }
                        } else {
                            if (mList.mListCtrl.getCtrl() != nullptr) {
                                if (mList.mListCtrl.getCtrl()->getCurrentPos() != mList.mListCtrl.getCtrl()->mOldPos) {
                                    setFlowId(3u);
                                    msg->changeSE = 2;
                                    setInputEvent(70u);
                                }
                            }
                        }
                    }
                    return 0;
                } else {
                    if (msg->pSender != mList.mListCtrl.getCtrl()) {
                        if (msg->pSender == mQuestInfo.mScrollCtrl.mpVCtrl) {
                            setFlowId(5u);
                            if (static_cast<unsigned int>(msg->current) < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                                cDetailInfo* pInfo = static_cast<cDetailInfo*>(mQuestInfo.mScrollCtrl.mInfoArray.getBuffer()[msg->current]);
                                if (pInfo != nullptr) {
                                    if (pInfo->mIsReward) {
                                        if (mpInfoLRCtrl != nullptr) {
                                            mpInfoLRCtrl->setCurrentPos(msg->click_vol, false);
                                        }
                                        msg->changeSE = 2;
                                        setInputEvent(70u);
                                    } else {
                                        if (pInfo->mIsButton) {
                                            eventAdjustCursor();
                                            return evCtrlDecide(msg);
                                        }
                                    }
                                }
                                return 0;
                            }
                        }
                        return 0;
                    } else {
                        if ((mList.mListCtrl.getCtrl() != nullptr) && (mList.mListCtrl.getCtrl()->getCurrentPos() != mList.mListCtrl.getCtrl()->mOldPos)) {
                            msg->changeSE = 2;
                            setInputEvent(70u);
                            return 0;
                        }
                        return evCtrlDecide(msg);
                    }
                }
            }
        } else {
            if (mFlowId == 16) {
                if (msg->pSender == mList.mListCtrl.mpVCtrl) {
                    msg->changeSE = 2;
                    setInputEvent(70u);
                }
            }
            return 0;
        }
    } else {
        return 0;
    }
}

void uGUIAreaMaster::makeNotice(MT_CTSTR msg) {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
    mpGUISystemMsg->setText(msg, -1);
    sUnit::getInstance()->addBottom(
        static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(static_cast<u32>(getMoveLine()))),
        mpGUISystemMsg,
        getUnitGroup()
    );
    uGUISystemMsg* t1 = mpGUISystemMsg;
    t1->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

bool uGUIAreaMaster::questListSort(const uGUIAreaMaster::cSortData* pA, const uGUIAreaMaster::cSortData* pB, u32 param) {
    if (pA->mpData != nullptr) {
        if (pB->mpData != nullptr) {
            u32 t0 = pA->mpData->getBaseLevel();
            if (t0 == pB->mpData->getBaseLevel()) {
                nQuest::SCHEDULE_ID frame64(pA->mpData->getScheduleId());
                u32 t2 = frame64.toU32();
                nQuest::SCHEDULE_ID frame80(pB->mpData->getScheduleId());
                u32 t4 = frame80.toU32();
                return t4 < t2;
            } else {
                u32 t5 = pA->mpData->getBaseLevel();
                return pB->mpData->getBaseLevel() < t5;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uGUIAreaMaster::clearInfoVisible() {
    setInstanceVisible(mQuestInfo.mpInstNullImg, false);
    setInstanceVisible(mQuestInfo.mpInstNullLv, false);
    setInstanceVisible(mQuestInfo.mpInstNullCondition, false);
    setInstanceVisible(mQuestInfo.mpInstNullItemHeader, false);
    setInstanceVisible(mQuestInfo.mpInstNullCaption, false);
    setInstanceVisible(mQuestInfo.mpInstNullMonster, false);
    setInstanceVisible(mQuestInfo.mpInstNullDeliveryItem, false);
    setInstanceVisible(mQuestInfo.mpInstNullRewardHeader, false);
    setInstanceVisible(mQuestInfo.mpInstNullReward, false);
    setInstanceVisible(mQuestInfo.mpInstNullAP, false);
    setInstanceVisible(mQuestInfo.mpInstNullNoItem, false);
    setInstanceVisible(mQuestInfo.mpInstNullItem, false);
    setInstanceVisible(mQuestInfo.mpInstNullBonus, false);
    for (u32 i = 0; i < 7; ++i) {
        setInstanceVisible(mQuestInfo.mReward[i].mpInstNull, false);
        setInstanceVisible(mQuestInfo.mReward[i].mpInstAnimSpecial, false);
        mQuestInfo.mReward[i].mIcon.setFocus(false);
    }
    setInstanceVisible(mQuestInfo.mpInstAnimRewardBox[0], false);
    setInstanceVisible(mQuestInfo.mpInstAnimRewardBox[1], false);
    setInstanceVisible(mQuestInfo.mpInstAnimRewardBox[2], false);
    setObjectMessage(mQuestInfo.mpObjMsgSelectReward, "", 0, false);
    setObjectMessage(mQuestInfo.mpObjMsgRandomReward, "", 0, false);
    mQuestInfo.mRewardNum = 0;
    for (u32 i = 0; i < 30; ++i) {
        stMonsterItem& item = mQuestInfo.mMonster[i];
        setInstanceVisible(item.mpInstAnim, false);
        setObjectMessage(item.mpObjMsgLv, "", 0, false);
        setObjectMessage(item.mpObjMsgLvVal, "", 0, false);
        setObjectMessage(item.mpObjMsgName, "", 0, false);
    }
    mQuestInfo.mMonsterNum = 0;
    for (u32 i = 0; i < 5; ++i) {
        stDeliverItem& item = mQuestInfo.mDeliverItem[i];
        setInstanceVisible(item.mpInstAnim, false);
        setObjectMessage(item.mpObjMsgName, "", 0, false);
    }
    mQuestInfo.mDeliverItemNum = 0;
    setObjectMessage(mQuestInfo.mpObjMsgCaption, "", 0, false);
    setObjectMessage(mQuestInfo.mpObjMsgClient, "", 0, false);
    for (u32 i = 0; i < 6; ++i) {
        stQuestBonusItem& bonus = mQuestInfo.mBonus[i];
        setInstanceVisible(bonus.mpInstNull, false);
        bonus.mCharge.deleteData();
        setObjectMessage(bonus.mpObjMsgTitle, "", 0, false);
    }
}

uGUIAreaMaster::cDetailInfo* uGUIAreaMaster::addInfo(cGUIInstance* pInst, cGUIObject* pObj, s32 top, s32 bottom, s32 mouse_top) {
    uGUIAreaMaster::cDetailInfo* t0 = new (16u) uGUIAreaMaster::cDetailInfo;
    t0->mTopPos = static_cast<float>(top);
    t0->mBottomPos = static_cast<float>(bottom);
    if (mouse_top != -1) {
        t0->mMouseTopPos = static_cast<float>(mouse_top);
        t0->mMouseBottomPos = static_cast<float>(bottom);
        t0->mpInstPointerTarget = pInst;
        t0->mpObjPointerTarget = pObj;
        t0->mpOwner = this;
        u32 t1 = mQuestInfo.mScrollCtrl.mInfoArray.mLength;
        u32 t2 = mQuestInfo.mScrollCtrl.mInfoArray.mBufsiz;
        if (t1 < t2) {
            mQuestInfo.mScrollCtrl.mInfoArray.mLength = t1 + 1u;
            mQuestInfo.mScrollCtrl.mInfoArray.mpArray[t1] = static_cast<MtObject*>(t0);
            return t0;
        } else {
            void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
            memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
            memcpy(t3, static_cast<const void*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray), static_cast<size_t>(mQuestInfo.mScrollCtrl.mInfoArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray));
            mQuestInfo.mScrollCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t3);
            mQuestInfo.mScrollCtrl.mInfoArray.mBufsiz = t2 + 32u;
            u32 t4 = mQuestInfo.mScrollCtrl.mInfoArray.mLength;
            mQuestInfo.mScrollCtrl.mInfoArray.mLength = t4 + 1u;
            mQuestInfo.mScrollCtrl.mInfoArray.mpArray[t4] = static_cast<MtObject*>(t0);
            return t0;
        }
    } else {
        t0->mpInstPointerTarget = pInst;
        t0->mpObjPointerTarget = pObj;
        t0->mpOwner = this;
        if (t0 != nullptr) {
            u32 t1 = mQuestInfo.mScrollCtrl.mInfoArray.mLength;
            u32 t2 = mQuestInfo.mScrollCtrl.mInfoArray.mBufsiz;
            if (t1 < t2) {
                mQuestInfo.mScrollCtrl.mInfoArray.mLength = t1 + 1u;
                mQuestInfo.mScrollCtrl.mInfoArray.mpArray[t1] = static_cast<MtObject*>(t0);
                return t0;
            } else {
                void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                memcpy(t3, static_cast<const void*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray), static_cast<size_t>(mQuestInfo.mScrollCtrl.mInfoArray.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray));
                mQuestInfo.mScrollCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t3);
                mQuestInfo.mScrollCtrl.mInfoArray.mBufsiz = t2 + 32u;
                u32 t4 = mQuestInfo.mScrollCtrl.mInfoArray.mLength;
                mQuestInfo.mScrollCtrl.mInfoArray.mLength = t4 + 1u;
                mQuestInfo.mScrollCtrl.mInfoArray.mpArray[t4] = static_cast<MtObject*>(t0);
                return t0;
            }
        } else {
            return t0;
        }
    }
}

void uGUIAreaMaster::setupCaptionPos(s32& top_pos, s32& list_pos, bool isClient, bool isAddInfo) {
    setInstanceVisible(mQuestInfo.mpInstNullCaption, true);
    if (mQuestInfo.mpInstNullCaption) {
        mQuestInfo.mpInstNullCaption->setPositionY(static_cast<f32>(list_pos));
    }
    
    const s32 line_num = mQuestInfo.mpObjMsgCaption ? mQuestInfo.mpObjMsgCaption->getLineNum(0) : 0;
    const s32 add_height = (line_num + (isClient ? 0 : -1)) * mVar.mParam_ofst_caption;
    const s32 t1 = mVar.mParam_size_caption;
    cGUIObjTexture* const t2 = mQuestInfo.mpObjTexCaptionBg;
    const f32 t3 = static_cast<f32>(add_height);
    
    if (t2) {
        const f32 t4 = t3 + mQuestInfo.mCaptionBgDefSize;
        MtFloat2 t5;
        t5.x = t2->getSize().x;
        t5.y = t4;
        t2->setSize(t5);
    }
    if (mQuestInfo.mpObjTexCaptionBottom) {
        mQuestInfo.mpObjTexCaptionBottom->setPositionY(t3 + mQuestInfo.mCaptionBottomDefPos);
    }
    
    const s32 height = t1 + add_height;
    if (isAddInfo) {
        addInfo(nullptr, mQuestInfo.mpObjNullCaption, top_pos, list_pos + height, -1);
    }
    list_pos += height;
    top_pos = list_pos;
}

void uGUIAreaMaster::setupMonsterPos(u32 lv, MT_CTSTR name, s32& top_pos, s32& list_pos) {
    if (mQuestInfo.mMonsterNum < mQuestInfo.monster_num) {
        uGUIAreaMaster::stMonsterItem& item = mQuestInfo.mMonster[mQuestInfo.mMonsterNum];
    
        setInstanceVisible(item.mpInstAnim, true);
        cGUIUtility::setPosY(item.mpInstAnim, static_cast<f32>(mVar.mParam_monsterlist * mQuestInfo.mMonsterNum));
    
        setObjectMessage(item.mpObjMsgLv, getCmnMsg(21u), 0u, false);
        mTempStr.format("%d", lv);
        setObjectMessage(item.mpObjMsgLvVal, mTempStr.ptr(), 0u, false);
    
        setObjectMessage(item.mpObjMsgName, name, 0u, false);
    
        s32 height = 0;
        if (mQuestInfo.mMonsterNum == 0) {
            setInstanceVisible(mQuestInfo.mpInstNullMonster, true);
            cGUIUtility::setPosY(mQuestInfo.mpInstNullMonster, static_cast<f32>(list_pos));
            height = mVar.mParam_size_monster;
        } else {
            height = mVar.mParam_monsterlist;
        }
    
        addInfo(nullptr, item.mpObjNullPointer, top_pos, list_pos + height, -1);
    
        list_pos += height;
        top_pos = list_pos;
    
        mQuestInfo.mMonsterNum++;
    }
}

void uGUIAreaMaster::setupDeliverItemPos(u32 num, u32 itemId, s32& top_pos, s32& list_pos) {
    if (mQuestInfo.mDeliverItemNum >= mQuestInfo.deliver_item_num) {
        return;
    }
    rItemList::rItemParam* deliverItem = sItemManager::getInstance()->getItemParam(itemId);
    if (deliverItem == nullptr || itemId == 0) {
        return;
    }
    
    uGUIAreaMaster::stDeliverItem& item = mQuestInfo.mDeliverItem[mQuestInfo.mDeliverItemNum];
    
    setInstanceVisible(item.mpInstAnim, true);
    cGUIUtility::setPosY(item.mpInstAnim, static_cast<f32>(mVar.mParam_monsterlist * mQuestInfo.mDeliverItemNum));
    
    mTempStr.format("%s %s%d", deliverItem->getItemName(), getMsg(35u), num);
    setObjectMessage(item.mpObjMsgName, mTempStr.ptr(), 0u, false);
    
    s32 height = 0;
    if (mQuestInfo.mDeliverItemNum == 0) {
        setInstanceVisible(mQuestInfo.mpInstNullDeliveryItem, true);
        cGUIUtility::setPosY(mQuestInfo.mpInstNullDeliveryItem, static_cast<f32>(list_pos));
        height = mVar.mParam_size_monster;
    } else {
        height = mVar.mParam_monsterlist;
    }
    
    addInfo(nullptr, item.mpObjNullPointer, top_pos, list_pos + height, -1);
    
    list_pos += height;
    top_pos = list_pos;
    
    mQuestInfo.mDeliverItemNum++;
}

void uGUIAreaMaster::setupItemIcon(u32& count, u32 id, u32 num, bool isOffset, bool isSpecial) {
    if (count < sizeof(mQuestInfo.mReward) / sizeof(mQuestInfo.mReward[0])) {
        stRewardItem& reward = mQuestInfo.mReward[count];
        setInstanceVisible(reward.mpInstNull, true);
        const f32 base_pos = cGUIUtility::getPosX(mQuestInfo.mReward[0].mpInstNull);
        const s32 offset = mVar.mParam_reward;
        const s32 offset2 = mVar.mParam_spacing_reward;
        const f32 pos = base_pos + (offset * count + (isOffset ? offset2 : 0));
        cGUIUtility::setPosX(reward.mpInstNull, pos);
        reward.mIcon.setIconFromId(id);
        reward.mIcon.setFocus(false);
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(id);
        if (pParam != nullptr) {
            if (pParam->getItemCategory() != rItemList::CATEGORY_ARMS) {
                reward.mIcon.setNum(num);
            } else {
                reward.mIcon.setGrade(pParam->getGrade());
            }
        }
        setInstanceVisible(reward.mpInstAnimSpecial, isSpecial);
        count++;
    }
}

void uGUIAreaMaster::setupUnkownIcon(u32& count, bool isOffset) {
    if (count < sizeof(mQuestInfo.mReward) / sizeof(mQuestInfo.mReward[0])) {
        stRewardItem& reward = mQuestInfo.mReward[count];
        setInstanceVisible(reward.mpInstNull, true);
        const f32 base_pos = cGUIUtility::getPosX(mQuestInfo.mReward[0].mpInstNull);
        const s32 offset = mVar.mParam_reward;
        const s32 offset2 = mVar.mParam_spacing_reward;
        const f32 pos = base_pos + (offset * count + (isOffset ? offset2 : 0));
        cGUIUtility::setPosX(reward.mpInstNull, pos);
        reward.mIcon.setUnknown(false);
        reward.mIcon.setFocus(false);
        setInstanceVisible(reward.mpInstAnimSpecial, false);
        count++;
    }
}

void uGUIAreaMaster::setupBonusPos(uGUIAreaMaster::stQuestBonusItem& bonus, s32& top_pos, s32& list_pos, s32 bonus_top) {
    const s32 title_length = 22;
    const s32 line_length = 20;
    const s32 bonus_margin = 14;
    
    setInstanceVisible(bonus.mpInstNull, true);
    cGUIUtility::setPosY(bonus.mpInstNull, static_cast<f32>(list_pos - bonus_top));
    
    const u32 line_num = cGUIUtility::getMsgLineNum(bonus.mpObjMsgCaption);
    s32 bonus_length = title_length + line_length * line_num;
    cGUIUtility::setPosY(bonus.mpObjPolyLine, static_cast<f32>(bonus_length));
    
    addInfo(bonus.mpInstAnim, nullptr, top_pos, list_pos + bonus_length, -1);
    
    list_pos += bonus_length + bonus_margin;
    top_pos = list_pos;
}

bool uGUIAreaMaster::isDrawMap() {
    switch (getFlowType(mFlowId)) {
    case FLOW_TYPE_QUEST: {
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            if (pInfo->mIndexData.getScheduleId() != nQuest::INVALID_SCHEDULE_ID) {
            return pInfo->mIsBought || pInfo->mIsRelease;
        }
        }
        break;
    }
    case FLOW_TYPE_SPOT: {
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            const cAreaMasterSpotData* pSpotData = getSpotData(pInfo->mId);
            if (pSpotData != nullptr) {
                return !pSpotData->mPosHide;
            }
        }
        break;
    }
    }
    return false;
}

__attribute__((weak)) void uGUIAreaMaster::setupSpotInfo() {
    DDON_STUB("uGUIAreaMaster::setupSpotInfo")
    /* stub */
}

void uGUIAreaMaster::makeYesNoDialog() {
    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
    mpGUISystemMsg = t0;
    t0->mMode = 2;
    t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
    uGUISystemMsg* t1 = mpGUISystemMsg;
    t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
    mpGUISystemMsg->setDefaultChoicePos(1, -1);
    mpGUISystemMsg->setCancelChoicePos(1, -1);
    sUnit* t2 = sUnit::getInstance();
    t2->addBottom(static_cast<MOVE_LINE>(t2->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
    mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

bool uGUIAreaMaster::reqCostRecover() {
    mIsPawnExpeditionReqSuccess = false;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPawnExpeditionChargeSallyCount();
}

void uGUIAreaMaster::callbackPawnExpeditionReq() {
    mIsPawnExpeditionReqSuccess = true;
}

bool uGUIAreaMaster::reqSallyInfo() {
    mIsPawnExpeditionReqSuccess = false;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionGetSallyInfo();
}

bool uGUIAreaMaster::reqSally() {
    mIsPawnExpeditionReqSuccess = false;
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            if (pInfo->mItemType > 1) {
                return false;
            } else {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPawnExpeditionSally(mAreaId, pInfo->mId);
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool uGUIAreaMaster::reqGoldSally() {
    mIsPawnExpeditionReqSuccess = false;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPawnExpeditionChargeGoldenSally();
}

void uGUIAreaMaster::updateWait() {
}

bool uGUIAreaMaster::requestAreaMasterInfo() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaMasterInfo(mAreaId);
}

void uGUIAreaMaster::callbackAreaMasterInfo() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServer(mFlowIdNext);
}

bool uGUIAreaMaster::requestGetSupplyList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaSupplyInfoList(mAreaId);
}

void uGUIAreaMaster::callbackGetSupplyList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServer(mFlowIdNext);
}

bool uGUIAreaMaster::requestGetQuestList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAreaQuestInfoList(mAreaId);
}

void uGUIAreaMaster::callbackGetQuestList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServer(mFlowIdNext);
}

bool uGUIAreaMaster::requestBuyQuestInfo() {
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    u32 t1 = mAreaId;
    return t0->buyAreaQuestInfo(t1, mScheduleId.toU32());
}

void uGUIAreaMaster::callbackBuyQuestInfo() {
    mRequestFlag = (mRequestFlag & 0xFFFFFFF3u) | 4u;
    requestServer(mFlowIdNext);
}

bool uGUIAreaMaster::requestGetSpotInfoList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSpotInfoList(mAreaId);
}

void uGUIAreaMaster::callbackGetSpotInfoList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFEFu;
    requestServer(mFlowIdNext);
}

const MtDTI& uGUIAreaMaster::getDTI() const {
    return uGUIAreaMaster::DTI;
}

const MtDTI& uGUIAreaMaster::cSuppliesItem::getDTI() const {
    return uGUIAreaMaster::cSuppliesItem::DTI;
}

uGUIAreaMaster::stQuestInfo::stQuestInfo() : mpInstNullImg(nullptr), mpInstNullLv(nullptr), mpInstNullCondition(nullptr), mpInstNullItemHeader(nullptr), mpInstNullCaption(nullptr), mpInstNullMonster(nullptr), mpInstNullDeliveryItem(nullptr), mpInstNullRewardHeader(nullptr), mpInstNullReward(nullptr), mpInstNullAP(nullptr), mpInstNullNoItem(nullptr), mpInstNullItem(nullptr), mpInstNullBonus(nullptr), mpInstAnimMask(nullptr), mpInstAnimEmblem(nullptr), mpInstAnimMonsterHeader(nullptr), mpInstAnimDeliverItemHeader(nullptr), mpInstAnimPeriod(nullptr), mpInstAnimAreaPoint(nullptr), mpObjMsgQuestTitle(nullptr), mpObjMsgSpotTitle(nullptr), mpObjMsgRecommend(nullptr), mpObjMsgLv(nullptr), mpObjMsgLvVal(nullptr), mpObjMsgConditionHeader(nullptr), mpObjMsgCondition(nullptr), mpObjMsgCaption(nullptr), mpObjMsgClient(nullptr), mpObjMsgAreaName(nullptr), mpObjMsgAreaPointVal(nullptr), mpObjMsgAreaPointUnit(nullptr), mpObjMsgAreaPointUnknown(nullptr), mpObjMsgMonster(nullptr), mpObjMsgDeliveryItem(nullptr), mpObjMsgMonsterUnknown(nullptr), mpObjMsgSelectReward(nullptr), mpObjMsgRandomReward(nullptr), mpObjMsgBonus(nullptr), mpObjMsgBonusUnknown(nullptr), mpObjMsgPeriod(nullptr), mpObjMsgReward(nullptr), mpObjMsgItem(nullptr), mpObjMsgNoItem(nullptr), mpObjNullCondition(nullptr), mpObjNullCaption(nullptr), mpObjNullReward(nullptr), mpObjNullMonster(nullptr), mpObjNullDeliveryItem(nullptr), mpObjTexSpotImg(nullptr), mpObjTexCaptionBg(nullptr), mpObjTexCaptionBottom(nullptr), mNowScheduleId(nQuest::INVALID_SCHEDULE_ID), mRewardIndex(0), mRewardNum(0), mMonsterNum(0), mDeliverItemNum(0), mUpdateTimer(0.0f), mCaptionBgDefSize(0.0f), mCaptionBottomDefPos(0.0f), mIsUpdate(false) {
    mpInstAnimRewardBox[0] = mpInstAnimRewardBox[1] = mpInstAnimRewardBox[2] = nullptr;
}

uGUIAreaMaster::stList::stList() {
    DDON_STUB("uGUIAreaMaster::stList::stList")
    /* stub */
}

const MtDTI& uGUIAreaMaster::cSuppliesInfo::getDTI() const {
    return uGUIAreaMaster::cSuppliesInfo::DTI;
}

const MtDTI& uGUIAreaMaster::cSuppliesHeaderInfo::getDTI() const {
    return uGUIAreaMaster::cSuppliesHeaderInfo::DTI;
}

const MtDTI& uGUIAreaMaster::cSuppliesHeaderItem::getDTI() const {
    return uGUIAreaMaster::cSuppliesHeaderItem::DTI;
}

const MtDTI& uGUIAreaMaster::cDetailInfo::getDTI() const {
    return uGUIAreaMaster::cDetailInfo::DTI;
}

void uGUIAreaMaster::cDetailInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (mpOwner == nullptr) {
        return;
    }
    mpOwner->setupMouseCollision(pCtrl, pos, mIsReward, mIsButton, mIsSpotButton);
}

void uGUIAreaMaster::setupMouseCollision(cControl* pCtrl, s32 pos, bool isReward, bool isButton, bool isQuickParty) {
    if (!isReward) {
        if (isButton) {
            if (pCtrl != nullptr) {
                cGUIInstAnimation* t1 = mQuestInfo.mButton.mpInstance;
                pCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(t1), static_cast<cGUIObject*>((&mQuestInfo.mButton)->getMouseOverObject()), pos, -1);
                return;
            }
        } else {
            if (pCtrl != nullptr) {
                if (isQuickParty) {
                    pCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mQuestInfo.mQuickParty.mpInstAnim), static_cast<cGUIObject*>(nullptr), pos, -1);
                    return;
                }
            }
        }
    } else {
        if (mQuestInfo.mRewardNum != 0) {
            u32 v0_0 = mQuestInfo.mRewardNum;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (pCtrl == nullptr) {
                    v1_0 = v0_0;
                } else {
                    cGUIInstAnimation* t0 = mQuestInfo.mReward[i0_3].mIcon.mpInstance;
                    pCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(t0), static_cast<cGUIObject*>((&mQuestInfo.mReward[i0_3].mIcon)->getMouseOverObject()), pos, static_cast<s32>(i0_3));
                    v1_0 = mQuestInfo.mRewardNum;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

const MtDTI& uGUIAreaMaster::cPointInfo::getDTI() const {
    return uGUIAreaMaster::cPointInfo::DTI;
}

const MtDTI& uGUIAreaMaster::cPointItem::getDTI() const {
    return uGUIAreaMaster::cPointItem::DTI;
}

const MtDTI& uGUIAreaMaster::cListInfo::getDTI() const {
    return uGUIAreaMaster::cListInfo::DTI;
}

const MtDTI& uGUIAreaMaster::cPawnListItem::getDTI() const {
    return uGUIAreaMaster::cPawnListItem::DTI;
}

const MtDTI& uGUIAreaMaster::cListItem::getDTI() const {
    return uGUIAreaMaster::cListItem::DTI;
}

inline uGUIAreaMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::MyDTI uGUIAreaMaster::DTI("uGUIAreaMaster", &::uGUIBase::DTI, 38432ul, 0u, 0u);

inline uGUIAreaMaster::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cListItem::MyDTI uGUIAreaMaster::cListItem::DTI("uGUIAreaMaster::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 216ul, 0u, 0u);

inline uGUIAreaMaster::cPawnListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cPawnListItem::MyDTI uGUIAreaMaster::cPawnListItem::DTI("uGUIAreaMaster::cPawnListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

inline uGUIAreaMaster::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cListInfo::MyDTI uGUIAreaMaster::cListInfo::DTI("uGUIAreaMaster::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

inline uGUIAreaMaster::cPointItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cPointItem::MyDTI uGUIAreaMaster::cPointItem::DTI("uGUIAreaMaster::cPointItem", &::uGUIBase::cScrollListItemBase::DTI, 376ul, 0u, 0u);

inline uGUIAreaMaster::cPointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cPointInfo::MyDTI uGUIAreaMaster::cPointInfo::DTI("uGUIAreaMaster::cPointInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIAreaMaster::cDetailInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cDetailInfo::MyDTI uGUIAreaMaster::cDetailInfo::DTI("uGUIAreaMaster::cDetailInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUIAreaMaster::cSuppliesHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesHeaderItem::MyDTI uGUIAreaMaster::cSuppliesHeaderItem::DTI("uGUIAreaMaster::cSuppliesHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUIAreaMaster::cSuppliesHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesHeaderInfo::MyDTI uGUIAreaMaster::cSuppliesHeaderInfo::DTI("uGUIAreaMaster::cSuppliesHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIAreaMaster::cSuppliesItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesItem::MyDTI uGUIAreaMaster::cSuppliesItem::DTI("uGUIAreaMaster::cSuppliesItem", &::uGUIBase::cScrollListItemBase::DTI, 480ul, 0u, 0u);

inline uGUIAreaMaster::cSuppliesInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesInfo::MyDTI uGUIAreaMaster::cSuppliesInfo::DTI("uGUIAreaMaster::cSuppliesInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

template MtTypedArray<uGUIAreaMaster::cSortData>::~MtTypedArray();

template MtTypedArray<nQuest::cGUIAreaMasterData>::~MtTypedArray();

template sItemManager::stRequest* sItemManager::cItemBag::getAreaMasterSupplyReq<sGUIExt>(sItemManager::cItemBag::cAreaMasterSuppyData&, void(sGUIExt::*)(void*), void*);

template uGUIBase::cHorizontalList* uGUIBase::createControl<uGUIBase::cHorizontalList>(int, const unsigned int*, int);

