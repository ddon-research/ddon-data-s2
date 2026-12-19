// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIRimWarp.h"
#include "Protocol/PacketData/Clan.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Warp.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rWarpLocation.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIRimWarp::getDTI() const {
    return uGUIRimWarp::DTI;
}

void* uGUIRimWarp::operator new(size_t sz, u32 align) {
    return uGUIRimWarp::getAllocator()->memAlloc(sz, align, uGUIRimWarp::DTI.getID());
}

__attribute__((noinline)) uGUIRimWarp::~uGUIRimWarp() {
    // Approximate from the ELF
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpWarpLoc != nullptr) {
        mpWarpLoc->release();
        mpWarpLoc = nullptr;
    }
    if (mpLobbyWarpLoc == nullptr) {
        return;
    }
    mpLobbyWarpLoc->release();
    mpLobbyWarpLoc = nullptr;
}

void uGUIRimWarp::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMenuType", &mMenuType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlowId", &mFlowId, 0u, 0u);
}

bool uGUIRimWarp::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_WARP_GUI"), 129u, 1467795096l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpLobbyWarpLoc == nullptr) && ((mpLobbyWarpLoc = static_cast<rWarpLocation*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_LOBBYWARPLOCATIONLIST_WAL"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpWarpLoc == nullptr) && ((mpWarpLoc = static_cast<rWarpLocation*>(uiCreateResource(rArchiveListArray::convTagId("gui_cmn"), rArchiveListArray::convSearchId("RES_ID_WARPLOCATIONLIST_WAL"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIRimWarp::setup() {
    DDON_STUB("uGUIRimWarp::setup")
    /* stub */
}

void uGUIRimWarp::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIRimWarp::updatePtr() {
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

__attribute__((weak)) s32 uGUIRimWarp::getStageNo() {
    DDON_STUB("uGUIRimWarp::getStageNo")
    return {};
}

__attribute__((weak)) u32 uGUIRimWarp::getPosNo() {
    DDON_STUB("uGUIRimWarp::getPosNo")
    return {};
}

__attribute__((weak)) void uGUIRimWarp::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUIRimWarp::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::setPlayFlow(u32 flow_id) {
    DDON_STUB("uGUIRimWarp::setPlayFlow")
    /* stub */
}

void uGUIRimWarp::moveInput() {
    switch (mFlowId - 3u) {
        case 0:
        {
            mDialog.mClose.execute();
            if (mpDialogCtrl != nullptr) {
                mpDialogCtrl->execute();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            } else {
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            }
            break;
        }
        case 1:
        {
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            } else {
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            }
            break;
        }
        case 4:
        {
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            } else {
                mMain.mClose.execute();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                } else {
                    if (mpCancelCtrl != nullptr) {
                        mpCancelCtrl->execute();
                    }
                }
            }
            break;
        }
        case 6:
        {
            mMain.mClose.execute();
            mList.mListCtrl.executeCtrl();
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            } else {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            }
            break;
        }
        default:
        {
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            } else {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            }
            break;
        }
    }
}

void uGUIRimWarp::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        eventAdjustCursor();
        if (mList.mListCtrl.getInputEvent() == 14) {
            eventDecide();
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                eventAdjustCursor();
                eventDecide();
                break;
            }
            case 1:
            {
                eventCancel();
                break;
            }
            case 2:
            {
                eventAdjustCursor();
                break;
            }
            case 3:
            {
                eventAdjustTab();
                break;
            }
            case 4:
            {
                if ((mFlowId - 2u) <= 2u) {
                    setFlowId(13u, true);
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void uGUIRimWarp::updateMove() {
    // Approximate from the ELF
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarp(true)) {
        if (mIsPaid) {
            mDialog.mClose.uGUIBase::cReferenceUICloseBtn::update();
            mDialog.mCursor.uGUIBase::cReferenceUIVlCursor::update();
            mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
            mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
            if (mFlowId <= 8u) {
                if (((352ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                    adjustMapPin(true);
                } else {
                    if (((144ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                        adjustMapPin(false);
                    }
                }
            }
            if (mFlowId <= 11u) {
                if (((3424ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                    updateSystemMsg();
                } else {
                    if (mFlowId == 4) {
                        updateFavoriteList();
                    }
                }
            }
        } else {
            bool t0 = static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge();
            sGUI* t1 = sGUI::getInstance();
            if (t0) {
                static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 143u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                mWarpResult = 1;
                setFlowId(13u, true);
            } else {
                if (static_cast<sGUIExt*>(t1)->isBattle()) {
                    sGUI* t2 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 142u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    mWarpResult = 1;
                    setFlowId(13u, true);
                } else {
                    mWarpResult = 1;
                    setFlowId(13u, true);
                }
            }
        }
    } else {
        mDialog.mClose.uGUIBase::cReferenceUICloseBtn::update();
        mDialog.mCursor.uGUIBase::cReferenceUIVlCursor::update();
        mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
        mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
        if (mFlowId <= 8u) {
            if (((352ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                adjustMapPin(true);
            } else {
                if (((144ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                    adjustMapPin(false);
                }
            }
        }
        if (mFlowId <= 11u) {
            if (((3424ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                updateSystemMsg();
            } else {
                if (mFlowId == 4) {
                    updateFavoriteList();
                }
            }
        }
    }
}

void uGUIRimWarp::updateExit() {
    end();
}

__attribute__((weak)) void uGUIRimWarp::setupInit() {
    DDON_STUB("uGUIRimWarp::setupInit")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::setupDialog() {
    DDON_STUB("uGUIRimWarp::setupDialog")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::setupList() {
    DDON_STUB("uGUIRimWarp::setupList")
    /* stub */
}

__attribute__((weak)) bool uGUIRimWarp::isWarpPointFilter(u32 index, u32 slot) {
    DDON_STUB("uGUIRimWarp::isWarpPointFilter")
    return {};
}

__attribute__((weak)) void uGUIRimWarp::addPartyWarp(MtTypedArray<uGUIRimWarp::cListInfo>& sort_list) {
    DDON_STUB("uGUIRimWarp::addPartyWarp")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::updateFavoriteList() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        if (mPartyWarpSec != 0) {
            setFlowId(4u, true);
        }
    } else {
        const u32 id = sGame::getInstance()->getPartyWarpId();
        const u32 sec = sGame::getInstance()->getPartyWarpLimit();
        if (mPartyWarpSec != 0) {
            if (sec != 0) {
                if (id != mPartyWarpId) {
                    setFlowId(4u, true);
                }
                mPartyWarpId = id;
                mPartyWarpSec = sec;
            } else {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 18u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setFlowId(4u, true);
                mPartyWarpId = id;
                mPartyWarpSec = sec;
            }
        } else {
            if (sec != 0) {
                setFlowId(4u, true);
            }
            mPartyWarpId = id;
            mPartyWarpSec = sec;
        }
    }
}

__attribute__((weak)) void uGUIRimWarp::adjustMapPin(bool isUseCtrlPos) {
    DDON_STUB("uGUIRimWarp::adjustMapPin")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::setupRegistList() {
    DDON_STUB("uGUIRimWarp::setupRegistList")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::setupSystemMsg() {
    DDON_STUB("uGUIRimWarp::setupSystemMsg")
    /* stub */
}

void uGUIRimWarp::setup2WayDialog(MT_CTSTR msg, MT_CTSTR ok, MT_CTSTR cancel, MT_CTSTR error_msg, s32 def_pos) {
    // Approximate from the ELF
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpSystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            t0->setText(msg, -1);
            mpSystemMsg->addChoiceInfo(ok, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->addChoiceInfo(cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setChoiceErrorMsg(0u, error_msg, -1);
            mpSystemMsg->setDefaultChoicePos(def_pos, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            mpSystemMsg->mPointerPosPrio = 8;
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            uGUISystemMsg* t2 = mpSystemMsg;
            t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            if (t2 != nullptr) {
                if (t2->mResult != RESULT_EXIT) {
                    if (mFlowId <= 8u) {
                        if (((352ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                            t2->setChoiceEnable(0u, static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(true), -1);
                        }
                    }
                }
            }
        }
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpSystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            t0->setText(msg, -1);
            mpSystemMsg->addChoiceInfo(ok, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->addChoiceInfo(cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setChoiceErrorMsg(0u, error_msg, -1);
            mpSystemMsg->setDefaultChoicePos(def_pos, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            mpSystemMsg->mPointerPosPrio = 8;
            sUnit* t1 = sUnit::getInstance();
            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            uGUISystemMsg* t2 = mpSystemMsg;
            t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
            if (t2 != nullptr) {
                if (t2->mResult != RESULT_EXIT) {
                    if (mFlowId <= 8u) {
                        if (((352ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                            t2->setChoiceEnable(0u, static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(true), -1);
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIRimWarp::updateSystemMsg() {
    DDON_STUB("uGUIRimWarp::updateSystemMsg")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIRimWarp::setupListItem")
    /* stub */
}

void uGUIRimWarp::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == 1) {
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        if (pItem->mpInstAnimIcon != nullptr) {
            pItem->mpInstAnimIcon->cGUIInstAnimation::setCurrentFrame(0.0f, true);
        }
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPlace), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgRim), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgRimVal), "", 0u, false);
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
    } else {
        if (pItemBase->mItemType == 0) {
            cHeaderItem* pItem = static_cast<cHeaderItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
        }
    }
}

__attribute__((weak)) u32 uGUIRimWarp::getPosNo(u32 index) {
    DDON_STUB("uGUIRimWarp::getPosNo")
    return {};
}

__attribute__((weak)) void uGUIRimWarp::requestServer(u32 next_flow_id) {
    DDON_STUB("uGUIRimWarp::requestServer")
    /* stub */
}

bool uGUIRimWarp::requestGetWarpPointList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getWarpPointList(mNowPlaceId);
}

__attribute__((weak)) void uGUIRimWarp::callbackGetWarpPointList() {
    DDON_STUB("uGUIRimWarp::callbackGetWarpPointList")
    /* stub */
}

bool uGUIRimWarp::requestGetFavoriteWarpPointList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFavoriteWarpPointList(0u);
}

void uGUIRimWarp::callbackGetFavoriteWarpPointList() {
    mIsFavoriteFree = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_FREE_MY_WARP_POINT);
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestRegisterFavoriteWarpList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->registerFavoriteWarp(mFavoriteSlot, mNowPlaceId);
}

__attribute__((weak)) void uGUIRimWarp::callbackRegisterFavoriteWarpList() {
    DDON_STUB("uGUIRimWarp::callbackRegisterFavoriteWarpList")
    /* stub */
}

bool uGUIRimWarp::requestWarp() {
    const bool ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->warp(mNowPlaceId, mWarpPlaceId, mWarpPrice);
    if (ret) {
        mIsPaid = true;
    }
    return ret;
}

void uGUIRimWarp::callbackWarp() {
    mRequestFlag = mRequestFlag & 0xFFFFFFF7u;
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestAreaWarp() {
    const bool ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->areaWarp(mWarpPlaceId, mWarpPrice);
    if (ret) {
        mIsPaid = true;
    }
    return ret;
}

void uGUIRimWarp::callbackAreaWarp() {
    mRequestFlag = mRequestFlag & 0xFFFFFFEFu;
    requestServer(mNextFlowId);
}

bool uGUIRimWarp::requestPartyWarp() {
    const bool ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->partyWarp();
    if (ret) {
        mIsPartyWarp = true;
        mIsPaid = true;
    }
    return ret;
}

void uGUIRimWarp::callbackPartyWarp() {
    mRequestFlag = mRequestFlag & 0xFFFFFFDFu;
    requestServer(mNextFlowId);
}

__attribute__((weak)) void uGUIRimWarp::eventDecide() {
    DDON_STUB("uGUIRimWarp::eventDecide")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::eventCancel() {
    if (mFlowId != 9) {
        if (mFlowId != 7) {
            if ((mFlowId - 2u) <= 2u) {
                setFlowId(13u, true);
            }
        } else {
            if (mMenuType == 2) {
                setFlowId(13u, true);
            } else {
                setFlowId(3u, true);
            }
        }
    } else {
        if (mMenuType != 3) {
            setFlowId(3u, true);
        } else {
            setFlowId(13u, true);
        }
    }
}

__attribute__((weak)) void uGUIRimWarp::eventAdjustCursor() {
    DDON_STUB("uGUIRimWarp::eventAdjustCursor")
    /* stub */
}

__attribute__((weak)) void uGUIRimWarp::eventAdjustTab() {
    DDON_STUB("uGUIRimWarp::eventAdjustTab")
    /* stub */
}

__attribute__((weak)) u32 uGUIRimWarp::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIRimWarp::evCtrlDecide")
    return {};
}

u32 uGUIRimWarp::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

u32 uGUIRimWarp::evCtrlStart(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(70u);
    return 0;
}

u32 uGUIRimWarp::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUIRimWarp::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(69u);
    return 0;
}

u32 uGUIRimWarp::evCtrlMouseClick(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (mFlowId <= 9u) {
            if (((664ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                if (msg->reason == nGUIExt::MOUSE_MCLICK) {
                    if (msg->pSender != nullptr) {
                        if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                            msg->changeSE = 2;
                            setInputEvent(68u);
                        }
                    }
                    return 0;
                } else {
                    return evCtrlDecide(msg);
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

MtObject* uGUIRimWarp::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp;
}

const MtDTI& uGUIRimWarp::cHeaderItem::getDTI() const {
    return uGUIRimWarp::cHeaderItem::DTI;
}

inline uGUIRimWarp::cHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cHeaderItem::MyDTI uGUIRimWarp::cHeaderItem::DTI("uGUIRimWarp::cHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

MtObject* uGUIRimWarp::cHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cHeaderItem;
}

const MtDTI& uGUIRimWarp::cListItem::getDTI() const {
    return uGUIRimWarp::cListItem::DTI;
}

inline uGUIRimWarp::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cListItem::MyDTI uGUIRimWarp::cListItem::DTI("uGUIRimWarp::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 136ul, 0u, 0u);

MtObject* uGUIRimWarp::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cListItem;
}

const MtDTI& uGUIRimWarp::cListInfo::getDTI() const {
    return uGUIRimWarp::cListInfo::DTI;
}

inline uGUIRimWarp::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cListInfo::MyDTI uGUIRimWarp::cListInfo::DTI("uGUIRimWarp::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

MtObject* uGUIRimWarp::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cListInfo;
}

const MtDTI& uGUIRimWarp::cHeaderInfo::getDTI() const {
    return uGUIRimWarp::cHeaderInfo::DTI;
}

inline uGUIRimWarp::cHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cHeaderInfo::MyDTI uGUIRimWarp::cHeaderInfo::DTI("uGUIRimWarp::cHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIRimWarp::cHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cHeaderInfo;
}

template MtTypedArray<uGUIRimWarp::cListInfo>::~MtTypedArray();

