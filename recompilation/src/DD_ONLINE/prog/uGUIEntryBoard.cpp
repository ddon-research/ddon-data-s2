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

inline uGUIEntryBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoard::MyDTI uGUIEntryBoard::DTI("uGUIEntryBoard", &::uGUIsMenuBase::DTI, 4160ul, 0u, 0u);

inline uGUIEntryBoard::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoard::cData::MyDTI uGUIEntryBoard::cData::DTI("uGUIEntryBoard::cData", &::MtObject::DTI, 192ul, 0u, 0u);

MtObject* uGUIEntryBoard::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoard;
}

MtObject* uGUIEntryBoard::cData::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoard::cData;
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

u32 uGUIEntryBoard::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlTopBtn(cControl::Message* msg) {
    mIsTopBtn = true;
    setInputEvent(68u);
    return 0;
}

u32 uGUIEntryBoard::evCtrlCursor(cControl::Message* msg) {
    setInputEvent(66u);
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

void uGUIEntryBoard::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoard::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoard::updateWait);
}

__attribute__((weak)) void uGUIEntryBoard::updateWait() {
    DDON_STUB("uGUIEntryBoard::updateWait")
    /* stub */
}

bool uGUIEntryBoard::isValidIRItem(const CEntryItem& item) {
    cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    u8 job = cContextInterface::getJob(pInstHm);
    u32 role = 1;
    switch (job) {
    case 5:
    case 9:
        role = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
        role = 1;
        break;
    case 4:
    case 8:
    case 10:
        role = 2;
        break;
    }
    u32 ir_role = 0;
    switch (role) {
    case 0:
        ir_role = 2;
        break;
    case 1:
        ir_role = 4;
        break;
    case 2:
        ir_role = 8;
        break;
    }
    if (!(item.m_Param.m_unItemRankCheckRoleType & ir_role)) {
        return true;
    }
    if (item.m_Param.m_ucItemRankType == 1) {
        if (cContextInterface::getContextEquipConst(pInstHm).getItemRankAverage() < item.m_Param.m_usRequiredItemRank) {
            return false;
        }
    } else {
        if (cContextInterface::getContextEquipConst(pInstHm).getMainWeaponItemRank() < item.m_Param.m_usRequiredItemRank) {
            return false;
        }
    }
    return true;
}

void uGUIEntryBoard::moveInput() {
    mIsTopBtn = false;
    if (mpButtonCtrl == nullptr || mpButtonOtherCtrl == nullptr || mpVCtrl == nullptr || mpWindowCtrl == nullptr) {
        return;
    }
    mCloseBtn.execute();
    mpButtonCtrl->execute();
    if (mIsFirst || sMenu::getInstance()->mMenuEntryBoardItemList.isRemakeList()) {
        const u32 count = sMenu::getInstance()->mMenuEntryBoardItemList.getMenuNum();
        s32 posY = -1;
        s32 posX = -1;
        switch (sMenu::getInstance()->mMenuEntryBoardItemList.getMenuId(-1)) {
        default:
            posY = sMenu::getInstance()->mMenuEntryBoardItemList.getListCursor();
            break;
        case cMenuEntryBoardItemList::ENTRY_BOARD_ITEM_CREATE:
        case cMenuEntryBoardItemList::ENTRY_BOARD_ITEM_SEARCH_SETTING:
            posY = count - 2;
            break;
        }
        if (mpVCtrl != nullptr) {
            const s32 num = static_cast<s32>(count - 1);
            mpVCtrl->resetItemNum(num > 0 ? num : 1, nullptr, posY == -1 ? mpVCtrl->getCurrentPos() : posY);
        }
        resetItemNum(mpPageCtrl, sMenu::getInstance()->mMenuEntryBoardItemList.getPageNum(), posX);
        mRefNumPager.setOwnerCtrl(mpPageCtrl);
        mIsFirst = false;
    }
    if (!sMenu::getInstance()->mMenuEntryBoardItemList.isUpdateCursor()) {
        return;
    }
    mpVCtrl->execute();
    const s32 idxV = mpVCtrl->getCurrentPos();
    if (idxV == (mpVCtrl->getItemNum() - 1)) {
        if (mpHCtrl != nullptr) {
            mpHCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    } else {
        if (mpHCtrl != nullptr) {
            mpHCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mpButtonOtherCtrl->execute();
    }
    mRefNumPager.execute();
    if (mpHCtrl != nullptr) {
        mpHCtrl->execute();
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->execute();
    }
    if (mpWindowCtrl != nullptr) {
        mpWindowCtrl->execute();
    }
}

void uGUIEntryBoard::moveEvent() {
    switch (getInputEvent()) {
    case INPUTEVENT_PAGE_MOVE:
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
        evPageMove();
        break;
    case INPUTEVENT_CHANGE_WINDOW:
        evChangeWindow();
        break;
    default:
        break;
    }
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

bool uGUIEntryBoard::isItemEnable(u32 index) {
    if (index < mDataArray.mLength) {
        return static_cast<cData*>(mDataArray.getBuffer()[static_cast<int>(index)])->mIsEnable;
    } else {
        return false;
    }
}

const MtDTI& uGUIEntryBoard::getDTI() const {
    return uGUIEntryBoard::DTI;
}

const MtDTI& uGUIEntryBoard::cData::getDTI() const {
    return uGUIEntryBoard::cData::DTI;
}

template MtTypedArray<uGUIEntryBoard::cData>::~MtTypedArray();

