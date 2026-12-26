// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIChat.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cInputTextKeyboardHook.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sInputText.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUICommunityList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

double elf_d_ZL13FixWindowSizeRN8uGUIBase17cAdjustableWindowERK7MtSizeF(uGUIBase::cAdjustableWindow&, const MtSizeF&) __asm__("_ZL13FixWindowSizeRN8uGUIBase17cAdjustableWindowERK7MtSizeF");

static const u32 tblAddress[7] = {
    1,
    0,
    2,
    6,
    4,
    5,
    7,
};

static const u32 tblChatAreaToMsgIds[8] = {
    1,
    0,
    2,
    2,
    5,
    6,
    3,
    11,
};

static const u32 tblChannelIndexToMsgIds[12] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    10,
    11,
};

static const u32 tblAddCh[12] = {
    4,
    2,
    24,
    32768,
    1048576,
    96,
    32640,
    262144,
    524288,
    2097152,
    131072,
    65536,
};

static __attribute__((used)) void ClearLogSubMenuParam(uGUIChat::LogSubMenuParam& logSubMenuParam) {
    DDON_STUB("ClearLogSubMenuParam")
    /* stub */
}

const MtDTI& uGUIChat::getDTI() const {
    return uGUIChat::DTI;
}

void* uGUIChat::operator new(size_t sz, u32 align) {
    return uGUIChat::getAllocator()->memAlloc(sz, align, uGUIChat::DTI.getID());
}

void uGUIChat::showLogItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase != nullptr && pInfoBase != nullptr) {
        static_cast<uGUIChat::cLogItem*>(pItemBase)->show(*this, *static_cast<uGUIChat::cLogInfo*>(pInfoBase));
    }
}

void uGUIChat::hideLogItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cLogItem* const item = static_cast<cLogItem*>(pItemBase);
    if (item->mpOBJ_msg_id_m_id != nullptr) {
        item->mpOBJ_msg_id_m_id->clearMessage();
    }
    if (item->mpINST_Null_log_item == nullptr) {
        return;
    }
    item->mpINST_Null_log_item->setVisible(false);
    if (item->mpINST_Null_log_item == nullptr) {
        return;
    }
    item->mpINST_Null_log_item->setExecute(false);
}

__attribute__((weak)) bool uGUIChat::evCtrlLogDecideCheck() {
    DDON_STUB("uGUIChat::evCtrlLogDecideCheck")
    return {};
}

bool uGUIChat::evCtrlScrollList(cControl::Message* msg) {
    if (msg != nullptr) {
        cControl* const sender = msg->pSender;
        if (sender != nullptr) {
            if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                if (static_cast<unsigned int>(msg->reason) <= 1) {
                    return sender->getCurrentPos() != sender->mOldPos;
                }
            } else {
                if (!evCtrlLogDecideCheck()) {
                    msg->changeSE = sender->getPresetSEId(nGUIExt::CLICK_NOT_SELECT);
                }
            }
        }
        return true;
    } else {
        return true;
    }
}

__attribute__((weak)) bool uGUIChat::setLog(cGUIObjMessage* objMessage, sChat::stMsgQueue& msgQueue, uGUIChat::LogCursorInfo* logCursorInfo) {
    DDON_STUB("uGUIChat::setLog")
    return {};
}

uGUIChat::~uGUIChat() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUICList != nullptr) {
        mpGUICList->kill();
        mpGUICList = nullptr;
    }
}

bool uGUIChat::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CHAT_GUI"), 129u, 1464316096l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CHAT_RES_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_CHATFILTER_RES_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_CHAT_RES_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_CHATFILTER_RES_GMD", 1u);
        }
    }
    return false;
}

__attribute__((weak)) void uGUIChat::setup() {
    DDON_STUB("uGUIChat::setup")
    /* stub */
}

void uGUIChat::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUICList == nullptr) {
        return;
    }
    mpGUICList->kill();
    mpGUICList = nullptr;
}

__attribute__((weak)) void uGUIChat::move() {
    DDON_STUB("uGUIChat::move")
    /* stub */
}

void uGUIChat::draw(cDraw* pDraw) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getCharacterEditMode() == 0) {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIChat::replacePriority(u32 uPrioGrp) {
    if (mPriorityGroup == uPrioGrp) {
        return;
    }
    this->uGUIBase::replacePriority(uPrioGrp);
    mPriorityGroup = uPrioGrp;
}

void uGUIChat::finish() {
    mBootUp = false;
    mAlpha = 0.0f;
    disableMenu(true);
    updateDisp();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateHide);
    setButtonGuide(true);
}

__attribute__((weak)) void uGUIChat::noticeLogReset() {
    DDON_STUB("uGUIChat::noticeLogReset")
    /* stub */
}

__attribute__((weak)) bool uGUIChat::noticeLogAdd(s32 sFiterGrp) {
    DDON_STUB("uGUIChat::noticeLogAdd")
    return {};
}

__attribute__((weak)) void uGUIChat::updateFilter() {
    DDON_STUB("uGUIChat::updateFilter")
    /* stub */
}

bool uGUIChat::isMenuUI() const {
    bool is_menu_ui = cmpCurrentFunc(&uGUIChat::updateWaitMenu)
        | cmpCurrentFunc(&uGUIChat::updateWaitInput)
        | cmpCurrentFunc(&uGUIChat::updateWaitAddCh)
        | cmpCurrentFunc(&uGUIChat::updateWaitAddress)
        | cmpCurrentFunc(&uGUIChat::updateWaitAddressCL)
        | cmpCurrentFunc(&uGUIChat::updateWaitLog)
        | cmpCurrentFunc(&uGUIChat::updateWaitLogSubCmd)
        | cmpCurrentFunc(&uGUIChat::updateWaitFilterSubCmd)
        | cmpCurrentFunc(&uGUIChat::updateWaitFilterSubCmdDelete)
        | cmpCurrentFunc(&uGUIChat::updateWaitFrame);
    return is_menu_ui;
}

bool uGUIChat::isChatInput() const {
    return mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateWaitInput);
}

__attribute__((weak)) MtRectF uGUIChat::getFormSize() const {
    DDON_STUB("uGUIChat::getFormSize")
    __builtin_unreachable();
}

__attribute__((weak)) void uGUIChat::moveInput() {
    DDON_STUB("uGUIChat::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIChat::moveEvent() {
    DDON_STUB("uGUIChat::moveEvent")
    /* stub */
}

void uGUIChat::updateInit() {
    // Approximate from the ELF
    mBootUpReq = true;
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    s32 v0_1 = static_cast<sGUIExt*>(sGUI::getInstance())->getChatArea();
    unsigned int i0_0 = 0;
    const unsigned int* p0_2 = tblAddress;
    unsigned int v1_3;
    for (;;) {
        if ((*p0_2) != static_cast<unsigned int>(v0_1)) {
            if ((i0_0 + 1u) <= 6u) {
                i0_0 += 1u;
                p0_2 += 1;
            } else {
                v1_3 = 0;
                break;
            }
        } else {
            v1_3 = i0_0;
            break;
        }
    }
    if (mpCtrlAddress != nullptr) {
        mpCtrlAddress->setCurrentPos(static_cast<s32>(v1_3), false);
    }
    mAddressOld = v1_3;
    mUpdF = mUpdF | 16u;
    updateFilter();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateHide);
    setButtonGuide(true);
}

void uGUIChat::updateHide() {
    f32 v0_1;
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isChatDefaultBoot()) {
        v0_1 = 0.0f;
    } else {
        v0_1 = mFrmNoneCtrl;
    }
    mFrmCntNoneCtrl = v0_1;
    mAlpha = 0.0f;
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    u32 v1_0;
    if (!mBootUpReq) {
        return;
    } else {
        execDirectChat();
        v1_0 = mUpdF;
        if ((mUpdF & 7u) == 0) {
            if (mFrmCntNoneCtrl > 0.0f) {
            } else {
                goto region_a27550;
            }
        }
    }
    mBootUp = true;
    mBootUpReq = false;
    mUpdF = v1_0 | 31u;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateIn);
    setButtonGuide(true);
    region_a27550:;
    updateDisp();
}

void uGUIChat::updateIn() {
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    execDirectChat();
    mAlpha = mAlpha + (sMain::getInstance()->mDeltaTime * 0.5f);
    if (mAlpha >= 1.0f) {
        mAlpha = 1.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateWait);
        setButtonGuide(true);
    }
    updateDisp();
}

void uGUIChat::updateWait() {
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    if (mIsReqTellState) {
        enableMenu();
    } else {
        execDirectChat();
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->mChat.mIsDefaultBoot) {
            mFrmCntNoneCtrl = sMain::getInstance()->mDeltaTime + mFrmCntNoneCtrl;
            if (mFrmCntNoneCtrl >= mFrmNoneCtrl) {
                mFrmCntNoneCtrl = 0.0f;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateOutToHide);
                setButtonGuide(true);
            } else {
                updateDisp();
            }
        } else {
            updateDisp();
        }
    }
}

void uGUIChat::updateWaitMenu() {
    // Approximate from the ELF
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    if (mIsReqTellState) {
        if (mpCtrlMenu != nullptr) {
            mpCtrlMenu->setCurrentPos(2, false);
        }
        s32 v0_1 = static_cast<sGUIExt*>(sGUI::getInstance())->getChatArea();
        unsigned int i0_0 = 0;
        const unsigned int* p0_2 = tblAddress;
        unsigned int v1_3;
        for (;;) {
            if ((*p0_2) != static_cast<unsigned int>(v0_1)) {
                if ((i0_0 + 1u) <= 6u) {
                    i0_0 += 1u;
                    p0_2 += 1;
                } else {
                    v1_3 = 0;
                    break;
                }
            } else {
                v1_3 = i0_0;
                break;
            }
        }
        if (mpCtrlAddress != nullptr) {
            mpCtrlAddress->setCurrentPos(static_cast<s32>(v1_3), false);
        }
        mAddressOld = v1_3;
        mIsReqTellState = false;
    } else {
        execDirectChat();
    }
    updateDisp();
    if (mpCtrlMenu != nullptr) {
        setMenuPointerPos(mpCtrlMenu->getCurrentPos());
    } else {
        setMenuPointerPos(0);
    }
}

__attribute__((weak)) void uGUIChat::updateWaitInput() {
    DDON_STUB("uGUIChat::updateWaitInput")
    /* stub */
}

void uGUIChat::updateWaitAddCh() {
    mBtnGuide.update();
    switch (mRno0) {
    case 0:
        if (mpCtrlAddChVl != nullptr) {
            mpCtrlAddChVl->setCurrentPos(0, false);
        }
        if (mpCtrlYoN != nullptr) {
            mpCtrlYoN->setCurrentPos(0, false);
        }
        mPopWndwAddCh.mTextBox.setFocus(true);
        mPopWndwAddCh.mBtnDecide.setFocus(false);
        mPopWndwAddCh.mBtnCancel.setFocus(false);
        mRno0 = 1;
        break;
    case 2:
        if (mPopWndwAddCh.mTextBox.isEndKeyboard()) {
            mRno0 = 1;
        }
        break;
    }
    updateDisp();
    if (mRno0 != 3) {
        mPopWndwAddCh.mTextBox.update();
        mPopWndwAddCh.mBtnDecide.update();
        mPopWndwAddCh.mBtnCancel.update();
    } else {
        mPopWndwAddChFilter.update();
    }
}

__attribute__((weak)) void uGUIChat::updateWaitAddress() {
    DDON_STUB("uGUIChat::updateWaitAddress")
    /* stub */
}

__attribute__((weak)) void uGUIChat::updateWaitAddressCL() {
    DDON_STUB("uGUIChat::updateWaitAddressCL")
    /* stub */
}

void uGUIChat::updateWaitLog() {
    static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority() + 1u);
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    updateDisp();
}

__attribute__((weak)) void uGUIChat::updateWaitLogSubCmd() {
    DDON_STUB("uGUIChat::updateWaitLogSubCmd")
    /* stub */
}

void uGUIChat::updateWaitFilterSubCmd() {
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    updateDisp();
    mPopWndwChSubCmd.update();
}

void uGUIChat::updateWaitFilterSubCmdDelete() {
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    updateDisp();
    (&mPopWndwYoN.mBtnDecide)->update();
    (&mPopWndwYoN.mBtnCancel)->update();
}

void uGUIChat::updateOutToHide() {
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
    execDirectChat();
    mAlpha = mAlpha + (sMain::getInstance()->mDeltaTime * -0.5f);
    if (0.0f >= mAlpha) {
        mAlpha = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateHide);
        setButtonGuide(true);
    }
    updateDisp();
}

void uGUIChat::updateWaitFrame() {
    if (mWaitFrame > 0) {
        mWaitFrame = mWaitFrame - 1;
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(mpNextFunc);
        setButtonGuide(true);
        mpNextFunc = static_cast<void(uGUIChat::*)()>(0);
    }
    updateDisp();
}

void uGUIChat::updateDisableMenu() {
    disableMenu(true);
    updateDisp();
}

u32 uGUIChat::evCtrlStart(cControl::Message* msg) {
    if (!sKeyboardInterface::getInstance()->isBusy()) {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isActiveNumBox()) {
            if (mpCtrlMenu != nullptr) {
                if (mpCtrlMenu->getFocus()) {
                    if (msg != nullptr) {
                        msg->changeSE = 5;
                    }
                    setInputEvent(66u);
                } else {
                    if (msg != nullptr) {
                        msg->changeSE = 445;
                    }
                    setInputEvent(67u);
                }
            }
            return 1;
        }
    }
    return 0;
}

u32 uGUIChat::evCtrlMenuMoveV(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 1;
    }
    if (mpCtrlMenu != nullptr) {
        if (mpCtrlMenu->mCurrentPos != 0) {
            setInputEvent(68u);
        } else {
            setInputEvent(74u);
        }
    } else {
        setInputEvent(74u);
    }
    return 0;
}

__attribute__((weak)) u32 uGUIChat::evCtrlMenuMoveH(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlMenuMoveH")
    return {};
}

u32 uGUIChat::evCtrlMenuDecide(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    u32 se_id = 0xffffffff;
    u32 input_event_id = 0;
    u32 ret = 0;
    const u32 ctrl_menu_pos = mpCtrlMenu != nullptr ? mpCtrlMenu->getCurrentPos() : 0;
    switch (ctrl_menu_pos) {
    case 0:
        input_event_id = INPUTEVENT_MENU_TO_LOG;
        se_id = 4;
        ret = 1;
        break;
    case 1:
        input_event_id = INPUTEVENT_MENU_DECIDE;
        se_id = 4;
        ret = 1;
        break;
    case 2:
        input_event_id = INPUTEVENT_MENU_DECIDE;
        se_id = 4;
        ret = 1;
        break;
    }
    if (ret != 0) {
        msg->changeSE = se_id;
        setInputEvent(input_event_id);
    }
    return ret;
}

u32 uGUIChat::evCtrlMenuCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(71u);
    return 1;
}

u32 uGUIChat::evCtrlMenuTopBtn(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpCtrlMenu != nullptr) {
            if (mpCtrlMenu->mCurrentPos == 2) {
                msg->changeSE = 4;
                setInputEvent(72u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUIChat::evCtrlMenuChgWndwSize(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(73u);
    return 0;
}

u32 uGUIChat::evCtrlMenuToLog(cControl::Message* msg) {
    if (mpCtrlMenu != nullptr) {
        mpCtrlMenu->setCurrentPos(0, false);
    }
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(74u);
    return 1;
}

u32 uGUIChat::evCtrlMenuMouseDecide(cControl::Message* msg) {
    return evCtrlMenuDecide(msg);
}

u32 uGUIChat::evCtrlMenuMouseSelect(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                msg->changeSE = 1;
                if (mpCtrlMenu != nullptr) {
                    if (mpCtrlMenu->mCurrentPos != 0) {
                        setInputEvent(68u);
                    } else {
                        setInputEvent(74u);
                    }
                } else {
                    setInputEvent(74u);
                }
            }
        }
    } else {
        if (mpCtrlMenu != nullptr) {
            if (mpCtrlMenu->mCurrentPos != 0) {
                setInputEvent(68u);
            } else {
                setInputEvent(74u);
            }
        } else {
            setInputEvent(74u);
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUIChat::evCtrlMenuSpecialKeyMoveAddress(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlMenuSpecialKeyMoveAddress")
    return {};
}

u32 uGUIChat::evCtrlMenuSpecialKeyMoveFilter(cControl::Message* msg) {
    const nGUIExt::MSG_REASON msg_reason = msg != nullptr ? msg->reason : nGUIExt::MESSAGE_REASON_MAX;
    if (mpCtrlFilter == nullptr) {
        return 0;
    }
    const s32 filter_num = mpCtrlFilter->getItemNum();
    if (filter_num < 2) {
        return 0;
    }
    const s32 current_pos = mpCtrlFilter->getCurrentPos();
    s32 next_pos;
    if (msg_reason == nGUIExt::KEYBOARD_CHAT_CHANNEL_NEXT) {
        next_pos = (current_pos + 1) % filter_num;
    } else if (msg_reason == nGUIExt::KEYBOARD_CHAT_CHANNEL_BACK) {
        next_pos = (filter_num + current_pos - 1) % filter_num;
    } else {
        return 0;
    }
    if (next_pos == current_pos) {
        return 0;
    }
    mpCtrlFilter->setCurrentPos(next_pos, false);
    if (mpCtrlFilterLR != nullptr) {
        mpCtrlFilterLR->setCurrentPos(next_pos, false);
    }
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(76);
    return 0;
}

u32 uGUIChat::evCtrlFilterToMenu(cControl::Message* msg) {
    if (mpCtrlMenu != nullptr) {
        mpCtrlMenu->setCurrentPos(2, false);
    }
    if (msg != nullptr) {
        msg->changeSE = 1;
    }
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) u32 uGUIChat::evCtrlFilterMove(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlFilterMove")
    return {};
}

u32 uGUIChat::evCtrlFilterDecide(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        cControl* t0 = msg->pSender;
        if (t0 != nullptr) {
            if (static_cast<unsigned int>(t0->mCurrentPos) <= 1) {
                evCtrlFilterMove(msg);
                return 0;
            } else {
                if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                    if (mpCtrlMenu != nullptr) {
                        mpCtrlMenu->setCurrentPos(3, false);
                        if (msg->pSender != mpCtrlFilter) {
                            if (msg->pSender == mpCtrlFilterLR) {
                                if (mpCtrlFilter != nullptr) {
                                    if (msg->pSender != nullptr) {
                                        mpCtrlFilter->resetItemNum(msg->pSender->getItemNum(), static_cast<const u32*>(nullptr), msg->pSender->getCurrentPos());
                                    } else {
                                        mpCtrlFilter->resetItemNum(0, static_cast<const u32*>(nullptr), 0);
                                    }
                                }
                            }
                        } else {
                            if (mpCtrlFilterLR != nullptr) {
                                if (msg->pSender != nullptr) {
                                    mpCtrlFilterLR->resetItemNum(msg->pSender->getItemNum(), static_cast<const u32*>(nullptr), msg->pSender->getCurrentPos());
                                } else {
                                    mpCtrlFilterLR->resetItemNum(0, static_cast<const u32*>(nullptr), 0);
                                }
                            }
                        }
                    } else {
                        if (t0 != mpCtrlFilter) {
                            if (t0 == mpCtrlFilterLR) {
                                if (mpCtrlFilter != nullptr) {
                                    mpCtrlFilter->resetItemNum(msg->pSender->getItemNum(), static_cast<const u32*>(nullptr), msg->pSender->getCurrentPos());
                                }
                            }
                        } else {
                            if (mpCtrlFilterLR != nullptr) {
                                mpCtrlFilterLR->resetItemNum(msg->pSender->getItemNum(), static_cast<const u32*>(nullptr), msg->pSender->getCurrentPos());
                            }
                        }
                    }
                } else {
                    if (t0 != mpCtrlFilter) {
                        if (t0 == mpCtrlFilterLR) {
                            if (mpCtrlFilter != nullptr) {
                                mpCtrlFilter->resetItemNum(msg->pSender->getItemNum(), static_cast<const u32*>(nullptr), msg->pSender->getCurrentPos());
                            }
                        }
                    } else {
                        if (mpCtrlFilterLR != nullptr) {
                            mpCtrlFilterLR->resetItemNum(msg->pSender->getItemNum(), static_cast<const u32*>(nullptr), msg->pSender->getCurrentPos());
                        }
                    }
                }
                msg->changeSE = 4;
                setInputEvent(77u);
                return 1;
            }
        } else {
            evCtrlFilterMove(msg);
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIChat::evCtrlLogCancel(cControl::Message* msg) {
    if (msg->pSender != nullptr) {
        msg->changeSE = 1;
        setInputEvent(79u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIChat::evCtrlLogDecide(cControl::Message* msg) {
    if (evCtrlLogDecideCheck()) {
        if (msg != nullptr) {
            msg->changeSE = 4;
        }
        setInputEvent(80u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIChat::evCtrlAddChVlMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
        setInputEvent(81u);
    }
    return 0;
}

u32 uGUIChat::evCtrlAddChVlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(82u);
    return 1;
}

u32 uGUIChat::evCtrlAddChVlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpCtrlAddChVl != nullptr) {
            if (mpCtrlAddChVl->mCurrentPos == 1) {
                if (mpCtrlYoN != nullptr) {
                    const s32 button_index = mpCtrlYoN->getCurrentPos();
                    if (button_index == 1) {
                        msg->changeSE = 5;
                        setInputEvent(82u);
                    } else {
                        if ((button_index == 0) && ((*mPopWndwAddCh.mTextBox.mMsg.ptr()) == 0)) {
                            sGUI* t0 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            msg->changeSE = 20;
                            setInputEvent(2u);
                            return 0;
                        }
                        msg->changeSE = 4;
                        setInputEvent(83u);
                    }
                    return 1;
                } else {
                    if ((*mPopWndwAddCh.mTextBox.mMsg.ptr()) != 0) {
                        msg->changeSE = 4;
                        setInputEvent(83u);
                        return 1;
                    } else {
                        sGUI* t0 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        msg->changeSE = 20;
                        setInputEvent(2u);
                        return 0;
                    }
                }
            } else {
                msg->changeSE = 4;
                setInputEvent(83u);
                return 1;
            }
        } else {
            msg->changeSE = 4;
            setInputEvent(83u);
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIChat::evCtrlAddChVlClick(cControl::Message* msg) {
    if (mpCtrlAddChVl != nullptr) {
        mpCtrlAddChVl->setCurrentPos(0, false);
    }
    mPopWndwAddCh.mTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
    mPopWndwAddCh.mBtnDecide.uGUIBase::cReferenceUIButton::setFocus(false);
    mPopWndwAddCh.mBtnCancel.uGUIBase::cReferenceUIButton::setFocus(false);
    return evCtrlAddChVlDecide(msg);
}

u32 uGUIChat::evCtrlYoNMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(84u);
    return 0;
}

u32 uGUIChat::evCtrlYoNClick(cControl::Message* msg) {
    if (mpCtrlAddChVl != nullptr) {
        mpCtrlAddChVl->setCurrentPos(1, false);
    }
    mPopWndwAddCh.mTextBox.uGUIBase::cReferenceUITextBox::setFocus(false);
    if (mpCtrlYoN != nullptr) {
        if (mpCtrlYoN->mCurrentPos != 0) {
            mPopWndwAddCh.mBtnDecide.uGUIBase::cReferenceUIButton::setFocus(false);
            mPopWndwAddCh.mBtnCancel.uGUIBase::cReferenceUIButton::setFocus(true);
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            setInputEvent(82u);
            return 1;
        }
    }
    mPopWndwAddCh.mBtnDecide.uGUIBase::cReferenceUIButton::setFocus(true);
    mPopWndwAddCh.mBtnCancel.uGUIBase::cReferenceUIButton::setFocus(false);
    return evCtrlAddChVlDecide(msg);
}

u32 uGUIChat::evCtrlAddressMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
        setInputEvent(85u);
    }
    return 0;
}

u32 uGUIChat::evCtrlAddressCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(86u);
    return 1;
}

u32 uGUIChat::evCtrlAddressDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->current > -1) {
            if (static_cast<unsigned int>(msg->current) <= 6) {
                msg->changeSE = 4;
                setInputEvent(87u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUIChat::evCtrlAddressClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->current > -1) {
            if (static_cast<unsigned int>(msg->current) <= 6) {
                msg->changeSE = 4;
                setInputEvent(87u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUIChat::evCtrlFilterSubCmdMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
        setInputEvent(88u);
    }
    return 0;
}

u32 uGUIChat::evCtrlFilterSubCmdCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(89u);
    return 1;
}

u32 uGUIChat::evCtrlFilterSubCmdDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
        setInputEvent(90u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIChat::evCtrlFilterSubCmdClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
        setInputEvent(90u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIChat::evCtrlYoNDelMove(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
        setInputEvent(91u);
    }
    return 0;
}

u32 uGUIChat::evCtrlYoNDelDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mpCtrlFilter != nullptr) {
            if (static_cast<unsigned int>(mpCtrlFilter->mCurrentPos) > 1) {
                msg->changeSE = 4;
                setInputEvent(92u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUIChat::evCtrlYoNDelCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(93u);
    return 1;
}

u32 uGUIChat::evCtrlYoNDelClick(cControl::Message* msg) {
    if (mpCtrlYoNDel != nullptr) {
        s32 t0 = mpCtrlYoNDel->mCurrentPos;
        mPopWndwYoN.mBtnDecide.uGUIBase::cReferenceUIButton::setFocus(t0 == 0);
        mPopWndwYoN.mBtnCancel.uGUIBase::cReferenceUIButton::setFocus(!(t0 == 0));
        if (msg != nullptr) {
            if (mpCtrlFilter != nullptr) {
                if (static_cast<unsigned int>(mpCtrlFilter->mCurrentPos) > 1) {
                    msg->changeSE = 4;
                    setInputEvent(92u);
                    return 1;
                }
            }
        }
        return 0;
    } else {
        mPopWndwYoN.mBtnDecide.uGUIBase::cReferenceUIButton::setFocus(true);
        mPopWndwYoN.mBtnCancel.uGUIBase::cReferenceUIButton::setFocus(false);
        if (msg != nullptr) {
            if (mpCtrlFilter != nullptr) {
                if (static_cast<unsigned int>(mpCtrlFilter->mCurrentPos) > 1) {
                    msg->changeSE = 4;
                    setInputEvent(92u);
                    return 1;
                }
            }
        }
        return 0;
    }
}

u32 uGUIChat::evCtrlFormLDecide(cControl::Message* msg) {
    setInputEvent(94u);
    return 1;
}

u32 uGUIChat::evCtrlFormLCancel(cControl::Message* msg) {
    setInputEvent(95u);
    return 1;
}

__attribute__((weak)) void uGUIChat::updateDisp() {
    DDON_STUB("uGUIChat::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIChat::setMenuPointerPos(s32 menuPos) {
    DDON_STUB("uGUIChat::setMenuPointerPos")
    /* stub */
}

__attribute__((weak)) void uGUIChat::execDirectChat() {
    DDON_STUB("uGUIChat::execDirectChat")
    /* stub */
}

void uGUIChat::enableMenu() {
    if (mpCtrlMenu != nullptr) {
        mpCtrlMenu->setFocus(true);
    }
    orUpdF(31);
    mAlpha = 1.0f;
    if (mpCtrlMenu != nullptr) {
        mpCtrlMenu->setCurrentPos(2, false);
    }
    const u32 uChatArea = static_cast<sGUIExt*>(sGUI::getInstance())->getChatArea();
    u32 t0 = 0;
    for (u32 i = 0; i < 7; i++) {
        if (tblAddress[i] == uChatArea) {
            t0 = i;
            break;
        }
    }
    if (mpCtrlAddress != nullptr) {
        mpCtrlAddress->setCurrentPos(t0, false);
    }
    mAddressOld = t0;
    static_cast<sGUIExt*>(sGUI::getInstance())->stopBrowserOperate();
    mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIChat::updateWaitMenu);
    setButtonGuide(true);
    static_cast<sGUIExt*>(sGUI::getInstance())->moveMenuUIF();
}

__attribute__((weak)) void uGUIChat::disableMenu(bool bClearInputForm) {
    DDON_STUB("uGUIChat::disableMenu")
    /* stub */
}

void uGUIChat::setButtonGuide(bool bReset) {
    u32 uBtnGuideId = 0;
    if (cmpCurrentFunc(&uGUIChat::updateInit) || cmpCurrentFunc(&uGUIChat::updateHide) || cmpCurrentFunc(&uGUIChat::updateIn) || cmpCurrentFunc(&uGUIChat::updateWait)) {
        uBtnGuideId = 0;
    } else if (cmpCurrentFunc(&uGUIChat::updateWaitMenu)) {
        uBtnGuideId = 2;
    } else if (cmpCurrentFunc(&uGUIChat::updateWaitInput)) {
        uBtnGuideId = 3;
    } else if (cmpCurrentFunc(&uGUIChat::updateWaitLog)) {
        uBtnGuideId = 1;
    } else {
        return;
    }
    if (!bReset && mBtnGuideId == uBtnGuideId) {
        return;
    }
    mBtnGuideId = uBtnGuideId;
    struct stBtnGuide
    {
        nKeyCustom::KB_CUSTOM keyCustom;
        u32 msgId;
    };
    struct stBtnGuides
    {
        stBtnGuide guides[9];
    };
    static const stBtnGuides tblBtnGuides[] = {
        { { { nKeyCustom::KEY_CUSTOM_UI_CHAT, 16 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 } } },
        { { { nKeyCustom::KEY_CUSTOM_KEY_UP, 9 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 }, { nKeyCustom::KEY_CUSTOM_NOTHING, 23 } } },
    };
    mBtnGuide.clearGuide();
    if (uBtnGuideId == 2) {
        const u32 ctrl_menu_pos = mpCtrlMenu != nullptr ? mpCtrlMenu->getCurrentPos() : 0;
        if (ctrl_menu_pos == 3) {
            mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_UP, getGMDMsg(9, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
            mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_LEFT, getGMDMsg(20, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
            if (mpCtrlFilter != nullptr) {
                const u32 ctrl_filter_pos = mpCtrlFilter->getCurrentPos();
                if (ctrl_filter_pos == 2 || ctrl_filter_pos == 3) {
                    const u32 chat_channel_num = static_cast<sGUIExt*>(sGUI::getInstance())->getChatEnableChNum();
                    const u32 guide_text_id = ctrl_filter_pos < chat_channel_num ? 15 : 18;
                    const MT_CTSTR guide_text = getGMDMsg(guide_text_id, 0);
                    mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_DECIDE, guide_text, nGUIExt::ICONTAGKB_2WAY, nullptr, false);
                }
            }
        } else {
            mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_UP, getGMDMsg(9, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
            mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_LT, getGMDMsg(1, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
            switch (ctrl_menu_pos) {
            case 2:
                mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_LEFT, getGMDMsg(11, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
                if (mInputString.length() == 0) {
                    mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_DECIDE, getGMDMsg(14, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
                } else {
                    mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_DECIDE, getGMDMsg(10, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
                }
                mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDMsg(4, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
                break;
            case 1:
                mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_KEY_LEFT, getGMDMsg(19, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
                break;
            }
        }
    } else if (uBtnGuideId < 2) {
        for (u32 i = 0; i < 9; i++) {
            const stBtnGuide& tbl_btn_guide = tblBtnGuides[uBtnGuideId].guides[i];
            const nKeyCustom::KB_CUSTOM key_custom = tbl_btn_guide.keyCustom;
            if (key_custom != nKeyCustom::KEY_CUSTOM_NOTHING) {
                const MT_CTSTR msg = getGMDMsg(tbl_btn_guide.msgId, 0);
                mBtnGuide.addGuide(key_custom, msg, nGUIExt::ICONTAGKB_2WAY, nullptr, false);
            }
        }
    }
}

bool uGUIChat::startInput(bool bPad, bool bSendMsgAtInputEnd) {
    if (!sChat::getInstance()->checkChatOk()) {
        return false;
    }
    if (sKeyboardInterface::getInstance()->isBusy()) {
        return false;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isActiveNumBox()) {
        return false;
    }
    sChat::getInstance()->setKeyboardSetting(reinterpret_cast<const char*>(&mInputString) + 4);
    const bool is_open = bPad
        ? sKeyboardInterface::getInstance()->requestOpenPad(0u, &mInputTextKeyboardHook)
        : sKeyboardInterface::getInstance()->requestOpen(0u, &mInputTextKeyboardHook);
    if (!is_open) {
        return false;
    }
    const f32 mask_width = (mpObjPolygonSMask != nullptr ? mpObjPolygonSMask->getSize() : MtFloat2::Zero).x;
    const s32 input_mode_icon_width = static_cast<s32>(mask_width - static_cast<f32>(getVariableInitParamS32FromId(29u)));
    static_cast<sGUIExt*>(sGUI::getInstance())->setInputTextProperty(
        mpObjMsgSendMsg,
        mPos,
        getScaleForDefaultResolution(1.0f),
        static_cast<f32>(input_mode_icon_width),
        mpObjPolygonSMask
    );
    mIsSendMsgAtInputEnd = bSendMsgAtInputEnd;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIChat::updateWaitInput);
    setButtonGuide(true);
    return true;
}

__attribute__((weak)) void uGUIChat::evFilterDecide() {
    DDON_STUB("uGUIChat::evFilterDecide")
    /* stub */
}

bool uGUIChat::onKeyEvent(const nInputTextKeyboardHook::Keycode& keycode) {
    return this->uGUIBase::onKeyEvent(keycode);
}

MtObject* uGUIChat::MyDTI::newInstance() const {
    return new (16u) uGUIChat;
}

const MtDTI& uGUIChat::cWindow::getDTI() const {
    return uGUIChat::cWindow::DTI;
}

__attribute__((weak)) void uGUIChat::cWindow::setup(uGUIChat* pParentGUI) {
    DDON_STUB("uGUIChat::cWindow::setup")
    /* stub */
}

void uGUIChat::cWindow::setWindowSizeH(bool isLarge, bool isLogMode) {
    const f32 window_height_center = isLarge ? mLargeWindowHeightCenter : mDefaultWindowHeightCenter;
    const f32 window_height_top = isLarge ? mLargeWindowHeightTop : mDefaultWindowHeightTop;
    const f32 mask_height_center = isLarge ? mLargeMaskHeightCenter : mDefaultMaskHeightCenter;
    const f32 mask_height_top = isLarge ? mLargeMaskHeightTop : mDefaultMaskHeightTop;
    const f32 mask_height = mask_height_center + mask_height_top;
    cGUIObjTexture* const window_centers[] = {mpObjWndwL, mpObjWndwC, mpObjWndwR};
    for (u32 i = 0; i < sizeof(window_centers) / sizeof(window_centers[0]); i++) {
        cGUIUtility::setSizeY(window_centers[i], window_height_center);
    }
    cGUIObjTexture* const window_tops[] = {mpObjWndwLT, mpObjWndwCT, mpObjWndwRT};
    for (u32 i = 0; i < sizeof(window_tops) / sizeof(window_tops[0]); i++) {
        cGUIObjTexture* const window_top = window_tops[i];
        cGUIUtility::setPosY(window_top, -window_height_center);
        cGUIUtility::setSizeY(window_top, window_height_top);
    }
    if (isLogMode) {
        cGUIUtility::setSizeY(mpObjMaskC, mask_height);
        cGUIUtility::setPosY(mpObjMaskT, -mask_height);
        cGUIUtility::setSizeY(mpObjMaskT, 0.0f);
    } else {
        cGUIUtility::setSizeY(mpObjMaskC, mask_height_center);
        cGUIUtility::setPosY(mpObjMaskT, -mask_height_center);
        cGUIUtility::setSizeY(mpObjMaskT, mask_height_top);
    }
    cGUIUtility::setSizeY(mpOBJ_window00_mouseover, mask_height);
    mIsLarge = isLarge;
}

MtObject* uGUIChat::cWindow::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cWindow;
}

const MtDTI& uGUIChat::cPopWndwChSubCmd::getDTI() const {
    return uGUIChat::cPopWndwChSubCmd::DTI;
}

void uGUIChat::cPopWndwChSubCmd::setup() {
    if (mpParentGUI == nullptr) {
        return;
    }
    const f32 fCsrW = static_cast<f32>(mpParentGUI->getVariableInitParamS32FromId(8));
    const f32 fCsrH = static_cast<f32>(mpParentGUI->getVariableInitParamS32FromId(9));
    const f32 mouse_over_w = static_cast<f32>(mpParentGUI->getVariableInitParamS32FromId(30));
    cGUIInstAnimation* pInst = static_cast<cGUIInstAnimation*>(mpParentGUI->getInstance(256, false));
    if (pInst != nullptr) {
        pInst->setVisible(false);
        for (u32 i = 0; i < DISPLIST_MAX; i++) {
            mpInstMsg[i] = static_cast<cGUIInstAnimation*>(mpParentGUI->ManageDuplicate(pInst, pInst->getParent()));
            if (mpInstMsg[i] != nullptr) {
                mpInstMsg[i]->setVisible(true);
                mpInstMsg[i]->setExecute(true);
                mpObjMsg[i] = static_cast<cGUIObjMessage*>(mpParentGUI->getObjectFromId(mpInstMsg[i], 9));
                cGUIUtility::setSizeX(mpObjMsg[i], fCsrW);
                mpParentGUI->getCastObject(mpObjMouseOver[i], mpInstMsg[i], 15);
                cGUIUtility::setSizeX(mpObjMouseOver[i], mouse_over_w);
            }
        }
    }
    u32 chat_window20_ObjectIdTable[] = {1, 11, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    mWindow._setup9(mpParentGUI, mpParentGUI->getInstance(255, false), chat_window20_ObjectIdTable, sizeof(chat_window20_ObjectIdTable) / sizeof(chat_window20_ObjectIdTable[0]), 2);
    mCursor.setup(mpParentGUI, mpParentGUI->getInstance(374, false), MtFloat2(fCsrW, fCsrH), fCsrH);
    mCursorWidth = mouse_over_w;
}

void uGUIChat::cPopWndwChSubCmd::clearList() {
    if (mpParentGUI == nullptr) {
        return;
    }
    if (mpInstMsg[0] != nullptr) {
        mpInstMsg[0]->cGUIInstance::setVisible(false);
        mpParentGUI->setObjectMessage(static_cast<cGUIObject*>(mpObjMsg[0]), "", 0u, false);
    }
    if (mpInstMsg[1] != nullptr) {
        mpInstMsg[1]->cGUIInstance::setVisible(false);
        mpParentGUI->setObjectMessage(static_cast<cGUIObject*>(mpObjMsg[1]), "", 0u, false);
    }
    if (mpInstMsg[2] != nullptr) {
        mpInstMsg[2]->cGUIInstance::setVisible(false);
        mpParentGUI->setObjectMessage(static_cast<cGUIObject*>(mpObjMsg[2]), "", 0u, false);
    }
    if (mpInstMsg[3] != nullptr) {
        mpInstMsg[3]->cGUIInstance::setVisible(false);
        mpParentGUI->setObjectMessage(static_cast<cGUIObject*>(mpObjMsg[3]), "", 0u, false);
    }
    mListCount = 0;
}

__attribute__((weak)) void uGUIChat::cPopWndwChSubCmd::adjustWindow() {
    DDON_STUB("uGUIChat::cPopWndwChSubCmd::adjustWindow")
    /* stub */
}

__attribute__((weak)) void uGUIChat::cPopWndwChSubCmd::update() {
    DDON_STUB("uGUIChat::cPopWndwChSubCmd::update")
    /* stub */
}

MtObject* uGUIChat::cPopWndwChSubCmd::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cPopWndwChSubCmd;
}

const MtDTI& uGUIChat::cPopWndwAddress::getDTI() const {
    return uGUIChat::cPopWndwAddress::DTI;
}

uGUIChat::cPopWndwAddress::cPopWndwAddress() {
    mCursorWidth = 0.0f;
    memset(static_cast<void*>(&mpParentGUI), 0, 304ul);
}

__attribute__((weak)) void uGUIChat::cPopWndwAddress::setupList(cGUIInstance* pInst, u32 uNum) {
    DDON_STUB("uGUIChat::cPopWndwAddress::setupList")
    /* stub */
}

MtObject* uGUIChat::cPopWndwAddress::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cPopWndwAddress;
}

const MtDTI& uGUIChat::cPopWndwYoN::getDTI() const {
    return uGUIChat::cPopWndwYoN::DTI;
}

MtObject* uGUIChat::cPopWndwYoN::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cPopWndwYoN;
}

const MtDTI& uGUIChat::cPopWndwAddCh::getDTI() const {
    return uGUIChat::cPopWndwAddCh::DTI;
}

MtObject* uGUIChat::cPopWndwAddCh::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cPopWndwAddCh;
}

const MtDTI& uGUIChat::cCheckList::getDTI() const {
    return uGUIChat::cCheckList::DTI;
}

MtSizeF uGUIChat::cCheckList::calcWindowSize(f32 totalWidth, f32 rowHeight, s32 rowNum, MtFloat2& outWindowFrameOffset, MtFloat2& outTitleOffset, MtFloat2& outCheckboxOffset, MtFloat2& outButtonOffset) {
    MtSizeF window_size;
    const MtSizeF default_window_size(mWindow.getDefaultWindowSize());
    const f32 cell_lc_width = cGUIUtility::getSize(mWindow.getObj(uGUIBase::cAdjustableWindow::CELL_LC)).x;
    const f32 checkbox_x = cGUIUtility::getPosX(mData.mpINST_Null_checkbox);
    const f32 checkbox_width = cGUIUtility::getSize(mData.mpOBJ_checkbox_box).x;
    const f32 checkbox_margin_l = cell_lc_width + checkbox_x - checkbox_width * 0.5f;
    const f32 window_size_h_plus = (rowNum - 1) * rowHeight;
    window_size.w = checkbox_margin_l * 2.0f + totalWidth;
    window_size.h = window_size_h_plus + default_window_size.h;
    const f32 window_size_w_plus = window_size.w - default_window_size.w;
    outWindowFrameOffset = MtFloat2(window_size_w_plus * 0.5f, -window_size_h_plus);
    outTitleOffset = MtFloat2(0.0f, -window_size_h_plus);
    outCheckboxOffset = MtFloat2(0.0f, -window_size_h_plus);
    outButtonOffset = MtFloat2(window_size_w_plus * 0.5f, 0.0f);
    return window_size;
}

void uGUIChat::cCheckList::setWindowSize(uGUIBase::cAdjustableWindow& window, const MtSize& windowSize) {
    MtSizeF frame32;
    frame32.w = static_cast<float>(windowSize.w);
    frame32.h = static_cast<float>(windowSize.h);
    elf_d_ZL13FixWindowSizeRN8uGUIBase17cAdjustableWindowERK7MtSizeF(window, frame32);
}

MtObject* uGUIChat::cCheckList::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cCheckList;
}

const MtDTI& uGUIChat::cLogItem::getDTI() const {
    return uGUIChat::cLogItem::DTI;
}

void uGUIChat::cLogItem::setup(uGUIChat& owner, cGUIInstNull* inst_null_log_item) {
    if (inst_null_log_item == nullptr) {
        return;
    }
    cGUIInstNull* inst_copy = static_cast<cGUIInstNull*>(owner.ManageDuplicate(static_cast<cGUIInstance*>(inst_null_log_item), inst_null_log_item->getParent()));
    if (inst_copy == nullptr) {
        return;
    }
    mpINST_Null_log_item = inst_copy;
    cGUIInstAnimation* inst_msg_log_item = static_cast<cGUIInstAnimation*>(inst_copy->getDuplicateInstanceFromId(429u));
    if (inst_msg_log_item != nullptr) {
        mpINST_msg_log_item = inst_msg_log_item;
        mpOBJ_msg_id_m_id = static_cast<cGUIObjMessage*>(owner.getObjectFromId(static_cast<cGUIInstance*>(inst_msg_log_item), 94u));
        cGUIObject* t0 = owner.getObjectFromId(static_cast<cGUIInstance*>(inst_msg_log_item), 11u);
        mpOBJ_msg_id_mouseover = static_cast<cGUIObjPolygon*>(t0);
        mpInstMouseCollision = static_cast<cGUIInstance*>(inst_msg_log_item);
        mpObjMouseCollision = t0;
        inst_msg_log_item->setVisible(true);
        inst_msg_log_item->setExecute(true);
        inst_copy->setVisible(false);
        inst_copy->setExecute(false);
    } else {
        inst_copy->setVisible(false);
        inst_copy->setExecute(false);
    }
}

void uGUIChat::cLogItem::show(uGUIChat& owner, uGUIChat::cLogInfo& logInfo) {
    MtFloat2 t1;
    LogCursorInfo log_cursor_info = {};
    // workaround
    sChat::stMsgQueue* t7 = nullptr;
    if (logInfo.getLogId() != -1) {
        const u8* const t8 = reinterpret_cast<const u8*>(&logInfo);
        memcpy(&t7, t8 + 0x28, sizeof(t7));
    }
    sChat::stMsgQueue* const msg_queue = t7;
    if (msg_queue != nullptr && msg_queue->logId == logInfo.getLogId() &&
        owner.setLog(mpOBJ_msg_id_m_id, *msg_queue, &log_cursor_info)) {
        if (mpOBJ_msg_id_mouseover != nullptr) {
            const f32 t4 = logInfo.getHeight();
            t1.x = mpOBJ_msg_id_mouseover->getSize().x;
            t1.y = t4;
            mpOBJ_msg_id_mouseover->setSize(t1);
        }
        cGUIInstAnimation* const t2 = mpINST_msg_log_item;
        sGUIExt* const t6 = static_cast<sGUIExt*>(sGUI::getInstance());
        const s32 t5 = msg_queue->filterGroup;
        MtVector4 t3 = t6->mChat.getLogColorScale(t5);
        if (t2 != nullptr) {
            t2->setColorScale(t3);
        }
    } else if (mpOBJ_msg_id_m_id != nullptr) {
        // workaround
        (*reinterpret_cast<void (***)(cGUIObjMessage*)>(mpOBJ_msg_id_m_id))[25](mpOBJ_msg_id_m_id);
    }
    mCursorInfo = log_cursor_info;
    if (mpINST_Null_log_item != nullptr) {
        mpINST_Null_log_item->setPositionY(logInfo.mTopPos);
        if (mpINST_Null_log_item != nullptr) {
            mpINST_Null_log_item->setVisible(true);
            if (mpINST_Null_log_item != nullptr) {
                mpINST_Null_log_item->setExecute(true);
            }
        }
    }
}

MtObject* uGUIChat::cLogItem::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cLogItem;
}

const MtDTI& uGUIChat::cLogInfo::getDTI() const {
    return uGUIChat::cLogInfo::DTI;
}

MtObject* uGUIChat::cLogInfo::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cLogInfo;
}

uGUIChat::cLogList::~cLogList() {
}

void uGUIChat::cLogList::setup(uGUIChat& owner) {
    cGUIObjPolygon* obj_mask = nullptr;
    owner.getCastObject(obj_mask, 424, 4);
    cGUIInstAnimation* inst_scr_bar = nullptr;
    owner.getCastInstance(inst_scr_bar, 421);
    cGUIInstNull* inst_null_list = nullptr;
    owner.getCastInstance(inst_null_list, 425);
    if (obj_mask != nullptr && inst_scr_bar != nullptr && inst_null_list != nullptr) {
        mScrollList.mpOwner = &owner;
        mScrollList.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIChat::showLogItem);
        mScrollList.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIChat::hideLogItem);
        mScrollList.cScrollCtrl::setup(&owner, inst_scr_bar, inst_null_list, obj_mask);
        if (inst_scr_bar != nullptr) {
            inst_scr_bar->setVisible(false);
        }
        mScrollList.setAutoDeleteInfo(false);
        mScrollList.setDirectPosSet(true);
        mScrollList.setAutoUpdateMouseOperation(false);
    }
    {
        cGUIInstAnimation* inst_cursor = nullptr;
        owner.getCastInstance(inst_cursor, 426);
        const s32 cursor_h = owner.getVariableInitParamS32FromId(28);
        const s32 cursor_w = owner.getVariableInitParamS32FromId(8);
        MtFloat2 cursor_size(cursor_w, cursor_h);
        mScrollList.setupCursor(inst_cursor, cursor_size, cursor_h);
    }
    {
        cGUIInstNull* inst_null_item = nullptr;
        owner.getCastInstance(inst_null_item, 428);
        if (inst_null_item != nullptr) {
            for (u32 i = 0; i < 29; i++) {
                cLogItem& item = owner.mLogItems[i];
                item.setup(owner, inst_null_item);
                mScrollList.addItem(&item);
            }
            cGUIUtility::setVisible(inst_null_item, false);
            cGUIUtility::setExecute(inst_null_item, false);
        }
    }
    owner.getCastInstance(mpINST_Null_log_adjust, 431);
    owner.getCastInstance(mpINST_Null_cursor_log, 432);
}

inline uGUIChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::MyDTI uGUIChat::DTI("uGUIChat", &::uGUIBase::DTI, 34112ul, 0u, 0u);

inline uGUIChat::cWindow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cWindow::MyDTI uGUIChat::cWindow::DTI("uGUIChat::cWindow", &::MtObject::DTI, 144ul, 0u, 0u);

inline uGUIChat::cPopWndwChSubCmd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwChSubCmd::MyDTI uGUIChat::cPopWndwChSubCmd::DTI("uGUIChat::cPopWndwChSubCmd", &::MtObject::DTI, 480ul, 0u, 0u);

inline uGUIChat::cPopWndwAddress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwAddress::MyDTI uGUIChat::cPopWndwAddress::DTI("uGUIChat::cPopWndwAddress", &::MtObject::DTI, 672ul, 0u, 0u);

inline uGUIChat::cPopWndwYoN::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwYoN::MyDTI uGUIChat::cPopWndwYoN::DTI("uGUIChat::cPopWndwYoN", &::MtObject::DTI, 824ul, 0u, 0u);

inline uGUIChat::cPopWndwAddCh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwAddCh::MyDTI uGUIChat::cPopWndwAddCh::DTI("uGUIChat::cPopWndwAddCh", &::MtObject::DTI, 1344ul, 0u, 0u);

inline uGUIChat::cCheckList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cCheckList::MyDTI uGUIChat::cCheckList::DTI("uGUIChat::cCheckList", &::uGUIBase::cReferenceUICheckList::DTI, 1336ul, 0u, 0u);

inline uGUIChat::cLogInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cLogInfo::MyDTI uGUIChat::cLogInfo::DTI("uGUIChat::cLogInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIChat::cLogItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cLogItem::MyDTI uGUIChat::cLogItem::DTI("uGUIChat::cLogItem", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

