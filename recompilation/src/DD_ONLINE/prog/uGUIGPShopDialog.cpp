// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGPShopDialog.h"
#include "Protocol/PacketData/GP.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/UserSession/S2C.h"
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
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGPShop.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
extern const u32 elf_type_tbl_1bf8414[3] __asm__("_ZZN16uGUIGPShopDialog9updateTabEvE8type_tbl") __attribute__((visibility("hidden")));

const MtDTI& uGUIGPShopDialog::getDTI() const {
    return uGUIGPShopDialog::DTI;
}

void* uGUIGPShopDialog::operator new(size_t sz, u32 align) {
    return uGUIGPShopDialog::getAllocator()->memAlloc(sz, align, uGUIGPShopDialog::DTI.getID());
}

uGUIGPShopDialog::~uGUIGPShopDialog() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseGPPeriodPacket();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGPShop == nullptr) {
        return;
    }
    mpGPShop->kill();
    mpGPShop = nullptr;
}

bool uGUIGPShopDialog::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPSHOP_DIALOG_GUI"), 129u, 1428652135l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GPSHOPDIALOG_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGPShopDialog::updatePtr() {
    if (mpGPShop == nullptr) {
        return;
    }
    if (mpGPShop->isEnable()) {
        return;
    }
    mpGPShop = nullptr;
}

void uGUIGPShopDialog::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    mGuideCode.setup(static_cast<uGUIBase*>(this), getInstance(286u, false), 0.0f);
    mGuideDialog.setup(static_cast<uGUIBase*>(this), getInstance(287u, false), 0.0f);
    initType();
}

void uGUIGPShopDialog::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGPShop == nullptr) {
        return;
    }
    mpGPShop->kill();
    mpGPShop = nullptr;
}

void uGUIGPShopDialog::adjustScale() {
    this->uGUIBase::adjustScale();
    if (mpGPShop != nullptr) {
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isExecBrowser()) {
        return;
    }
    f32 scale = getScaleForDefaultResolution(1.0f);
    static_cast<sGUIExt*>(sGUI::getInstance())->setBrowserPos(580.0f * scale, 114.0f * scale);
}

void uGUIGPShopDialog::moveInput() {
    if (mpServerRequestFunc != nullptr) {
        return;
    }
    if (mpGPShop != nullptr) {
        if (mpGPShop->mResult != RESULT_EXIT) {
            return;
        }
        mpGPShop->kill();
        mpGPShop = nullptr;
        setVisible(true);
        setWindowActive(true);
        mIsGoldStoneRequest = false;
        mIsLimitRequest = false;
        mIsHistoryRequest = false;
        if (mpCtrl != nullptr) {
            setType(::elf_type_tbl_1bf8414[mpCtrl->mCurrentPos]);
        }
    }
    if (mpGPShop == nullptr) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isExecBrowser()) {
            return;
        }
    }
    
    bool is_execute_close = true;
    switch (mType) {
    case TYPE_EVENTCODE:
        if (mIsMoveKeyboard) {
            is_execute_close = false;
            mTextBox[mSelectEventCodeTextBoxNo].execute();
            if (mTextBox[mSelectEventCodeTextBoxNo].isEndKeyboard()) {
                mIsMoveKeyboard = false;
                mTextBox[mSelectEventCodeTextBoxNo].closeKeyboard(true);
                if (mpCtrl != nullptr) {
                    mpCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                }
            }
        } else {
            if (mpCtrl != nullptr) {
                mpCtrl->execute();
            }
        }
        if (mpSpecialKeyCtrl != nullptr) {
            mpSpecialKeyCtrl->execute();
        }
        break;
    case TYPE_GOLDSTONE:
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
        }
        if (mpGSCtrl != nullptr) {
            mpGSCtrl->execute();
        }
        break;
    case TYPE_LIMIT:
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
        }
        if (mpLimitCtrl != nullptr) {
            mpLimitCtrl->execute();
        }
        break;
    case TYPE_HISTORY:
        mHistoryScrollbar.executeCtrl();
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
        }
        break;
    }
    if (is_execute_close) {
        mClose.execute();
    }
}

__attribute__((weak)) void uGUIGPShopDialog::moveEvent() {
    DDON_STUB("uGUIGPShopDialog::moveEvent")
    /* stub */
}

void uGUIGPShopDialog::updateWait() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIGPShopDialog::updateLimit() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    MtVector2 frame64(getObjectScreenPos(static_cast<cGUIObject*>(mpLimitExplainCursorObj), mPos));
    u32 t1 = getBasePointerPriority();
    sGUI* t2 = sGUI::getInstance();
    static_cast<sGUIExt*>(t2)->setPointerPosReq(static_cast<uGUIBase*>(this), frame64, t1, static_cast<sGUIExt*>(t2)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
    mLimitScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
}

void uGUIGPShopDialog::updateHistory() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    mHistoryScrollbar.uGUIBase::cScrollList::update(getDeltaTime());
}

void uGUIGPShopDialog::updateGoldStone() {
    mClose.uGUIBase::cReferenceUICloseBtn::update();
    MtVector2 frame64(getObjectScreenPos(static_cast<cGUIObject*>(mpGSBuyButtonCursorObj), mPos));
    u32 t1 = getBasePointerPriority();
    sGUI* t2 = sGUI::getInstance();
    static_cast<sGUIExt*>(t2)->setPointerPosReq(static_cast<uGUIBase*>(this), frame64, t1, static_cast<sGUIExt*>(t2)->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
}

void uGUIGPShopDialog::updateEventCode() {
    mClose.update();
    mCautionScrollbar.update(mDeltaTime);
    for (u32 idx = 0; idx < 4; idx++) {
        mTextBox[idx].update();
    }
    bool codeok = isEnableEventCodeButton();
    mCodeButton.setEnable(codeok);
    mCodeButton.update();
}

u32 uGUIGPShopDialog::evCtrlCancel(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(false);
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShopDialog::evCtrlTabLR(cControl::Message* pMsg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUIGPShopDialog::evCtrlGSDecide(cControl::Message* pMsg) {
    if (mIsOnlineShopOpen) {
        setInputEvent(72u);
    } else {
        setInputEvent(71u);
    }
    return 1;
}

u32 uGUIGPShopDialog::evCtrlLimitDecide(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

u32 uGUIGPShopDialog::evCtrlLimitCursorUD(cControl::Message* pMsg) {
    if (mLimitListNum > 3) {
        if (pMsg != nullptr) {
            if (pMsg->reason == nGUIExt::TRG_DOWN) {
                mScrollDir = 1;
                setInputEvent(69u);
                return 1;
            } else {
                if (pMsg->reason == nGUIExt::BTN_START) {
                    mScrollDir = -1;
                    setInputEvent(69u);
                    return 1;
                } else {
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

u32 uGUIGPShopDialog::evCtrlHistoryCursorUD(cControl::Message* pMsg) {
    if (mHistoryListNum > 8) {
        if (pMsg != nullptr) {
            if (pMsg->reason == nGUIExt::TRG_DOWN) {
                mScrollDir = 1;
                setInputEvent(70u);
                return 1;
            } else {
                if (pMsg->reason == nGUIExt::BTN_START) {
                    mScrollDir = -1;
                    setInputEvent(70u);
                    return 1;
                } else {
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

u32 uGUIGPShopDialog::evCtrlEventCodeCancel(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(false);
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIGPShopDialog::evCtrlEventCodeDecide(cControl::Message* pMsg) {
    if (mpCtrl == nullptr) {
        return 0;
    }
    if (mpCtrl->mCurrentPos < 4) {
        setInputEvent(INPUTEVENT_WAKEUPTEXTBOX);
    } else if (isEnableEventCodeButton()) {
        setInputEvent(INPUTEVENT_SENDCODE);
    } else {
        setInputEvent(0x4d);
    }
    return 1;
}

u32 uGUIGPShopDialog::evCtrlEventCodeCursorLR(cControl::Message* pMsg) {
    setInputEvent(73u);
    return 1;
}

u32 uGUIGPShopDialog::evCtrlEventCodeCursorUD(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->reason == nGUIExt::TRG_DOWN) {
            if (mCautionScrollbar.mPosCtrl.getTargetPos() >= (mCautionScrollbar.mBar.mListRange - mCautionScrollbar.mBar.mDispRange)) {
                return 0;
            } else {
                mScrollDir = 1;
                setInputEvent(76u);
                return 1;
            }
        } else {
            if (pMsg->reason == nGUIExt::BTN_START) {
                if (0.0f >= mCautionScrollbar.mPosCtrl.mTargetPos.x) {
                    return 0;
                } else {
                    mScrollDir = -1;
                    setInputEvent(76u);
                    return 1;
                }
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 uGUIGPShopDialog::evCtrlEventCodeMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        if (pMsg->mouse_hit_id < 4) {
            setInputEvent(INPUTEVENT_WAKEUPTEXTBOX);
        } else if (isEnableEventCodeButton()) {
            setInputEvent(INPUTEVENT_SENDCODE);
        } else {
            setInputEvent(0x4d);
        }
    }
    return 0;
}

u32 uGUIGPShopDialog::evCtrlEventCodeNext(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        setInputEvent(78u);
    }
    return 0;
}

void uGUIGPShopDialog::initType() {
    if ((mInitType - 1u) <= 2u) {
        initConfirmCommon();
        initGoldStone();
        initLimit();
        initHistory();
        if (mpCtrl != nullptr) {
            setType(elf_type_tbl_1bf8414[mpCtrl->mCurrentPos]);
        }
    } else {
        if (mInitType == 0) {
            initEventCode();
            setType(mInitType);
        }
    }
}

void uGUIGPShopDialog::initConfirmCommon() {
    // Approximate from the ELF
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0u);
    setWindowTitle(277u, 111u, 106u, t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u));
    cGUIInstance* t1 = getInstance(276u, false);
    mTab.setup(static_cast<uGUIBase*>(this), t1, 3u, getTabWidth(277u, 10u), uGUIBase::cReferenceUITab::ALIGN_CENTER);
    mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u));
    mTab.uGUIBase::cReferenceUITab::setFocus(0u, false, true);
    mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u));
    mTab.uGUIBase::cReferenceUITab::setFocus(1u, false, true);
    mTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u));
    mTab.uGUIBase::cReferenceUITab::setFocus(2u, false, true);
    cGUIInstance* t2 = getInstance(268u, false);
    if ((mpCaution = static_cast<cGUIInstAnimation*>(t2)) == nullptr) {
        mpCaution;
    } else {
        t2->setVisible(false);
    }
    mClose.setup(static_cast<uGUIBase*>(this), getInstance(281u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIGPShopDialog::evCtrlCancel));
    cHorizontalList* v1_10 = mpCtrl;
    if (v1_10 != nullptr) {
        u32 v1_0 = mControls.mLength;
        if (v1_0 != 0) {
            MtObject* * v1_1 = mControls.mpArray;
            unsigned int i1_3 = 0;
            u32 v4_0;
            unsigned int v4_11;
            unsigned int v5_1;
            u32 v5_2;
            unsigned int v5_3;
            for (;;) {
                if (v1_10 == v1_1[i1_3]) {
                    if (!mControls.mAutoDelete) {
                        v4_0 = v1_0;
                    } else {
                        delete v1_10;
                        v4_0 = mControls.mLength;
                    }
                    v4_11 = i1_3 + 1u;
                    if (v4_11 < v4_0) {
                        v5_1 = v4_11;
                        v5_2 = v4_0;
                        v5_3 = i1_3;
                        for (;;) {
                            mControls.mpArray[v5_3] = mControls.mpArray[v5_1];
                            if (v5_2 != (v5_1 + 1u)) {
                                v5_3 = v5_1;
                                v5_1 = v5_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v4_0 - 1u;
                    break;
                } else {
                    if ((i1_3 + 1u) < v1_0) {
                        i1_3 = i1_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v1_10;
    }
    cHorizontalList* t3 = this->uGUIBase::createControl<uGUIBase::cHorizontalList>(3, static_cast<const u32*>(nullptr), 1);
    if ((mpCtrl = t3) != nullptr) {
        mTab.setupMouseTouchList(static_cast<cControl*>(t3), -1);
        cHorizontalList* t4 = mpCtrl;
        t4->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIGPShopDialog::evCtrlCancel);
        t4->mpMessageEventData[5] = nullptr;
        t4->mAutoDispatch = true;
        cHorizontalList* t5 = mpCtrl;
        t5->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIGPShopDialog::evCtrlTabLR);
        t5->mpMessageEventData[37] = nullptr;
        t5->mAutoDispatch = true;
        cHorizontalList* t6 = mpCtrl;
        t6->messageEvent[12] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIGPShopDialog::evCtrlTabLR);
        t6->mpMessageEventData[12] = nullptr;
        t6->mAutoDispatch = true;
        cHorizontalList* t7 = mpCtrl;
        t7->messageEvent[13] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIGPShopDialog::evCtrlTabLR);
        t7->mpMessageEventData[13] = nullptr;
        t7->mAutoDispatch = true;
        mpCtrl->setUsePresetSE(true);
        cHorizontalList* t8 = mpCtrl;
        t8->mTabType = true;
        t8->setPresetSE(12u, 3u);
        t8->setPresetSE(13u, 3u);
        t8->setPresetSE(2u, 0u);
        t8->setPresetSE(3u, 0u);
        mpCtrl->setTrgLoop(true);
        mpCtrl->setCurrentPos(static_cast<s32>(uGUIGPShopDialog::mCTType2TabTable[mInitType]), false);
        mpCtrl->setFocus(true);
        return;
    }
}

void uGUIGPShopDialog::initGoldStone() {
    // Approximate from the ELF
    cGUIInstance* t0 = getInstance(264u, false);
    mpGSConfirm = static_cast<cGUIInstAnimation*>(t0);
    cGUIObject* t1 = getObjectFromId(t0, 81u);
    if (t1 != nullptr) {
        setObjectMessage(t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 5u), 0u, false);
    }
    cGUIObject* t2 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 82u);
    if ((mpMyGoldStone = static_cast<cGUIObjMessage*>(t2)) == nullptr) {
        mpMyGoldStone;
    } else {
        setObjectMessage(t2, "0", 0u, false);
    }
    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 84u);
    if (t3 != nullptr) {
        setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u), 0u, false);
    }
    cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 85u);
    if (t4 != nullptr) {
        setObjectMessage(t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u), 0u, false);
    }
    cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 87u);
    if ((mpBuyGoldStone = static_cast<cGUIObjMessage*>(t5)) == nullptr) {
        mpBuyGoldStone;
    } else {
        setObjectMessage(t5, "0", 0u, false);
    }
    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 86u);
    if (t6 != nullptr) {
        setObjectMessage(t6, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u), 0u, false);
    }
    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 88u);
    if ((mpFreeGoldStone = static_cast<cGUIObjMessage*>(t7)) == nullptr) {
        mpFreeGoldStone;
    } else {
        setObjectMessage(t7, "0", 0u, false);
    }
    cGUIObject* t8 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 101u);
    if ((mpGSCaution = static_cast<cGUIObjTexture*>(t8)) == nullptr) {
        mpGSCaution;
    } else {
        t8->setVisible(false);
    }
    cGUIObject* t9 = getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 92u);
    if ((mpGSCautionTxt = static_cast<cGUIObjMessage*>(t9)) != nullptr) {
        t9->setVisible(false);
        cGUIObjMessage* t10 = mpGSCautionTxt;
        setObjectMessage(static_cast<cGUIObject*>(t10), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
    }
    mpGSBuyButtonCursorObj = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(mpGSConfirm), 120u));
    cVerticalList* v9_10 = mpGSCtrl;
    if (v9_10 != nullptr) {
        u32 v9_0 = mControls.mLength;
        if (v9_0 != 0) {
            MtObject* * v9_1 = mControls.mpArray;
            unsigned int i9_3 = 0;
            u32 v12_0;
            unsigned int v12_11;
            unsigned int v13_1;
            u32 v13_2;
            unsigned int v13_3;
            for (;;) {
                if (v9_10 == v9_1[i9_3]) {
                    if (!mControls.mAutoDelete) {
                        v12_0 = v9_0;
                    } else {
                        delete v9_10;
                        v12_0 = mControls.mLength;
                    }
                    v12_11 = i9_3 + 1u;
                    if (v12_11 < v12_0) {
                        v13_1 = v12_11;
                        v13_2 = v12_0;
                        v13_3 = i9_3;
                        for (;;) {
                            mControls.mpArray[v13_3] = mControls.mpArray[v13_1];
                            if (v13_2 != (v13_1 + 1u)) {
                                v13_3 = v13_1;
                                v13_1 = v13_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v12_0 - 1u;
                    break;
                } else {
                    if ((i9_3 + 1u) < v9_0) {
                        i9_3 = i9_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v9_10;
    }
    cVerticalList* t11 = this->uGUIBase::createControl<uGUIBase::cVerticalList>(1, static_cast<const u32*>(nullptr), 1);
    if ((mpGSCtrl = t11) != nullptr) {
        t11->messageEvent[4] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIGPShopDialog::evCtrlGSDecide);
        t11->mpMessageEventData[4] = nullptr;
        t11->mAutoDispatch = true;
        cVerticalList* t12 = mpGSCtrl;
        t12->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIGPShopDialog::evCtrlGSDecide);
        t12->mpMessageEventData[37] = nullptr;
        t12->mAutoDispatch = true;
        mpGSCtrl->setPresetSE(4u, 0u);
        mpGSCtrl->setUsePresetSE(true);
        mpGSCtrl->setCurrentPos(0, false);
        mpGSCtrl->setFocus(true);
        cVerticalList* t13 = mpGSCtrl;
        cGUIInstAnimation* t14 = mpGSConfirm;
        t13->addMouseTouchListLight(static_cast<cGUIInstance*>(t14), getObjectFromId(static_cast<cGUIInstance*>(t14), 119u), 0, -1);
        return;
    }
}

__attribute__((weak)) void uGUIGPShopDialog::initLimit() {
    DDON_STUB("uGUIGPShopDialog::initLimit")
    /* stub */
}

void uGUIGPShopDialog::initHistory() {
    cGUIObjMessage* pmsg;
    getCastObject(pmsg, 300, 3);
    if (pmsg != nullptr) {
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 21), 0, false);
    }
    getCastObject(mpHistoryNoList, 303, 2);
    if (mpHistoryNoList != nullptr) {
        setObjectMessage(mpHistoryNoList, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 31), 0, false);
    }
    getCastInstance(mHistoryList[0].mpInst, 271);
    if (mHistoryList[0].mpInst != nullptr) {
        mHistoryBaseY = mHistoryList[0].mpInst->getPositionY();
    } else {
        mHistoryBaseY = 0.0f;
    }
    mHistoryListNum = 0;
    getCastObject(mHistoryList[0].mpTime, mHistoryList[0].mpInst, 84);
    if (mHistoryList[0].mpTime != nullptr) {
        setObjectMessage(mHistoryList[0].mpTime, "", 0, false);
    }
    getCastObject(mHistoryList[0].mpName, mHistoryList[0].mpInst, 120);
    if (mHistoryList[0].mpName != nullptr) {
        setObjectMessage(mHistoryList[0].mpName, "", 0, false);
    }
    getCastObject(mHistoryList[0].mpKind, mHistoryList[0].mpInst, 85);
    if (mHistoryList[0].mpKind != nullptr) {
        setObjectMessage(mHistoryList[0].mpKind, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 14), 0, false);
    }
    getCastObject(mHistoryList[0].mpGoldStone, mHistoryList[0].mpInst, 87);
    if (mHistoryList[0].mpGoldStone != nullptr) {
        setObjectMessage(mHistoryList[0].mpGoldStone, "", 0, false);
    }
    cGUIInstNull* pnull;
    getCastInstance(pnull, 273);
    for (u32 idx = 1; idx < HISTORY_LIST_MAX; idx++) {
        applyCast(mHistoryList[idx].mpInst, ManageDuplicate(mHistoryList[0].mpInst, pnull));
        if (mHistoryList[idx].mpInst != nullptr) {
            getCastObject(mHistoryList[idx].mpTime, mHistoryList[idx].mpInst, 84);
            getCastObject(mHistoryList[idx].mpName, mHistoryList[idx].mpInst, 120);
            getCastObject(mHistoryList[idx].mpKind, mHistoryList[idx].mpInst, 85);
            getCastObject(mHistoryList[idx].mpGoldStone, mHistoryList[idx].mpInst, 87);
            mHistoryList[idx].mpInst->setExecute(true);
        } else {
            mHistoryList[idx].mpTime = mHistoryList[idx].mpName = mHistoryList[idx].mpKind = mHistoryList[idx].mpGoldStone = nullptr;
        }
    }
    cGUIInstance* pInstScrollBar = getInstance(275, false);
    cGUIObject* pObjWheelArea = getObjectFromId(270, 127);
    mHistoryScrollbar.mpOwner = this;
    mHistoryScrollbar.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIGPShopDialog::updateScrollHistoryListDisp);
    mHistoryScrollbar.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIGPShopDialog::updateScrollHistoryListHide);
    mHistoryScrollbar.cScrollCtrl::setup(this, pInstScrollBar, pnull, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (s32 idx = 0; idx < HISTORY_LIST_MAX; idx++) {
        mHistoryScrollbar.addItem(&mHistoryList[idx]);
    }
}

__attribute__((weak)) void uGUIGPShopDialog::initEventCode() {
    DDON_STUB("uGUIGPShopDialog::initEventCode")
    /* stub */
}

bool uGUIGPShopDialog::initConfirmRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPPeriod();
}

bool uGUIGPShopDialog::limitRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPPeriod();
}

bool uGUIGPShopDialog::historyRequestServer() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGPDetailHistory(true);
}

void uGUIGPShopDialog::initConfirmCallBack() {
    mIsGoldStoneRequest = true;
    setupGoldStone();
}

void uGUIGPShopDialog::limitCallBack() {
    mIsLimitRequest = true;
    setupLimit();
}

void uGUIGPShopDialog::historyCallBack() {
    mIsHistoryRequest = true;
    setupHistory();
}

__attribute__((weak)) void uGUIGPShopDialog::setupGoldStone() {
    DDON_STUB("uGUIGPShopDialog::setupGoldStone")
    /* stub */
}

__attribute__((weak)) void uGUIGPShopDialog::setupLimit() {
    DDON_STUB("uGUIGPShopDialog::setupLimit")
    /* stub */
}

__attribute__((weak)) void uGUIGPShopDialog::setupHistory() {
    DDON_STUB("uGUIGPShopDialog::setupHistory")
    /* stub */
}

__attribute__((weak)) void uGUIGPShopDialog::updateEventCodeLine() {
    DDON_STUB("uGUIGPShopDialog::updateEventCodeLine")
    /* stub */
}

__attribute__((weak)) void uGUIGPShopDialog::updateScrollLimitListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShopDialog::updateScrollLimitListDisp")
    /* stub */
}

void uGUIGPShopDialog::updateScrollLimitListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollLimitDispList* pdisp = static_cast<cScrollLimitDispList*>(pDispItem);
    if (pdisp->mpInst == nullptr) {
        return;
    }
    pdisp->mpInst->setVisible(false);
}

__attribute__((weak)) void uGUIGPShopDialog::updateScrollHistoryListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUIGPShopDialog::updateScrollHistoryListDisp")
    /* stub */
}

void uGUIGPShopDialog::updateScrollHistoryListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollHistoryDispList* pdisp = static_cast<cScrollHistoryDispList*>(pDispItem);
    if (pdisp->mpInst == nullptr) {
        return;
    }
    pdisp->mpInst->setVisible(false);
}

void uGUIGPShopDialog::setType(u32 Type) {
    // Approximate from the ELF
    switch (Type) {
        case 0:
        {
            if (mType == 4) {
                setPlayingFlow(getFlow(43u), true);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateEventCode);
                updateEventCodeLine();
                play(0.0f);
                mType = Type;
            }
            break;
        }
        case 1:
        {
            if (mType != 0) {
                setPlayingFlow(getFlow(44u), true);
                if (mpGSConfirm == nullptr) {
                    if (mpGSCaution == nullptr) {
                        if (mpGSCautionTxt == nullptr) {
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        } else {
                            mpGSCautionTxt->setVisible(false);
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        mpGSCaution->setVisible(false);
                        if (mpGSCautionTxt == nullptr) {
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        } else {
                            mpGSCautionTxt->setVisible(false);
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    mpGSConfirm->setSequenceId(4u);
                    if (mpGSCaution == nullptr) {
                        if (mpGSCautionTxt == nullptr) {
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        } else {
                            mpGSCautionTxt->setVisible(false);
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        mpGSCaution->setVisible(false);
                        if (mpGSCautionTxt == nullptr) {
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        } else {
                            mpGSCautionTxt->setVisible(false);
                            if (mpCaution == nullptr) {
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            } else {
                                mpCaution->setVisible(false);
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateGoldStone);
                                if (mIsGoldStoneRequest) {
                                    play(0.0f);
                                    mType = Type;
                                    if (Type != 0) {
                                        mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                        mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                    }
                                } else {
                                    if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                        mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatusRsv = 206;
                                        mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    } else {
                                        mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::initConfirmRequestServer);
                                        mServerCommandStatus = 206;
                                        mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::initConfirmCallBack);
                                        mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                        mServerRno = 0;
                                        mServerResult = 0;
                                        play(0.0f);
                                        mType = Type;
                                        if (Type != 0) {
                                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        case 2:
        {
            if (mType != 0) {
                setPlayingFlow(getFlow(45u), true);
                if (mpLimitExplain == nullptr) {
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateLimit);
                    if (mLimitScrollbar.mpVCtrl == nullptr) {
                        if (mIsLimitRequest) {
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        } else {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatusRsv = 206;
                                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            } else {
                                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatus = 206;
                                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                mServerRno = 0;
                                mServerResult = 0;
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            }
                        }
                    } else {
                        mLimitScrollbar.mpVCtrl->setCurrentPos(0, false);
                        if (mIsLimitRequest) {
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        } else {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatusRsv = 206;
                                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            } else {
                                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatus = 206;
                                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                mServerRno = 0;
                                mServerResult = 0;
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            }
                        }
                    }
                } else {
                    mpLimitExplain->setSequenceId(4u);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateLimit);
                    if (mLimitScrollbar.mpVCtrl == nullptr) {
                        if (mIsLimitRequest) {
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        } else {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatusRsv = 206;
                                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            } else {
                                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatus = 206;
                                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                mServerRno = 0;
                                mServerResult = 0;
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            }
                        }
                    } else {
                        mLimitScrollbar.mpVCtrl->setCurrentPos(0, false);
                        if (mIsLimitRequest) {
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        } else {
                            if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatusRsv = 206;
                                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            } else {
                                mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::limitRequestServer);
                                mServerCommandStatus = 206;
                                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::limitCallBack);
                                mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                                mServerRno = 0;
                                mServerResult = 0;
                                play(0.0f);
                                mType = Type;
                                if (Type != 0) {
                                    mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                    mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            if (mType != 0) {
                setPlayingFlow(getFlow(48u), true);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateHistory);
                if (mHistoryScrollbar.mpVCtrl == nullptr) {
                    if (mIsHistoryRequest) {
                        play(0.0f);
                        mType = Type;
                        if (Type != 0) {
                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                        }
                    } else {
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::historyRequestServer);
                            mServerCommandStatusRsv = 205;
                            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::historyCallBack);
                            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        } else {
                            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::historyRequestServer);
                            mServerCommandStatus = 205;
                            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::historyCallBack);
                            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                            mServerRno = 0;
                            mServerResult = 0;
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        }
                    }
                } else {
                    mHistoryScrollbar.mpVCtrl->setCurrentPos(0, false);
                    if (mIsHistoryRequest) {
                        play(0.0f);
                        mType = Type;
                        if (Type != 0) {
                            mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                            mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                            mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                        }
                    } else {
                        if (mpServerRequestFunc != static_cast<uGUIBase::ServerRequestFunc>(0)) {
                            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::historyRequestServer);
                            mServerCommandStatusRsv = 205;
                            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::historyCallBack);
                            mpServerFailedFuncRsv = static_cast<uGUIBase::ServerFailedCallBack>(0);
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        } else {
                            mpServerRequestFunc = static_cast<ServerRequestFunc>(&::uGUIGPShopDialog::historyRequestServer);
                            mServerCommandStatus = 205;
                            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&::uGUIGPShopDialog::historyCallBack);
                            mpServerFailedFunc = static_cast<uGUIBase::ServerFailedCallBack>(0);
                            mServerRno = 0;
                            mServerResult = 0;
                            play(0.0f);
                            mType = Type;
                            if (Type != 0) {
                                mTab.uGUIBase::cReferenceUITab::setFocus(0u, (Type & 0xFFFFFFFEu) != 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(1u, Type == 2, true);
                                mTab.uGUIBase::cReferenceUITab::setFocus(2u, Type == 3, true);
                            }
                        }
                    }
                }
            }
            break;
        }
        default:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGPShopDialog::updateWait);
            break;
        }
    }
}

void uGUIGPShopDialog::startGPShop() {
    if (mpGPShop != nullptr) {
        mpGPShop->kill();
        mpGPShop = nullptr;
    }
    mpGPShop = new (16u) uGUIGPShop;
    if (mpGPShop == nullptr) {
        return;
    }
    mpGPShop->setStartType(uGUIGPShop::SHOPMENU_CHARGE);
    mpGPShop->setGPDialogOpen();
    sUnit* t1 = sUnit::getInstance();
    const MOVE_LINE t2 = static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine()));
    t1->addBottom(t2, mpGPShop, getUnitGroup());
    // workaround
    constexpr u32 t3 = 0x10;
    u8* const t4 = reinterpret_cast<u8*>(static_cast<cUnit*>(this)) + t3;
    u32 t5;
    memcpy(&t5, t4, sizeof(t5));
    const u32 t6 = t5 & (((UATTR_VISIBLE | UATTR_DRAW) << 10) | 7u);
    t5 &= ~(UATTR_VISIBLE << 10);
    memcpy(t4, &t5, sizeof(t5));
    if (t6 == (((UATTR_VISIBLE | UATTR_DRAW) << 10) | BEFLAG_MOVE)) {
        callbackChangeVisibleTrueToFalse();
    }
    setWindowActive(false);
}

__attribute__((weak)) bool uGUIGPShopDialog::initEventCodeSend() {
    DDON_STUB("uGUIGPShopDialog::initEventCodeSend")
    return {};
}

void uGUIGPShopDialog::initEventCodeSendCallBack() {
    mEndReason = END_REASON_START_BTN;
    end();
}

bool uGUIGPShopDialog::onKeyEvent(const nInputTextKeyboardHook::Keycode& keycode) {
    if (sKeyboardInterface::getInstance()->isSoftwareKeyboard()) {
        return false;
    } else {
        return this->uGUIBase::onKeyEvent(keycode);
    }
}

MtObject* uGUIGPShopDialog::MyDTI::newInstance() const {
    return new (16u) uGUIGPShopDialog;
}

const MtDTI& uGUIGPShopDialog::cScrollLimitDispList::getDTI() const {
    return uGUIGPShopDialog::cScrollLimitDispList::DTI;
}

MtObject* uGUIGPShopDialog::cScrollLimitDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShopDialog::cScrollLimitDispList;
}

const MtDTI& uGUIGPShopDialog::cScrollHistoryDispList::getDTI() const {
    return uGUIGPShopDialog::cScrollHistoryDispList::DTI;
}

MtObject* uGUIGPShopDialog::cScrollHistoryDispList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShopDialog::cScrollHistoryDispList;
}

const MtDTI& uGUIGPShopDialog::cScrollLimitItemList::getDTI() const {
    return uGUIGPShopDialog::cScrollLimitItemList::DTI;
}

MtObject* uGUIGPShopDialog::cScrollLimitItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShopDialog::cScrollLimitItemList;
}

const MtDTI& uGUIGPShopDialog::cScrollHistoryItemList::getDTI() const {
    return uGUIGPShopDialog::cScrollHistoryItemList::DTI;
}

MtObject* uGUIGPShopDialog::cScrollHistoryItemList::MyDTI::newInstance() const {
    return new (16u) uGUIGPShopDialog::cScrollHistoryItemList;
}

inline uGUIGPShopDialog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShopDialog::MyDTI uGUIGPShopDialog::DTI("uGUIGPShopDialog", &::uGUIBase::DTI, 8528ul, 0u, 0u);

inline uGUIGPShopDialog::cScrollLimitItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShopDialog::cScrollLimitItemList::MyDTI uGUIGPShopDialog::cScrollLimitItemList::DTI("uGUIGPShopDialog::cScrollLimitItemList", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIGPShopDialog::cScrollLimitDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShopDialog::cScrollLimitDispList::MyDTI uGUIGPShopDialog::cScrollLimitDispList::DTI("uGUIGPShopDialog::cScrollLimitDispList", &::uGUIBase::cScrollListItemBase::DTI, 120ul, 0u, 0u);

inline uGUIGPShopDialog::cScrollHistoryItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShopDialog::cScrollHistoryItemList::MyDTI uGUIGPShopDialog::cScrollHistoryItemList::DTI("uGUIGPShopDialog::cScrollHistoryItemList", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUIGPShopDialog::cScrollHistoryDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGPShopDialog::cScrollHistoryDispList::MyDTI uGUIGPShopDialog::cScrollHistoryDispList::DTI("uGUIGPShopDialog::cScrollHistoryDispList", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

