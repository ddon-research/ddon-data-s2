// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "rAreaMasterSpotData.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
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

const MtDTI& uGUIAreaMaster::getDTI() const {
    return uGUIAreaMaster::DTI;
}

void* uGUIAreaMaster::operator new(size_t sz, u32 align) {
    return uGUIAreaMaster::getAllocator()->memAlloc(sz, align, uGUIAreaMaster::DTI.getID());
}

__attribute__((weak)) void uGUIAreaMaster::setupMouseCollision(cControl* pCtrl, s32 pos, bool isReward, bool isButton, bool isQuickParty) {
    DDON_STUB("uGUIAreaMaster::setupMouseCollision")
    /* stub */
}

__attribute__((noinline)) uGUIAreaMaster::~uGUIAreaMaster() {
    DDON_STUB("uGUIAreaMaster::~uGUIAreaMaster")
    /* stub */
}

void uGUIAreaMaster::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

__attribute__((weak)) bool uGUIAreaMaster::loadResource() {
    DDON_STUB("uGUIAreaMaster::loadResource")
    return {};
}

__attribute__((weak)) void uGUIAreaMaster::setup() {
    DDON_STUB("uGUIAreaMaster::setup")
    /* stub */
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
    // Approximate from the ELF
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

void uGUIAreaMaster::setMenuMode(u32 area_id, u32 mode) {
    mAreaId = area_id;
    mMode = mode;
}

__attribute__((weak)) void uGUIAreaMaster::adjustScale() {
    DDON_STUB("uGUIAreaMaster::adjustScale")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIAreaMaster::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setProcess(u32 flow_id, bool isInit) {
    DDON_STUB("uGUIAreaMaster::setProcess")
    /* stub */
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

__attribute__((weak)) void uGUIAreaMaster::moveInput() {
    DDON_STUB("uGUIAreaMaster::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::moveEvent() {
    DDON_STUB("uGUIAreaMaster::moveEvent")
    /* stub */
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

__attribute__((weak)) void uGUIAreaMaster::updateMove() {
    DDON_STUB("uGUIAreaMaster::updateMove")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::updateWait() {
}

__attribute__((weak)) void uGUIAreaMaster::initTop() {
    DDON_STUB("uGUIAreaMaster::initTop")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::decideTop() {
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

__attribute__((weak)) void uGUIAreaMaster::initQuest() {
    DDON_STUB("uGUIAreaMaster::initQuest")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::createQuestList() {
    DDON_STUB("uGUIAreaMaster::createQuestList")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::clearInfoVisible() {
    // Approximate from the ELF
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullImg), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullLv), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullCondition), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullItemHeader), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullCaption), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullMonster), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullDeliveryItem), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullRewardHeader), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullReward), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullAP), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullNoItem), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullItem), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstNullBonus), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[0].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[0].mpInstAnimSpecial), false);
    mQuestInfo.mReward[0].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[1].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[1].mpInstAnimSpecial), false);
    mQuestInfo.mReward[1].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[2].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[2].mpInstAnimSpecial), false);
    mQuestInfo.mReward[2].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[3].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[3].mpInstAnimSpecial), false);
    mQuestInfo.mReward[3].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[4].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[4].mpInstAnimSpecial), false);
    mQuestInfo.mReward[4].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[5].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[5].mpInstAnimSpecial), false);
    mQuestInfo.mReward[5].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[6].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mReward[6].mpInstAnimSpecial), false);
    mQuestInfo.mReward[6].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstAnimRewardBox[0]), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstAnimRewardBox[1]), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mpInstAnimRewardBox[2]), false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mpObjMsgSelectReward), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mpObjMsgRandomReward), "", 0u, false);
    mQuestInfo.mRewardNum = 0;
    for (unsigned int i0_3 = 0; i0_3 != 1200; i0_3 = i0_3 + 40u) {
        setInstanceVisible(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 26672)), false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 26688)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 26696)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 26704)), "", 0u, false);
    }
    mQuestInfo.mMonsterNum = 0;
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mDeliverItem[0].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mDeliverItem[0].mpObjMsgName), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mDeliverItem[1].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mDeliverItem[1].mpObjMsgName), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mDeliverItem[2].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mDeliverItem[2].mpObjMsgName), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mDeliverItem[3].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mDeliverItem[3].mpObjMsgName), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mDeliverItem[4].mpInstAnim), false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mDeliverItem[4].mpObjMsgName), "", 0u, false);
    mQuestInfo.mDeliverItemNum = 0;
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mpObjMsgCaption), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mpObjMsgClient), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mBonus[0].mpInstNull), false);
    mQuestInfo.mBonus[0].mCharge.deleteData();
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mBonus[0].mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mBonus[1].mpInstNull), false);
    mQuestInfo.mBonus[1].mCharge.deleteData();
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mBonus[1].mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mBonus[2].mpInstNull), false);
    mQuestInfo.mBonus[2].mCharge.deleteData();
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mBonus[2].mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mBonus[3].mpInstNull), false);
    mQuestInfo.mBonus[3].mCharge.deleteData();
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mBonus[3].mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mBonus[4].mpInstNull), false);
    mQuestInfo.mBonus[4].mCharge.deleteData();
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mBonus[4].mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mQuestInfo.mBonus[5].mpInstNull), false);
    mQuestInfo.mBonus[5].mCharge.deleteData();
    setObjectMessage(static_cast<cGUIObject*>(mQuestInfo.mBonus[5].mpObjMsgTitle), "", 0u, false);
}

__attribute__((weak)) void uGUIAreaMaster::setupQuestInfo() {
    DDON_STUB("uGUIAreaMaster::setupQuestInfo")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupCaptionPos(s32& top_pos, s32& list_pos, bool isClient, bool isAddInfo) {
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

__attribute__((weak)) void uGUIAreaMaster::setupMonsterPos(u32 lv, MT_CTSTR name, s32& top_pos, s32& list_pos) {
    DDON_STUB("uGUIAreaMaster::setupMonsterPos")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupDeliverItemPos(u32 num, u32 itemId, s32& top_pos, s32& list_pos) {
    DDON_STUB("uGUIAreaMaster::setupDeliverItemPos")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupBonusPos(uGUIAreaMaster::stQuestBonusItem& bonus, s32& top_pos, s32& list_pos, s32 bonus_top) {
    DDON_STUB("uGUIAreaMaster::setupBonusPos")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::updateQuestInfo() {
    DDON_STUB("uGUIAreaMaster::updateQuestInfo")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupItemIcon(u32& count, u32 id, u32 num, bool isOffset, bool isSpecial) {
    DDON_STUB("uGUIAreaMaster::setupItemIcon")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupUnkownIcon(u32& count, bool isOffset) {
    DDON_STUB("uGUIAreaMaster::setupUnkownIcon")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupQuestConfirm() {
    DDON_STUB("uGUIAreaMaster::setupQuestConfirm")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::adjustQuestListCursor() {
    DDON_STUB("uGUIAreaMaster::adjustQuestListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::adjustQuestInfoCursor() {
    DDON_STUB("uGUIAreaMaster::adjustQuestInfoCursor")
    /* stub */
}

__attribute__((weak)) uGUIAreaMaster::cDetailInfo* uGUIAreaMaster::addInfo(cGUIInstance* pInst, cGUIObject* pObj, s32 top, s32 bottom, s32 mouse_top) {
    DDON_STUB("uGUIAreaMaster::addInfo")
    return nullptr;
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

__attribute__((weak)) void uGUIAreaMaster::hideDetailItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

__attribute__((weak)) void uGUIAreaMaster::initSpot() {
    DDON_STUB("uGUIAreaMaster::initSpot")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::createSpotList() {
    DDON_STUB("uGUIAreaMaster::createSpotList")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setupSpotInfo() {
    DDON_STUB("uGUIAreaMaster::setupSpotInfo")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::adjustSpotListCursor() {
    DDON_STUB("uGUIAreaMaster::adjustSpotListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::adjustSpotInfoCursor() {
    DDON_STUB("uGUIAreaMaster::adjustSpotInfoCursor")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::updatePawnExpedition() {
    DDON_STUB("uGUIAreaMaster::updatePawnExpedition")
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

__attribute__((weak)) void uGUIAreaMaster::makeNotice(MT_CTSTR msg) {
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

bool uGUIAreaMaster::reqCostRecover() {
    mIsPawnExpeditionReqSuccess = false;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPawnExpeditionChargeSallyCount();
}

bool uGUIAreaMaster::reqSallyInfo() {
    mIsPawnExpeditionReqSuccess = false;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionGetSallyInfo();
}

bool uGUIAreaMaster::reqSally() {
    // Approximate from the ELF
    mIsPawnExpeditionReqSuccess = false;
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 32)) > 1) {
                return false;
            } else {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqPawnExpeditionSally(mAreaId, *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 72));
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

void uGUIAreaMaster::callbackPawnExpeditionReq() {
    mIsPawnExpeditionReqSuccess = true;
}

__attribute__((weak)) void uGUIAreaMaster::initHistory() {
    DDON_STUB("uGUIAreaMaster::initHistory")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::createHistoryList() {
    DDON_STUB("uGUIAreaMaster::createHistoryList")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::adjustHistoryCursor(bool isImmediate) {
    DDON_STUB("uGUIAreaMaster::adjustHistoryCursor")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::createSuppliesList() {
    DDON_STUB("uGUIAreaMaster::createSuppliesList")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::adjustSuppliesListCursor(bool isImmediate) {
    DDON_STUB("uGUIAreaMaster::adjustSuppliesListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::initSuppliesReceive() {
    DDON_STUB("uGUIAreaMaster::initSuppliesReceive")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::decideSuppliesReceive() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIAreaMaster::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIAreaMaster::setupListItem")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUIAreaMaster::hideListItem")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::setDrawMap(bool isDraw) {
    // Approximate from the ELF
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

__attribute__((weak)) bool uGUIAreaMaster::isDrawMap() {
    DDON_STUB("uGUIAreaMaster::isDrawMap")
    return {};
}

__attribute__((weak)) bool uGUIAreaMaster::setupQuestMap() {
    DDON_STUB("uGUIAreaMaster::setupQuestMap")
    return {};
}

void uGUIAreaMaster::setupSpotMap() {
    // Approximate from the ELF
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 32)) > 1) {
                return;
            } else {
                if (mpSpotRes != nullptr) {
                    unsigned int v0_11 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 72);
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

__attribute__((weak)) void uGUIAreaMaster::setupLargeMap() {
    DDON_STUB("uGUIAreaMaster::setupLargeMap")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::updateLargeMap() {
    DDON_STUB("uGUIAreaMaster::updateLargeMap")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::updateDetail() {
    DDON_STUB("uGUIAreaMaster::updateDetail")
    /* stub */
}

__attribute__((weak)) void uGUIAreaMaster::calcMapPos(bool in_force) {
    DDON_STUB("uGUIAreaMaster::calcMapPos")
    /* stub */
}

bool uGUIAreaMaster::questListSort(const uGUIAreaMaster::cSortData* pA, const uGUIAreaMaster::cSortData* pB, u32 param) {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIAreaMaster::requestServer(u32 next_flow_id) {
    DDON_STUB("uGUIAreaMaster::requestServer")
    /* stub */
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

__attribute__((weak)) void uGUIAreaMaster::eventAdjustCursor() {
    DDON_STUB("uGUIAreaMaster::eventAdjustCursor")
    /* stub */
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

__attribute__((weak)) u32 uGUIAreaMaster::evCtrlDecide(cControl::Message* msg) {
    // Approximate from the ELF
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
                    if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 32)) <= 1) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 92)) == 0) {
                                if (mQuestInfo.mScrollCtrl.getCtrl() != nullptr) {
                                    if (mQuestInfo.mScrollCtrl.getCtrl()->mItemNum == (mQuestInfo.mScrollCtrl.getCtrl()->getCurrentPos() + 1)) {
                                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 93)) == 0) {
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
                            if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)] != nullptr) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]) + 66)) != 0) {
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
                        if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)] != nullptr) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]) + 66)) != 0) {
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
                    if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 32)) <= 1) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 92)) == 0) {
                                if (mQuestInfo.mScrollCtrl.getCtrl() != nullptr) {
                                    if (mQuestInfo.mScrollCtrl.getCtrl()->mItemNum == (mQuestInfo.mScrollCtrl.getCtrl()->getCurrentPos() + 1)) {
                                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 93)) == 0) {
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
                            if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)] != nullptr) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]) + 66)) != 0) {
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
                        if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)] != nullptr) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[static_cast<int>(mQuestInfo.mScrollCtrl.mListPos)]) + 66)) != 0) {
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

u32 uGUIAreaMaster::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUIAreaMaster::evCtrlCheck(cControl::Message* msg) {
    // Approximate from the ELF
    if ((mFlowId - 9u) <= 1u) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 32)) <= 1) {
                    if (mpSpotRes != nullptr) {
                        unsigned int v0_10 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 72);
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

u32 uGUIAreaMaster::evCtrlMouseClick(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (static_cast<int>(mFlowId) <= 15) {
            if ((mFlowId - 9u) <= 1u) {
                if (msg->pSender != mList.mListCtrl.getCtrl()) {
                    if (msg->pSender == mQuestInfo.mScrollCtrl.mpVCtrl) {
                        if (mFlowId == 9) {
                            setFlowId(10u);
                        }
                        if (static_cast<unsigned int>(msg->current) < mQuestInfo.mScrollCtrl.mInfoArray.mLength) {
                            if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current] != nullptr) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current]) + 64)) == 0) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current]) + 66)) == 0) {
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
                                    if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current] != nullptr) {
                                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current]) + 64)) != 0) {
                                            if (mpInfoLRCtrl != nullptr) {
                                                mpInfoLRCtrl->setCurrentPos(msg->click_vol, false);
                                            }
                                            msg->changeSE = 2;
                                            setInputEvent(70u);
                                        } else {
                                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current]) + 65)) != 0) {
                                                eventAdjustCursor();
                                                return evCtrlDecide(msg);
                                            }
                                        }
                                    }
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
                                if (mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current] != nullptr) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current]) + 64)) != 0) {
                                        if (mpInfoLRCtrl != nullptr) {
                                            mpInfoLRCtrl->setCurrentPos(msg->click_vol, false);
                                        }
                                        msg->changeSE = 2;
                                        setInputEvent(70u);
                                    } else {
                                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mQuestInfo.mScrollCtrl.mInfoArray.mpArray[msg->current]) + 65)) != 0) {
                                            eventAdjustCursor();
                                            return evCtrlDecide(msg);
                                        }
                                    }
                                }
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

inline uGUIAreaMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::MyDTI uGUIAreaMaster::DTI("uGUIAreaMaster", &::uGUIBase::DTI, 38432ul, 0u, 0u);

MtObject* uGUIAreaMaster::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster;
}

uGUIAreaMaster::stList::stList() {
    DDON_STUB("uGUIAreaMaster::stList::stList")
    /* stub */
}

const MtDTI& uGUIAreaMaster::cListItem::getDTI() const {
    return uGUIAreaMaster::cListItem::DTI;
}

inline uGUIAreaMaster::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cListItem::MyDTI uGUIAreaMaster::cListItem::DTI("uGUIAreaMaster::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 216ul, 0u, 0u);

MtObject* uGUIAreaMaster::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cListItem;
}

const MtDTI& uGUIAreaMaster::cPawnListItem::getDTI() const {
    return uGUIAreaMaster::cPawnListItem::DTI;
}

inline uGUIAreaMaster::cPawnListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cPawnListItem::MyDTI uGUIAreaMaster::cPawnListItem::DTI("uGUIAreaMaster::cPawnListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

MtObject* uGUIAreaMaster::cPawnListItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cPawnListItem;
}

const MtDTI& uGUIAreaMaster::cPointItem::getDTI() const {
    return uGUIAreaMaster::cPointItem::DTI;
}

inline uGUIAreaMaster::cPointItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cPointItem::MyDTI uGUIAreaMaster::cPointItem::DTI("uGUIAreaMaster::cPointItem", &::uGUIBase::cScrollListItemBase::DTI, 376ul, 0u, 0u);

MtObject* uGUIAreaMaster::cPointItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cPointItem;
}

const MtDTI& uGUIAreaMaster::cSuppliesHeaderItem::getDTI() const {
    return uGUIAreaMaster::cSuppliesHeaderItem::DTI;
}

inline uGUIAreaMaster::cSuppliesHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesHeaderItem::MyDTI uGUIAreaMaster::cSuppliesHeaderItem::DTI("uGUIAreaMaster::cSuppliesHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUIAreaMaster::cSuppliesHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesHeaderItem;
}

const MtDTI& uGUIAreaMaster::cSuppliesItem::getDTI() const {
    return uGUIAreaMaster::cSuppliesItem::DTI;
}

inline uGUIAreaMaster::cSuppliesItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesItem::MyDTI uGUIAreaMaster::cSuppliesItem::DTI("uGUIAreaMaster::cSuppliesItem", &::uGUIBase::cScrollListItemBase::DTI, 480ul, 0u, 0u);

MtObject* uGUIAreaMaster::cSuppliesItem::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesItem;
}

uGUIAreaMaster::stQuestInfo::stQuestInfo() {
    DDON_STUB("uGUIAreaMaster::stQuestInfo::stQuestInfo")
    /* stub */
}

uGUIAreaMaster::cSpotTexLoader::~cSpotTexLoader() {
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

inline uGUIAreaMaster::cDetailInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cDetailInfo::MyDTI uGUIAreaMaster::cDetailInfo::DTI("uGUIAreaMaster::cDetailInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

MtObject* uGUIAreaMaster::cDetailInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cDetailInfo;
}

const MtDTI& uGUIAreaMaster::cListInfo::getDTI() const {
    return uGUIAreaMaster::cListInfo::DTI;
}

inline uGUIAreaMaster::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cListInfo::MyDTI uGUIAreaMaster::cListInfo::DTI("uGUIAreaMaster::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIAreaMaster::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIAreaMaster::cListInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIAreaMaster::cPointInfo::getDTI() const {
    return uGUIAreaMaster::cPointInfo::DTI;
}

inline uGUIAreaMaster::cPointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cPointInfo::MyDTI uGUIAreaMaster::cPointInfo::DTI("uGUIAreaMaster::cPointInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIAreaMaster::cPointInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cPointInfo;
}

const MtDTI& uGUIAreaMaster::cSuppliesHeaderInfo::getDTI() const {
    return uGUIAreaMaster::cSuppliesHeaderInfo::DTI;
}

inline uGUIAreaMaster::cSuppliesHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesHeaderInfo::MyDTI uGUIAreaMaster::cSuppliesHeaderInfo::DTI("uGUIAreaMaster::cSuppliesHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIAreaMaster::cSuppliesHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesHeaderInfo;
}

const MtDTI& uGUIAreaMaster::cSuppliesInfo::getDTI() const {
    return uGUIAreaMaster::cSuppliesInfo::DTI;
}

inline uGUIAreaMaster::cSuppliesInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAreaMaster::cSuppliesInfo::MyDTI uGUIAreaMaster::cSuppliesInfo::DTI("uGUIAreaMaster::cSuppliesInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIAreaMaster::cSuppliesInfo::MyDTI::newInstance() const {
    return new (16u) uGUIAreaMaster::cSuppliesInfo;
}

template MtTypedArray<nQuest::cGUIAreaMasterData>::~MtTypedArray();

