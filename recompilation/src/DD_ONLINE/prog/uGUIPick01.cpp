// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPick01.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Stage.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpOmGather.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUIUseItemBase.h"
#include "uGUIsMenuBase.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPick01::getDTI() const {
    return uGUIPick01::DTI;
}

uGUIPick01::uGUIPick01() : uGUIUseItemBase(0u) {
    mProc = PR_PICK;
    mCtrlFocus = 0u;
    mCtrlFocusOld = 0u;
    mpOmCtrl = nullptr;
    mIsGetAllItem = false;
    mIsGetItem = false;
    memset(&mDataInst, 0, sizeof(mDataInst));
    memset(&mDataObj, 0, sizeof(mDataObj));
    mpGUIRes = nullptr;
    mListY = 0.0f;
    mUseItemNum = 1;
    mMatrixSelPos = 0;
    mGUIUseItemArray.setAutoDelete(true);
    mGUIItemArray.setAutoDelete(true);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPick01"), 0u, false);
    setArcTag(rArchiveListArray::convTagId("uGUIPopPopDetail"), 1u, true);
    mpButtonCtrl = nullptr;
    mpDebugCtrl = nullptr;
    mpVCtrl = nullptr;
    mpVCtrlPick = nullptr;
    mpMatCtrl = nullptr;
    mVAR_sw = 2u;
    mVAR_change_flow = 1u;
}

uGUIPick01::~uGUIPick01() {
    static_cast<sGUIExt*>(sGUI::getInstance())->releaseGatheringData(static_cast<MtObject*>(this));
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPick01::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIPick01::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PICK01_GUI"), 129u, 1436330666l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_PICK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUIPick01::setup() {
    DDON_STUB("uGUIPick01::setup")
    /* stub */
}

void uGUIPick01::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    this->uGUIUseItemBase::kill();
    if (mProc == PR_PICK) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI = false;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPick01::move() {
    this->uGUIUseItemBase::move();
}

void uGUIPick01::moveInput() {
    uGUIBase::moveInput();
    switch (mProc) {
    case PR_ITEM:
        if (mIsExeCtrl) {
            mpVCtrl->execute();
            mpButtonCtrl->execute();
        }
        break;
    case PR_PICK:
        if (mIsExeCtrl) {
            mpButtonCtrl->execute();
            if (mCtrlFocusOld == mCtrlFocus) {
                switch (mCtrlFocusOld) {
                case CF_PICKALL:
                    mpVCtrlPick->execute();
                    break;
                case CF_ITEM:
                    mpMatCtrl->execute();
                    break;
                }
            }
        }
        mCloseButton.execute();
        break;
    }
}

__attribute__((weak)) void uGUIPick01::moveEvent() {
    DDON_STUB("uGUIPick01::moveEvent")
    /* stub */
}

bool uGUIPick01::setProc(uGUIPick01::PR proc, bool force) {
    if (mProc == proc && !force) {
        return false;
    }
    mProc = proc;
    setFlowId(1);
    setVisible(true);
    mResult = RESULT_NONE;
    clrBaseF(4);
    switch (mProc) {
    case PR_PICK:
        static_cast<sGUIExt*>(sGUI::getInstance())->setEnableMenuUI(true);
        reserveFlow(PR_PICK, force);
        break;
    case PR_ITEM:
        reserveFlow(PR_ITEM, force);
        break;
    }
    return true;
}

void uGUIPick01::setOM(cOmControl* pOmCtrl, u32 pick_type) {
    mpOmCtrl = pOmCtrl;
    mPickType = pick_type;
    cGatherItemList* pGatherItemList = pOmCtrl->getGatherItemList();
    if (pGatherItemList == nullptr) {
        return;
    }
    sGUIExt::stGatheringData* t0 = mpGatheringData;
    if (t0 == nullptr) {
        sGUIExt::stGatheringData* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getGatheringData(static_cast<MtObject*>(this));
        mpGatheringData = t1;
        t1->mGatherData.mStageId = static_cast<u32>(sGame::getInstance()->getStageNo());
        if (mPickType != 2) {
            if (mPickType == 1) {
                t1->mGatherData.mGroupId = pGatherItemList->getItemListGroupId();
                sGUIExt::stGatheringData* t2 = getGatheringData();
                t2->mGatherData.mLayerNo = pGatherItemList->getItemListLayerNo();
                sGUIExt::stGatheringData* t3 = getGatheringData();
                t3->mGatherData.mPosId = pGatherItemList->getItemListPosId();
            } else {
                if (mPickType == 0) {
                    cNetGameServer* t4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
                    t1->mGatherData.mGroupId = t4->getGatheringItemListGroupId();
                    t1->mGatherData.mLayerNo = t4->getGatheringItemListLayerNo();
                    t1->mGatherData.mPosId = t4->getGatheringItemListPosId();
                }
            }
        } else {
            t1->mGatherData.mGroupId = pGatherItemList->getItemListGroupId();
            sGUIExt::stGatheringData* t2 = getGatheringData();
            t2->mGatherData.mLayerNo = pGatherItemList->getItemListLayerNo();
            sGUIExt::stGatheringData* t3 = getGatheringData();
            t3->mGatherData.mPosId = pGatherItemList->getItemListPosId();
        }
    } else {
        t0->mGatherData.mStageId = static_cast<u32>(sGame::getInstance()->getStageNo());
        if (mPickType != 2) {
            if (mPickType == 1) {
                t0->mGatherData.mGroupId = pGatherItemList->getItemListGroupId();
                sGUIExt::stGatheringData* t2 = getGatheringData();
                t2->mGatherData.mLayerNo = pGatherItemList->getItemListLayerNo();
                sGUIExt::stGatheringData* t3 = getGatheringData();
                t3->mGatherData.mPosId = pGatherItemList->getItemListPosId();
            } else {
                if (mPickType == 0) {
                    cNetGameServer* t4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
                    t0->mGatherData.mGroupId = t4->getGatheringItemListGroupId();
                    t0->mGatherData.mLayerNo = t4->getGatheringItemListLayerNo();
                    t0->mGatherData.mPosId = t4->getGatheringItemListPosId();
                }
            }
        } else {
            t0->mGatherData.mGroupId = pGatherItemList->getItemListGroupId();
            sGUIExt::stGatheringData* t2 = getGatheringData();
            t2->mGatherData.mLayerNo = pGatherItemList->getItemListLayerNo();
            sGUIExt::stGatheringData* t3 = getGatheringData();
            t3->mGatherData.mPosId = pGatherItemList->getItemListPosId();
        }
    }
}

bool uGUIPick01::isUseItem() {
    if ((mBaseF & 4u) != 0) {
        return false;
    }
    if (mpVCtrl != nullptr && mpVCtrl->getCurrentTag() != 0) {
        return true;
    }
    return false;
}

void uGUIPick01::setFlowId(u32 flowId) {
    this->uGUIUseItemBase::setFlowId(flowId);
    switch (flowId - 1u) {
        case 0:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPick01::updateInit);
            break;
        }
        case 1:
        {
            mIsExeCtrl = true;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPick01::updateWait);
            break;
        }
        case 2:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPick01::updateWaitOM);
            break;
        }
        case 9:
        {
            mIsExeCtrl = false;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPick01::updateExit);
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUIPick01::updateInit() {
    DDON_STUB("uGUIPick01::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIPick01::updateWait() {
    DDON_STUB("uGUIPick01::updateWait")
    /* stub */
}

void uGUIPick01::updateWaitPopup() {
    this->uGUIUseItemBase::updateWaitPopup();
    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIPick01::updateWaitServer() {
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & mItemList.mWaitFlag) == 0) {
        mItemList.mWaitFlag = 0;
        if (mpOmCtrl != nullptr) {
            if (mpOmCtrl->getGatherItemList() != nullptr) {
                cGatherItemList* p = mpOmCtrl->getGatherItemList();
                if (p != nullptr) {
                    p->reqGatherAgain();
                }
                releaseGlobalItem(true);
                setFlowId(3u);
                mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
            } else {
                releaseGlobalItem(true);
                setFlowId(3u);
                mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
            }
        } else {
            releaseGlobalItem(true);
            setFlowId(3u);
            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
        }
    }
}

void uGUIPick01::updateWaitOM() {
    cOmControl* t0 = mpOmCtrl;
    if (t0 != nullptr) {
        if (t0->getGatherItemList() != nullptr) {
            cOmControl* t2 = mpOmCtrl;
            cGatherItemList* p = t2->getGatherItemList();
            if (p != nullptr) {
                p->move();
                if (p->isItemGetListComplete()) {
                    mItemList.deleteAll();
                    u32 num = mItemList.sizeAll();
                    cOmControl* t8 = mpOmCtrl;
                    mItemList.loadList(t8);
                    bool t10 = mIsGetItem;
                    if (!t10) {
                        u32 t11 = mItemList.sizeAll();
                        mIsGetItem = num != t11;
                        if (mItemList.sizeAll() != 0) {
                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                            unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 992);
                            setFlowId(2u);
                            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
                        } else {
                            mIsGetAllItem = true;
                            unsigned long t17 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                            unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 992);
                            setFlowId(10u);
                            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
                        }
                    } else {
                        if (mItemList.sizeAll() != 0) {
                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                            unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 992);
                            setFlowId(2u);
                            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
                        } else {
                            mIsGetAllItem = true;
                            unsigned long t17 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                            unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 992);
                            setFlowId(10u);
                            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
                        }
                    }
                } else {
                    mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
                }
            } else {
                mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
            }
        } else {
            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 992);
            setFlowId(2u);
            mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
        }
    } else {
        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
        unsigned long t16 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 992);
        setFlowId(2u);
        mCloseButton.uGUIBase::cReferenceUICloseBtn::update();
    }
}

void uGUIPick01::updateExit() {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    if (mRefCursor.mpInstance != nullptr) {
        mRefCursor.mpInstance->setVisible(false);
    }
    mRefCursor.uGUIBase::cReferenceUIVlCursor::update();
    end();
}

__attribute__((weak)) u32 uGUIPick01::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIPick01::evCtrlDecide")
    return {};
}

u32 uGUIPick01::evCtrlCancel(cControl::Message* msg) {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    if (mProc == PR_PICK) {
        if (isCatchMode()) {
            releaseGlobalItem(true);
        } else {
            setInputEvent(68u);
            setFlowId(10u);
        }
    } else {
        if (mProc == PR_ITEM) {
            mBaseF = mBaseF | 4u;
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            setFlowId(10u);
            return 0;
        }
    }
    return 0;
}

u32 uGUIPick01::evCtrlMoveFocusCtrl(cControl::Message* msg) {
    // Approximate from the ELF
    if (mProc != PR_PICK) {
        return 0;
    }
    if (msg == nullptr) {
        return 0;
    }
    if (mpMatCtrl == nullptr) {
        return 0;
    }
    if (mpVCtrlPick == nullptr) {
        return 0;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
    if (mCtrlFocus == 1) {
        if (msg->reason == nGUIExt::BTN_START) {
            if (!mpMatCtrl->isUpperRow()) {
                if (msg->reason != nGUIExt::TRG_DOWN) {
                    return 0;
                }
                if (!mpMatCtrl->isLastRow()) {
                    return 0;
                }
            }
        } else {
            if (msg->reason != nGUIExt::TRG_DOWN) {
                return 0;
            }
            if (!mpMatCtrl->isLastRow()) {
                return 0;
            }
        }
        if (mGUIItemArray.mLength != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[static_cast<int>(i0_3)])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
                if ((i0_3 + 1u) < mGUIItemArray.mLength) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        mCtrlFocus = 0;
    } else {
        if (mCtrlFocus != 0) {
            return 0;
        }
        mCtrlFocus = 1;
        if (msg->reason == nGUIExt::TRG_DOWN) {
            mpMatCtrl->setCurrentRow(0);
        } else {
            if (msg->reason == nGUIExt::BTN_START) {
                mpMatCtrl->setCurrentRow(mpMatCtrl->getRow() - 1);
            }
        }
        s32 v2_10 = mpMatCtrl->getCurrentPos();
        mMatrixSelPos = v2_10;
        u32 v3_0;
        if (mGUIItemArray.mLength == 0) {
            v3_0 = 0;
        } else {
            for (unsigned int i2_3 = 0;;) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[static_cast<int>(i2_3)])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
                if ((i2_3 + 1u) < mGUIItemArray.mLength) {
                    i2_3 += 1u;
                } else {
                    v3_0 = mGUIItemArray.mLength;
                    break;
                }
            }
        }
        if (v2_10 > -1) {
            if (v2_10 < static_cast<int>(v3_0)) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[mMatrixSelPos])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(true);
            }
        }
    }
    return 0;
}

u32 uGUIPick01::evCtrlMove(cControl::Message* msg) {
    if (msg != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        s32 v0_11 = msg->current;
        mMatrixSelPos = v0_11;
        u32 v1_10;
        if (mGUIItemArray.mLength == 0) {
            v1_10 = 0;
        } else {
            for (unsigned int i0_3 = 0;;) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[static_cast<int>(i0_3)])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
                if ((i0_3 + 1u) < mGUIItemArray.mLength) {
                    i0_3 += 1u;
                } else {
                    v1_10 = mGUIItemArray.mLength;
                    break;
                }
            }
        }
        if (v0_11 > -1) {
            if (v0_11 < static_cast<int>(v1_10)) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[mMatrixSelPos])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(true);
            }
        }
    }
    return 0;
}

u32 uGUIPick01::evCtrlMouseOver(cControl::Message* msg) {
    if (msg != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        s32 v0_11 = msg->mouse_hit_id;
        mMatrixSelPos = v0_11;
        u32 v1_10;
        if (mGUIItemArray.mLength == 0) {
            v1_10 = 0;
        } else {
            for (unsigned int i0_3 = 0;;) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[static_cast<int>(i0_3)])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
                if ((i0_3 + 1u) < mGUIItemArray.mLength) {
                    i0_3 += 1u;
                } else {
                    v1_10 = mGUIItemArray.mLength;
                    break;
                }
            }
        }
        if (v0_11 > -1) {
            if (v0_11 < static_cast<int>(v1_10)) {
                static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[mMatrixSelPos])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(true);
            }
        }
        mCtrlFocus = 1;
    }
    return 0;
}

u32 uGUIPick01::evCtrlMouseOverBtn(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    if (msg->mouse_hit_id == 1) {
        mCtrlFocus = 1;
        return 0;
    }
    if (msg->mouse_hit_id != 0) {
        return 0;
    }
    mCtrlFocus = 0;
    if (mGUIItemArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        return 0;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[static_cast<int>(i3)])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
        i3 += 1u;
    } while (i3 < mGUIItemArray.mLength);
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
    return 0;
}

u32 uGUIPick01::evCtrlMouseDecide(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        if (mProc == PR_PICK) {
            if (mpMatCtrl != nullptr) {
                if (mpVCtrlPick != nullptr) {
                    if (msg->mouse_hit_id == 1) {
                        mCtrlFocus = 1;
                        (&mRefButton)->setFocus(false);
                        s32 t0 = msg->click_vol;
                        mMatrixSelPos = t0;
                        mpMatCtrl->setCurrentPos(t0, false);
                    } else {
                        if (msg->mouse_hit_id == 0) {
                            mCtrlFocus = 0;
                            (&mRefButton)->setFocus(true);
                            s32 v0_10 = msg->click_vol;
                            mMatrixSelPos = v0_10;
                            u32 v1_0;
                            if (mGUIItemArray.mLength == 0) {
                                v1_0 = 0;
                            } else {
                                for (unsigned int i0_3 = 0;;) {
                                    static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[static_cast<int>(i0_3)])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
                                    if ((i0_3 + 1u) < mGUIItemArray.mLength) {
                                        i0_3 += 1u;
                                    } else {
                                        v1_0 = mGUIItemArray.mLength;
                                        break;
                                    }
                                }
                            }
                            if (v0_10 > -1) {
                                if (v0_10 < static_cast<int>(v1_0)) {
                                    static_cast<cGUIItem*>(mGUIItemArray.getBuffer()[mMatrixSelPos])->mIcon.uGUIBase::cReferenceUIIconItem::setFocus(true);
                                }
                            }
                        }
                    }
                }
            }
        }
        evCtrlDecide(msg);
    }
    return 0;
}

inline uGUIPick01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPick01::MyDTI uGUIPick01::DTI("uGUIPick01", &::uGUIUseItemBase::DTI, 5200ul, 0u, 0u);

MtObject* uGUIPick01::MyDTI::newInstance() const {
    return new (16u) uGUIPick01;
}

const MtDTI& uGUIPick01::cGUIUseItem::getDTI() const {
    return uGUIPick01::cGUIUseItem::DTI;
}

inline uGUIPick01::cGUIUseItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPick01::cGUIUseItem::MyDTI uGUIPick01::cGUIUseItem::DTI("uGUIPick01::cGUIUseItem", &::MtObject::DTI, 88ul, 0u, 0u);

MtObject* uGUIPick01::cGUIUseItem::MyDTI::newInstance() const {
    return new (16u) uGUIPick01::cGUIUseItem;
}

const MtDTI& uGUIPick01::cGUIItem::getDTI() const {
    return uGUIPick01::cGUIItem::DTI;
}

inline uGUIPick01::cGUIItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPick01::cGUIItem::MyDTI uGUIPick01::cGUIItem::DTI("uGUIPick01::cGUIItem", &::MtObject::DTI, 432ul, 0u, 0u);

MtObject* uGUIPick01::cGUIItem::MyDTI::newInstance() const {
    return new (16u) uGUIPick01::cGUIItem;
}

template MtTypedArray<uGUIPick01::cGUIItem>::~MtTypedArray();

template MtTypedArray<uGUIPick01::cGUIUseItem>::~MtTypedArray();

