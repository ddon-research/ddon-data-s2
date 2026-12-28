// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIRetrySelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
extern const u32 elf_seq_id_1bf9934[3] __asm__("_ZZN15uGUIRetrySelect8setFocusEvE6seq_id") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_seq_id_1bf994c[3] __asm__("_ZZN15uGUIRetrySelect8turnLeftEvE6seq_id") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_seq_id_1bf9958[3] __asm__("_ZZN15uGUIRetrySelect9turnRightEvE6seq_id") __attribute__((visibility("hidden")));

inline uGUIRetrySelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRetrySelect::MyDTI uGUIRetrySelect::DTI("uGUIRetrySelect", &::uGUIBase::DTI, 2592ul, 0u, 0u);

MtObject* uGUIRetrySelect::MyDTI::newInstance() const {
    return new (16u) uGUIRetrySelect;
}

void* uGUIRetrySelect::operator new(size_t sz, u32 align) {
    return uGUIRetrySelect::getAllocator()->memAlloc(sz, align, uGUIRetrySelect::DTI.getID());
}

uGUIRetrySelect::uGUIRetrySelect() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr), mFlowId(0), mIsBegin(false), mIsDecide(false), mIsEnable(), mIsUpdateText(false), mpDecideCtrl(nullptr), mpMouseCtrl(nullptr), mpListCtrl(nullptr) {
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIRetrySelect"), 0u, false);
}

uGUIRetrySelect::~uGUIRetrySelect() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIRetrySelect::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIRetrySelect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RETRY_SELECT_GUI"), 129u, 1436533414l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIRetrySelect::kill() {
    this->uGUIBase::kill();
}

void uGUIRetrySelect::move() {
    this->uGUIBase::move();
}

void uGUIRetrySelect::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    setDraw(false);
    applyCast(mpInstNull, getInstance(2, false));
    setInstNull(mpInstNull, true);
    applyCast(mObj.mpInstNull, getInstance(62, false));
    applyCast(mObj.mpInstAnimImage, getInstance(55, false));
    applyCast(mObj.mpInstAnimBase, getInstance(56, false));
    applyCast(mObj.mpInstAnimArrow, getInstance(58, false));
    applyCast(mObj.mpInstAnimText, getInstance(60, false));
    applyCast(mObj.mpInstAnimAnnounce, getInstance(61, false));
    applyCast(mObj.mpObjMsgAnnounce, getObjectFromId(mObj.mpInstAnimAnnounce, 2));
    applyCast(mObj.mpObjMsgExp, getObjectFromId(mObj.mpInstAnimBase, 5));
    applyCast(mObj.mpObjMsgNum, getObjectFromId(mObj.mpInstAnimBase, 6));
    applyCast(mObj.mpObjMsgPlace, getObjectFromId(mObj.mpInstAnimBase, 10));
    applyCast(mObj.mpObjMsgGoldStoneNum, getObjectFromId(mObj.mpInstAnimImage, 13));
    applyCast(mObj.mpObjMsgReviveNum, getObjectFromId(mObj.mpInstAnimImage, 15));
    applyCast(mObj.mpObjTexArrowL, getObjectFromId(mObj.mpInstAnimArrow, 4));
    applyCast(mObj.mpObjTexArrowR, getObjectFromId(mObj.mpInstAnimArrow, 2));
    applyCast(mObj.mpObjPolyMouseCollisionLeft, getObjectFromId(mObj.mpInstAnimArrow, 3));
    applyCast(mObj.mpObjPolyMouseCollisionRight, getObjectFromId(mObj.mpInstAnimArrow, 9));
    applyCast(mObj.mpObjPolyMouseCollisionCenter, getObjectFromId(mObj.mpInstAnimText, 8));
    mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpDecideCtrl) {
        mpDecideCtrl->setMessageEvent(&uGUIRetrySelect::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpDecideCtrl->setFocus(true);
    }
    mpMouseCtrl = createControl<cControl>(3, nullptr, 3);
    if (mpMouseCtrl) {
        mpMouseCtrl->setMessageEvent(&uGUIRetrySelect::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpMouseCtrl->addMouseTouchListLight(mObj.mpInstAnimArrow, mObj.mpObjPolyMouseCollisionLeft, 0, -1);
        mpMouseCtrl->addMouseTouchListLight(mObj.mpInstAnimArrow, mObj.mpObjPolyMouseCollisionRight, 1, -1);
        mpMouseCtrl->addMouseTouchListLight(mObj.mpInstAnimText, mObj.mpObjPolyMouseCollisionCenter, 2, -1);
        mpMouseCtrl->setFocus(true);
        mpMouseCtrl->setUsePresetSE(true);
    }
    mpListCtrl = createControl<cHorizontalList>(3, nullptr, 3);
    if (mpListCtrl) {
        mpListCtrl->setMessageEvent(&uGUIRetrySelect::evCtrlAdjustCursor, nGUIExt::TRG_LEFT, nullptr);
        mpListCtrl->setMessageEvent(&uGUIRetrySelect::evCtrlAdjustCursor, nGUIExt::TRG_RIGHT, nullptr);
        mpListCtrl->setLoop(true);
        mpListCtrl->setFocus(true);
        mpListCtrl->setUsePresetSE(true);
    }
    setNextFunc(&uGUIRetrySelect::updateInit);
}

u32 uGUIRetrySelect::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIRetrySelect::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->current != 2) {
            if (msg->current == 1) {
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos((mpListCtrl->getCurrentPos() + (((mpListCtrl->getCurrentPos() + 1) / 3) * -3)) + 1, false);
                }
            } else {
                if (msg->current == 0) {
                    if (mpListCtrl != nullptr) {
                        mpListCtrl->setCurrentPos((mpListCtrl->getCurrentPos() + (((mpListCtrl->getCurrentPos() + 2) / 3) * -3)) + 2, false);
                    }
                }
            }
            msg->changeSE = 2;
            setInputEvent(67u);
        } else {
            setInputEvent(66u);
        }
    }
    return 0;
}

u32 uGUIRetrySelect::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(67u);
    return 0;
}

void uGUIRetrySelect::updateInit() {
    if (!mIsBegin) {
        return;
    }
    setPlay(false);
    setPlay(true);
    play(0.0f);
    mFlowId = 2;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setWindowActive(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->mCtrlF = mpListCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        setupSelect();
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setWindowActive(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->mCtrlF = mpListCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        setupSelect();
    }
    mIsBegin = false;
}

void uGUIRetrySelect::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(8);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->orCtrlF(8);
    }
    switch (flow_id) {
    case 1:
        setDraw(true);
        break;
    case 2:
        setDraw(true);
        setWindowActive(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(8);
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->clrCtrlF(8);
        }
        setupSelect();
        break;
    case 3:
        setDraw(true);
        setupFinish();
        break;
    case 4:
        setDraw(false);
        setNextFunc<uGUIRetrySelect>(&uGUIRetrySelect::updateExit);
    }
}

void uGUIRetrySelect::updateExit() {
    end();
}

__attribute__((weak)) void uGUIRetrySelect::updateText() {
    DDON_STUB("uGUIRetrySelect::updateText")
    /* stub */
}

void uGUIRetrySelect::updateFinish() {
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow == nullptr) {
        return;
    }
    if (pFlow->id != 2) {
        return;
    }
    mFlowId = 4;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetrySelect::updateExit);
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetrySelect::updateExit);
    }
}

void uGUIRetrySelect::setupSelect() {
    s32 v0_0;
    if (mpListCtrl != nullptr) {
        if (static_cast<unsigned int>(mpListCtrl->getCurrentPos()) > 2) {
            updateText();
            cGUIObjMessage* t1 = mObj.mpObjMsgAnnounce;
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u), 0u, false);
            return;
        } else {
            v0_0 = mpListCtrl->getCurrentPos();
        }
    } else {
        v0_0 = 0;
    }
    const unsigned int t0 = elf_seq_id_1bf9934[static_cast<unsigned int>(v0_0)];
    setSequenceId(mObj.mpInstAnimImage, t0, true);
    setSequenceId(mObj.mpInstAnimText, t0, true);
    updateText();
    cGUIObjMessage* t1 = mObj.mpObjMsgAnnounce;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u), 0u, false);
}

void uGUIRetrySelect::moveInput() {
    mIsDecide = false;
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_SCM) != 0) {
        return;
    }
    if (mFlowId != 2) {
        return;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpMouseCtrl != nullptr) {
        mpMouseCtrl->execute();
    }
}

void uGUIRetrySelect::moveEvent() {
    if (getInputEvent() == 67) {
        eventAdjustCursor();
    } else {
        if (getInputEvent() == 66) {
            if (mFlowId == 2) {
                mIsDecide = true;
            }
        }
    }
}

void uGUIRetrySelect::eventAdjustCursor() {
    if (mFlowId != 2) {
        return;
    }
    s32 v3_0;
    if (mpListCtrl == nullptr) {
        v3_0 = 0;
        const unsigned int t1 = elf_seq_id_1bf994c[static_cast<unsigned int>(v3_0)];
        setSequenceId(mObj.mpInstAnimImage, t1, true);
        setSequenceId(mObj.mpInstAnimText, t1, true);
        setSequenceId(mObj.mpInstAnimArrow, 0xF424Eu, true);
        updateText();
        return;
    } else {
        s32 v2_0 = mpListCtrl->getCurrentPos();
        if (v2_0 != ((mpListCtrl->getOldPos() + (((mpListCtrl->getOldPos() + 1) / 3) * -3)) + 1)) {
            if (static_cast<unsigned int>(v2_0) > 2) {
                setSequenceId(mObj.mpInstAnimArrow, 0xF424Eu, true);
                updateText();
                return;
            } else {
                v3_0 = v2_0;
            }
            const unsigned int t1 = elf_seq_id_1bf994c[static_cast<unsigned int>(v3_0)];
            setSequenceId(mObj.mpInstAnimImage, t1, true);
            setSequenceId(mObj.mpInstAnimText, t1, true);
            setSequenceId(mObj.mpInstAnimArrow, 0xF424Eu, true);
            updateText();
            return;
        } else {
            if (static_cast<unsigned int>(v2_0) <= 2) {
                const unsigned int t0 = elf_seq_id_1bf9958[static_cast<unsigned int>(v2_0)];
                setSequenceId(mObj.mpInstAnimImage, t0, true);
                setSequenceId(mObj.mpInstAnimText, t0, true);
            }
            setSequenceId(mObj.mpInstAnimArrow, 0xF424Fu, true);
            updateText();
            return;
        }
    }
}

const MtDTI& uGUIRetrySelect::getDTI() const {
    return uGUIRetrySelect::DTI;
}

