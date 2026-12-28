// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkMailNotice.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUICaplinkMailNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMailNotice::MyDTI uGUICaplinkMailNotice::DTI("uGUICaplinkMailNotice", &::uGUIBase::DTI, 4592ul, 0u, 0u);

MtObject* uGUICaplinkMailNotice::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkMailNotice;
}

void* uGUICaplinkMailNotice::operator new(size_t sz, u32 align) {
    return uGUICaplinkMailNotice::getAllocator()->memAlloc(sz, align, uGUICaplinkMailNotice::DTI.getID());
}

uGUICaplinkMailNotice::uGUICaplinkMailNotice() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(0), mIsDecide(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpListCtrl(nullptr), mpBtnCtrl(nullptr) {
    mEndType = 1u;
    mBaseF |= 80u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUICaplinkMailNotice"), 0u, false);
}

uGUICaplinkMailNotice::~uGUICaplinkMailNotice() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkMailNotice::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkMailNotice::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_MAIL_GUI"), 129u, 1430977997l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkMailNotice::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkMailNotice::move() {
    this->uGUIBase::move();
}

void uGUICaplinkMailNotice::updatePtr() {
}

void uGUICaplinkMailNotice::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUICaplinkMailNotice::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_MENU), true);
        setPlay(true);
        setupElement();
        mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
            mpDecideCtrl->setFocus(false);
        }
        mpCancelCtrl = createControl<cControl>(1, nullptr, 1);
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
            mpCancelCtrl->setFocus(false);
        }
        mpListCtrl = createControl<uGUIBase::cVerticalList>(1, nullptr, 1);
        if (mpListCtrl != nullptr) {
            mpListCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
            mpListCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
            mpListCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
            mpListCtrl->setTrgLoop(true);
            mpListCtrl->setFocus(false);
        }
        mpBtnCtrl = createControl<uGUIBase::cHorizontalList>(2, nullptr, 1);
        if (mpBtnCtrl != nullptr) {
            mpBtnCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlAdjustCursor, nGUIExt::TRG_LEFT, nullptr);
            mpBtnCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlAdjustCursor, nGUIExt::TRG_RIGHT, nullptr);
            mpBtnCtrl->setMessageEvent(&uGUICaplinkMailNotice::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
            mpBtnCtrl->setTrgLoop(true);
            mpBtnCtrl->setFocus(false);
            mTop.mBtn[0].addMouseTouchList(mpBtnCtrl, 0, -1, true);
            mTop.mBtn[1].addMouseTouchList(mpBtnCtrl, 1, -1, true);
        }
        setFlowId(FLOW_MAIL);
        setNextFunc(&uGUICaplinkMailNotice::updateMove);
    }
}

void uGUICaplinkMailNotice::setupElement() {
    applyCast(mTop.mpInstNull, getInstance(3, false));
    applyCast(mTop.mpInstAnimTitle, getInstance(6, false));
    applyCast(mTop.mpObjMsgTitle, getObjectFromId(mTop.mpInstAnimTitle, 9));
    mTop.mBtn[BTN_OK].setup(this, getInstance(108, false), "", -1.0f);
    mTop.mBtn[BTN_CANCEL].setup(this, getInstance(113, false), "", -1.0f);
    const s32 offset = getVariableInitParamS32FromId(1);
    for (u32 cnt = 0; cnt < LIST_MAX; cnt++) {
        stCheckList& item = mTop.mCheckItem[cnt];
        if (cnt == 0) {
            applyCast(item.mpInstNull, getInstance(18, false));
            applyCast(item.mpInstAnim, getInstance(11, false));
            item.mCheck.setup(this, static_cast<cGUIInstAnimation*>(getInstance(112, false)));
        } else {
            stCheckList& org = mTop.mCheckItem[0];
            applyCast(item.mpInstNull, org.mpInstNull != nullptr ? ManageDuplicateAuto(org.mpInstNull) : nullptr);
            if (item.mpInstNull != nullptr) {
                setInstanceExecuteTree(item.mpInstNull, true);
                setInstanceVisible(item.mpInstNull, false);
                cGUIUtility::setPosY(item.mpInstNull, cGUIUtility::getPosY(org.mpInstNull) + cnt * offset);
                applyCast(item.mpInstAnim, item.mpInstNull->getDuplicateInstanceFromId(11));
                item.mCheck.setup(this, static_cast<cGUIInstAnimation*>(item.mpInstNull->getDuplicateInstanceFromId(112)));
            }
        }
        applyCast(item.mpObjMsg, getObjectFromId(item.mpInstAnim, 2));
    }
}

u32 uGUICaplinkMailNotice::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 0;
}

u32 uGUICaplinkMailNotice::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkMailNotice::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkMailNotice::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpBtnCtrl) {
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(mpListCtrl->getItemNum() - 1, false);
                }
            }
        }
        adjustCursor();
        msg->changeSE = 4;
    } else {
        adjustCursor();
    }
    setInputEvent(66u);
    return 0;
}

void uGUICaplinkMailNotice::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    cControl* v0_0 = mpDecideCtrl;
    if (v0_0 != nullptr) {
        v0_0->mCtrlF = v0_0->mCtrlF | 8u;
    }
    cControl* v1_1 = mpCancelCtrl;
    if (v1_1 != nullptr) {
        v1_1->mCtrlF = v1_1->mCtrlF | 8u;
    }
    cVerticalList* v2_1 = mpListCtrl;
    if (v2_1 != nullptr) {
        v2_1->mCtrlF = v2_1->mCtrlF | 8u;
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
    }
    if (flow_id != 3) {
        if (flow_id != 2) {
            if (flow_id != 1) {
                return;
            } else {
                cControl* v9_4;
                if (v0_0 == nullptr) {
                    v9_4 = v1_1;
                } else {
                    v0_0->setFocus(true);
                    v9_4 = mpCancelCtrl;
                }
                if (v9_4 != nullptr) {
                    v9_4->setFocus(true);
                }
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setFocus(true);
                }
                if (mpBtnCtrl != nullptr) {
                    mpBtnCtrl->setFocus(true);
                }
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                if (mpListCtrl != nullptr) {
                    mpListCtrl->mCtrlF = mpListCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                initMail();
            }
        } else {
            if (v0_0 != nullptr) {
                v0_0->mCtrlF = v0_0->mCtrlF & 0xFFFFFFF7u;
            }
            if (v1_1 != nullptr) {
                v1_1->mCtrlF = v1_1->mCtrlF & 0xFFFFFFF7u;
            }
            if (v2_1 != nullptr) {
                v2_1->mCtrlF = v2_1->mCtrlF & 0xFFFFFFF7u;
            }
            initTime();
        }
        adjustCursor();
        return;
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMailNotice::updateExit);
        return;
    }
}

void uGUICaplinkMailNotice::updateMove() {
    mTop.mCheckItem[0].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[1].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[2].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[3].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[4].mCheck.uGUIBase::cReferenceUICheckbox::update();
    (&mTop.mBtn[0])->update();
    (&mTop.mBtn[1])->update();
}

void uGUICaplinkMailNotice::initMail() {
    setFlowAndInit(3, false);
    play(0.0f);
    setObjectMessage(mTop.mpObjMsgTitle, getGMDMsg(173, 0), 0, false);
    MT_CTSTR msg[MAIL_NUM] = {
        getGMDMsg(174, 0),
        getGMDMsg(43, 0),
        getGMDMsg(175, 0),
        getGMDMsg(44, 0),
        getGMDMsg(42, 0),
    };
    for (u32 i = 0; i < 5; i++) {
        stCheckList& list = mTop.mCheckItem[i];
        const bool isEnable = i < MAIL_NUM;
        setInstanceExecuteTree(list.mpInstNull, isEnable);
        setInstanceVisible(list.mpInstNull, isEnable);
        setObjectMessage(list.mpObjMsg, msg[i], 0, false);
        list.mCheck.setCheck(mTop.mIsMailFlag[i]);
    }
    mTop.mBtn[BTN_OK].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 0));
    mTop.mBtn[BTN_CANCEL].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4));
    if (mpListCtrl != nullptr) {
        mpListCtrl->resetItemNum(MAIL_NUM + 1, nullptr, 0);
        mpListCtrl->clearMouseTouchList();
        for (u32 i = 0; i < MAIL_NUM; i++) {
            stCheckList& list = mTop.mCheckItem[i];
            list.mCheck.addMouseTouchListDefault(mpListCtrl, i, 0);
            mpListCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjMsg, i, 1);
        }
    }
}

void uGUICaplinkMailNotice::initTime() {
    setFlowAndInit(5, false);
    play(0.0f);
    setObjectMessage(mTop.mpObjMsgTitle, getGMDMsg(176, 0), 0, false);
    MT_CTSTR msg[4] = {
        getGMDMsg(177, 0),
        getGMDMsg(178, 0),
        getGMDMsg(179, 0),
        getGMDMsg(180, 0),
    };
    for (u32 i = 0; i < 5; i++) {
        stCheckList& list = mTop.mCheckItem[i];
        const bool isEnable = i < 4;
        setInstanceExecuteTree(list.mpInstNull, isEnable);
        setInstanceVisible(list.mpInstNull, isEnable);
        if (isEnable) {
            setObjectMessage(list.mpObjMsg, msg[i], 0, false);
            list.mCheck.setCheck(mTop.mIsTimeFlag[i]);
        }
    }
    mTop.mBtn[BTN_OK].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 43));
    mTop.mBtn[BTN_CANCEL].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4));
    if (mpListCtrl != nullptr) {
        mpListCtrl->resetItemNum(5, nullptr, 0);
        mpListCtrl->clearMouseTouchList();
        for (u32 i = 0; i < 4; i++) {
            stCheckList& list = mTop.mCheckItem[i];
            list.mCheck.addMouseTouchListDefault(mpListCtrl, i, 0);
            mpListCtrl->addMouseTouchListLight(list.mpInstAnim, list.mpObjMsg, i, 1);
        }
    }
}

void uGUICaplinkMailNotice::updateExit() {
    end();
}

void uGUICaplinkMailNotice::adjustCursor() {
    for (u32 i = 0; i < MAIL_NUM; i++) {
        mTop.mCheckItem[i].mCheck.setFocus(false);
    }
    mTop.mBtn[BTN_OK].setFocus(false);
    mTop.mBtn[BTN_CANCEL].setFocus(false);
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->orCtrlF(8);
    }
    if (mpListCtrl != nullptr) {
        if (!mpListCtrl->isBottomLimit()) {
            const u32 select = mpListCtrl->getCurrentPos();
            if (select < MAIL_NUM) {
                mTop.mCheckItem[select].mCheck.setFocus(true);
            }
        } else {
            u32 select = 0;
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->clrCtrlF(8);
                select = mpBtnCtrl->getCurrentPos();
            }
            if (select < BTN_NUM) {
                mTop.mBtn[select].setFocus(true);
            }
        }
    }
}

void uGUICaplinkMailNotice::moveInput() {
    if ((mFlowId - 1u) <= 1u) {
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->execute();
        }
        if (mpBtnCtrl != nullptr) {
            mpBtnCtrl->execute();
        }
    }
}

void uGUICaplinkMailNotice::moveEvent() {
    if (getInputEvent() != 68) {
        if (getInputEvent() == 67) {
            mFlowId = 3;
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
            }
            if (mpListCtrl != nullptr) {
                mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMailNotice::updateExit);
            } else {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMailNotice::updateExit);
            }
        } else {
            if (getInputEvent() == 66) {
                eventDecide();
            }
        }
    } else {
        adjustCursor();
    }
}

void uGUICaplinkMailNotice::eventDecide() {
    const bool isMail = mFlowId == FLOW_MAIL;
    if (mpListCtrl != nullptr) {
        if (mpListCtrl->isBottomLimit()) {
            if (mpBtnCtrl == nullptr || mpBtnCtrl->getCurrentPos() == BTN_OK) {
                if (isMail) {
                    setFlowId(FLOW_TIME);
                } else {
                    mIsDecide = true;
                    setFlowId(FLOW_END);
                }
            } else {
                setFlowId(FLOW_END);
            }
        } else {
            const u32 select = mpListCtrl->getCurrentPos();
            if (select < MAIL_NUM) {
                mTop.mCheckItem[select].mCheck.reverseCheck();
                if (isMail) {
                    mTop.mIsMailFlag[select] = mTop.mCheckItem[select].mCheck.isCheck();
                } else if (select < TIME_NUM) {
                    mTop.mIsTimeFlag[select] = mTop.mCheckItem[select].mCheck.isCheck();
                }
            }
        }
    }
}

const MtDTI& uGUICaplinkMailNotice::getDTI() const {
    return uGUICaplinkMailNotice::DTI;
}

