// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIEmblemEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEmblemColorTable.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIEmblemEdit::getDTI() const {
    return uGUIEmblemEdit::DTI;
}

uGUIEmblemEdit::uGUIEmblemEdit() : uGUIBase(1u, false), mpGUIRes(nullptr), mMode(MODE_INVALID), mpMatrixCtrl(nullptr), mpINST_cursor_list(nullptr), mpOBJ_cursor_list_Null_pointer(nullptr), mpINST_editbase(nullptr) {
    mpOBJ_base_edit_mouseovers.fill(nullptr);
    mpOBJ_base_color_mouseovers.fill(nullptr);
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(8u, 1u);
    setArcTag(rArchiveListArray::convTagId("uGUIEmblemEdit"), 0u, false);
}

__attribute__((noinline)) uGUIEmblemEdit::~uGUIEmblemEdit() {
    DDON_STUB("uGUIEmblemEdit::~uGUIEmblemEdit")
    /* stub */
}

bool uGUIEmblemEdit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_EMBLEM_EDIT_GUI"), 129u, 1424262940l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CLAN_EMBLEM_EDIT_GMD", 0u);
}

void uGUIEmblemEdit::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    mpINST_cursor_list = static_cast<cGUIInstAnimation*>(getInstance(149u, false));
    mpINST_editbase = static_cast<cGUIInstAnimation*>(getInstance(127u, false));
    setupObjects();
    setupRefrenceUIs();
    setupControls();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEmblemEdit::updateInit);
}

void uGUIEmblemEdit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEmblemEdit::move() {
    this->uGUIBase::move();
}

s32 uGUIEmblemEdit::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    if (pos_v == 1) {
        const s32 button_id = mControlMgr.getCurrentPos(2u);
        if (button_id == 1) {
            return 5;
        } else {
            if (button_id == 0) {
                return 4;
            } else {
                return 10;
            }
        }
    } else {
        if (pos_v == 0) {
            const s32 parts_type = mControlMgr.getCurrentPos(1u);
            switch (static_cast<unsigned int>(parts_type)) {
                case 0:
                {
                    return 0;
                }
                case 1:
                {
                    return 1;
                }
                case 2:
                {
                    return 2;
                }
                case 3:
                {
                    return 3;
                }
                default:
                {
                    return 10;
                }
            }
        } else {
            return 10;
        }
    }
}

__attribute__((weak)) void uGUIEmblemEdit::setupObjects() {
    DDON_STUB("uGUIEmblemEdit::setupObjects")
    /* stub */
}

__attribute__((weak)) void uGUIEmblemEdit::setupRefrenceUIs() {
    DDON_STUB("uGUIEmblemEdit::setupRefrenceUIs")
    /* stub */
}

__attribute__((weak)) void uGUIEmblemEdit::setupControls() {
    DDON_STUB("uGUIEmblemEdit::setupControls")
    /* stub */
}

void uGUIEmblemEdit::resetMatrixControl(s32 partsType, s32 itemNum, s32 columnNum, s32 cursorPos) {
    // Approximate from the ELF
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->clearMouseTouchList();
        mpMatrixCtrl->resetItemNum(itemNum, columnNum, static_cast<const u32*>(nullptr), cursorPos, 0u);
        if (static_cast<unsigned int>(partsType) <= 1) {
            if (itemNum > 0) {
                for (unsigned int i0_3 = 0;;) {
                    mpMatrixCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mpINST_editbase), static_cast<cGUIObject*>(mpOBJ_base_edit_mouseovers.elems[(i0_3 <= 8u) ? i0_3 : 0u]), static_cast<s32>(i0_3), -1);
                    if (itemNum != static_cast<int>(i0_3 + 1u)) {
                        i0_3 = i0_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        } else {
            if (static_cast<unsigned int>(partsType - 2) <= 1) {
                if (itemNum > 0) {
                    for (unsigned int i2_3 = 0;;) {
                        mpMatrixCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mpINST_editbase), static_cast<cGUIObject*>(mpOBJ_base_color_mouseovers.elems[(i2_3 <= 15u) ? i2_3 : 0u]), static_cast<s32>(i2_3), -1);
                        if (itemNum != static_cast<int>(i2_3 + 1u)) {
                            i2_3 = i2_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void uGUIEmblemEdit::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIEmblemEdit::updateWait))) {
        return;
    }
    mControlMgr.offAllFocus();
    mControlMgr.setCategoryFocus(0u, true);
    mControlMgr.moveInput();
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->execute();
    }
    mCloseButton.execute();
}

void uGUIEmblemEdit::moveEvent() {
    const u32 event_id = getInputEvent();
    if (event_id == 0) {
        return;
    }
    mPageListPartsType.moveEvent(event_id);
    switch (event_id - 58u) {
        case 0:
        {
            evMove();
            break;
        }
        case 1:
        {
            evMove();
            break;
        }
        case 3:
        {
            evMove();
            break;
        }
        case 4:
        {
            evMove();
            break;
        }
        case 6:
        {
            evMove();
            break;
        }
        case 7:
        {
            evMove();
            if (mMode != MODE_PARTS) {
                mControlMgr.disablePadControl(0u);
                mControlMgr.disablePadControl(1u);
                mControlMgr.disablePadControl(2u);
                mTab.setCtrlable(true);
                mControlMgr.enablePadControl(3u);
                if (mpMatrixCtrl != nullptr) {
                    mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                mMode = MODE_PARTS;
            }
            break;
        }
        case 9:
        {
            if (mMode != MODE_PARTS) {
                mControlMgr.disablePadControl(0u);
                mControlMgr.disablePadControl(1u);
                mControlMgr.disablePadControl(2u);
                mTab.setCtrlable(true);
                mControlMgr.enablePadControl(3u);
                if (mpMatrixCtrl != nullptr) {
                    mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                }
                mMode = MODE_PARTS;
            }
            break;
        }
        case 10:
        {
            evTabMove();
            break;
        }
        case 12:
        {
            evPartsDecide();
            break;
        }
        case 13:
        {
            evPartsCancel();
            break;
        }
        default:
        {
            break;
        }
    }
}

u32 uGUIEmblemEdit::evCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent((mControlMgr.getCurrentPos(0u) == 0) ? 67u : 4u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlTabMove(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlPartsMove(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlPartsDecide(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIEmblemEdit::evCtrlPartsCancel(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

void uGUIEmblemEdit::evMove() {
    if (mControlMgr.getCurrentPos(0u) != 0) {
        if (mMode != MODE_MENU) {
            initParts(mControlMgr.getCurrentPos(1u));
            if (mMode != MODE_MENU) {
                mControlMgr.enablePadControl(0u);
                mControlMgr.enablePadControl(1u);
                mControlMgr.enablePadControl(2u);
                mTab.setCtrlable(false);
                mControlMgr.disablePadControl(3u);
                if (mpMatrixCtrl != nullptr) {
                    mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
                }
                mMode = MODE_MENU;
            }
        }
    } else {
        initParts(mControlMgr.getCurrentPos(1u));
        if (mMode != MODE_MENU) {
            mControlMgr.enablePadControl(0u);
            mControlMgr.enablePadControl(1u);
            mControlMgr.enablePadControl(2u);
            mTab.setCtrlable(false);
            mControlMgr.disablePadControl(3u);
            if (mpMatrixCtrl != nullptr) {
                mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
            }
            mMode = MODE_MENU;
        }
    }
}

void uGUIEmblemEdit::evTabMove() {
    // Approximate from the ELF
    const s32 parts_type = mControlMgr.getCurrentPos(1u);
    if (static_cast<unsigned int>(parts_type - 2) <= 1) {
        rEmblemColorTable* const table = getEmblemColorTableRes();
        if (table != nullptr) {
            s32 parts_num = table->getDataNum();
            s32 t2 = mControlMgr.getCurrentPos(3u);
            if (mpMatrixCtrl != nullptr) {
                s32 t3 = mpMatrixCtrl->getCurrentPos();
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                resetMatrixControl(parts_type, static_cast<s32>(((parts_num + (t2 * -16)) <= 16) ? static_cast<unsigned int>(parts_num + (t2 * -16)) : 16u), 4, static_cast<s32>((static_cast<int>((((parts_num + (t2 * -16)) <= 16) ? static_cast<unsigned int>(parts_num + (t2 * -16)) : 16u) - 1u) < t3) ? ((((parts_num + (t2 * -16)) <= 16) ? static_cast<unsigned int>(parts_num + (t2 * -16)) : 16u) - 1u) : t3));
                updateParts(parts_type);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
            } else {
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                resetMatrixControl(parts_type, static_cast<s32>(((parts_num + (t2 * -16)) <= 16) ? static_cast<unsigned int>(parts_num + (t2 * -16)) : 16u), 4, static_cast<s32>((static_cast<int>((((parts_num + (t2 * -16)) <= 16) ? static_cast<unsigned int>(parts_num + (t2 * -16)) : 16u) - 1u) <= -1) ? ((((parts_num + (t2 * -16)) <= 16) ? static_cast<unsigned int>(parts_num + (t2 * -16)) : 16u) - 1u) : 0u));
                updateParts(parts_type);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
            }
        } else {
            s32 t2 = mControlMgr.getCurrentPos(3u);
            if (mpMatrixCtrl != nullptr) {
                s32 t3 = mpMatrixCtrl->getCurrentPos();
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                resetMatrixControl(parts_type, static_cast<s32>(((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u), 1, static_cast<s32>((static_cast<int>((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) < t3) ? ((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) : t3));
                updateParts(parts_type);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
            } else {
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                resetMatrixControl(parts_type, static_cast<s32>(((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u), 1, static_cast<s32>((static_cast<int>((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) <= -1) ? ((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) : 0u));
                updateParts(parts_type);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
            }
        }
    } else {
        if (static_cast<unsigned int>(parts_type) <= 1) {
            if (parts_type != 0) {
                s32 t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemBaseNum();
                s32 t2 = mControlMgr.getCurrentPos(3u);
                if (mpMatrixCtrl != nullptr) {
                    s32 t3 = mpMatrixCtrl->getCurrentPos();
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                    resetMatrixControl(parts_type, static_cast<s32>(((t0 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t0 + (t2 * -9)) : 9u), 3, static_cast<s32>((static_cast<int>((((t0 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t0 + (t2 * -9)) : 9u) - 1u) < t3) ? ((((t0 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t0 + (t2 * -9)) : 9u) - 1u) : t3));
                    updateParts(parts_type);
                    if (mMode != MODE_PARTS) {
                        mControlMgr.disablePadControl(0u);
                        mControlMgr.disablePadControl(1u);
                        mControlMgr.disablePadControl(2u);
                        mTab.setCtrlable(true);
                        mControlMgr.enablePadControl(3u);
                        if (mpMatrixCtrl != nullptr) {
                            mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                        }
                        mMode = MODE_PARTS;
                    }
                } else {
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                    resetMatrixControl(parts_type, static_cast<s32>(((t0 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t0 + (t2 * -9)) : 9u), 3, static_cast<s32>((static_cast<int>((((t0 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t0 + (t2 * -9)) : 9u) - 1u) <= -1) ? ((((t0 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t0 + (t2 * -9)) : 9u) - 1u) : 0u));
                    updateParts(parts_type);
                    if (mMode != MODE_PARTS) {
                        mControlMgr.disablePadControl(0u);
                        mControlMgr.disablePadControl(1u);
                        mControlMgr.disablePadControl(2u);
                        mTab.setCtrlable(true);
                        mControlMgr.enablePadControl(3u);
                        if (mpMatrixCtrl != nullptr) {
                            mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                        }
                        mMode = MODE_PARTS;
                    }
                }
            } else {
                s32 t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemMarkNum();
                s32 t2 = mControlMgr.getCurrentPos(3u);
                if (mpMatrixCtrl != nullptr) {
                    s32 t3 = mpMatrixCtrl->getCurrentPos();
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                    resetMatrixControl(parts_type, static_cast<s32>(((t1 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t1 + (t2 * -9)) : 9u), 3, static_cast<s32>((static_cast<int>((((t1 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t1 + (t2 * -9)) : 9u) - 1u) < t3) ? ((((t1 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t1 + (t2 * -9)) : 9u) - 1u) : t3));
                    updateParts(parts_type);
                    if (mMode != MODE_PARTS) {
                        mControlMgr.disablePadControl(0u);
                        mControlMgr.disablePadControl(1u);
                        mControlMgr.disablePadControl(2u);
                        mTab.setCtrlable(true);
                        mControlMgr.enablePadControl(3u);
                        if (mpMatrixCtrl != nullptr) {
                            mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                        }
                        mMode = MODE_PARTS;
                    }
                } else {
                    mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                    resetMatrixControl(parts_type, static_cast<s32>(((t1 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t1 + (t2 * -9)) : 9u), 3, static_cast<s32>((static_cast<int>((((t1 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t1 + (t2 * -9)) : 9u) - 1u) <= -1) ? ((((t1 + (t2 * -9)) <= 9) ? static_cast<unsigned int>(t1 + (t2 * -9)) : 9u) - 1u) : 0u));
                    updateParts(parts_type);
                    if (mMode != MODE_PARTS) {
                        mControlMgr.disablePadControl(0u);
                        mControlMgr.disablePadControl(1u);
                        mControlMgr.disablePadControl(2u);
                        mTab.setCtrlable(true);
                        mControlMgr.enablePadControl(3u);
                        if (mpMatrixCtrl != nullptr) {
                            mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                        }
                        mMode = MODE_PARTS;
                    }
                }
            }
        } else {
            s32 t2 = mControlMgr.getCurrentPos(3u);
            if (mpMatrixCtrl != nullptr) {
                s32 t3 = mpMatrixCtrl->getCurrentPos();
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                resetMatrixControl(parts_type, static_cast<s32>(((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u), 1, static_cast<s32>((static_cast<int>((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) < t3) ? ((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) : t3));
                updateParts(parts_type);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
            } else {
                mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t2), true, true);
                resetMatrixControl(parts_type, static_cast<s32>(((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u), 1, static_cast<s32>((static_cast<int>((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) <= -1) ? ((((1 - t2) <= 1) ? static_cast<unsigned int>(1 - t2) : 1u) - 1u) : 0u));
                updateParts(parts_type);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
            }
        }
    }
}

void uGUIEmblemEdit::evPartsDecide() {
    // Approximate from the ELF
    sMenu* t0 = sMenu::getInstance();
    const s32 page_index = mControlMgr.getCurrentPos(3u);
    if (mpMatrixCtrl != nullptr) {
        s32 t1 = mpMatrixCtrl->getCurrentPos();
        const s32 parts_type = mControlMgr.getCurrentPos(1u);
        switch (static_cast<unsigned int>(parts_type)) {
            case 0:
            {
                t0->mMenuEditClanEmblem.mEmblem.mark = static_cast<unsigned char>((t1 + (page_index * 9)) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            case 1:
            {
                t0->mMenuEditClanEmblem.mEmblem.base = static_cast<unsigned char>((t1 + (page_index * 9)) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            case 2:
            {
                t0->mMenuEditClanEmblem.mEmblem.baseMainColor = static_cast<unsigned char>((t1 + (page_index * 16)) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            case 3:
            {
                t0->mMenuEditClanEmblem.mEmblem.baseSubColor = static_cast<unsigned char>((t1 + (page_index * 16)) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            default:
            {
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
        }
    } else {
        const s32 parts_type = mControlMgr.getCurrentPos(1u);
        switch (static_cast<unsigned int>(parts_type)) {
            case 0:
            {
                t0->mMenuEditClanEmblem.mEmblem.mark = static_cast<unsigned char>((page_index * 9) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            case 1:
            {
                t0->mMenuEditClanEmblem.mEmblem.base = static_cast<unsigned char>((page_index * 9) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            case 2:
            {
                t0->mMenuEditClanEmblem.mEmblem.baseMainColor = static_cast<unsigned char>((page_index * 16) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            case 3:
            {
                t0->mMenuEditClanEmblem.mEmblem.baseSubColor = static_cast<unsigned char>((page_index * 16) + 1);
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
            default:
            {
                mEmblem.applyParam(t0->mMenuEditClanEmblem.mEmblem);
                if (mMode != MODE_PARTS) {
                    mControlMgr.disablePadControl(0u);
                    mControlMgr.disablePadControl(1u);
                    mControlMgr.disablePadControl(2u);
                    mTab.setCtrlable(true);
                    mControlMgr.enablePadControl(3u);
                    if (mpMatrixCtrl != nullptr) {
                        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF & 0xFFFFFFF7u;
                    }
                    mMode = MODE_PARTS;
                }
                break;
            }
        }
    }
}

void uGUIEmblemEdit::evPartsCancel() {
    initParts(mControlMgr.getCurrentPos(1u));
    if (mMode == MODE_MENU) {
        return;
    }
    mControlMgr.enablePadControl(0u);
    mControlMgr.enablePadControl(1u);
    mControlMgr.enablePadControl(2u);
    mTab.setCtrlable(false);
    mControlMgr.disablePadControl(3u);
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
    }
    mMode = MODE_MENU;
}

void uGUIEmblemEdit::updateInit() {
    mEmblem.applyParam((sMenu::mpInstance)->mMenuEditClanEmblem.mEmblem);
    initParts(mControlMgr.getCurrentPos(1u));
    if (mMode != MODE_MENU) {
        mControlMgr.enablePadControl(0u);
        mControlMgr.enablePadControl(1u);
        mControlMgr.enablePadControl(2u);
        mTab.setCtrlable(false);
        mControlMgr.disablePadControl(3u);
        if (mpMatrixCtrl != nullptr) {
            mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
        }
        mMode = MODE_MENU;
    }
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEmblemEdit::updateWait);
}

void uGUIEmblemEdit::updateWait() {
    updateFocus();
    (&mPageListPartsType)->update();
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
    mCursor.uGUIBase::cReferenceUIVlCursor::update();
    updatePartsCursor();
    f32 t0 = getDeltaTime();
    mTextures.elems[0].mEmblem.updateArcLoader(t0);
    mTextures.elems[1].mEmblem.updateArcLoader(t0);
    mTextures.elems[2].mEmblem.updateArcLoader(t0);
    mTextures.elems[3].mEmblem.updateArcLoader(t0);
    mTextures.elems[4].mEmblem.updateArcLoader(t0);
    mTextures.elems[5].mEmblem.updateArcLoader(t0);
    mTextures.elems[6].mEmblem.updateArcLoader(t0);
    mTextures.elems[7].mEmblem.updateArcLoader(t0);
    mTextures.elems[8].mEmblem.updateArcLoader(t0);
    mEmblem.updateArcLoader(t0);
}

void uGUIEmblemEdit::updateFocus() {
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->setFocus(false);
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCursor.mpInstance != nullptr) {
        mCursor.mpInstance->setVisible(false);
    }
    if (mMode == MODE_MENU) {
        s32 t0 = mControlMgr.getCurrentPos(0u);
        if (t0 == 1) {
            s32 t1 = mControlMgr.getCurrentPos(2u);
            mButtons.elems[(static_cast<unsigned int>(t1) <= 1) ? static_cast<unsigned int>(t1) : 0u].setFocus(true);
        } else {
            if (t0 == 0) {
                if (mCursor.mpInstance != nullptr) {
                    mCursor.mpInstance->setVisible(true);
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIEmblemEdit::initParts(s32 partsType) {
    DDON_STUB("uGUIEmblemEdit::initParts")
    /* stub */
}

void uGUIEmblemEdit::updateParts(s32 partsType) {
    // Approximate from the ELF
    s32 t0 = mControlMgr.getCurrentPos(3u);
    if (static_cast<unsigned int>(partsType - 2) > 1) {
        if (partsType == 1) {
            mTextures.elems[0].mEmblem.setEmblemBase((t0 * 9) + 1);
            mTextures.elems[1].mEmblem.setEmblemBase((t0 * 9) + 2);
            mTextures.elems[2].mEmblem.setEmblemBase((t0 * 9) + 3);
            mTextures.elems[3].mEmblem.setEmblemBase((t0 * 9) + 4);
            mTextures.elems[4].mEmblem.setEmblemBase((t0 * 9) + 5);
            mTextures.elems[5].mEmblem.setEmblemBase((t0 * 9) + 6);
            mTextures.elems[6].mEmblem.setEmblemBase((t0 * 9) + 7);
            mTextures.elems[7].mEmblem.setEmblemBase((t0 * 9) + 8);
            mTextures.elems[8].mEmblem.setEmblemBase((t0 * 9) + 9);
            return;
        } else {
            if (partsType == 0) {
                mTextures.elems[0].mEmblem.setEmblemMark((t0 * 9) + 1);
                mTextures.elems[1].mEmblem.setEmblemMark((t0 * 9) + 2);
                mTextures.elems[2].mEmblem.setEmblemMark((t0 * 9) + 3);
                mTextures.elems[3].mEmblem.setEmblemMark((t0 * 9) + 4);
                mTextures.elems[4].mEmblem.setEmblemMark((t0 * 9) + 5);
                mTextures.elems[5].mEmblem.setEmblemMark((t0 * 9) + 6);
                mTextures.elems[6].mEmblem.setEmblemMark((t0 * 9) + 7);
                mTextures.elems[7].mEmblem.setEmblemMark((t0 * 9) + 8);
                mTextures.elems[8].mEmblem.setEmblemMark((t0 * 9) + 9);
                return;
            }
        }
    } else {
        rEmblemColorTable* const table = getEmblemColorTableRes();
        if (table != nullptr) {
            unsigned int i0_3 = 0;
            for (unsigned int v0_12 = t0 * 16; i0_3 != 16; i0_3 = i0_3 + 1u) {
                mColors.elems[i0_3].mColor.rgba = MtColor::White.rgba;
                if (mColors.elems[i0_3].mpOBJ_fix_color_f_color != nullptr) {
                    if ((i0_3 + v0_12) < table->getDataNum()) {
                        mColors.elems[i0_3].mColor.rgba = table->getData(i0_3 + v0_12)->mColor.rgba;
                    }
                    cGUIObjPolygon* t2 = mColors.elems[i0_3].mpOBJ_fix_color_f_color;
                    if (t2 != nullptr) {
                        t2->setColor(mColors.elems[i0_3].mColor, 0u);
                        t2->setColor(mColors.elems[i0_3].mColor, 1u);
                        t2->setColor(mColors.elems[i0_3].mColor, 2u);
                        t2->setColor(mColors.elems[i0_3].mColor, 3u);
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIEmblemEdit::updatePartsCursor() {
    DDON_STUB("uGUIEmblemEdit::updatePartsCursor")
    /* stub */
}

MtObject* uGUIEmblemEdit::MyDTI::newInstance() const {
    return new (16u) uGUIEmblemEdit;
}

const MtDTI& uGUIEmblemEdit::cGUIPageListPartsType::getDTI() const {
    return uGUIEmblemEdit::cGUIPageListPartsType::DTI;
}

void uGUIEmblemEdit::cGUIPageListPartsType::setupParam(uGUIEmblemEdit* owner) {
    if (owner == nullptr) {
        return;
    }
    mPartsParams.elems[0].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(10u, false));
    mPartsParams.elems[0].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(10u, 10u));
    mPartsParams.elems[1].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(116u, false));
    mPartsParams.elems[1].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(116u, 10u));
    mPartsParams.elems[2].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(117u, false));
    mPartsParams.elems[2].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(117u, 10u));
    mPartsParams.elems[3].mpINST_msg_menu = static_cast<cGUIInstAnimation*>(owner->getInstance(118u, false));
    mPartsParams.elems[3].mpOBJ_msg_menu00_mouseover01 = static_cast<cGUIObjPolygon*>(owner->getObjectFromId(118u, 10u));
}

s32 uGUIEmblemEdit::cGUIPageListPartsType::getItemNum() const {
    return 4;
}

s32 uGUIEmblemEdit::cGUIPageListPartsType::getPageItemNum() const {
    return 4;
}

void uGUIEmblemEdit::cGUIPageListPartsType::getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const {
    instance = static_cast<cGUIInstance*>(mPartsParams.elems[(static_cast<unsigned int>(dispItemIndex) <= 3) ? static_cast<unsigned int>(dispItemIndex) : 0u].mpINST_msg_menu);
    object = static_cast<cGUIObject*>(mPartsParams.elems[(static_cast<unsigned int>(dispItemIndex) <= 3) ? static_cast<unsigned int>(dispItemIndex) : 0u].mpOBJ_msg_menu00_mouseover01);
}

__attribute__((weak)) void uGUIEmblemEdit::cGUIPageListPartsType::callbackShowItem(s32 dispItemIndex, s32 itemIndex) {
    DDON_STUB("uGUIEmblemEdit::cGUIPageListPartsType::callbackShowItem")
    /* stub */
}

void uGUIEmblemEdit::cGUIPageListPartsType::callbackHideItem(s32 dispItemIndex) {
}

__attribute__((weak)) MtObject* uGUIEmblemEdit::cGUIPageListPartsType::MyDTI::newInstance() const {
    DDON_STUB("uGUIEmblemEdit::cGUIPageListPartsType::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIEmblemEdit::cTexture::getDTI() const {
    return uGUIEmblemEdit::cTexture::DTI;
}

uGUIEmblemEdit::cTexture::~cTexture() {
    DDON_STUB("uGUIEmblemEdit::cTexture::~cTexture")
    /* stub */
}

MtObject* uGUIEmblemEdit::cTexture::MyDTI::newInstance() const {
    return new (16u) uGUIEmblemEdit::cTexture;
}

const MtDTI& uGUIEmblemEdit::cColor::getDTI() const {
    return uGUIEmblemEdit::cColor::DTI;
}

__attribute__((weak)) MtObject* uGUIEmblemEdit::cColor::MyDTI::newInstance() const {
    DDON_STUB("uGUIEmblemEdit::cColor::MyDTI::newInstance")
    return nullptr;
}

inline uGUIEmblemEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::MyDTI uGUIEmblemEdit::DTI("uGUIEmblemEdit", &::uGUIBase::DTI, 9456ul, 0u, 0u);

inline uGUIEmblemEdit::cTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::cTexture::MyDTI uGUIEmblemEdit::cTexture::DTI("uGUIEmblemEdit::cTexture", &::MtObject::DTI, 312ul, 0u, 0u);

inline uGUIEmblemEdit::cColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::cColor::MyDTI uGUIEmblemEdit::cColor::DTI("uGUIEmblemEdit::cColor", &::MtObject::DTI, 72ul, 0u, 0u);

inline uGUIEmblemEdit::cGUIPageListPartsType::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEmblemEdit::cGUIPageListPartsType::MyDTI uGUIEmblemEdit::cGUIPageListPartsType::DTI("uGUIEmblemEdit::cGUIPageListPartsType", &::cGUIPageList::DTI, 136ul, 0u, 0u);

template const char* MtStringEx<4>::format(const char*, ...);

