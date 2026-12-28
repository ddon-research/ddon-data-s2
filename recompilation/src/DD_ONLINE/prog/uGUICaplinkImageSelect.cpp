// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUICaplinkImageSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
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
#include "uGUICaplinkProfile.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUICaplinkImageSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkImageSelect::MyDTI uGUICaplinkImageSelect::DTI("uGUICaplinkImageSelect", &::uGUIBase::DTI, 4160ul, 0u, 0u);

MtObject* uGUICaplinkImageSelect::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkImageSelect;
}

void* uGUICaplinkImageSelect::operator new(size_t sz, u32 align) {
    return uGUICaplinkImageSelect::getAllocator()->memAlloc(sz, align, uGUICaplinkImageSelect::DTI.getID());
}

uGUICaplinkImageSelect::uGUICaplinkImageSelect() : uGUIBase(1u, false), mpGUIRes(nullptr), mFlowId(0), mSelectIndex(0), mSelectResult(0) {
    mpButtonCtrl = nullptr;
    mpTabCtrl = nullptr;
    mpListCtrl = nullptr;
    mpCancelCtrl = nullptr;
    mpDecideCtrl = nullptr;
    mVar.mParam_tabsize_x = 0;
    mVar.mParam_mouse_collision = 0;
    mVar.mParam_tab_x = 0;
    mVar.mParam_spacing00 = 0;
    mEndType = 1u;
    mBaseF |= 80u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUICaplinkImageSelect"), 0u, false);
}

uGUICaplinkImageSelect::~uGUICaplinkImageSelect() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUICaplinkImageSelect::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkImageSelect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_IMAGE_GUI"), 129u, 1428554834l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkImageSelect::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkImageSelect::move() {
    this->uGUIBase::move();
}

void uGUICaplinkImageSelect::updatePtr() {
}

void uGUICaplinkImageSelect::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkImageSelect::setup() {
    DDON_STUB("uGUICaplinkImageSelect::setup")
    /* stub */
}

u32 uGUICaplinkImageSelect::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUICaplinkImageSelect::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mMain.mIsSelectList) {
        const u32 index = getListIndex();
        if (index < static_cast<sGUIExt*>(sGUI::getInstance())->mCaplinkIcon.mLength) {
            setInputEvent(66u);
            if (msg != nullptr) {
                msg->changeSE = 4;
            }
            return 1;
        }
        setInputEvent(2u);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
        return 0;
    }
    if (mpButtonCtrl == nullptr || mpButtonCtrl->getCurrentPos() == 0) {
        setInputEvent(67u);
        if (msg != nullptr) {
            msg->changeSE = 4;
        }
    } else {
        return evCtrlCancel(msg);
    }
    return 1;
}

u32 uGUICaplinkImageSelect::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUICaplinkImageSelect::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr && msg->pSender != nullptr) {
        if (msg->pSender == mpListCtrl) {
            const s32 row_old = (mpListCtrl != nullptr) ? (mpListCtrl->getOldPos() / 3u) : 0;
            switch (msg->reason) {
            case nGUIExt::TRG_UP:
                if (row_old == 0) {
                    mMain.mIsSelectList = false;
                }
                break;
            case nGUIExt::TRG_DOWN:
                if (row_old == mpListCtrl->getRow() - 1) {
                    mMain.mIsSelectList = false;
                }
                break;
            default:
                break;
            }
        } else if (msg->pSender == mpButtonCtrl) {
            switch (msg->reason) {
            case nGUIExt::TRG_UP:
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentRow(mpListCtrl->getRow() - 1);
                }
                mMain.mIsSelectList = true;
                break;
            case nGUIExt::TRG_DOWN:
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentRow(0);
                }
                mMain.mIsSelectList = true;
                break;
            default:
                break;
            }
        }
    }
    setInputEvent(INPUTEVENT_ADJUST_CURSOR);
    return 0;
}

u32 uGUICaplinkImageSelect::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender != mpListCtrl) {
                if (msg->pSender != mpButtonCtrl) {
                    return 0;
                }
                mMain.mIsSelectList = false;
            } else {
                mMain.mIsSelectList = true;
            }
            adjustCursor();
            return evCtrlDecide(msg);
        }
    }
    return 0;
}

u32 uGUICaplinkImageSelect::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    setInputEvent(70u);
    return 1;
}

void uGUICaplinkImageSelect::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl) { mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpCancelCtrl) { mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpListCtrl) { mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpTabCtrl) { mpTabCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpButtonCtrl) { mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    mPointerPos = MtVector2::Zero;
    if (flow_id == 1) {
        setDraw(true);
        if (mpDecideCtrl) { mpDecideCtrl->setFocus(true); }
        if (mpCancelCtrl) { mpCancelCtrl->setFocus(true); }
        if (mpListCtrl) { mpListCtrl->setFocus(true); }
        if (mpTabCtrl) { mpTabCtrl->setFocus(true); }
        if (mpButtonCtrl) { mpButtonCtrl->setFocus(true); }
        if (mpDecideCtrl) { mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpCancelCtrl) { mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        setupTab();
    } else if (flow_id == 2) {
        setDraw(false);
        if (mpDecideCtrl) { mpDecideCtrl->setFocus(false); }
        if (mpCancelCtrl) { mpCancelCtrl->setFocus(false); }
        if (mpListCtrl) { mpListCtrl->setFocus(false); }
        if (mpTabCtrl) { mpTabCtrl->setFocus(false); }
        if (mpButtonCtrl) { mpButtonCtrl->setFocus(false); }
        setNextFunc(&uGUICaplinkImageSelect::updateExit);
    }
}

void uGUICaplinkImageSelect::updateMove() {
    if (mFlowId == FLOW_LIST) {
        if (mMain.mIsSelectList) {
            const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
            if (select < stMain::icon_num) {
                mPointerPos = getObjectScreenPos(mMain.mIcon[select].mpObjNullPointer, MtVector3::Zero);
            }
        }
        callPointer();
        mMain.mButton[0].update();
        mMain.mButton[1].update();
        mMain.mClose.update();
        mMain.mPreviewIcon.update();
        for (u32 i = 0; i < stMain::icon_num; i++) {
            mMain.mIcon[i].mProfIcon.update();
        }
    }
}

void uGUICaplinkImageSelect::updateExit() {
    end();
}

void uGUICaplinkImageSelect::setupTab() {
    u32 t0 = static_cast<sGUIExt*>(sGUI::getInstance())->mCaplinkIcon.mLength;
    mMain.mTabNum = (t0 / 9u) + (t0 != ((t0 / 9u) * 9u));
    mMain.mTab.setVisibleTabMax((t0 / 9u) + (t0 != ((t0 / 9u) * 9u)));
    if (mMain.mTabNum != 0) {
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->resetItemNum(static_cast<s32>(mMain.mTabNum), static_cast<const u32*>(nullptr), 0);
            mMain.mTab.setupMouseTouchList(static_cast<cControl*>(mpTabCtrl), -1);
            cHorizontalList* t1 = mpTabCtrl;
            if (t1 != nullptr) {
                t1->mCtrlF = t1->mCtrlF & 0xFFFFFFF7u;
                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t1->getCurrentPos()), true, true);
            } else {
                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
            }
            setupList();
        } else {
            mMain.mTab.setupMouseTouchList(static_cast<cControl*>(nullptr), -1);
            cHorizontalList* t1 = mpTabCtrl;
            if (t1 != nullptr) {
                t1->mCtrlF = t1->mCtrlF & 0xFFFFFFF7u;
                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t1->getCurrentPos()), true, true);
            } else {
                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
            }
            setupList();
        }
    } else {
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->setFocus(false);
        }
        setupList();
    }
}

void uGUICaplinkImageSelect::moveInput() {
    if (mFlowId != 1) {
        return;
    }
    mMain.mClose.execute();
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->execute();
    }
    if (mpButtonCtrl == nullptr) {
        return;
    }
    mpButtonCtrl->execute();
}

void uGUICaplinkImageSelect::moveEvent() {
    switch (getInputEvent()) {
    case 66:
        decideList();
        break;
    case 67:
        decideButton();
        break;
    case 68:
        eventCancel();
        setFlowId(2);
        break;
    case 69:
        eventAdjustCursor();
        break;
    case 70:
        eventAdjustTab();
        break;
    default:
        break;
    }
}

void uGUICaplinkImageSelect::adjustCursor() {
    mPointerPos = MtVector2::Zero;
    mMain.mButton[0].setFocus(false);
    mMain.mButton[1].setFocus(false);
    cGUIUtility::setVisible(mMain.mpInstAnimCursor, false);
    if (mpListCtrl != nullptr) {
        mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mMain.mIsSelectList) {
        if (mpListCtrl != nullptr) {
            mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
        if (select < stMain::icon_num) {
            stIcon& icon = mMain.mIcon[select];
            cGUIUtility::setPos(mMain.mpInstAnimCursor, cGUIUtility::getPos(icon.mpInstNull));
            cGUIUtility::setVisible(mMain.mpInstAnimCursor, true);
            mPointerPos = getObjectScreenPos(icon.mpObjNullPointer, MtVector3::Zero);
        }
    } else {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 select = mpButtonCtrl != nullptr ? mpButtonCtrl->getCurrentPos() : 0;
        if (select < 2) {
            mMain.mButton[select].setFocus(true);
        }
    }
}

void uGUICaplinkImageSelect::setupList() {
    const u32 page = mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0;
    const u32 offset = page * 9;
    for (u32 i = 0; i < 9; i++) {
        stIcon& icon = mMain.mIcon[i];
        const u32 index = offset + i;
        if (index < sCaplinkManager::getInstance()->mProfIconNum) {
            icon.mProfIcon.request(index);
        } else {
            icon.mProfIcon.setVisible(false);
        }
    }
    setupPreviewIcon();
    adjustCursor();
}

const MtDTI& uGUICaplinkImageSelect::getDTI() const {
    return uGUICaplinkImageSelect::DTI;
}

uGUICaplinkImageSelect::stMain::stMain() : mpInstAnimPreview(nullptr), mpInstAnimCursor(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpObjMsgPreview(nullptr) {
    mTabNum = 0;
    mIsSelectList = true;
}

