// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uGUIEntryBoardSearch.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIEntryBoardSearch::getDTI() const {
    return uGUIEntryBoardSearch::DTI;
}

uGUIEntryBoardSearch::~uGUIEntryBoardSearch() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIEntryBoardSearch::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_SEARCH_GUI"), 129u, 1465176824l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

__attribute__((weak)) void uGUIEntryBoardSearch::setup() {
    DDON_STUB("uGUIEntryBoardSearch::setup")
    /* stub */
}

void uGUIEntryBoardSearch::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoardSearch::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoardSearch::updateWait);
}

__attribute__((weak)) void uGUIEntryBoardSearch::updateWait() {
    DDON_STUB("uGUIEntryBoardSearch::updateWait")
    /* stub */
}

s32 uGUIEntryBoardSearch::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

__attribute__((weak)) s32 uGUIEntryBoardSearch::getSMenuCursorY() {
    DDON_STUB("uGUIEntryBoardSearch::getSMenuCursorY")
    return {};
}

__attribute__((weak)) void uGUIEntryBoardSearch::moveInput() {
    DDON_STUB("uGUIEntryBoardSearch::moveInput")
    /* stub */
}

void uGUIEntryBoardSearch::moveEvent() {
    mRefNumBoxs.elems[0].moveEvent();
    if (mRefNumBoxs.elems[0].getModeOld() != mRefNumBoxs.elems[0].mMode) {
        if (mRefNumBoxs.elems[0].getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t0 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t1 = mRefNumBoxs.elems[0].getNum();
            t0->mRankMin = static_cast<u32>(t1);
            if (mRefNumBoxs.elems[1].mCurrentNum < t1) {
                mRefNumBoxs.elems[1].setNum(t1);
                t0->mRankMax = static_cast<u32>(t1);
            }
        }
    }
    mRefNumBoxs.elems[1].moveEvent();
    if (mRefNumBoxs.elems[1].mModeOld != mRefNumBoxs.elems[1].mMode) {
        if (mRefNumBoxs.elems[1].mModeOld == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t2 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t3 = mRefNumBoxs.elems[1].getNum();
            t2->mRankMax = static_cast<u32>(t3);
            if (t3 < mRefNumBoxs.elems[0].mCurrentNum) {
                mRefNumBoxs.elems[0].setNum(t3);
                t2->mRankMin = static_cast<u32>(t3);
            }
        }
    }
    mRefNumBoxs2.elems[0].moveEvent();
    if (mRefNumBoxs2.elems[0].getModeOld() != mRefNumBoxs2.elems[0].mMode) {
        if (mRefNumBoxs2.elems[0].getModeOld() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t4 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t5 = mRefNumBoxs2.elems[0].getNum();
            t4->mItemRankMin = static_cast<u32>(t5);
            if (mRefNumBoxs2.elems[1].mCurrentNum < t5) {
                mRefNumBoxs2.elems[1].setNum(t5);
                t4->mItemRankMax = static_cast<u32>(t5);
            }
        }
    }
    mRefNumBoxs2.elems[1].moveEvent();
    if (mRefNumBoxs2.elems[1].mModeOld != mRefNumBoxs2.elems[1].mMode) {
        if (mRefNumBoxs2.elems[1].mModeOld == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            cCharacterData::stSearchFilterSetting* t6 = sMenu::getInstance()->mSearchFilter.mpSetting;
            s32 t7 = mRefNumBoxs2.elems[1].getNum();
            t6->mItemRankMax = static_cast<u32>(t7);
            if (t7 < mRefNumBoxs2.elems[0].mCurrentNum) {
                mRefNumBoxs2.elems[0].setNum(t7);
                t6->mItemRankMin = static_cast<u32>(t7);
            }
        }
    }
    switch (getInputEvent() - 66u) {
        case 0:
        {
            evDecide();
            return;
        }
        case 2:
        {
            evCursorLeft();
            return;
        }
        case 3:
        {
            evCursorRight();
            return;
        }
        case 4:
        {
            if (mTabType != 1) {
                return;
            }
            break;
        }
        case 5:
        {
            evTab();
            return;
        }
        default:
        {
            return;
        }
    }
    cVerticalList* v5_0 = mpVCtrl;
    if (v5_0 == nullptr) {
        return;
    }
    cReferenceUINumBox* v6_2;
    switch (static_cast<unsigned int>(v5_0->getCurrentPos() - 1)) {
        case 0:
        {
            v6_2 = reinterpret_cast<cReferenceUINumBox*>(&mRefNumBoxs);
            break;
        }
        case 1:
        {
            v6_2 = &mRefNumBoxs.elems[1];
            break;
        }
        case 3:
        {
            v6_2 = reinterpret_cast<cReferenceUINumBox*>(&mRefNumBoxs2);
            break;
        }
        case 4:
        {
            v6_2 = &mRefNumBoxs2.elems[1];
            break;
        }
        default:
        {
            return;
        }
    }
    v6_2->setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
}

__attribute__((weak)) void uGUIEntryBoardSearch::itemSizeReset() {
    DDON_STUB("uGUIEntryBoardSearch::itemSizeReset")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoardSearch::evDecide() {
    DDON_STUB("uGUIEntryBoardSearch::evDecide")
    /* stub */
}

__attribute__((weak)) void uGUIEntryBoardSearch::evCursorLeft() {
    DDON_STUB("uGUIEntryBoardSearch::evCursorLeft")
    /* stub */
}

void uGUIEntryBoardSearch::evCursorRight() {
    if (mTabType != 1) {
        return;
    }
    if (mpVCtrl == nullptr) {
        return;
    }
    const s32 idxV = mpVCtrl->getCurrentPos();
    switch (static_cast<unsigned int>(idxV - 1)) {
        case 0:
        {
            mRefNumBoxs.elems[0].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t0 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t1 = mRefNumBoxs.elems[0].getNum();
            t0->mRankMin = static_cast<u32>(t1);
            if (mRefNumBoxs.elems[1].mCurrentNum < t1) {
                mRefNumBoxs.elems[1].setNum(t1);
                t0->mRankMax = static_cast<u32>(t1);
            }
            break;
        }
        case 1:
        {
            mRefNumBoxs.elems[1].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t2 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t3 = mRefNumBoxs.elems[1].getNum();
            t2->mRankMax = static_cast<u32>(t3);
            if (t3 < mRefNumBoxs.elems[0].mCurrentNum) {
                mRefNumBoxs.elems[0].setNum(t3);
                t2->mRankMin = static_cast<u32>(t3);
            }
            break;
        }
        case 3:
        {
            mRefNumBoxs2.elems[0].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t4 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t5 = mRefNumBoxs2.elems[0].getNum();
            t4->mItemRankMin = static_cast<u32>(t5);
            if (mRefNumBoxs2.elems[1].mCurrentNum < t5) {
                mRefNumBoxs2.elems[1].setNum(t5);
                t4->mItemRankMax = static_cast<u32>(t5);
            }
            break;
        }
        case 4:
        {
            mRefNumBoxs2.elems[1].pushRArrow(1);
            cCharacterData::stSearchFilterSetting* t6 = sMenu::getInstance()->mSearchFilter.getSetting();
            s32 t7 = mRefNumBoxs2.elems[1].getNum();
            t6->mItemRankMax = static_cast<u32>(t7);
            if (t7 < mRefNumBoxs2.elems[0].mCurrentNum) {
                mRefNumBoxs2.elems[0].setNum(t7);
                t6->mItemRankMin = static_cast<u32>(t7);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUIEntryBoardSearch::evTab() {
    DDON_STUB("uGUIEntryBoardSearch::evTab")
    /* stub */
}

u32 uGUIEntryBoardSearch::evCtrlDecide(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mpButtonCtrl != nullptr) {
                if (mTabType != 0) {
                    if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 7) {
                        if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) == 0) {
                            if (((192u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) == 0) {
                                setInputEvent(4u);
                            } else {
                                setInputEvent(66u);
                            }
                        }
                    } else {
                        setInputEvent(4u);
                    }
                } else {
                    if (mpVCtrl->getCurrentPos() == 2) {
                        if (static_cast<unsigned int>(mpHCtrl->getCurrentPos() - 1) <= 1) {
                            if (msg != nullptr) {
                                msg->changeSE = 4;
                            }
                            setInputEvent(66u);
                        } else {
                            if (mpHCtrl->getCurrentPos() == 0) {
                                setInputEvent(4u);
                            }
                        }
                    } else {
                        setInputEvent(4u);
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlVMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlCursorLeft(cControl::Message* msg) {
    u32 b4_3;
    if (mTabType != 1) {
        b4_3 = 1;
    } else {
        for (unsigned int i0_1 = 0; i0_1 <= 1u; i0_1 += 1u) {
            if (mRefNumBoxs.elems[i0_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        for (unsigned int i2_1 = 0; i2_1 <= 1u; i2_1 += 1u) {
            if (mRefNumBoxs2.elems[i2_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        if (mpVCtrl != nullptr) {
            if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
                if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                    setInputEvent(68u);
                }
            }
        }
        b4_3 = 0;
    }
    return b4_3;
}

u32 uGUIEntryBoardSearch::evCtrlCursorRight(cControl::Message* msg) {
    u32 b4_3;
    if (mTabType != 1) {
        b4_3 = 1;
    } else {
        for (unsigned int i0_1 = 0; i0_1 <= 1u; i0_1 += 1u) {
            if (mRefNumBoxs.elems[i0_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        for (unsigned int i2_1 = 0; i2_1 <= 1u; i2_1 += 1u) {
            if (mRefNumBoxs2.elems[i2_1].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
                b4_3 = 1;
                return b4_3;
            }
        }
        if (mpVCtrl != nullptr) {
            if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
                if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                    setInputEvent(69u);
                }
            }
        }
        b4_3 = 0;
    }
    return b4_3;
}

__attribute__((weak)) u32 uGUIEntryBoardSearch::evCtrlClick(cControl::Message* msg) {
    DDON_STUB("uGUIEntryBoardSearch::evCtrlClick")
    return {};
}

u32 uGUIEntryBoardSearch::evCtrlOver(cControl::Message* msg) {
    return 0;
}

u32 uGUIEntryBoardSearch::evCtrlStart(cControl::Message* msg) {
    if (mTabType == 1) {
        if (mpVCtrl != nullptr) {
            if (static_cast<unsigned int>(mpVCtrl->getCurrentPos()) <= 5) {
                if (((54u >> (mpVCtrl->getCurrentPos() & 31)) & 1u) != 0) {
                    setInputEvent(70u);
                }
            }
        }
    }
    return 1;
}

u32 uGUIEntryBoardSearch::evCtrlTab(cControl::Message* msg) {
    if (msg != nullptr) {
        mTabType = static_cast<u32>(msg->current);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        setInputEvent(71u);
    }
    return 0;
}

inline uGUIEntryBoardSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardSearch::MyDTI uGUIEntryBoardSearch::DTI("uGUIEntryBoardSearch", &::uGUIsMenuBase::DTI, 8064ul, 0u, 0u);

MtObject* uGUIEntryBoardSearch::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardSearch;
}

