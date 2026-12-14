// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "uGUIPopTopSel.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
#include "nQuest.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIPopBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 flow_id_table[20] = {
    3,
    19,
    5,
    6,
    12,
    12,
    7,
    13,
    13,
    10,
    16,
    17,
    5,
    11,
    11,
    25,
    15,
    18,
    23,
    21,
};

static const u32 clan_button_msg_id_table[12] = {
    60,
    53,
    59,
    58,
    64,
    65,
    57,
    56,
    82,
    29,
    28,
    52,
};

const MtDTI& uGUIPopTopSel::getDTI() const {
    return uGUIPopTopSel::DTI;
}

void* uGUIPopTopSel::operator new(size_t sz, u32 align) {
    return uGUIPopTopSel::getAllocator()->memAlloc(sz, align, uGUIPopTopSel::DTI.getID());
}

u32 uGUIPopTopSel::GetClanMode() {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        return static_cast<u32>(static_cast<unsigned long>(static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader()) | 4);
    } else {
        return 3;
    }
}

__attribute__((noinline)) uGUIPopTopSel::~uGUIPopTopSel() {
    DDON_STUB("uGUIPopTopSel::~uGUIPopTopSel")
    /* stub */
}

void uGUIPopTopSel::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIPopTopSel::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_TOPSEL_GUI"), 129u, 1476264485l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPopTopSel::setup() {
    DDON_STUB("uGUIPopTopSel::setup")
    /* stub */
}

void uGUIPopTopSel::begin() {
    mSelectResult = 0;
    mIsBegin = true;
    mIsInitOnce = false;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateInit);
}

void uGUIPopTopSel::hide() {
    // Approximate from the ELF
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->setFocus(false);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setFocus(false);
    }
    mIsBegin = false;
    mIsInitialized = false;
    setWindowActive(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateWait);
}

void uGUIPopTopSel::stay() {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->setFocus(false);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setFocus(false);
    }
    mIsBegin = false;
    mIsInitialized = false;
    mStayCursorPos = mpListCtrl->getCurrentPos();
    setWindowActive(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateWait);
}

void uGUIPopTopSel::setEnable(u32 index, bool isEnable) {
    if (index <= 5u) {
        mEnable[index].mIsEnable = isEnable;
    }
}

__attribute__((weak)) void uGUIPopTopSel::setEnableMsg(u32 index, MT_CTSTR pMsg, u32 color_type, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1) {
    DDON_STUB("uGUIPopTopSel::setEnableMsg")
    /* stub */
}

__attribute__((weak)) uGUIPopTopSel::CLAN_MENU_ID uGUIPopTopSel::getSelectClanMenuId() const {
    DDON_STUB("uGUIPopTopSel::getSelectClanMenuId")
    return {};
}

void uGUIPopTopSel::setCompleteIcon(bool isVisible, u32 value) {
    mNumberIcons.elems[0].mIsVisible = isVisible;
    mNumberIcons.elems[0].mValue = value;
}

void uGUIPopTopSel::setExamIcon(bool isVisible) {
    mIsVisibleExamIcon = isVisible;
    if (!mIsAttachedResource) {
        return;
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimExamIcon), isVisible);
}

void uGUIPopTopSel::setBazaarIcon(u32 index, u8 type) {
    static const u8 iconType[3] = {
        0,
        1,
        2,
    };
    if (index == 1) {
        mBazaarIcon01 = type;
        if (mpObjTexBazaarIcon01 != nullptr) {
            mpObjTexBazaarIcon01->setCurrentFrame(static_cast<float>(iconType[type]), true);
        }
    } else {
        if (index == 0) {
            mBazaarIcon00 = type;
            if (mpObjTexBazaarIcon00 != nullptr) {
                mpObjTexBazaarIcon00->setCurrentFrame(static_cast<float>(iconType[type]), true);
            }
        }
    }
}

void uGUIPopTopSel::playEntryFlashAnm() {
    if (mpInstAnimBtn02_flash == nullptr) {
        return;
    }
    if ((mMode & 0xFFFFFFFEu) != 16) {
        return;
    }
    setSequenceId(mpInstAnimBtn02_flash, 1u, true);
    if (mpInstAnimBtn02_flash == nullptr) {
        return;
    }
    mpInstAnimBtn02_flash->setVisible(true);
}

void uGUIPopTopSel::moveInput() {
    if (!mIsInitialized) {
        return;
    }
    if (!mIsExecuteCtrl) {
        return;
    }
    mClose.execute();
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->execute();
    }
    if (mMode <= 1u) {
        if (mpSelectorCtrl != nullptr) {
            mpSelectorCtrl->execute();
        }
    }
}

void uGUIPopTopSel::moveEvent() {
    // Approximate from the ELF
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() != 2) {
            if (getInputEvent() != 4) {
                if (getInputEvent() == 5) {
                    mSelectResult = 2;
                    if ((mMode & 0xFFFFFFFEu) != 10) {
                        end();
                    }
                }
            } else {
                adjustCursor();
                eventDecide();
            }
        } else {
            adjustCursor();
            eventNotSelect();
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                adjustCursor();
                eventDecide();
                break;
            }
            case 1:
            {
                mSelectResult = 2;
                if ((mMode & 0xFFFFFFFEu) != 10) {
                    end();
                }
                break;
            }
            case 2:
            {
                mSelectResult = 3;
                break;
            }
            case 3:
            {
                mSelectResult = 4;
                break;
            }
            case 4:
            {
                adjustCursor();
                break;
            }
            case 5:
            {
                if (mpSelectorCtrl != nullptr) {
                    s32 t0 = mpSelectorCtrl->getCurrentPos();
                    setupStatus(static_cast<u32>(t0));
                    mSelector.setIndex(static_cast<u32>(t0));
                }
                break;
            }
            case 6:
            {
                if ((mMode - 12u) <= 5u) {
                    if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu == nullptr) {
                        if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI != nullptr) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI) + 2786) = 1;
                        }
                    } else {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu) + 2786) = 1;
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUIPopTopSel::updateInit() {
    DDON_STUB("uGUIPopTopSel::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::updateMove() {
    DDON_STUB("uGUIPopTopSel::updateMove")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::updateWait() {
    DDON_STUB("uGUIPopTopSel::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::initStatus(const cContextInstHm* pContext) {
    DDON_STUB("uGUIPopTopSel::initStatus")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::initialize() {
    DDON_STUB("uGUIPopTopSel::initialize")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::setupSelector() {
    DDON_STUB("uGUIPopTopSel::setupSelector")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::setupStatus(u32 index) {
    DDON_STUB("uGUIPopTopSel::setupStatus")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::setPointerPos() {
    DDON_STUB("uGUIPopTopSel::setPointerPos")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::btnValidCheck() {
    DDON_STUB("uGUIPopTopSel::btnValidCheck")
    /* stub */
}

bool uGUIPopTopSel::isExitEntryBoard() {
    return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isExecuteMenuJump();
}

__attribute__((weak)) void uGUIPopTopSel::applyClanParam() {
    DDON_STUB("uGUIPopTopSel::applyClanParam")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::eventDecide() {
    DDON_STUB("uGUIPopTopSel::eventDecide")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::eventNotSelect() {
    DDON_STUB("uGUIPopTopSel::eventNotSelect")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::adjustCursor() {
    DDON_STUB("uGUIPopTopSel::adjustCursor")
    /* stub */
}

__attribute__((weak)) u32 uGUIPopTopSel::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIPopTopSel::evCtrlDecide")
    return {};
}

u32 uGUIPopTopSel::evCtrlCancel(cControl::Message* msg) {
    if (mMode != 9) {
        if (mMode == 18) {
            setInputEvent(5u);
        } else {
            setInputEvent(67u);
        }
    } else {
        setInputEvent(5u);
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlChkout(cControl::Message* msg) {
    if ((mMode - 12u) <= 5u) {
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
            setInputEvent(68u);
        }
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlTopbtn(cControl::Message* msg) {
    if ((mMode - 12u) <= 5u) {
        setInputEvent(69u);
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

__attribute__((weak)) u32 uGUIPopTopSel::evCtrlAdjustSelector(cControl::Message* msg) {
    DDON_STUB("uGUIPopTopSel::evCtrlAdjustSelector")
    return {};
}

__attribute__((weak)) u32 uGUIPopTopSel::evCtrlClick(cControl::Message* msg) {
    DDON_STUB("uGUIPopTopSel::evCtrlClick")
    return {};
}

s32 uGUIPopTopSel::getSMenuCursorY() {
    if (mpListCtrl != nullptr) {
        return mpListCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

__attribute__((weak)) s32 uGUIPopTopSel::getClanMenuIds(uGUIPopTopSel::ClanMenuIds& clanMenuIds, uGUIPopTopSel::NumberIconIndexs* numberIconIndexs) {
    DDON_STUB("uGUIPopTopSel::getClanMenuIds")
    return {};
}

inline uGUIPopTopSel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopTopSel::MyDTI uGUIPopTopSel::DTI("uGUIPopTopSel", &::uGUIPopBase::DTI, 5056ul, 0u, 0u);

MtObject* uGUIPopTopSel::MyDTI::newInstance() const {
    return new (16u) uGUIPopTopSel(false, 0u);
}

__attribute__((weak)) void uGUIPopTopSel::stNumberIcon::update() {
    DDON_STUB("uGUIPopTopSel::stNumberIcon::update")
    /* stub */
}

