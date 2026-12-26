// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

uGUIRimWarp::~uGUIRimWarp() {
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

u32 uGUIRimWarp::getPosNo() {
    s32 v0_0;
    if (mList.mListCtrl.mpVCtrl == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mList.mListCtrl.mpVCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v0_0) >= mList.mListCtrl.mInfoArray.mLength) {
        return getPosNo(0u);
    } else {
        MtObject* v5_0 = mList.mListCtrl.mInfoArray.mpArray[v0_0];
        if (v5_0 == nullptr) {
            return getPosNo(0u);
        } else {
            cListInfo* pInfo = static_cast<cListInfo*>(v5_0);
            if (!pInfo->mIsPartyWarp) {
                return getPosNo(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v5_0) + 44));
            } else {
                unsigned int v4_9;
                if (mpWarpLoc == nullptr) {
                    v4_9 = 0;
                    return getPosNo(v4_9);
                } else {
                    u32 v1_10 = sGame::getInstance()->getPartyWarpId();
                    u32 v1_11 = mpWarpLoc->getDataNum();
                    if (v1_11 == 0) {
                        v4_9 = 0;
                        return getPosNo(v4_9);
                    } else {
                        for (unsigned int i1_3 = 0;;) {
                            cWarpLocation* t0 = mpWarpLoc->getData(i1_3);
                            if (t0 != nullptr) {
                                if (t0->mId == v1_10) {
                                    v4_9 = i1_3;
                                    return getPosNo(v4_9);
                                }
                            }
                            if ((i1_3 + 1u) < v1_11) {
                                i1_3 += 1u;
                            } else {
                                break;
                            }
                        }
                        v4_9 = 0;
                        return getPosNo(v4_9);
                    }
                }
            }
        }
    }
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
                if (((352u >> (mFlowId & 31u)) & 1u) != 0) {
                    adjustMapPin(true);
                } else {
                    if (((144u >> (mFlowId & 31u)) & 1u) != 0) {
                        adjustMapPin(false);
                    }
                }
            }
            if (mFlowId <= 11u) {
                if (((3424u >> (mFlowId & 31u)) & 1u) != 0) {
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
            if (((352u >> (mFlowId & 31u)) & 1u) != 0) {
                adjustMapPin(true);
            } else {
                if (((144u >> (mFlowId & 31u)) & 1u) != 0) {
                    adjustMapPin(false);
                }
            }
        }
        if (mFlowId <= 11u) {
            if (((3424u >> (mFlowId & 31u)) & 1u) != 0) {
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

void uGUIRimWarp::updateFavoriteList() {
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
                        if (((352u >> (mFlowId & 31u)) & 1u) != 0) {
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
                        if (((352u >> (mFlowId & 31u)) & 1u) != 0) {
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

void uGUIRimWarp::requestServer(u32 next_flow_id) {
    mNextFlowId = next_flow_id;
    if (mFlowId != FLOW_SERVER_WAIT) {
        setFlowId(FLOW_SERVER_WAIT, true);
    }
    if (isRequest(REQ_FLAG_GET_WARP_POINT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetWarpPointList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_WARP_POINT_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetWarpPointList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetWarpPointList);
            mServerCommandStatus = cNetGameServer::COM_GET_WARP_POINT_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetWarpPointList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_FAVORITE_WARP_POINT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetFavoriteWarpPointList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_FAVORITE_WARP_POINT_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetFavoriteWarpPointList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestGetFavoriteWarpPointList);
            mServerCommandStatus = cNetGameServer::COM_GET_FAVORITE_WARP_POINT_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackGetFavoriteWarpPointList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_REGISTER_FAVORITE_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestRegisterFavoriteWarpList);
            mServerCommandStatusRsv = cNetGameServer::COM_REGISTER_FAVORITE_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackRegisterFavoriteWarpList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestRegisterFavoriteWarpList);
            mServerCommandStatus = cNetGameServer::COM_REGISTER_FAVORITE_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackRegisterFavoriteWarpList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestWarp);
            mServerCommandStatusRsv = cNetGameServer::COM_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackWarp);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestWarp);
            mServerCommandStatus = cNetGameServer::COM_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackWarp);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_AREA_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestAreaWarp);
            mServerCommandStatusRsv = cNetGameServer::COM_AREA_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackAreaWarp);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestAreaWarp);
            mServerCommandStatus = cNetGameServer::COM_AREA_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackAreaWarp);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_PARTY_WARP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestPartyWarp);
            mServerCommandStatusRsv = cNetGameServer::COM_PARTY_WARP;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackPartyWarp);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIRimWarp::requestPartyWarp);
            mServerCommandStatus = cNetGameServer::COM_PARTY_WARP;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIRimWarp::callbackPartyWarp);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

bool uGUIRimWarp::requestGetWarpPointList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getWarpPointList(mNowPlaceId);
}

void uGUIRimWarp::callbackGetWarpPointList() {
    nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetWarpPointListPacket();
    if (pData != nullptr) {
        bool isRelease = false;
        for (u32 i = 0; i < pData->m_WarpPointList.length(); i++) {
            const CDataWarpPoint* pParam = static_cast<const CDataWarpPoint*>(pData->m_WarpPointList.MtArray::operator[](i));
            if (pParam != nullptr) {
                for (u32 j = 0; j < mpWarpLoc->getDataNum(); j++) {
                    const cWarpLocation* t0 = mpWarpLoc->getData(j);
                    if (t0 != nullptr && (pParam->m_ulID == t0->mId || mNowPlaceId == t0->mId) && t0->mIconType == 3) {
                        sQuestManagerExt::getInstance()->notifyReleasePortal();
                        isRelease = true;
                        break;
                    }
                }
            }
            if (isRelease) {
                break;
            }
        }
    }
    clearRequest(1);
    requestServer(mNextFlowId);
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

void uGUIRimWarp::eventCancel() {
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

void uGUIRimWarp::eventAdjustTab() {
    if (mFlowId == FLOW_FAVORITE_LIST || mFlowId == FLOW_WARP_LIST) {
        mMain.mTab.setFocus(mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0, true, true);
        setupList();
        adjustListCursor(true);
    }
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
    if (msg != nullptr) {
        if (mFlowId <= 9u) {
            if (((664u >> (mFlowId & 31u)) & 1u) != 0) {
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

MtObject* uGUIRimWarp::cHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cHeaderItem;
}

const MtDTI& uGUIRimWarp::cListItem::getDTI() const {
    return uGUIRimWarp::cListItem::DTI;
}

MtObject* uGUIRimWarp::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cListItem;
}

const MtDTI& uGUIRimWarp::cListInfo::getDTI() const {
    return uGUIRimWarp::cListInfo::DTI;
}

MtObject* uGUIRimWarp::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cListInfo;
}

const MtDTI& uGUIRimWarp::cHeaderInfo::getDTI() const {
    return uGUIRimWarp::cHeaderInfo::DTI;
}

MtObject* uGUIRimWarp::cHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUIRimWarp::cHeaderInfo;
}

inline uGUIRimWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::MyDTI uGUIRimWarp::DTI("uGUIRimWarp", &::uGUIBase::DTI, 7232ul, 0u, 0u);

inline uGUIRimWarp::cHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cHeaderItem::MyDTI uGUIRimWarp::cHeaderItem::DTI("uGUIRimWarp::cHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIRimWarp::cHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cHeaderInfo::MyDTI uGUIRimWarp::cHeaderInfo::DTI("uGUIRimWarp::cHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIRimWarp::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cListItem::MyDTI uGUIRimWarp::cListItem::DTI("uGUIRimWarp::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 136ul, 0u, 0u);

inline uGUIRimWarp::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRimWarp::cListInfo::MyDTI uGUIRimWarp::cListInfo::DTI("uGUIRimWarp::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

template MtTypedArray<uGUIRimWarp::cListInfo>::~MtTypedArray();

