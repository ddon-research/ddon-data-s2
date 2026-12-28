// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopNumber01.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#include "uGUIPopBase.h"
#include "uGUIPopListDialog.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopNumber01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopNumber01::MyDTI uGUIPopNumber01::DTI("uGUIPopNumber01", &::uGUIPopBase::DTI, 3824ul, 0u, 0u);

MtObject* uGUIPopNumber01::MyDTI::newInstance() const {
    return new (16u) uGUIPopNumber01;
}

void* uGUIPopNumber01::operator new(size_t sz, u32 align) {
    return uGUIPopNumber01::getAllocator()->memAlloc(sz, align, uGUIPopNumber01::DTI.getID());
}

uGUIPopNumber01::uGUIPopNumber01() : uGUIPopBase(0u, false), mData() {
    mpGUIRes = nullptr;
    mpDialog = nullptr;
    mpFuncParam = nullptr;
    mpFuncUnit = nullptr;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3744) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 3736) = 0;
    mpCtrlHnumbox = nullptr;
    mpCtrlH = nullptr;
    mpCtrlV = nullptr;
    mTitle = 237;
    mNum = 1;
    mMaxNum = 10;
    mIsDefaultDecide = false;
    mFlowEndType = END_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3801) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 3805) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3807) = 0;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3780) = 0;
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_BLANK;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mBaseF = mBaseF | 80u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIPopNumber01"), 0u, false);
}

uGUIPopNumber01::~uGUIPopNumber01() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpDialog == nullptr) {
        return;
    }
    mpDialog->kill();
    mpDialog = nullptr;
}

bool uGUIPopNumber01::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_NUMBER01_GUI"), 129u, 1421734081l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPopNumber01::updatePtr() {
    this->uGUIPopBase::updatePtr();
    if (mpDialog == nullptr) {
        return;
    }
    if (mpDialog->isEnable()) {
        return;
    }
    mpDialog = nullptr;
}

void uGUIPopNumber01::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12), true);
    setPlay(true);
    setFlowAndInit(3, false);
    getCastObjectMessage(mData.mpOBJ_msg_title_m_title, 4, 2, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), mTitle));
    mRefButtons[0].setup(this, getInstance(249, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3), -1.0f);
    mRefButtons[1].setup(this, getInstance(251, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4), -1.0f);
    mRefNumBox.setup(this, static_cast<cGUIInstAnimation*>(getInstance(250, false)), 1, mMaxNum, mNum);
    mRefBtnGuide.setup(this, getInstance(252, false), 0.0f);
    mpCtrlV = createControl<cVerticalList>(2, nullptr, 1);
    if (mpCtrlV) {
        mpCtrlV->setMessageEvent(&uGUIPopNumber01::evCtrlMove, nGUIExt::TRG_UP, nullptr);
        mpCtrlV->setMessageEvent(&uGUIPopNumber01::evCtrlMove, nGUIExt::TRG_DOWN, nullptr);
        mpCtrlV->setMessageEvent(&uGUIPopNumber01::evCtrlCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
        mpCtrlV->setMessageEvent(&uGUIPopNumber01::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpCtrlV->setLoop(true);
        mpCtrlV->setTrgLoop(true);
        mpCtrlV->setFocus(true);
        mpCtrlV->addMouseTouchList(mRefNumBox.getInstance(), mRefNumBox.getMouseOverObject(), 0, nullptr, 1, 1, -1);
        mRefButtons[0].addMouseTouchList(mpCtrlV, 1, 0, false);
        mRefButtons[1].addMouseTouchList(mpCtrlV, 1, 1, false);
        const s32 pos = mIsDefaultDecide;
        mpCtrlV->setCurrentPos(pos, false);
    }
    mpCtrlH = createControl<cHorizontalList>(2, nullptr, 1);
    if (mpCtrlH) {
        mpCtrlH->setMessageEvent(&uGUIPopNumber01::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrlH->setMessageEvent(&uGUIPopNumber01::evCtrlCancel, static_cast<nGUIExt::MSG_REASON>(5), nullptr);
        mpCtrlH->setMessageEvent(&uGUIPopNumber01::evCtrlMove, static_cast<nGUIExt::MSG_REASON>(36), nullptr);
        mpCtrlH->setMessageEvent(&uGUIPopNumber01::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
        mpCtrlH->setMessageEvent(&uGUIPopNumber01::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
        mpCtrlH->setMessageEvent(&uGUIPopNumber01::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpCtrlH->setLoop(true);
        mpCtrlH->setTrgLoop(false);
        mpCtrlH->setFocus(true);
        mRefButtons[0].addMouseTouchList(mpCtrlH, 0, 0, false);
        mRefButtons[1].addMouseTouchList(mpCtrlH, 1, 1, false);
    }
    mpCtrlHnumbox = createControl<cHorizontalList>(mMaxNum, nullptr, 1);
    if (mpCtrlHnumbox) {
        mpCtrlHnumbox->setMessageEvent(&uGUIPopNumber01::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrlHnumbox->setMessageEvent(&uGUIPopNumber01::evCtrlNumDecide, nGUIExt::TRG_LEFT, nullptr);
        mpCtrlHnumbox->setMessageEvent(&uGUIPopNumber01::evCtrlNumDecide, nGUIExt::TRG_RIGHT, nullptr);
        mpCtrlHnumbox->setMessageEvent(&uGUIPopNumber01::evCtrlNumStartMenu, static_cast<nGUIExt::MSG_REASON>(8), nullptr);
        mpCtrlHnumbox->setMessageEvent(&uGUIPopNumber01::evCtrlNumDecide, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpCtrlHnumbox->setLoop(true);
        mpCtrlHnumbox->setFocus(true);
        mRefNumBox.addMouseTouchList(mpCtrlHnumbox, 0);
    }
    const cReferenceUIBtnGuide::stGuideBtnData tblPN01Guide[1] = { cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM };
    for (u32 i = 0; i < 1; ++i) {
        mTblGuide[i].copy(tblPN01Guide[i]);
    }
    mRefBtnGuide.setGuideTable(mTblGuide);
    setNextFunc(&uGUIPopNumber01::updateInit);
}

u32 uGUIPopNumber01::evCtrlMove(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        if (msg != nullptr) {
            if (msg->reason != nGUIExt::MOUSE_OVER) {
                msg->changeSE = 2;
            }
        }
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlCancel(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        if (mpCtrlH != nullptr) {
            setInputEvent(68u);
        }
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlDecide(cControl::Message* msg) {
    if (mpCtrlH == nullptr) {
        return 0;
    }
    if (msg->reason == nGUIExt::MOUSE_DECIDE) {
        if (mpCtrlV != nullptr) {
            mpCtrlV->setCurrentPos(1, false);
        }
        if (msg->click_vol == 0) {
            setInputEvent(INPUT_EVENT_DECIDE);
        } else {
            setInputEvent(INPUT_EVENT_CANCEL);
        }
    } else {
        const s32 ctrl_v_pos = mpCtrlV != nullptr ? mpCtrlV->getCurrentPos() : 0;
        if (ctrl_v_pos != 0) {
            setInputEvent(INPUT_EVENT_DECIDE);
        } else {
            if (mpCtrlV != nullptr) {
                mpCtrlV->setCurrentPos(1, false);
            }
            if (mpCtrlH != nullptr) {
                mpCtrlH->setCurrentPos(0, false);
            }
            setInputEvent(INPUT_EVENT_MOVE);
        }
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlNumDecide(cControl::Message* msg) {
    if (mpCtrlHnumbox != nullptr) {
        if (mRefNumBox.mMode != uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                if (msg->reason != nGUIExt::TRG_RIGHT) {
                    if (msg->reason == nGUIExt::TRG_LEFT) {
                        setInputEvent(70u);
                    }
                } else {
                    setInputEvent(71u);
                }
            } else {
                if (mpCtrlV != nullptr) {
                    mpCtrlV->setCurrentPos(0, false);
                }
                if (msg->click_vol != 0) {
                    if (msg->click_vol == 2) {
                        setInputEvent(69u);
                    } else {
                        if (msg->click_vol == 1) {
                            setInputEvent(71u);
                        }
                    }
                } else {
                    setInputEvent(70u);
                }
            }
        }
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlNumStartMenu(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        setInputEvent(69u);
    }
    return 0;
}

void uGUIPopNumber01::setFlowId(uGUIPopNumber01::FLOW_ID flowId) {
    switch (flowId) {
        case FLOW_ID_INIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateInit);
            break;
        }
        case FLOW_ID_WAIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
            break;
        }
        case FLOW_ID_NUM_EDIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateNumEdit);
            break;
        }
        case FLOW_ID_POP_DIALOG_WAIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updatePopListDialog);
            break;
        }
        case FLOW_ID_EXIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateExit);
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIPopNumber01::kill() {
    this->uGUIBase::kill();
    updatePtr();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpDialog == nullptr) {
        return;
    }
    mpDialog->kill();
    mpDialog = nullptr;
}

void uGUIPopNumber01::move() {
    this->uGUIPopBase::move();
}

void uGUIPopNumber01::reboot() {
    setVisible(true);
    setDraw(true);
    setMove(true);
    mFlowEndType = END_NONE;
    if (mpCtrlV != nullptr) {
        mpCtrlV->setCurrentPos(mIsDefaultDecide, false);
    }
}

void uGUIPopNumber01::updateInit() {
    if (mRefrenceUIArray.mLength == 0) {
        mRefNumBox.uGUIBase::cReferenceUINumBox::update();
        setKeyControl();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
    setKeyControl();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
}

void uGUIPopNumber01::setKeyControl() {
    u32 dispBit = 0;
    if (!mpCtrlV) {
        mRefNumBox.setFocus(false);
        if (mpCtrlHnumbox) {
            mpCtrlHnumbox->orCtrlF(8);
        }
        if (mpCtrlH) {
            mpCtrlH->clrCtrlF(8);
        }
        return;
    }
    if (mpCtrlV->getCurrentPos() == 0) {
        mRefNumBox.setFocus(true);
        dispBit = mRefNumBox.isEnableDispGuide();
        mRefButtons[0].setFocus(false);
        mRefButtons[1].setFocus(false);
        if (mpCtrlHnumbox) {
            mpCtrlHnumbox->clrCtrlF(8);
        }
        if (mpCtrlH) {
            mpCtrlH->orCtrlF(8);
        }
    } else if (mpCtrlV->getCurrentPos() == 1) {
        mRefNumBox.setFocus(false);
        mRefButtons[0].setFocus(false);
        mRefButtons[1].setFocus(false);
        mRefButtons[mpCtrlH->getCurrentPos()].setFocus(true);
        if (mpCtrlHnumbox) {
            mpCtrlHnumbox->orCtrlF(8);
        }
        if (mpCtrlH) {
            mpCtrlH->clrCtrlF(8);
        }
    }
    mRefBtnGuide.setDispBit(dispBit);
}

void uGUIPopNumber01::updateWait() {
    if (mRefrenceUIArray.mLength == 0) {
        mRefNumBox.uGUIBase::cReferenceUINumBox::update();
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
}

void uGUIPopNumber01::updateNumEdit() {
    if (mRefrenceUIArray.mLength == 0) {
        mRefNumBox.uGUIBase::cReferenceUINumBox::update();
        if (mRefNumBox.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpCtrlV->setFocus(true);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
        }
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
    if (mRefNumBox.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
        mpCtrlV->setFocus(true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
    }
}

void uGUIPopNumber01::updatePopListDialog() {
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->update();
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
    uGUIBase* v2_10 = mpDialog;
    if (v2_10 != nullptr) {
        const MtDTI& t0 = v2_10->getDTI();
        MT_CTSTR v2_1 = uGUIPopListDialog::DTI.mName;
        for (const MtDTI* v2_0 = &t0;;) {
            if (v2_1 == v2_0->mName) {
                break;
            } else {
                if (v2_0->mpParent != nullptr) {
                    v2_0 = v2_0->mpParent;
                } else {
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateExit);
                    return;
                }
            }
        }
        uGUIPopListDialog* pUnit = static_cast<uGUIPopListDialog*>(v2_10);
        if (pUnit->getSelect() == uGUIPopListDialog::SELECT_ID_CANCEL) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
            return;
        } else {
            if (pUnit->getSelect() != uGUIPopListDialog::SELECT_ID_DECIDE) {
                return;
            }
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateExit);
}

void uGUIPopNumber01::updateExit() {
    end();
}

void uGUIPopNumber01::moveInput() {
    if (mpDialog != nullptr) {
        return;
    }
    const cReferenceUINumBox::MODE numbox_mode = mRefNumBox.getMode();
    mRefNumBox.moveInput();
    if (numbox_mode != uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        mpCtrlV->execute();
        mpCtrlHnumbox->execute();
        mpCtrlH->execute();
    }
}

void uGUIPopNumber01::moveEvent() {
    const u32 input_event = getInputEvent();
    switch (input_event) {
    case 67:
        if (mpCtrlV != nullptr) {
            mpCtrlV->setCurrentPos(1, false);
        }
        if (mpCtrlH->getCurrentPos() == 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0U, 4);
            mFlowEndType = END_DECIDE;
            if (mpFunc != nullptr && mpFuncUnit != nullptr) {
                uGUIUseItemBase::cGetItemInfo info;
                info.mpParam = mpFuncParam;
                info.mNum = getNum();
                (mpFuncUnit->*mpFunc)(this, &info);
            } else {
                end();
            }
        } else if (mpCtrlH->getCurrentPos() == 1) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0U, 5);
            mFlowEndType = END_CANCEL;
            end();
        }
        break;
    case 68:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0U, 5);
        mFlowEndType = END_CANCEL;
        end();
        break;
    case 69:
        if (mpCtrlV->getCurrentPos() == 0) {
            mRefNumBox.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
            mpCtrlV->setFocus(false);
            setFlowId(FLOW_ID_NUM_EDIT);
        }
        break;
    case 70:
        mRefNumBox.pushLArrow(-1);
        break;
    case 71:
        mRefNumBox.pushRArrow(1);
        break;
    default:
        break;
    }
    mRefNumBox.moveEvent();
    if (input_event != 0) {
        setKeyControl();
    }
}

void uGUIPopNumber01::_setFunc(uGUIBase* pUnit, uGUIPopBase::DATA_FUNC pFunc, MtObject* pParam) {
    mpFunc = pFunc;
    mpFuncUnit = pUnit;
    mpFuncParam = pParam;
}

const MtDTI& uGUIPopNumber01::getDTI() const {
    return uGUIPopNumber01::DTI;
}

