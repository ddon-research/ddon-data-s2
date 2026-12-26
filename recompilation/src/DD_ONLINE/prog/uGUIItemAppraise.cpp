// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIItemAppraise.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/DispelItem.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopListDialog.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIItemAppraise::getDTI() const {
    return uGUIItemAppraise::DTI;
}

uGUIItemAppraise::~uGUIItemAppraise() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSeRes == nullptr) {
        return;
    }
    mpSeRes->release();
    mpSeRes = nullptr;
}

void uGUIItemAppraise::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIItemAppraise::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TRADE_GUI"), 129u, 1476757908l))) == nullptr)) {
        return false;
    }
    loadGMD("RES_ID_ITEMJUDGE_GMD", 0u);
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_APPRAISAL_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIItemAppraise::setup() {
    DDON_STUB("uGUIItemAppraise::setup")
    /* stub */
}

void uGUIItemAppraise::kill() {
    if (mpGUIDetail != nullptr) {
        mpGUIDetail->mEndType = 0;
        mpGUIDetail->end();
    }
    mpGUIDetail = nullptr;
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    if (mpGUIListDialog != nullptr) {
        mpGUIListDialog->mEndType = 0;
        mpGUIListDialog->end();
    }
    mpGUIListDialog = nullptr;
    this->uGUIBase::kill();
}

void uGUIItemAppraise::updatePtr() {
    if (mpGUIDetail != nullptr) {
        if (!mpGUIDetail->isEnable()) {
            mpGUIDetail = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIListDialog == nullptr) {
        return;
    }
    if (mpGUIListDialog->isEnable()) {
        return;
    }
    mpGUIListDialog = nullptr;
}

void uGUIItemAppraise::adjustScale() {
    this->uGUIBase::adjustScale();
    uGUIPopDetail01* t1 = mpGUIDetail;
    if (t1 == nullptr) {
        return;
    }
    cGUIInstNull* t2 = mDetail.mpInstNullDetail;
    MtVector2 frame40(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t2), mPos));
    f32 t3 = frame40.x;
    f32 t4 = frame40.y;
    uGUIPopDetail01* t5 = mpGUIDetail;
    t5->mPos.x = t3;
    t5->mPos.y = t4;
    t5->mPos.z = 0.0f;
    t5->mPos.pad_ = 0.0f;
}

void uGUIItemAppraise::setFlowId(u32 flow_id, bool isInit) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF | 8u;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
    }
    mList.mCategoryCtrl.setEnableKey(false);
    mList.mListCtrl.setEnableKey(false);
    mDetail.mListCtrl.setEnableKey(false);
    mCrestDetail.mListCtrl.setEnableKey(false);
    (&mList.mCategoryCtrl.mCursor)->setPosPointerReqAuto(false, mList.mCategoryCtrl.mpOwner->getBasePointerPriority());
    (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(false, mList.mListCtrl.mpOwner->getBasePointerPriority());
    u32 v4_0;
    if (mDetail.mListCtrl.mpOwner == nullptr) {
        v4_0 = 10;
    } else {
        v4_0 = mDetail.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mDetail.mListCtrl.mIsAutoDispPointer = false;
    mDetail.mListCtrl.mPointerPrio = v4_0;
    u32 v5_0;
    if (mCrestDetail.mListCtrl.mpOwner == nullptr) {
        v5_0 = 10;
    } else {
        v5_0 = mCrestDetail.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mCrestDetail.mListCtrl.mIsAutoDispPointer = false;
    mCrestDetail.mListCtrl.mPointerPrio = v5_0;
    (&mDetail.mButton[0])->setFocus(false);
    (&mDetail.mButton[1])->setFocus(false);
    switch (mFlowId - 2u) {
        case 0:
        {
            setProcess(41u);
            if (mpDecideCtrl == nullptr) {
                goto region_ad9f81;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_ad9f81;
            }
            break;
        }
        case 2:
        {
            setProcess(41u);
            if (mpDecideCtrl == nullptr) {
                goto region_ada071;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_ada071;
            }
            break;
        }
        case 3:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_ada180;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_ada180;
            }
            break;
        }
        case 4:
        {
            if (mpCancelCtrl == nullptr) {
                goto region_ada1dd;
            } else {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_ada1dd;
            }
            break;
        }
        case 5:
        {
            setupConfirm();
            return;
        }
        case 6:
        {
            setupResult();
            return;
        }
        case 7:
        {
            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 & 0xFFFFF7FFu;
            if ((t2 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            break;
        }
        default:
        {
            return;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIItemAppraise::updateExit);
    return;
    region_ada1dd:;
    mCrestDetail.mListCtrl.setEnableKey(true);
    u32 v8_0;
    if (mCrestDetail.mListCtrl.mpOwner == nullptr) {
        v8_0 = 10;
    } else {
        v8_0 = mCrestDetail.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mCrestDetail.mListCtrl.mIsAutoDispPointer = true;
    mCrestDetail.mListCtrl.mPointerPrio = v8_0;
    setupCrestList();
    s32 v9_3;
    if (mCrestDetail.mListCtrl.getCtrl() == nullptr) {
        v9_3 = 0;
    } else {
        v9_3 = mCrestDetail.mListCtrl.getCtrl()->getCurrentPos();
    }
    mCrestDetail.mListCtrl.setListPos(static_cast<u32>(v9_3), false);
    return;
    region_ada180:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    setupDetail(isInit);
    adjustDetailCursor();
    return;
    region_ada071:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mList.mCategoryCtrl.setFocusCursor(false);
    mList.mCategoryCtrl.mIsDecide = true;
    mList.mCategoryCtrl.setListFocus(false);
    mList.mListCtrl.setEnableKey(true);
    mList.mListCtrl.setFocusCursor(true);
    (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, mList.mListCtrl.mpOwner->getBasePointerPriority());
    cGUIObjMessage* t1;
    t1 = mList.mpObjMsgHeaderList;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u), 0u, false);
    s32 v15_3;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v15_3 = 0;
    } else {
        v15_3 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    mList.mListCtrl.setListPos(static_cast<u32>(v15_3), false);
    s32 v16_9;
    if (mList.mListCtrl.getCtrl() == nullptr) {
        v16_9 = 0;
    } else {
        v16_9 = mList.mListCtrl.getCtrl()->getCurrentPos();
    }
    MtObject* v17_0;
    if (static_cast<unsigned int>(v16_9) >= mList.mListCtrl.mInfoArray.mLength) {
        v17_0 = nullptr;
    } else {
        v17_0 = mList.mListCtrl.mInfoArray.mpArray[v16_9];
    }
    mList.mpSelectInfo = static_cast<cListInfo*>(v17_0);
    return;
    region_ad9f81:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mList.mCategoryCtrl.setFocusCursor(true);
    mList.mCategoryCtrl.mIsDecide = false;
    mList.mCategoryCtrl.setListFocus(false);
    mList.mCategoryCtrl.setEnableKey(true);
    (&mList.mCategoryCtrl.mCursor)->setPosPointerReqAuto(true, mList.mCategoryCtrl.mpOwner->getBasePointerPriority());
    mList.mListCtrl.setFocusCursor(false);
    cGUIObjMessage* t0 = mList.mpObjMsgHeaderList;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u), 0u, false);
    s32 v20_10;
    if (mList.mCategoryCtrl.getCtrl() == nullptr) {
        v20_10 = 0;
    } else {
        v20_10 = mList.mCategoryCtrl.getCtrl()->getCurrentPos();
    }
    mList.mCategoryCtrl.setListPos(static_cast<u32>(v20_10), false);
    mList.mpSelectInfo = nullptr;
}

void uGUIItemAppraise::setProcess(u32 flow_id) {
    // Approximate from the ELF
    nGUI::FLOW* t0 = getPlayingFlow();
    if (t0 != nullptr) {
        if (t0->id == flow_id) {
            return;
        }
    }
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
    if ((flow_id - 43u) <= 1u) {
        mDetail.mTab.setVisible(true);
    } else {
        mDetail.mTab.setVisible(false);
    }
    clearCostWindow();
    if (mTrade.mpInstNull != nullptr) {
        mTrade.mpInstNull->setVisible(false);
    }
    for (unsigned int i0_3 = 0; i0_3 != 672; i0_3 = i0_3 + 32u) {
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 9512)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 9520)), "", 0u, false);
        cGUIUtility::setExecuteTree(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 9496)), false);
    }
    if (mCrest.mpInstNull != nullptr) {
        mCrest.mpInstNull->setVisible(false);
    }
    for (unsigned int i2_3 = 0; i2_3 != 504; i2_3 = i2_3 + 24u) {
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 10200)), "", 0u, false);
        cGUIUtility::setExecuteTree(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 10184)), false);
    }
    if (mpGUIDetail != nullptr) {
        mpGUIDetail->setItemParam(static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr), nCharacterData::EQUIP_SLOT_TYPE_START);
        mDetail.mpDispInfo = nullptr;
        mCrestDetail.mpDispInfo = nullptr;
        mMain.mGuide.clearGuide();
    }
    mDetail.mpSelectInfo = nullptr;
    mList.mpDispInfo = nullptr;
    mList.mpSelectInfo = nullptr;
    mDetail.mpDispInfo = nullptr;
}

void uGUIItemAppraise::moveInput() {
    switch (mFlowId - 2u) {
        case 0:
        {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
                mList.mCategoryCtrl.executeCtrl();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                }
            } else {
                mList.mCategoryCtrl.executeCtrl();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                }
            }
            break;
        }
        case 2:
        {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
                mList.mCategoryCtrl.executeCtrl();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                }
            } else {
                mList.mCategoryCtrl.executeCtrl();
                mList.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                }
            }
            break;
        }
        case 3:
        {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
                if (mpTabCtrl != nullptr) {
                    mpTabCtrl->execute();
                    if (mpDetailCtrl != nullptr) {
                        mpDetailCtrl->execute();
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    } else {
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    }
                } else {
                    if (mpDetailCtrl != nullptr) {
                        mpDetailCtrl->execute();
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    } else {
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    }
                }
            } else {
                if (mpTabCtrl != nullptr) {
                    mpTabCtrl->execute();
                    if (mpDetailCtrl != nullptr) {
                        mpDetailCtrl->execute();
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    } else {
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    }
                } else {
                    if (mpDetailCtrl != nullptr) {
                        mpDetailCtrl->execute();
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    } else {
                        if (mpButtonCtrl != nullptr) {
                            mpButtonCtrl->execute();
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        } else {
                            mDetail.mListCtrl.executeCtrl();
                            if (mpDecideCtrl != nullptr) {
                                mpDecideCtrl->execute();
                            }
                        }
                    }
                }
            }
            break;
        }
        case 4:
        {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
                mCrestDetail.mListCtrl.executeCtrl();
            } else {
                mCrestDetail.mListCtrl.executeCtrl();
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIItemAppraise::moveEvent() {
    if (!mList.mCategoryCtrl.moveEvent()) {
        if (!mList.mListCtrl.moveEvent()) {
            if (mDetail.mListCtrl.moveEvent()) {
                adjustDetailCursor();
                return;
            } else {
                if (!mCrestDetail.mListCtrl.moveEvent()) {
                    switch (getInputEvent() - 66u) {
                        case 0:
                        {
                            eventDecide();
                            return;
                        }
                        case 1:
                        {
                            switch (mFlowId - 2u) {
                                case 0:
                                {
                                    setFlowId(9u, true);
                                    return;
                                }
                                case 2:
                                {
                                    setFlowId(2u, true);
                                    return;
                                }
                                case 3:
                                {
                                    setFlowId(4u, true);
                                    return;
                                }
                                case 4:
                                {
                                    setFlowId(5u, false);
                                    return;
                                }
                                default:
                                {
                                    return;
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            u32 v10_0 = mFlowId;
                            if (v10_0 == 2) {
                                setFlowId(9u, true);
                                return;
                            } else {
                                if (v10_0 != 5) {
                                    if (v10_0 == 4) {
                                        setFlowId(9u, true);
                                    }
                                } else {
                                    setFlowId(4u, true);
                                }
                                return;
                            }
                            break;
                        }
                        case 3:
                        {
                            if (mFlowId != 5) {
                                return;
                            } else {
                                setupDetail(true);
                                adjustDetailCursor();
                                return;
                            }
                            break;
                        }
                        case 4:
                        {
                            adjustDetailCursor();
                            return;
                        }
                        case 5:
                        {
                            if (mFlowId != 5) {
                                return;
                            } else {
                                adjustDetailCursor();
                                return;
                            }
                            break;
                        }
                        default:
                        {
                            return;
                        }
                    }
                } else {
                    s32 v7_3;
                    if (mCrestDetail.mListCtrl.getCtrl() == nullptr) {
                        v7_3 = 0;
                    } else {
                        v7_3 = mCrestDetail.mListCtrl.getCtrl()->getCurrentPos();
                    }
                    mCrestDetail.mListCtrl.setListPos(static_cast<u32>(v7_3), false);
                    return;
                }
            }
        } else {
            s32 v2_3;
            if (mList.mListCtrl.getCtrl() == nullptr) {
                v2_3 = 0;
            } else {
                v2_3 = mList.mListCtrl.getCtrl()->getCurrentPos();
            }
            mList.mListCtrl.setListPos(static_cast<u32>(v2_3), false);
            s32 v3_9;
            if (mList.mListCtrl.getCtrl() == nullptr) {
                v3_9 = 0;
            } else {
                v3_9 = mList.mListCtrl.getCtrl()->getCurrentPos();
            }
            MtObject* v4_0;
            if (static_cast<unsigned int>(v3_9) >= mList.mListCtrl.mInfoArray.mLength) {
                v4_0 = nullptr;
            } else {
                v4_0 = mList.mListCtrl.mInfoArray.mpArray[v3_9];
            }
            mList.mpSelectInfo = static_cast<cListInfo*>(v4_0);
            return;
        }
    } else {
        s32 v0_3;
        if (mList.mCategoryCtrl.getCtrl() == nullptr) {
            v0_3 = 0;
        } else {
            v0_3 = mList.mCategoryCtrl.getCtrl()->getCurrentPos();
        }
        mList.mCategoryCtrl.setListPos(static_cast<u32>(v0_3), false);
        requestList();
        return;
    }
}

__attribute__((weak)) void uGUIItemAppraise::updateMove() {
    DDON_STUB("uGUIItemAppraise::updateMove")
    /* stub */
}

void uGUIItemAppraise::updateExit() {
    end();
}

__attribute__((weak)) void uGUIItemAppraise::createCategory() {
    DDON_STUB("uGUIItemAppraise::createCategory")
    /* stub */
}

void uGUIItemAppraise::requestList() {
    s32 v0_1;
    if (mList.mCategoryCtrl.getCtrl() == nullptr) {
        v0_1 = 0;
    } else {
        v0_1 = mList.mCategoryCtrl.getCtrl()->getCurrentPos();
    }
    u32 v1_0 = mList.mCategoryCtrl.mInfoArray.mLength;
    if (static_cast<unsigned int>(v0_1) < v1_0) {
        MtObject* * v1_3 = mList.mCategoryCtrl.mInfoArray.mpArray;
        cCategoryInfo* pInfo = static_cast<cCategoryInfo*>(v1_3[v0_1]);
        if (pInfo != nullptr) {
            if (pInfo->mIsComplete) {
                createList();
                return;
            } else {
                if (pInfo->mIsRequest) {
                    return;
                } else {
                    if (v1_0 == 0) {
                        return;
                    } else {
                        u8 v2_4 = pInfo->mpData->m_ucCategory;
                        for (unsigned int i2_3 = 0;;) {
                            if (v1_3[static_cast<int>(i2_3)] != nullptr) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v1_3[static_cast<int>(i2_3)]) + 40)) + 8)) == v2_4) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v1_3[static_cast<int>(i2_3)]) + 80)) != 0) {
                                        return;
                                    } else {
                                        if (mRequestCategory == 0) {
                                            mRequestCategory = static_cast<u32>(v2_4);
                                            mRequestCategoryNext = 0;
                                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIItemAppraise::requestGetList);
                                                mServerCommandStatusRsv = 504;
                                                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIItemAppraise::callbackGetList);
                                                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                                return;
                                            }
                                            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIItemAppraise::requestGetList);
                                            mServerCommandStatus = 504;
                                            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIItemAppraise::callbackGetList);
                                            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                            *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2108) = 0;
                                        } else {
                                            mRequestCategoryNext = static_cast<u32>(v2_4);
                                        }
                                        return;
                                        break;
                                    }
                                }
                            }
                            if ((i2_3 + 1u) < v1_0) {
                                i2_3 += 1u;
                            } else {
                                return;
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
}

__attribute__((weak)) void uGUIItemAppraise::createList() {
    DDON_STUB("uGUIItemAppraise::createList")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::setupCostWindow(uGUIItemAppraise::cListInfo* pInfo) {
    DDON_STUB("uGUIItemAppraise::setupCostWindow")
    /* stub */
}

void uGUIItemAppraise::clearCostWindow() {
    // Approximate from the ELF
    if (mCost.mpInstNull != nullptr) {
        mCost.mpInstNull->setVisible(false);
    }
    if (mCost.mpInstAnimCostHeader != nullptr) {
        mCost.mpInstAnimCostHeader->setVisible(false);
    }
    if (mCost.mpInstAnimItemHeader != nullptr) {
        mCost.mpInstAnimItemHeader->setVisible(false);
    }
    for (unsigned int i0_3 = 0; i0_3 != 200; i0_3 = i0_3 + 40u) {
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 8272)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 8280)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 8288)), "", 0u, false);
        cGUIUtility::setExecuteTree(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i0_3) + 8256)), false);
    }
    for (unsigned int i2_3 = 0; i2_3 != 1008; i2_3 = i2_3 + 48u) {
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 8472)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 8480)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 8488)), "", 0u, false);
        setObjectMessage(reinterpret_cast<cGUIObject*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 8496)), "", 0u, false);
        cGUIUtility::setExecuteTree(reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(reinterpret_cast<char*>(this) + i2_3) + 8456)), false);
    }
}

__attribute__((weak)) void uGUIItemAppraise::setupTradeWindow(uGUIItemAppraise::cListInfo* pInfo) {
    DDON_STUB("uGUIItemAppraise::setupTradeWindow")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::getAppraiseName(MtStringEx<256>& temp, const CDispelBaseItem* pData) {
    DDON_STUB("uGUIItemAppraise::getAppraiseName")
    /* stub */
}

MT_CTSTR uGUIItemAppraise::getWalletName(u32 wallet_type) {
    switch (wallet_type - 1u) {
        case 0:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 22u);
        }
        case 1:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 23u);
        }
        case 2:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 24u);
        }
        case 3:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 93u);
        }
        case 5:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 101u);
        }
        default:
        {
            return "";
        }
    }
}

__attribute__((weak)) void uGUIItemAppraise::setupDetail(bool isInit) {
    DDON_STUB("uGUIItemAppraise::setupDetail")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::adjustDetailCursor() {
    DDON_STUB("uGUIItemAppraise::adjustDetailCursor")
    /* stub */
}

void uGUIItemAppraise::updateItemDetail() {
    cItemInfo* t0 = mDetail.mpSelectInfo;
    if (mDetail.mListCtrl.getCtrl() != nullptr) {
        if (mDetail.mListCtrl.getCtrl()->isMouseOver()) {
            s32 t1 = mDetail.mListCtrl.getCtrl()->getMouseOverPos();
            if (static_cast<unsigned int>(t1) < mDetail.mListCtrl.mInfoArray.mLength) {
                MtObject* t2 = mDetail.mListCtrl.mInfoArray.getBuffer()[t1];
                if (t2 != nullptr) {
                    cScrollListInfoBase* pInfo = static_cast<cScrollListInfoBase*>(t2);
                    if (pInfo->mItemType != 1) {
                        if (t0 != mDetail.mpDispInfo) {
                            setupCrestWindow(t0);
                            setupItemDetail(t0);
                            mDetail.mpDispInfo = t0;
                        }
                    } else {
                        if (t2 != mDetail.mpDispInfo) {
                            setupCrestWindow(static_cast<cItemInfo*>(t2));
                            setupItemDetail(static_cast<cItemInfo*>(t2));
                            mDetail.mpDispInfo = static_cast<cItemInfo*>(t2);
                        }
                    }
                    if (mpGUIDetail != nullptr) {
                        mMain.mGuide.clearGuide();
                        if (static_cast<int>(mpGUIDetail->mRefPageDot.mDispPageNum) > 1) {
                            mMain.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
                        }
                    }
                } else {
                    if (t0 != mDetail.mpDispInfo) {
                        setupCrestWindow(t0);
                        setupItemDetail(t0);
                        mDetail.mpDispInfo = t0;
                    }
                    if (mpGUIDetail != nullptr) {
                        mMain.mGuide.clearGuide();
                        if (static_cast<int>(mpGUIDetail->mRefPageDot.mDispPageNum) > 1) {
                            mMain.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
                        }
                    }
                }
            } else {
                if (t0 != mDetail.mpDispInfo) {
                    setupCrestWindow(t0);
                    setupItemDetail(t0);
                    mDetail.mpDispInfo = t0;
                }
                if (mpGUIDetail != nullptr) {
                    mMain.mGuide.clearGuide();
                    if (static_cast<int>(mpGUIDetail->mRefPageDot.mDispPageNum) > 1) {
                        mMain.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
                    }
                }
            }
        } else {
            if (t0 != mDetail.mpDispInfo) {
                setupCrestWindow(t0);
                setupItemDetail(t0);
                mDetail.mpDispInfo = t0;
            }
            if (mpGUIDetail != nullptr) {
                mMain.mGuide.clearGuide();
                if (static_cast<int>(mpGUIDetail->mRefPageDot.mDispPageNum) > 1) {
                    mMain.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
                }
            }
        }
    } else {
        if (t0 != mDetail.mpDispInfo) {
            setupCrestWindow(t0);
            setupItemDetail(t0);
            mDetail.mpDispInfo = t0;
        }
        if (mpGUIDetail != nullptr) {
            mMain.mGuide.clearGuide();
            if (static_cast<int>(mpGUIDetail->mRefPageDot.mDispPageNum) > 1) {
                mMain.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
            }
        }
    }
}

void uGUIItemAppraise::setupItemDetail(uGUIItemAppraise::cItemInfo* pInfo) {
    if (mpGUIDetail != nullptr) {
        cListInfo* pListInfo = getListInfo();
        const bool isHide = pListInfo == nullptr || !pListInfo->mpData->m_bIsHide;
        if (isHide && pInfo != nullptr) {
            if (pInfo->mpBaseItemData != nullptr) {
                mpGUIDetail->setItemParam(nullptr, sItemManager::getInstance()->getItemParam(pInfo->mpBaseItemData->m_unItemID), nCharacterData::EQUIP_SLOT_TYPE_START);
            } else if (pInfo->mpLotData != nullptr) {
                mpGUIDetail->setItemParam(nullptr, sItemManager::getInstance()->getItemParam(pInfo->mpLotData->m_ItemLot.m_unItemId), nCharacterData::EQUIP_SLOT_TYPE_START);
            }
        } else {
            hideItemDetail();
        }
    }
}

__attribute__((weak)) void uGUIItemAppraise::setupCrestWindow(uGUIItemAppraise::cItemInfo* pInfo) {
    DDON_STUB("uGUIItemAppraise::setupCrestWindow")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::setupCrestList() {
    DDON_STUB("uGUIItemAppraise::setupCrestList")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::updateCrestItemDetail() {
    DDON_STUB("uGUIItemAppraise::updateCrestItemDetail")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::setupConfirm() {
    DDON_STUB("uGUIItemAppraise::setupConfirm")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::updateConfirm() {
    DDON_STUB("uGUIItemAppraise::updateConfirm")
    /* stub */
}

__attribute__((weak)) void uGUIItemAppraise::setupResult() {
    DDON_STUB("uGUIItemAppraise::setupResult")
    /* stub */
}

void uGUIItemAppraise::setupCategoryItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    if (pItem == nullptr) {
        return;
    }
    if (pInfo == nullptr) {
        return;
    }
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), true);
    if (pItem->mpInstBase != nullptr) {
        pItem->mpInstBase->setPositionY(pInfo->mTopPos);
    }
    cCategoryItem* pCategoryItem = static_cast<cCategoryItem*>(pItem);
    cCategoryInfo* pCategoryInfo = static_cast<cCategoryInfo*>(pInfo);
    setObjectMessage(static_cast<cGUIObject*>(pCategoryItem->mpObjMsgCategoryName), pCategoryInfo->mpData->m_wstrCategoryName.ptr(), 0u, false);
}

void uGUIItemAppraise::hideCategoryItem(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem == nullptr) {
        return;
    }
    cCategoryItem* pCategoryItem = static_cast<cCategoryItem*>(pItem);
    setObjectMessage(static_cast<cGUIObject*>(pCategoryItem->mpObjMsgCategoryName), "", 0u, false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), false);
}

__attribute__((weak)) void uGUIItemAppraise::setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    DDON_STUB("uGUIItemAppraise::setupListItem")
    /* stub */
}

void uGUIItemAppraise::hideListItem(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem == nullptr) {
        return;
    }
    cListItem* pListItem = static_cast<cListItem*>(pItem);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNum), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgLimit), "", 0u, false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), false);
}

__attribute__((weak)) void uGUIItemAppraise::setupDetailItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index) {
    DDON_STUB("uGUIItemAppraise::setupDetailItem")
    /* stub */
}

void uGUIItemAppraise::hideDetailItem(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem == nullptr) {
        return;
    }
    if (pItem->mItemType == 1) {
        cItemItem* pListItem = static_cast<cItemItem*>(pItem);
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgName), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNum), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNeed), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgHaveBag), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgHaveBox), "", 0u, false);
        pListItem->mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    } else {
        if (pItem->mItemType == 0) {
            cCostItem* pListItem = static_cast<cCostItem*>(pItem);
            setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgName), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgNum), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pListItem->mpObjMsgUnit), "", 0u, false);
        }
    }
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstBase), false);
}

__attribute__((weak)) void uGUIItemAppraise::setupCrestItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIItemAppraise::setupCrestItem")
    /* stub */
}

void uGUIItemAppraise::hideCrestItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cCrestItem* pItem = static_cast<cCrestItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
    pItem->mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
}

bool uGUIItemAppraise::requestGetCategory() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDispelSetting();
}

__attribute__((weak)) void uGUIItemAppraise::callbackGetCategory() {
    DDON_STUB("uGUIItemAppraise::callbackGetCategory")
    /* stub */
}

__attribute__((weak)) bool uGUIItemAppraise::requestAppraise() {
    DDON_STUB("uGUIItemAppraise::requestAppraise")
    return {};
}

__attribute__((weak)) void uGUIItemAppraise::addSendItem(ItemUIDListVec& UIDList, u32 item_id, u32& need_num, sItemManager::cItemBag* pStorage) {
    DDON_STUB("uGUIItemAppraise::addSendItem")
    /* stub */
}

void uGUIItemAppraise::callbackAppraise() {
    u32 t0 = mRequestFlag;
    mRequestFlag = t0 & 0xFFFFFFFDu;
    if ((mRequestFlag & 1u) != 0) {
        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIItemAppraise::requestGetCategory);
            mServerCommandStatusRsv = 503;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIItemAppraise::callbackGetCategory);
            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIItemAppraise::requestGetCategory);
            mServerCommandStatus = 503;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIItemAppraise::callbackGetCategory);
            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

bool uGUIItemAppraise::requestGetList() {
    // Approximate from the ELF
    u32 v0_1 = mList.mCategoryCtrl.length();
    bool v3_0;
    if (v0_1 == 0) {
        v3_0 = false;
    } else {
        u32 v0_4 = mRequestCategory;
        for (unsigned int i0_0 = 0;;) {
            cCategoryInfo* pInfo = static_cast<cCategoryInfo*>(mList.mCategoryCtrl.mInfoArray.getBuffer()[static_cast<int>(i0_0)]);
            if (pInfo != nullptr) {
                u8 t0 = pInfo->mpData->m_ucCategory;
                if (t0 == v0_4) {
                    pInfo->mIsRequest = true;
                    v3_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDispelItemList(t0);
                    return v3_0;
                }
            }
            if ((i0_0 + 1u) < v0_1) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
        v3_0 = false;
    }
    return v3_0;
}

__attribute__((weak)) void uGUIItemAppraise::callbackGetList() {
    DDON_STUB("uGUIItemAppraise::callbackGetList")
    /* stub */
}

void uGUIItemAppraise::eventDecide() {
    if (mFlowId != 5) {
        if (mFlowId == 4) {
            mDetail.mIsResetButtonSelect = true;
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->setCurrentPos(0, false);
            }
            setFlowId(5u, true);
        } else {
            if (mFlowId == 2) {
                setFlowId(3u, true);
            }
        }
    } else {
        if (mpDetailCtrl != nullptr) {
            if (mpDetailCtrl->mCurrentPos == 1) {
                setFlowId(7u, true);
            } else {
                setFlowId(6u, true);
            }
        } else {
            setFlowId(6u, true);
        }
    }
}

u32 uGUIItemAppraise::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId != 5) {
        if (mFlowId != 4) {
            if (mFlowId == 2) {
                if (mList.mListCtrl.mInfoArray.mLength == 0) {
                    setInputEvent(2u);
                    if (msg != nullptr) {
                        msg->changeSE = 20;
                    }
                    return 0;
                }
            }
            goto region_ad936b;
        } else {
            s32 v0_0;
            if (mList.mListCtrl.getCtrl() == nullptr) {
                v0_0 = 0;
            } else {
                v0_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
            }
            if (static_cast<unsigned int>(v0_0) < mList.mListCtrl.mInfoArray.mLength) {
                if (mList.mListCtrl.mInfoArray.mpArray[v0_0] != nullptr) {
                    goto region_ad936b;
                }
            }
            setInputEvent(2u);
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            return 0;
        }
    } else {
        if (mpDetailCtrl != nullptr) {
            if (mpDetailCtrl->mCurrentPos == 1) {
                s32 v2_0;
                if (mList.mListCtrl.getCtrl() == nullptr) {
                    v2_0 = 0;
                } else {
                    v2_0 = mList.mListCtrl.getCtrl()->getCurrentPos();
                }
                if (static_cast<unsigned int>(v2_0) < mList.mListCtrl.mInfoArray.mLength) {
                    if (mList.mListCtrl.mInfoArray.mpArray[v2_0] != nullptr) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[v2_0]) + 49)) != 0) {
                            s32 v3_0;
                            if (mpButtonCtrl == nullptr) {
                                v3_0 = 0;
                            } else {
                                v3_0 = mpButtonCtrl->mCurrentPos;
                            }
                            if (!mDetail.mButton[v3_0].mIsEnable) {
                                sGUI* t0 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 24u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                                setInputEvent(2u);
                                if (msg != nullptr) {
                                    msg->changeSE = 20;
                                }
                                return 0;
                            } else {
                                goto region_ad936b;
                            }
                        }
                    }
                }
                sGUI* t1 = sGUI::getInstance();
                static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 23u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setInputEvent(2u);
                if (msg != nullptr) {
                    msg->changeSE = 20;
                }
                return 0;
            }
        }
    }
    if (mpTabCtrl != nullptr) {
        if (mpTabCtrl->mCurrentPos != 0) {
            s32 v6_0;
            if (mDetail.mListCtrl.getCtrl() == nullptr) {
                v6_0 = 0;
            } else {
                v6_0 = mDetail.mListCtrl.getCtrl()->getCurrentPos();
            }
            if (static_cast<unsigned int>(v6_0) < mDetail.mListCtrl.mInfoArray.mLength) {
                if (mDetail.mListCtrl.mInfoArray.mpArray[v6_0] != nullptr) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mListCtrl.mInfoArray.mpArray[v6_0]) + 48)) != 0) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mListCtrl.mInfoArray.mpArray[v6_0]) + 48)) + 48)) == 0) {
                            goto region_ad9413;
                        }
                    }
                    goto region_ad936b;
                }
            }
            region_ad9413:;
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            setInputEvent(2u);
            return 0;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    setInputEvent(0u);
    return 0;
    region_ad936b:;
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIItemAppraise::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

u32 uGUIItemAppraise::evCtrlClose(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIItemAppraise::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(69u);
    return 0;
}

__attribute__((weak)) u32 uGUIItemAppraise::evCtrlAdjustDetail(cControl::Message* msg) {
    DDON_STUB("uGUIItemAppraise::evCtrlAdjustDetail")
    return {};
}

u32 uGUIItemAppraise::evCtrlAdjustButton(cControl::Message* msg) {
    if (msg != nullptr) {
        nGUIExt::MSG_REASON t0 = msg->reason;
        if (static_cast<unsigned int>(t0 - 37) <= 1) {
            if (mpDetailCtrl != nullptr) {
                mpDetailCtrl->setCurrentPos(1, false);
            }
            if (t0 == nGUIExt::MOUSE_LCLICK) {
                adjustDetailCursor();
                evCtrlDecide(msg);
                return 1;
            }
        }
        msg->changeSE = 2;
        setInputEvent(71u);
        return 0;
    } else {
        setInputEvent(71u);
        return 0;
    }
}

bool uGUIItemAppraise::evCtrlScrlCategory(cControl::Message* msg) {
    if (msg != nullptr) {
        nGUIExt::MSG_REASON t0 = msg->reason;
        if (static_cast<unsigned int>(t0 - 37) <= 1) {
            if (mFlowId == 2) {
                if (t0 == nGUIExt::MOUSE_LCLICK) {
                    if (mList.mCategoryCtrl.getCtrl() != nullptr) {
                        mList.mCategoryCtrl.setListPos(static_cast<u32>(mList.mCategoryCtrl.getCtrl()->getCurrentPos()), false);
                    } else {
                        mList.mCategoryCtrl.setListPos(0u, false);
                    }
                    requestList();
                    evCtrlDecide(msg);
                    return false;
                }
            } else {
                setFlowId(2u, true);
                if (msg->pSender != nullptr) {
                    if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                        if (t0 == nGUIExt::MOUSE_LCLICK) {
                            if (mList.mCategoryCtrl.getCtrl() != nullptr) {
                                mList.mCategoryCtrl.setListPos(static_cast<u32>(mList.mCategoryCtrl.getCtrl()->getCurrentPos()), false);
                            } else {
                                mList.mCategoryCtrl.setListPos(0u, false);
                            }
                            requestList();
                            evCtrlDecide(msg);
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    } else {
        return true;
    }
}

bool uGUIItemAppraise::evCtrlScrlList(cControl::Message* msg) {
    if (msg == nullptr) {
        return true;
    }
    if (msg->reason == nGUIExt::MOUSE_LCLICK || msg->reason == nGUIExt::MOUSE_MCLICK) {
        const bool isDecide = msg->reason == nGUIExt::MOUSE_DECIDE;
        if (mFlowId != FLOW_LIST) {
            setFlowId(FLOW_LIST, true);
        }
        if (isDecide) {
            adjustListCursor();
            evCtrlDecide(msg);
            return false;
        }
    }
    return true;
}

bool uGUIItemAppraise::evCtrlScrlDetail(cControl::Message* msg) {
    if (msg != nullptr) {
        if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
            if (mpDetailCtrl != nullptr) {
                mpDetailCtrl->setCurrentPos(0, false);
            }
            if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                adjustDetailCursor();
                evCtrlDecide(msg);
                return false;
            }
        }
    }
    return true;
}

bool uGUIItemAppraise::evCtrlScrlCrest(cControl::Message* msg) {
    return true;
}

MtObject* uGUIItemAppraise::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise;
}

const MtDTI& uGUIItemAppraise::cCategoryItem::getDTI() const {
    return uGUIItemAppraise::cCategoryItem::DTI;
}

MtObject* uGUIItemAppraise::cCategoryItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cCategoryItem;
}

const MtDTI& uGUIItemAppraise::cListItem::getDTI() const {
    return uGUIItemAppraise::cListItem::DTI;
}

MtObject* uGUIItemAppraise::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cListItem;
}

const MtDTI& uGUIItemAppraise::cListInfo::getDTI() const {
    return uGUIItemAppraise::cListInfo::DTI;
}

__attribute__((weak)) MtObject* uGUIItemAppraise::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemAppraise::cListInfo::MyDTI::newInstance")
    return nullptr;
}

uGUIItemAppraise::stDetail::stDetail() {
    DDON_STUB("uGUIItemAppraise::stDetail::stDetail")
    /* stub */
}

const MtDTI& uGUIItemAppraise::cCostItem::getDTI() const {
    return uGUIItemAppraise::cCostItem::DTI;
}

MtObject* uGUIItemAppraise::cCostItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cCostItem;
}

const MtDTI& uGUIItemAppraise::cItemItem::getDTI() const {
    return uGUIItemAppraise::cItemItem::DTI;
}

MtObject* uGUIItemAppraise::cItemItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cItemItem;
}

const MtDTI& uGUIItemAppraise::cItemInfo::getDTI() const {
    return uGUIItemAppraise::cItemInfo::DTI;
}

MtObject* uGUIItemAppraise::cItemInfo::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cItemInfo;
}

const MtDTI& uGUIItemAppraise::cCrestItem::getDTI() const {
    return uGUIItemAppraise::cCrestItem::DTI;
}

MtObject* uGUIItemAppraise::cCrestItem::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cCrestItem;
}

const MtDTI& uGUIItemAppraise::cCrestInfo::getDTI() const {
    return uGUIItemAppraise::cCrestInfo::DTI;
}

MtObject* uGUIItemAppraise::cCrestInfo::MyDTI::newInstance() const {
    return new (16u) uGUIItemAppraise::cCrestInfo;
}

const MtDTI& uGUIItemAppraise::cCategoryInfo::getDTI() const {
    return uGUIItemAppraise::cCategoryInfo::DTI;
}

uGUIItemAppraise::cCategoryInfo::~cCategoryInfo() {
    if (mpData == nullptr) {
        return;
    }
    delete mpData;
    mpData = nullptr;
}

__attribute__((weak)) MtObject* uGUIItemAppraise::cCategoryInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemAppraise::cCategoryInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIItemAppraise::cCostInfo::getDTI() const {
    return uGUIItemAppraise::cCostInfo::DTI;
}

__attribute__((weak)) MtObject* uGUIItemAppraise::cCostInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIItemAppraise::cCostInfo::MyDTI::newInstance")
    return nullptr;
}

inline uGUIItemAppraise::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::MyDTI uGUIItemAppraise::DTI("uGUIItemAppraise", &::uGUIBase::DTI, 27856ul, 0u, 0u);

inline uGUIItemAppraise::cCategoryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cCategoryInfo::MyDTI uGUIItemAppraise::cCategoryInfo::DTI("uGUIItemAppraise::cCategoryInfo", &::uGUIBase::cScrollListInfoBase::DTI, 88ul, 0u, 0u);

inline uGUIItemAppraise::cCategoryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cCategoryItem::MyDTI uGUIItemAppraise::cCategoryItem::DTI("uGUIItemAppraise::cCategoryItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIItemAppraise::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cListInfo::MyDTI uGUIItemAppraise::cListInfo::DTI("uGUIItemAppraise::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIItemAppraise::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cListItem::MyDTI uGUIItemAppraise::cListItem::DTI("uGUIItemAppraise::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

inline uGUIItemAppraise::cCostInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cCostInfo::MyDTI uGUIItemAppraise::cCostInfo::DTI("uGUIItemAppraise::cCostInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIItemAppraise::cCostItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cCostItem::MyDTI uGUIItemAppraise::cCostItem::DTI("uGUIItemAppraise::cCostItem", &::uGUIBase::cScrollListItemBase::DTI, 120ul, 0u, 0u);

inline uGUIItemAppraise::cItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cItemInfo::MyDTI uGUIItemAppraise::cItemInfo::DTI("uGUIItemAppraise::cItemInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUIItemAppraise::cItemItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cItemItem::MyDTI uGUIItemAppraise::cItemItem::DTI("uGUIItemAppraise::cItemItem", &::uGUIBase::cScrollListItemBase::DTI, 528ul, 0u, 0u);

inline uGUIItemAppraise::cCrestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cCrestInfo::MyDTI uGUIItemAppraise::cCrestInfo::DTI("uGUIItemAppraise::cCrestInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIItemAppraise::cCrestItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIItemAppraise::cCrestItem::MyDTI uGUIItemAppraise::cCrestItem::DTI("uGUIItemAppraise::cCrestItem", &::uGUIBase::cScrollListItemBase::DTI, 480ul, 0u, 0u);

template MtTypedArray<CDataGetDispelItem>::~MtTypedArray();

