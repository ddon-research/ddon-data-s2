// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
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

static void ClearLogSubMenuParam(uGUIChat::LogSubMenuParam& logSubMenuParam) {
    DDON_STUB("ClearLogSubMenuParam")
    /* stub */
}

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

const MtDTI& uGUIChat::getDTI() const {
    return uGUIChat::DTI;
}

void* uGUIChat::operator new(size_t sz, u32 align) {
    return uGUIChat::getAllocator()->memAlloc(sz, align, uGUIChat::DTI.getID());
}

__attribute__((weak)) void uGUIChat::showLogItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIChat::showLogItem")
    /* stub */
}

__attribute__((weak)) void uGUIChat::hideLogItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUIChat::hideLogItem")
    /* stub */
}

__attribute__((weak)) bool uGUIChat::evCtrlLogDecideCheck() {
    DDON_STUB("uGUIChat::evCtrlLogDecideCheck")
    return {};
}

__attribute__((weak)) bool uGUIChat::evCtrlScrollList(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlScrollList")
    return {};
}

__attribute__((weak)) bool uGUIChat::setLog(cGUIObjMessage* objMessage, sChat::stMsgQueue& msgQueue, uGUIChat::LogCursorInfo* logCursorInfo) {
    DDON_STUB("uGUIChat::setLog")
    return {};
}

__attribute__((noinline)) uGUIChat::~uGUIChat() {
    // Approximate from the ELF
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

__attribute__((weak)) bool uGUIChat::isMenuUI() const {
    DDON_STUB("uGUIChat::isMenuUI")
    return {};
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

__attribute__((weak)) void uGUIChat::updateHide() {
    DDON_STUB("uGUIChat::updateHide")
    /* stub */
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

__attribute__((weak)) void uGUIChat::updateWaitAddCh() {
    DDON_STUB("uGUIChat::updateWaitAddCh")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUIChat::evCtrlMenuDecide(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlMenuDecide")
    return {};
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

__attribute__((weak)) u32 uGUIChat::evCtrlMenuMouseDecide(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlMenuMouseDecide")
    return {};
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

__attribute__((weak)) u32 uGUIChat::evCtrlMenuSpecialKeyMoveFilter(cControl::Message* msg) {
    DDON_STUB("uGUIChat::evCtrlMenuSpecialKeyMoveFilter")
    return {};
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

__attribute__((weak)) u32 uGUIChat::evCtrlAddChVlDecide(cControl::Message* msg) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIChat::enableMenu() {
    DDON_STUB("uGUIChat::enableMenu")
    /* stub */
}

__attribute__((weak)) void uGUIChat::disableMenu(bool bClearInputForm) {
    DDON_STUB("uGUIChat::disableMenu")
    /* stub */
}

__attribute__((weak)) void uGUIChat::setButtonGuide(bool bReset) {
    DDON_STUB("uGUIChat::setButtonGuide")
    /* stub */
}

__attribute__((weak)) bool uGUIChat::startInput(bool bPad, bool bSendMsgAtInputEnd) {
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

inline uGUIChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::MyDTI uGUIChat::DTI("uGUIChat", &::uGUIBase::DTI, 34112ul, 0u, 0u);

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

__attribute__((weak)) void uGUIChat::cWindow::setWindowSizeH(bool isLarge, bool isLogMode) {
    DDON_STUB("uGUIChat::cWindow::setWindowSizeH")
    /* stub */
}

inline uGUIChat::cWindow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cWindow::MyDTI uGUIChat::cWindow::DTI("uGUIChat::cWindow", &::MtObject::DTI, 144ul, 0u, 0u);

MtObject* uGUIChat::cWindow::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cWindow;
}

const MtDTI& uGUIChat::cPopWndwChSubCmd::getDTI() const {
    return uGUIChat::cPopWndwChSubCmd::DTI;
}

__attribute__((weak)) void uGUIChat::cPopWndwChSubCmd::setup() {
    DDON_STUB("uGUIChat::cPopWndwChSubCmd::setup")
    /* stub */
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

inline uGUIChat::cPopWndwChSubCmd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwChSubCmd::MyDTI uGUIChat::cPopWndwChSubCmd::DTI("uGUIChat::cPopWndwChSubCmd", &::MtObject::DTI, 480ul, 0u, 0u);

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

inline uGUIChat::cPopWndwAddress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwAddress::MyDTI uGUIChat::cPopWndwAddress::DTI("uGUIChat::cPopWndwAddress", &::MtObject::DTI, 672ul, 0u, 0u);

MtObject* uGUIChat::cPopWndwAddress::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIChat::cPopWndwAddress;
}

const MtDTI& uGUIChat::cPopWndwYoN::getDTI() const {
    return uGUIChat::cPopWndwYoN::DTI;
}

inline uGUIChat::cPopWndwYoN::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwYoN::MyDTI uGUIChat::cPopWndwYoN::DTI("uGUIChat::cPopWndwYoN", &::MtObject::DTI, 824ul, 0u, 0u);

MtObject* uGUIChat::cPopWndwYoN::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cPopWndwYoN;
}

const MtDTI& uGUIChat::cPopWndwAddCh::getDTI() const {
    return uGUIChat::cPopWndwAddCh::DTI;
}

inline uGUIChat::cPopWndwAddCh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cPopWndwAddCh::MyDTI uGUIChat::cPopWndwAddCh::DTI("uGUIChat::cPopWndwAddCh", &::MtObject::DTI, 1344ul, 0u, 0u);

MtObject* uGUIChat::cPopWndwAddCh::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cPopWndwAddCh;
}

const MtDTI& uGUIChat::cCheckList::getDTI() const {
    return uGUIChat::cCheckList::DTI;
}

uGUIChat::cCheckList::~cCheckList() {
    // Approximate from the ELF
}

__attribute__((weak)) MtSizeF uGUIChat::cCheckList::calcWindowSize(f32 totalWidth, f32 rowHeight, s32 rowNum, MtFloat2& outWindowFrameOffset, MtFloat2& outTitleOffset, MtFloat2& outCheckboxOffset, MtFloat2& outButtonOffset) {
    DDON_STUB("uGUIChat::cCheckList::calcWindowSize")
    __builtin_unreachable();
}

void uGUIChat::cCheckList::setWindowSize(uGUIBase::cAdjustableWindow& window, const MtSize& windowSize) {
    // Approximate from the ELF
    MtSizeF frame32;
    frame32.w = static_cast<float>(windowSize.w);
    frame32.h = static_cast<float>(windowSize.h);
    elf_d_ZL13FixWindowSizeRN8uGUIBase17cAdjustableWindowERK7MtSizeF(window, frame32);
}

inline uGUIChat::cCheckList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cCheckList::MyDTI uGUIChat::cCheckList::DTI("uGUIChat::cCheckList", &::uGUIBase::cReferenceUICheckList::DTI, 1336ul, 0u, 0u);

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

__attribute__((weak)) void uGUIChat::cLogItem::show(uGUIChat& owner, uGUIChat::cLogInfo& logInfo) {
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

inline uGUIChat::cLogItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cLogItem::MyDTI uGUIChat::cLogItem::DTI("uGUIChat::cLogItem", &::uGUIBase::cScrollListItemBase::DTI, 128ul, 0u, 0u);

MtObject* uGUIChat::cLogItem::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIChat::cLogItem;
}

const MtDTI& uGUIChat::cLogInfo::getDTI() const {
    return uGUIChat::cLogInfo::DTI;
}

inline uGUIChat::cLogInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIChat::cLogInfo::MyDTI uGUIChat::cLogInfo::DTI("uGUIChat::cLogInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIChat::cLogInfo::MyDTI::newInstance() const {
    return new (16u) uGUIChat::cLogInfo;
}

uGUIChat::cLogList::~cLogList() {
    // Approximate from the ELF
}

__attribute__((weak)) void uGUIChat::cLogList::setup(uGUIChat& owner) {
    DDON_STUB("uGUIChat::cLogList::setup")
    /* stub */
}

