// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIEntryBoard.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuEntryBoard.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIEntryBoard::getDTI() const {
    return uGUIEntryBoard::DTI;
}

uGUIEntryBoard::uGUIEntryBoard() : uGUIsMenuBase(0u, false) {
    for (u32 i = 0; i < PTS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    mpInfoUnit = nullptr;
    memset(&mDataInst, 0, sizeof(mDataInst));
    memset(&mDataObj, 0, sizeof(mDataObj));
    mpGUIRes = nullptr;
    mProc = PR_TEST;
    mDataArray.setAutoDelete(true);
    mpButtonCtrl = nullptr;
    mpButtonOtherCtrl = nullptr;
    mpWindowCtrl = nullptr;
    mpVCtrl = nullptr;
    mpHCtrl = nullptr;
    mpPageCtrl = nullptr;
    mIsTopBtn = false;
    mIsFirst = true;
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIEntryBoard"), 0, false);
}

uGUIEntryBoard::~uGUIEntryBoard() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpInfoUnit == nullptr) {
        return;
    }
    mpInfoUnit->kill();
    mpInfoUnit = nullptr;
}

bool uGUIEntryBoard::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_GUI"), 129u, 1431672609l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

__attribute__((weak)) void uGUIEntryBoard::setup() {
    DDON_STUB("uGUIEntryBoard::setup")
    /* stub */
}

void uGUIEntryBoard::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIEntryBoard::isItemEnable(u32 index) {
    if (index < mDataArray.mLength) {
        return static_cast<cData*>(mDataArray.getBuffer()[static_cast<int>(index)])->mIsEnable;
    } else {
        return false;
    }
}

void uGUIEntryBoard::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoard::updateWait);
}

__attribute__((weak)) void uGUIEntryBoard::updateWait() {
    DDON_STUB("uGUIEntryBoard::updateWait")
    /* stub */
}

s32 uGUIEntryBoard::getSMenuCursorX() {
    return mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() : DISABLE_IDX;
}

s32 uGUIEntryBoard::getSMenuCursorY() {
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mpVCtrl->getCurrentPos() == (mpVCtrl->getItemNum() - 1)) {
                if (mpHCtrl->mCurrentPos != 0) {
                    return (sMenu::mpInstance)->mMenuEntryBoardItemList.cMenuBase::getConvertCursorIdx(8);
                } else {
                    return (sMenu::mpInstance)->mMenuEntryBoardItemList.cMenuBase::getConvertCursorIdx(7);
                }
            } else {
                return (sMenu::mpInstance)->mMenuEntryBoardItemList.cMenuBase::getConvertCursorIdx(mpVCtrl->getCurrentPos());
            }
        } else {
            return uGUIBase::DISABLE_IDX;
        }
    } else {
        return uGUIBase::DISABLE_IDX;
    }
}

__attribute__((weak)) void uGUIEntryBoard::moveInput() {
    DDON_STUB("uGUIEntryBoard::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoard::moveEvent() {
    DDON_STUB("uGUIEntryBoard::moveEvent")
    /* stub */
}

__attribute__((weak)) bool uGUIEntryBoard::isValidIRItem(const CEntryItem& item) {
    DDON_STUB("uGUIEntryBoard::isValidIRItem")
    return {};
}

u32 uGUIEntryBoard::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlCursor(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlTopBtn(cControl::Message* msg) {
    mIsTopBtn = true;
    setInputEvent(68u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlClick(cControl::Message* msg) {
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31208)) == 0) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31216)) != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31216)) + 2776)) != 2) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31216)) + 2776)) == 1) {
                    setInputEvent(69u);
                } else {
                    setInputEvent(4u);
                }
            }
        } else {
            setInputEvent(4u);
        }
    } else {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31208)) + 2776)) != 2) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31208)) + 2776)) == 1) {
                setInputEvent(69u);
            } else {
                setInputEvent(4u);
            }
        }
    }
    return 0;
}

u32 uGUIEntryBoard::evCtrlClickSelect(cControl::Message* msg) {
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31208)) == 0) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31216)) != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31216)) + 2776)) != 2) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31216)) + 2776)) == 1) {
                    setInputEvent(69u);
                } else {
                    setInputEvent(70u);
                }
            }
        } else {
            setInputEvent(70u);
        }
    } else {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31208)) + 2776)) != 2) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sMenu::getInstance()) + 31208)) + 2776)) == 1) {
                setInputEvent(69u);
            } else {
                setInputEvent(70u);
            }
        }
    }
    return 0;
}

u32 uGUIEntryBoard::evCtrlPageMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlBtnClick(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        mpVCtrl->setCurrentPos(mpVCtrl->getItemNum() - 1, false);
    }
    uGUIBase* v1_0;
    if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu != nullptr) {
        v1_0 = sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu;
    } else {
        if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI != nullptr) {
            v1_0 = sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI;
        } else {
            goto region_a77c35;
        }
    }
    uGUIEntryBoardInfo::PR v2_0;
    v2_0 = static_cast<uGUIEntryBoardInfo*>(v1_0)->getProc();
    if (v2_0 == uGUIEntryBoardInfo::PR_POPUP) {
        return 0;
    }
    if (v2_0 == uGUIEntryBoardInfo::PR_SELECT) {
        setInputEvent(69u);
        return 0;
    }
    region_a77c35:;
    if (msg->click_vol == 0) {
        return 0;
    }
    setInputEvent(4u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlWindowClick(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu == nullptr) {
        if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI) + 2776)) == 1) {
                setInputEvent(69u);
            }
        }
    } else {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu) + 2776)) == 1) {
            setInputEvent(69u);
        }
    }
    return 0;
}

inline uGUIEntryBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoard::MyDTI uGUIEntryBoard::DTI("uGUIEntryBoard", &::uGUIsMenuBase::DTI, 4160ul, 0u, 0u);

MtObject* uGUIEntryBoard::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoard;
}

const MtDTI& uGUIEntryBoard::cData::getDTI() const {
    return uGUIEntryBoard::cData::DTI;
}

inline uGUIEntryBoard::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoard::cData::MyDTI uGUIEntryBoard::cData::DTI("uGUIEntryBoard::cData", &::MtObject::DTI, 192ul, 0u, 0u);

MtObject* uGUIEntryBoard::cData::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoard::cData;
}

template MtTypedArray<uGUIEntryBoard::cData>::~MtTypedArray();

