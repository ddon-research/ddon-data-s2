// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMail.h"
#include "Protocol/PacketData/Mail.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIMail::getDTI() const {
    return uGUIMail::DTI;
}

uGUIMail::uGUIMail() : uGUIsMenuBase(0u, false) {
    mProc = PROC_MAIN_INIT;
    memset(&mObj, 0, sizeof(mObj));
    memset(&mInst, 0, sizeof(mInst));
    mpGUIRes = nullptr;
    mpBtnCtrl = nullptr;
    mpTabCtrl = nullptr;
    mpCtrl = nullptr;
    mReqListUpdate = false;
    mReqDispUpdate = false;
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIMail"), 0u, false);
    setOpenSE(37u);
}

uGUIMail::~uGUIMail() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIMail::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIMail::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MAIL_GUI"), 129u, 1419397718l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_MAIL_BOX_GMD", 0u);
}

__attribute__((weak)) void uGUIMail::setup() {
    DDON_STUB("uGUIMail::setup")
    /* stub */
}

void uGUIMail::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMail::move() {
    this->uGUIsMenuBase::move();
}

__attribute__((weak)) MtVector4 uGUIMail::getDetailSetPosition() {
    DDON_STUB("uGUIMail::getDetailSetPosition")
    __builtin_unreachable();
}

f32 uGUIMail::getMailIconFrame(CMailInfo* pMailInfo) {
    bool t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isUnOpenedMail(pMailInfo);
    bool t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isUnGetItemMail(pMailInfo);
    if (t0) {
        if (!t1) {
            return 0.0f;
        } else {
            return 2.0f;
        }
    } else {
        if (!t1) {
            return 1.0f;
        } else {
            return 3.0f;
        }
    }
}

s32 uGUIMail::getSMenuCursorX() {
    return 0;
}

s32 uGUIMail::getSMenuCursorY() {
    s32 v0_1;
    if (mpTabCtrl == nullptr) {
        v0_1 = 0;
    } else {
        v0_1 = mpTabCtrl->getCurrentPos();
    }
    unsigned int v5_3;
    cMenuMail* v5_4;
    if (mTabData.elems[(static_cast<unsigned int>(v0_1) <= 2) ? static_cast<unsigned int>(v0_1) : 0u].mpMailListCtrl != nullptr) {
        if (mTabData.elems[(static_cast<unsigned int>(v0_1) <= 2) ? static_cast<unsigned int>(v0_1) : 0u].mpMailListCtrl->mCurrentPos != 0) {
            if (mTabData.elems[(static_cast<unsigned int>(v0_1) <= 2) ? static_cast<unsigned int>(v0_1) : 0u].mScrollList.mpVCtrl == nullptr) {
                v5_3 = 3;
            } else {
                v5_3 = mTabData.elems[(static_cast<unsigned int>(v0_1) <= 2) ? static_cast<unsigned int>(v0_1) : 0u].mScrollList.mpVCtrl->getCurrentPos() + 3;
            }
            v5_4 = &(sMenu::mpInstance)->mMenuMail;
            return v5_4->getConvertCursorIdx(static_cast<s32>(v5_3));
        }
    }
    if (!(&mBtn)->isFocus()) {
        if (!mReceiveBtn.mIsFocus) {
            return uGUIBase::DISABLE_IDX;
        } else {
            v5_3 = 1;
            v5_4 = &(sMenu::mpInstance)->mMenuMail;
            return v5_4->getConvertCursorIdx(static_cast<s32>(v5_3));
        }
    } else {
        if (v0_1 != 0) {
            if (v0_1 != 1) {
                if (v0_1 != 2) {
                    return uGUIBase::DISABLE_IDX;
                }
            } else {
                v5_3 = 0;
                v5_4 = &(sMenu::mpInstance)->mMenuMail;
                return v5_4->getConvertCursorIdx(static_cast<s32>(v5_3));
            }
        }
    }
    v5_3 = 2;
    v5_4 = &(sMenu::mpInstance)->mMenuMail;
    return v5_4->getConvertCursorIdx(static_cast<s32>(v5_3));
}

s32 uGUIMail::getSMenuTab() {
    if (mpTabCtrl != nullptr) {
        return mpTabCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

__attribute__((weak)) void uGUIMail::setupListInfo() {
    DDON_STUB("uGUIMail::setupListInfo")
    /* stub */
}

__attribute__((weak)) void uGUIMail::initScrollList(uGUIMail::cTabData* pTabData) {
    DDON_STUB("uGUIMail::initScrollList")
    /* stub */
}

__attribute__((weak)) void uGUIMail::updateScrollList(uGUIMail::cTabData* pTabData, bool oldPosUse) {
    DDON_STUB("uGUIMail::updateScrollList")
    /* stub */
}

void uGUIMail::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pListItem == nullptr) {
        return;
    }
    if (pDispItem == nullptr) {
        return;
    }
    if (pDispItem->mpInstBase != nullptr) {
        if (mInst.null_list != nullptr) {
            pDispItem->mpInstBase->setPositionY(pListItem->mTopPos + mInst.null_list->mPosition.y);
        } else {
            pDispItem->mpInstBase->setPositionY(0.0f + pListItem->mTopPos);
        }
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    if (pdisp->mpMailData == nullptr) {
        return;
    }
    cScrollItemList* pinfo = static_cast<cScrollItemList*>(pListItem);
    mTabData.elems[(static_cast<unsigned int>(pdisp->mTabType) <= 2) ? pdisp->mTabType : TAB_UNREAD].setData(pdisp->mpMailData, pinfo->mIndex);
}

void uGUIMail::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

bool uGUIMail::evScrollMsgEvent(cControl::Message* msg) {
    if (static_cast<unsigned int>(msg->reason - 37) <= 1) {
        s32 v0_0;
        if (mpTabCtrl == nullptr) {
            v0_0 = 0;
        } else {
            v0_0 = mpTabCtrl->getCurrentPos();
        }
        if (mTabData.elems[(static_cast<unsigned int>(v0_0) <= 2) ? static_cast<unsigned int>(v0_0) : 0u].mpMailListCtrl != nullptr) {
            if (mTabData.elems[(static_cast<unsigned int>(v0_0) <= 2) ? static_cast<unsigned int>(v0_0) : 0u].mpMailListCtrl->mCurrentPos == 0) {
                mTabData.elems[(static_cast<unsigned int>(v0_0) <= 2) ? static_cast<unsigned int>(v0_0) : 0u].mpMailListCtrl->setCurrentPos(1, false);
            }
        }
    }
    return true;
}

void uGUIMail::updateInit() {
    setCurrentTab(0);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMail::updateWait);
}

__attribute__((weak)) void uGUIMail::updateWait() {
    DDON_STUB("uGUIMail::updateWait")
    /* stub */
}

void uGUIMail::updateExit() {
    end();
}

__attribute__((weak)) void uGUIMail::moveInput() {
    DDON_STUB("uGUIMail::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIMail::moveEvent() {
    DDON_STUB("uGUIMail::moveEvent")
    /* stub */
}

void uGUIMail::setCurrentTab(s32 tabNo) {
    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(tabNo), true, true);
    if (tabNo == 2) {
        mBtn.setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u));
        if (tabNo != 0) {
            mTabData.elems[0].mScrollList.setFocus(false);
            if (tabNo == 1) {
                updateScrollList(&mTabData.elems[1], false);
            } else {
                mTabData.elems[1].mScrollList.setFocus(false);
            }
        } else {
            updateScrollList(&mTabData.elems[0], false);
            mTabData.elems[1].mScrollList.setFocus(false);
        }
        updateScrollList(&mTabData.elems[2], false);
    } else {
        if (tabNo == 1) {
            mBtn.setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u));
            mTabData.elems[0].mScrollList.setFocus(false);
            updateScrollList(&mTabData.elems[1], false);
        } else {
            if (tabNo != 0) {
                mTabData.elems[0].mScrollList.setFocus(false);
            } else {
                sMenu::getInstance()->mMenuMail.createSortList();
                mBtn.setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 21u));
                updateScrollList(&mTabData.elems[0], false);
            }
            mTabData.elems[1].mScrollList.setFocus(false);
        }
        mTabData.elems[2].mScrollList.setFocus(false);
    }
    if (mTabData.elems[(static_cast<unsigned int>(tabNo) <= 2) ? static_cast<unsigned int>(tabNo) : 0u].mpMailListCtrl != nullptr) {
        mTabData.elems[(static_cast<unsigned int>(tabNo) <= 2) ? static_cast<unsigned int>(tabNo) : 0u].mpMailListCtrl->setCurrentPos(0, false);
    }
    if (mpBtnCtrl == nullptr) {
        setBtnCursor(0);
    } else {
        setBtnCursor(mpBtnCtrl->getCurrentPos());
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpTabCtrl == nullptr) {
        mTabData.elems[0].mScrollList.clearCursorFocus();
    } else {
        mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mScrollList.clearCursorFocus();
    }
    if (mpTabCtrl == nullptr) {
        mTabData.elems[0].mScrollList.setEnableKey(false);
    } else {
        mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mScrollList.setEnableKey(false);
    }
}

void uGUIMail::setControlPoint(s32 point) {
    if (point == 1) {
        if (mpBtnCtrl != nullptr) {
            mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
        }
        (&mBtn)->setFocus(false);
        mReceiveBtn.uGUIBase::cReferenceUIIconButton::setFocus(false);
        mReceiveBtn.setSelected(false);
        if (mpTabCtrl != nullptr) {
            mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mScrollList.setEnableKey(true);
        } else {
            mTabData.elems[0].mScrollList.setEnableKey(true);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    } else {
        if (point == 0) {
            if (mpBtnCtrl != nullptr) {
                setBtnCursor(mpBtnCtrl->getCurrentPos());
            } else {
                setBtnCursor(0);
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpTabCtrl != nullptr) {
                mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mScrollList.clearCursorFocus();
            } else {
                mTabData.elems[0].mScrollList.clearCursorFocus();
            }
            if (mpTabCtrl != nullptr) {
                mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mScrollList.setEnableKey(false);
            } else {
                mTabData.elems[0].mScrollList.setEnableKey(false);
            }
        }
    }
}

__attribute__((weak)) void uGUIMail::setBtnCursor(s32 point) {
    (&mBtn)->setFocus(false);
    mReceiveBtn.uGUIBase::cReferenceUIIconButton::setFocus(false);
    mReceiveBtn.setSelected(false);
    if (point == 1) {
        (&mBtn)->setFocus(true);
        static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    } else {
        if (point == 0) {
            mReceiveBtn.uGUIBase::cReferenceUIIconButton::setFocus(true);
            mReceiveBtn.setSelected(true);
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->setPointerGuideMsg(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 23u), 0u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
        }
    }
}

u32 uGUIMail::evCtrlDecide(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMail.mMenuRno[0] == 4) {
        setInputEvent(4u);
    } else {
        msg->changeSE = 0;
    }
    return 0;
}

u32 uGUIMail::evCtrlCancel(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMail.mMenuRno[0] == 4) {
        if (mpTabCtrl != nullptr) {
            if (mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mpMailListCtrl != nullptr) {
                if (mTabData.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 2) ? mpTabCtrl->getCurrentPos() : 0)].mpMailListCtrl->mCurrentPos == 1) {
                    setInputEvent(67u);
                } else {
                    setInputEvent(5u);
                }
            } else {
                setInputEvent(5u);
            }
        } else {
            if (mTabData.elems[0].mpMailListCtrl != nullptr) {
                if (mTabData.elems[0].mpMailListCtrl->mCurrentPos == 1) {
                    setInputEvent(67u);
                } else {
                    setInputEvent(5u);
                }
            } else {
                setInputEvent(5u);
            }
        }
    }
    return 0;
}

u32 uGUIMail::evCtrlStart(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMail.mMenuRno[0] == 4) {
        setInputEvent(5u);
    }
    return 0;
}

u32 uGUIMail::evCtrlChkout(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMail.mMenuRno[0] == 4) {
        setInputEvent(6u);
    }
    return 0;
}

u32 uGUIMail::evCtrlTopbtn(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMail.mMenuRno[0] == 4) {
        if (mpTabCtrl != nullptr) {
            if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos() - 1) <= 1) {
                setInputEvent(7u);
            }
        }
    }
    return 0;
}

u32 uGUIMail::evCtrlAdjCursor(cControl::Message* msg) {
    setInputEvent(INPUTEVENT_ADJUST_CURSOR);
    cTabData* NowTabData = &mTabData[mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0];
    if (NowTabData->mpMailListCtrl != nullptr && NowTabData->mpMailListCtrl->getCurrentPos() == V_CURSOR_LIST) {
        switch (msg->reason) {
            case nGUIExt::TRG_UP:
                NowTabData->mScrollList.setCurrentPos(NowTabData->mScrollList.length() - 1);
                break;
            case nGUIExt::TRG_DOWN:
                NowTabData->mScrollList.setCurrentPos(0);
                break;
        }
    }
    return 0;
}

u32 uGUIMail::evCtrlAdjTab(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMail::evCtrlAdjBtn(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMail::evCtrlBtnClick(cControl::Message* msg) {
    s32 v0_0;
    if (mpTabCtrl == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mpTabCtrl->getCurrentPos();
    }
    if (mTabData.elems[(static_cast<unsigned int>(v0_0) <= 2) ? static_cast<unsigned int>(v0_0) : 0u].mpMailListCtrl != nullptr) {
        if (mTabData.elems[(static_cast<unsigned int>(v0_0) <= 2) ? static_cast<unsigned int>(v0_0) : 0u].mpMailListCtrl->mCurrentPos != 0) {
            mTabData.elems[(static_cast<unsigned int>(v0_0) <= 2) ? static_cast<unsigned int>(v0_0) : 0u].mpMailListCtrl->setCurrentPos(0, false);
            if (sMenu::getInstance()->mMenuMail.mMenuRno[0] != 4) {
                msg->changeSE = 0;
                return 0;
            } else {
                setInputEvent(4u);
                return 0;
            }
        }
    }
    if (sMenu::getInstance()->mMenuMail.mMenuRno[0] != 4) {
        msg->changeSE = 0;
        return 0;
    }
    setInputEvent(4u);
    return 0;
}

MtObject* uGUIMail::MyDTI::newInstance() const {
    return new (16u) uGUIMail;
}

const MtDTI& uGUIMail::cTabData::getDTI() const {
    return uGUIMail::cTabData::DTI;
}

void uGUIMail::cTabData::init(uGUIMail* pOwner, uGUIMail::MAIL_TAB tabType) {
    mpOwner = pOwner;
    mTabType = tabType;
    mpOwner->setListInfoTab(this);
    mpOwner->initScrollList(this);
    mpOwner->deleteControl(mpMailListCtrl);
    mpMailListCtrl = mpOwner->createControl<uGUIBase::cVerticalList>(2, nullptr, 2);
    if (mpMailListCtrl != nullptr) {
        mpMailListCtrl->setMessageEvent(&uGUIMail::evCtrlAdjCursor, nGUIExt::TRG_UP, nullptr);
        mpMailListCtrl->setMessageEvent(&uGUIMail::evCtrlAdjCursor, nGUIExt::TRG_DOWN, nullptr);
        mpMailListCtrl->setTrgLoop(true);
        mpMailListCtrl->setFocus(true);
        mpMailListCtrl->setUsePresetSE(true);
    }
}

__attribute__((weak)) void uGUIMail::cTabData::setData(uGUIMail::cMailData* pMailData, u32 cursorIndex) {
    DDON_STUB("uGUIMail::cTabData::setData")
    /* stub */
}

MtObject* uGUIMail::cTabData::MyDTI::newInstance() const {
    return new (16u) uGUIMail::cTabData;
}

const MtDTI& uGUIMail::cMailData::getDTI() const {
    return uGUIMail::cMailData::DTI;
}

MtObject* uGUIMail::cMailData::MyDTI::newInstance() const {
    return new (16u) uGUIMail::cMailData;
}

const MtDTI& uGUIMail::cScrollDispList::getDTI() const {
    return uGUIMail::cScrollDispList::DTI;
}

MtObject* uGUIMail::cScrollDispList::MyDTI::newInstance() const {
    return new (16u) uGUIMail::cScrollDispList;
}

const MtDTI& uGUIMail::cScrollItemList::getDTI() const {
    return uGUIMail::cScrollItemList::DTI;
}

MtObject* uGUIMail::cScrollItemList::MyDTI::newInstance() const {
    return new (16u) uGUIMail::cScrollItemList;
}

inline uGUIMail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMail::MyDTI uGUIMail::DTI("uGUIMail", &::uGUIsMenuBase::DTI, 14256ul, 0u, 0u);

inline uGUIMail::cMailData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMail::cMailData::MyDTI uGUIMail::cMailData::DTI("uGUIMail::cMailData", &::MtObject::DTI, 40ul, 0u, 0u);

inline uGUIMail::cTabData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMail::cTabData::MyDTI uGUIMail::cTabData::DTI("uGUIMail::cTabData", &::MtObject::DTI, 2176ul, 0u, 0u);

inline uGUIMail::cScrollDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMail::cScrollDispList::MyDTI uGUIMail::cScrollDispList::DTI("uGUIMail::cScrollDispList", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUIMail::cScrollItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMail::cScrollItemList::MyDTI uGUIMail::cScrollItemList::DTI("uGUIMail::cScrollItemList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

