// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMailCreate.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIMailCreate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMailCreate::MyDTI uGUIMailCreate::DTI("uGUIMailCreate", &::uGUIsMenuBase::DTI, 5728ul, 0u, 0u);

MtObject* uGUIMailCreate::MyDTI::newInstance() const {
    return new (16u) uGUIMailCreate;
}

uGUIMailCreate::uGUIMailCreate() : uGUIsMenuBase(0u, false) {
    mProc = PROC_MAIN;
    mpAddressCtrl = nullptr;
    mpVCtrl = nullptr;
    mpCtrl = nullptr;
    mpGUIRes = nullptr;
    memset(&mInst, 0, sizeof(mInst));
    memset(&mObj, 0, sizeof(mObj));
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(10u, 2u);
    setArcTag(rArchiveListArray::convTagId("uGUIMail"), 0u, false);
}

uGUIMailCreate::~uGUIMailCreate() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIMailCreate::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIMailCreate::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MAIL_GUI"), 129u, 1419397718l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_MAIL_BOX_GMD", 0u);
}

void uGUIMailCreate::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    setFlowAndInit(5u, false);
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(4u, false)), true);
    mInst.Null = static_cast<cGUIInstNull*>(getInstance(4u, false));
    mInst.Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
    mCloseBtn.setup(static_cast<uGUIBase*>(this), getInstance(50u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUIMailCreate::evCtrlEnd));
    cGUIInstance* t0 = getInstance(58u, false);
    if (t0 != nullptr) {
        t0->setVisible(false);
    }
    mInst.mainActiveBar = static_cast<cGUIInstAnimation*>(getInstance(3u, false));
    mInst.addressActiveBar = static_cast<cGUIInstAnimation*>(getInstance(21u, false));
    setFocusForActiveBar(mIsWindowActive);
    initMailCreate();
    initMailToList();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMailCreate::updateInit);
}

u32 uGUIMailCreate::evCtrlEnd(cControl::Message* msg) {
    if (mProc != 2) {
        if (mProc == 0) {
            if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                setInputEvent(5u);
            }
        }
    } else {
        setInputEvent(5u);
    }
    return 0;
}

__attribute__((weak)) void uGUIMailCreate::initMailCreate() {
    DDON_STUB("uGUIMailCreate::initMailCreate")
    /* stub */
}

__attribute__((weak)) void uGUIMailCreate::initMailToList() {
    DDON_STUB("uGUIMailCreate::initMailToList")
    /* stub */
}

void uGUIMailCreate::kill() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIMailCreate::move() {
    this->uGUIsMenuBase::move();
}

bool uGUIMailCreate::isInputMailContent() {
    if (mTextBox.isRegister()) {
        return (*mTextBox.mMsg.ptr()) != 0;
    } else {
        return false;
    }
}

MT_CTSTR uGUIMailCreate::getMailContent() {
    if (mTextBox.isRegister()) {
        if ((*mTextBox.mMsg.ptr()) != 0) {
            return mTextBox.mMsg.ptr();
        }
    }
    return "";
}

u32 uGUIMailCreate::evCtrlCancel(cControl::Message* msg) {
    if (mProc == 0) {
        if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
            setInputEvent(5u);
        }
    }
    return 0;
}

u32 uGUIMailCreate::evCtrlDecide(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos != 1) {
            if (mProc == 2) {
                setInputEvent(66u);
            } else {
                if (mProc == 0) {
                    if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                        setInputEvent(4u);
                    }
                }
            }
        } else {
            setInputEvent(66u);
        }
    } else {
        if (mProc == 2) {
            setInputEvent(66u);
        } else {
            if (mProc == 0) {
                if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                    setInputEvent(4u);
                }
            }
        }
    }
    return 0;
}

u32 uGUIMailCreate::evCtrlStart(cControl::Message* msg) {
    if (mProc != 2) {
        if (mProc == 0) {
            if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                if (sMenu::getInstance()->mMenuMailCreate.mList.mLength != 0) {
                    setInputEvent(70u);
                }
            }
        }
    } else {
        setInputEvent(70u);
    }
    return 0;
}

u32 uGUIMailCreate::evCtrlClickWindow(cControl::Message* msg) {
    if (mProc == 2) {
        if (msg->click_vol == 0) {
            setInputEvent(70u);
        }
    } else {
        if (mProc == 0) {
            if (msg->click_vol == 1) {
                if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                    if (sMenu::getInstance()->mMenuMailCreate.mList.mLength != 0) {
                        setInputEvent(70u);
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIMailCreate::evCtrlAdjCursor(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIMailCreate::evCtrlClick(cControl::Message* msg) {
    if (mProc == 2) {
        setInputEvent(71u);
    } else {
        if (mProc == 0) {
            if (mpVCtrl != nullptr) {
                if (mpVCtrl->mCurrentPos == 1) {
                    setInputEvent(66u);
                } else {
                    if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                        setInputEvent(4u);
                    }
                }
            } else {
                if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
                    setInputEvent(4u);
                }
            }
        }
    }
    return 0;
}

u32 uGUIMailCreate::evCtrlAdjCursorToList(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMailCreate::evCtrlClickToList(cControl::Message* msg) {
    // Approximate from the ELF
    u32 t0 = mProc;
    if (t0 == 2) {
        cVerticalList* t1 = mpAddressCtrl;
        if (t1 != nullptr) {
            s32 t2 = t1->getCurrentPos();
            s32 t3 = t1->mOldPos;
            if (t2 == t3) {
                msg->changeSE = 4;
                cVerticalList* t4 = mpVCtrl;
                if (t4 != nullptr) {
                    s32 t5 = t4->mCurrentPos;
                }
                setInputEvent(66u);
                return 0;
            } else {
                setInputEvent(69u);
                return 0;
            }
        } else {
            msg->changeSE = 4;
            cVerticalList* t4 = mpVCtrl;
            if (t4 != nullptr) {
                s32 t5 = t4->mCurrentPos;
            }
            setInputEvent(66u);
            return 0;
        }
    } else {
        if (t0 == 0) {
            setInputEvent(72u);
        }
        return 0;
    }
}

void uGUIMailCreate::setFocusForActiveBar(bool IsActive) {
    if (mInst.mainActiveBar != nullptr) {
        if (mInst.addressActiveBar != nullptr) {
            if (mProc == 2) {
                mInst.mainActiveBar->setVisible(false);
                mInst.addressActiveBar->setVisible(IsActive);
            } else {
                mInst.mainActiveBar->setVisible(IsActive);
                mInst.addressActiveBar->setVisible(false);
            }
        } else {
            this->uGUIBase::setFocusForActiveBar(IsActive);
        }
    } else {
        this->uGUIBase::setFocusForActiveBar(IsActive);
    }
}

void uGUIMailCreate::updateInit() {
    evAdjCursor();
    updateAddressList();
    setAddressList();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMailCreate::updateWait);
}

void uGUIMailCreate::evAdjCursor() {
    mIconBtn.uGUIBase::cReferenceUIIconButton::setFocus(false);
    mBtnSend.uGUIBase::cReferenceUIButton::setFocus(false);
    mTextBox.uGUIBase::cReferenceUITextBox::setFocus(false);
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->getCurrentPos() != 2) {
            if (mpVCtrl->getCurrentPos() == 1) {
                mTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
            } else {
                if (mpVCtrl->getCurrentPos() == 0) {
                    mIconBtn.uGUIBase::cReferenceUIIconButton::setFocus(true);
                }
            }
        } else {
            mBtnSend.uGUIBase::cReferenceUIButton::setFocus(true);
        }
    } else {
        mIconBtn.uGUIBase::cReferenceUIIconButton::setFocus(true);
    }
}

void uGUIMailCreate::updateAddressList() {
    CommunityCharacterBaseInfoVec& List = sMenu::getInstance()->getMenuMailCreate()->getAddressList();
    u32 num = List.length();
    if (mpAddressCtrl != nullptr) {
        mpAddressCtrl->clearMouseTouchList();
    }
    for (u32 i = 0; i < 10; i++) {
        stListInstData* p = &mListData[i];
        if (i < num) {
            CDataCommunityCharacterBaseInfo* pInfo = List[i];
            if (pInfo != nullptr) {
                MtString charName;
                cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, pInfo->m_CharacterName.m_wstrFirstName.ptr(), pInfo->m_CharacterName.m_wstrLastName.ptr(), nullptr);
                p->mName = charName.ptr();
            }
            p->mInst.setVisible(true);
            if (mpAddressCtrl != nullptr) {
                mpAddressCtrl->addMouseTouchList(p->mInst.getInsDupli(), p->mpObj_mouseover, i, nullptr, 1, 1, -1);
            }
        } else {
            p->mInst.setVisible(false);
        }
    }
    MtStringEx<16> numStr;
    numStr.format("%d", List.length());
    setObjectMessage(mObj.msg_footer_num, numStr, 0, false);
    resetItemNum(mpAddressCtrl, num, -1);
}

void uGUIMailCreate::setAddressList() {
    MtStringEx<128> addressStr;
    const u32 ADDRESS_STR_MAX = 32;
    
    CommunityCharacterBaseInfoVec& list = sMenu::getInstance()->mMenuMailCreate.mList;
    for (u32 i = 0; i < list.length(); i++) {
        CCommunityCharacterBaseInfo* pInfo = list[i];
        if (pInfo == nullptr) {
            continue;
        }
        MtString charName;
        cGUIUtility::makeCharName(
            charName,
            nGUIExt::NAME_TYPE_FULL_FULL,
            pInfo->m_CharacterName.m_wstrFirstName.ptr(),
            pInfo->m_CharacterName.m_wstrLastName.ptr(),
            nullptr);
    
        if (i != 0) {
            addressStr.concat(",");
        }
        addressStr.concat(charName.ptr());
    
        if (addressStr.length() > ADDRESS_STR_MAX + 1) {
            break;
        }
    }
    
    MtString setStr;
    cGUIUtility::TruncateStr(setStr, addressStr.ptr(), ADDRESS_STR_MAX, 2, '-');
    
    setObjectMessage(mObj.msg_address, setStr.ptr(), 0, false);
}

void uGUIMailCreate::updateWait() {
    mCloseBtn.update();
    mIconBtn.update();
    mTextBox.update();
    for (u32 i = 0; i < sMenu::getInstance()->mMenuMailCreate.getMenuNum(); i++) {
        const nMenu::MENU_PARTS& parts = sMenu::getInstance()->mMenuMailCreate.getMenuParts(i);
        s32 menuId = sMenu::getInstance()->mMenuMailCreate.getMenuId(i);
        if (menuId == cMenuMailCreate::MENU_SEND) {
            mBtnSend.setEnable(!sMenu::getInstance()->isMaskMenu(parts));
            mBtnSend.update();
        }
    }
    switch (mProc) {
    case PROC_MAIN:
        if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == cMenuMailCreate::RNO_TO_LIST) {
            mProc = PROC_TO_LIST;
            mIconBtn.setFocus(false);
            mBtnSend.setFocus(false);
            mTextBox.setFocus(false);
        }
        break;
    case PROC_TO_LIST:
        if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] != cMenuMailCreate::RNO_TO_LIST) {
            mProc = PROC_MAIN;
            updateAddressList();
            setAddressList();
            evAdjCursor();
            if (sMenu::getInstance()->mMenuMailCreate.mList.length() != 0) {
                mBtnGuide.setVisible(true);
            }
        }
        break;
    case PROC_ERASE:
        mCursor.setCtrlPos(mpAddressCtrl ? mpAddressCtrl->getCurrentPos() : 0, false);
        mCursor.update();
        break;
    }
    updateDisp();
}

void uGUIMailCreate::updateExit() {
    end();
}

void uGUIMailCreate::moveInput() {
    if (sMenu::getInstance()->mMenuMailCreate.mMenuRno[0] == 1) {
        mCloseBtn.execute();
        mTextBox.execute();
        cVerticalList* v2_4;
        if (mProc == 0) {
            cVerticalList* v0_4 = mpVCtrl;
            if (v0_4 != nullptr) {
                v0_4->mCtrlF = v0_4->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpAddressCtrl != nullptr) {
                mpAddressCtrl->mCtrlF = mpAddressCtrl->mCtrlF | 8u;
            }
            v2_4 = v0_4;
        } else {
            if (mProc == 2) {
                cVerticalList* v1_4 = mpVCtrl;
                if (v1_4 != nullptr) {
                    v1_4->mCtrlF = v1_4->mCtrlF | 8u;
                }
                if (mpAddressCtrl != nullptr) {
                    mpAddressCtrl->mCtrlF = mpAddressCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                v2_4 = v1_4;
            } else {
                v2_4 = mpVCtrl;
            }
        }
        if (v2_4 != nullptr) {
            v2_4->execute();
        }
        if (mpAddressCtrl != nullptr) {
            mpAddressCtrl->execute();
        }
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
            return;
        }
    }
}

void uGUIMailCreate::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() == 5) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMailCreate::updateExit);
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                if (mProc == 2) {
                    if (mpAddressCtrl != nullptr) {
                        (sMenu::mpInstance)->mMenuMailCreate.cMenuMailCreate::eraseList(static_cast<u32>(mpAddressCtrl->getCurrentPos()));
                        updateAddressList();
                        setAddressList();
                        if (sMenu::getInstance()->mMenuMailCreate.mList.mLength == 0) {
                            evStart();
                        }
                    } else {
                        (sMenu::mpInstance)->mMenuMailCreate.cMenuMailCreate::eraseList(0u);
                        updateAddressList();
                        setAddressList();
                        if (sMenu::getInstance()->mMenuMailCreate.mList.mLength == 0) {
                            evStart();
                        }
                    }
                } else {
                    if (mProc == 0) {
                        if (mpVCtrl != nullptr) {
                            if (mpVCtrl->mCurrentPos == 1) {
                                mTextBox.wakeupKeyboard();
                            }
                        }
                    }
                }
                break;
            }
            case 1:
            {
                evAdjCursor();
                break;
            }
            case 4:
            {
                evStart();
                break;
            }
            case 5:
            {
                evStart();
                evAdjCursor();
                if (mProc == 2) {
                    if (mpAddressCtrl != nullptr) {
                        (sMenu::mpInstance)->mMenuMailCreate.cMenuMailCreate::eraseList(static_cast<u32>(mpAddressCtrl->getCurrentPos()));
                        updateAddressList();
                        setAddressList();
                        if (sMenu::getInstance()->mMenuMailCreate.mList.mLength == 0) {
                            evStart();
                        }
                    } else {
                        (sMenu::mpInstance)->mMenuMailCreate.cMenuMailCreate::eraseList(0u);
                        updateAddressList();
                        setAddressList();
                        if (sMenu::getInstance()->mMenuMailCreate.mList.mLength == 0) {
                            evStart();
                        }
                    }
                } else {
                    if (mProc == 0) {
                        if (mpVCtrl != nullptr) {
                            if (mpVCtrl->mCurrentPos == 1) {
                                mTextBox.wakeupKeyboard();
                            }
                        }
                    }
                }
                break;
            }
            case 6:
            {
                evStart();
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void uGUIMailCreate::evStart() {
    if (mProc == 2) {
        mProc = 0;
        if (mCursor.mpInstance != nullptr) {
            mCursor.mpInstance->setVisible(false);
        }
        mBtnGuideAddressList.setVisible(false);
        if (sMenu::getInstance()->mMenuMailCreate.mList.mLength != 0) {
            mBtnGuide.setVisible(true);
        }
    } else {
        if (mProc == 0) {
            mProc = 2;
            if (mCursor.mpInstance != nullptr) {
                mCursor.mpInstance->setVisible(true);
            }
            mBtnGuideAddressList.setVisible(true);
            mBtnGuide.setVisible(false);
        }
    }
    setFocusForActiveBar(true);
}

s32 uGUIMailCreate::getSMenuCursorY() {
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->getCurrentPos() != 2) {
            if (mpVCtrl->getCurrentPos() == 1) {
                return (sMenu::mpInstance)->mMenuMailCreate.cMenuBase::getConvertCursorIdx(1);
            } else {
                if (mpVCtrl->getCurrentPos() == 0) {
                    return (sMenu::mpInstance)->mMenuMailCreate.cMenuBase::getConvertCursorIdx(0);
                } else {
                    return uGUIBase::DISABLE_IDX;
                }
            }
        } else {
            return (sMenu::mpInstance)->mMenuMailCreate.cMenuBase::getConvertCursorIdx(2);
        }
    } else {
        return (sMenu::mpInstance)->mMenuMailCreate.cMenuBase::getConvertCursorIdx(0);
    }
}

const MtDTI& uGUIMailCreate::getDTI() const {
    return uGUIMailCreate::DTI;
}

