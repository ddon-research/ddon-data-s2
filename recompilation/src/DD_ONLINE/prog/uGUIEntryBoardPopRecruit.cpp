// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIEntryBoardPopRecruit.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIEntryBoardPopRecruit::getDTI() const {
    return uGUIEntryBoardPopRecruit::DTI;
}

uGUIEntryBoardPopRecruit::uGUIEntryBoardPopRecruit() : uGUIsMenuBase(4u, false) {
    memset(static_cast<void*>(&mDataInst), 0, 180ul);
    mBtnSize = 0.0f;
    mpClickCtrk = nullptr;
    mpLevelCtrl = nullptr;
    mpHCtrl = nullptr;
    mpVCtrl = nullptr;
    mpButtonCtrl = nullptr;
    mbCtrlValid = true;
    mCheckId = 0;
    mDecideId = 0;
    mCancelId = 0;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUIEntryBoardPopRecruit"), 0u, false);
}

uGUIEntryBoardPopRecruit::~uGUIEntryBoardPopRecruit() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIEntryBoardPopRecruit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_POP_RECRUIT_GUI"), 129u, 1465176837l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

__attribute__((weak)) void uGUIEntryBoardPopRecruit::setup() {
    DDON_STUB("uGUIEntryBoardPopRecruit::setup")
    /* stub */
}

void uGUIEntryBoardPopRecruit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoardPopRecruit::clearCtrl() {
    if (mpVCtrl != nullptr) {
        mpVCtrl->setCurrentPos(4, false);
    }
    if (mpHCtrl != nullptr) {
        mpHCtrl->setCurrentPos(1, false);
    }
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
}

void uGUIEntryBoardPopRecruit::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoardPopRecruit::updateWait);
}

__attribute__((weak)) void uGUIEntryBoardPopRecruit::updateWait() {
    DDON_STUB("uGUIEntryBoardPopRecruit::updateWait")
    /* stub */
}

s32 uGUIEntryBoardPopRecruit::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

__attribute__((weak)) s32 uGUIEntryBoardPopRecruit::getSMenuCursorY() {
    DDON_STUB("uGUIEntryBoardPopRecruit::getSMenuCursorY")
    return {};
}

void uGUIEntryBoardPopRecruit::calcItemNum() {
    // Approximate from the ELF
    for (;;) {
        switch (mpVCtrl->mCurrentPos) {
            case 0:
            {
                if (mpHCtrl != nullptr) {
                    mpHCtrl->resetItemNum(1, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
                    return;
                } else {
                    goto loop_a7e3c4_end;
                }
                break;
            }
            case 1:
            {
                if (cGUIUtility::GetValidJobNum() <= 5) {
                    s32 t2 = cGUIUtility::GetValidJobNum();
                    if (mpHCtrl != nullptr) {
                        mpHCtrl->resetItemNum(static_cast<s32>((t2 <= 0) ? 1u : static_cast<unsigned int>(t2)), static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
                        return;
                    } else {
                        goto loop_a7e3c4_end;
                    }
                } else {
                    if (mpHCtrl != nullptr) {
                        mpHCtrl->resetItemNum(6, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
                        return;
                    } else {
                        goto loop_a7e3c4_end;
                    }
                }
                break;
            }
            case 2:
            {
                if (cGUIUtility::GetValidJobNum() > 6) {
                    s32 t0 = cGUIUtility::GetValidJobNum();
                    s32 t1 = cGUIUtility::GetValidJobNum();
                    if (mpHCtrl != nullptr) {
                        mpHCtrl->resetItemNum(static_cast<s32>((static_cast<int>((t1 <= 10) ? static_cast<unsigned int>(t0 - 6) : 4u) <= 0) ? 1u : ((t1 <= 10) ? static_cast<unsigned int>(t0 - 6) : 4u)), static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
                        return;
                    } else {
                        goto loop_a7e3c4_end;
                    }
                } else {
                    if (mpVCtrl->mOldPos <= 1) {
                        mpVCtrl->setCurrentPos(3, false);
                    } else {
                        mpVCtrl->setCurrentPos(1, false);
                    }
                }
                break;
            }
            case 3:
            {
                if (mpHCtrl != nullptr) {
                    mpHCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), mpHCtrl->getCurrentPos());
                    return;
                } else {
                    goto loop_a7e3c4_end;
                }
                break;
            }
            default:
            {
                goto loop_a7e3c4_end;
            }
        }
    }
    loop_a7e3c4_end:;
}

__attribute__((weak)) void uGUIEntryBoardPopRecruit::moveInput() {
    DDON_STUB("uGUIEntryBoardPopRecruit::moveInput")
    /* stub */
}

void uGUIEntryBoardPopRecruit::moveEvent() {
}

u32 uGUIEntryBoardPopRecruit::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIEntryBoardPopRecruit::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoardPopRecruit::evCtrlClick(cControl::Message* msg) {
    if (msg->mouse_hit_id == mCheckId) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(0, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(0, false);
        }
    } else if (msg->mouse_hit_id == mDecideId) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(3, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(0, false);
        }
    } else if (msg->mouse_hit_id == mCancelId) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(3, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(1, false);
        }
    } else if (msg->mouse_hit_id < 7) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(1, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(msg->mouse_hit_id - 1, false);
        }
    } else {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(2, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(msg->mouse_hit_id - 7, false);
        }
    }
    return evCtrlDecide(msg);
}

u32 uGUIEntryBoardPopRecruit::evCtrlDown(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mpVCtrl->getCurrentPos() == 3) {
                mpHCtrl->setCurrentPos(0, false);
            } else {
                if (mpVCtrl->getCurrentPos() == 2) {
                    if (static_cast<unsigned int>(mpHCtrl->getCurrentPos() + 6) > 9) {
                        mpVCtrl->setCurrentPos(3, false);
                        if (mpHCtrl != nullptr) {
                            mpHCtrl->setCurrentPos(0, false);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

inline uGUIEntryBoardPopRecruit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardPopRecruit::MyDTI uGUIEntryBoardPopRecruit::DTI("uGUIEntryBoardPopRecruit", &::uGUIsMenuBase::DTI, 4720ul, 0u, 0u);

MtObject* uGUIEntryBoardPopRecruit::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardPopRecruit;
}

