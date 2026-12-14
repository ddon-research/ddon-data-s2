// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cPcTouchAction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "cMenuBase.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "sMenu.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cPcTouchAction::getDTI() const {
    return cPcTouchAction::DTI;
}

cPcTouchAction::cPcTouchAction() {
    mRno = 0;
    mpTarget = nullptr;
    mpOwner = nullptr;
}

cPcTouchAction::~cPcTouchAction() {
}

void cPcTouchAction::updatePtr() {
    if (mpOwner != nullptr) {
        if (!mpOwner->isEnable()) {
            mpOwner = nullptr;
        }
    }
    if (mpTarget == nullptr) {
        return;
    }
    if (mpTarget->isEnable()) {
        return;
    }
    mpTarget = nullptr;
}

__attribute__((weak)) void cPcTouchAction::init(uDDOModel* pOwner, uDDOModel* pTarget) {
    DDON_STUB("cPcTouchAction::init")
    /* stub */
}

void cPcTouchAction::move() {
    if (mRno != 1) {
        return;
    }
    if (mpOwner != nullptr) {
        if (mpTarget != nullptr) {
            if ((sMenu::getInstance()->mMenuSubMenu.moveSubMenu() | 4) != 4) {
                mRno = 0;
                mpTarget = nullptr;
                mpOwner = nullptr;
            }
        } else {
            mRno = 0;
            mpTarget = nullptr;
            mpOwner = nullptr;
        }
    } else {
        mRno = 0;
        mpTarget = nullptr;
        mpOwner = nullptr;
    }
}

inline cPcTouchAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPcTouchAction::MyDTI cPcTouchAction::DTI("cPcTouchAction", &::cUIObject::DTI, 32ul, 0u, 0u);

MtObject* cPcTouchAction::MyDTI::newInstance() const {
    return new (16u) cPcTouchAction;
}

