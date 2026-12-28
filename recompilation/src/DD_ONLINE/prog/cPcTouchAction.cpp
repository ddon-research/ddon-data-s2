// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cPcTouchAction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "cMenuBase.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sMenu.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cPcTouchAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPcTouchAction::MyDTI cPcTouchAction::DTI("cPcTouchAction", &::cUIObject::DTI, 32ul, 0u, 0u);

MtObject* cPcTouchAction::MyDTI::newInstance() const {
    return new (16u) cPcTouchAction;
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

void cPcTouchAction::init(uDDOModel* pOwner, uDDOModel* pTarget) {
    // Approximate from the ELF
    if (mRno != 0) {
        return;
    }
    if (pOwner == nullptr) {
        return;
    }
    if (pOwner->isEnable()) {
        if (pTarget != nullptr) {
            if (pTarget->isEnable()) {
                mpOwner = pOwner;
                mpTarget = pTarget;
                unsigned short t0 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pTarget) + 8040);
                sMenu* t1 = sMenu::mpInstance;
                cContextInstance* t2 = pTarget->getContextInst();
                if (pTarget->mIsPlayer) {
                    t1->mMenuSubMenu.initSubMenu(24, cContextInterface::getPlCharacterId(t2), 1, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                    mRno = 1;
                } else {
                    u32 t3 = cContextInterface::getPawnId(t2);
                    t1->mMenuSubMenu.initSubMenu(25, t3, 0, cContextInterface::getPawnOwnerCharacterId(mpTarget->getContextInst()));
                    mRno = 1;
                }
            }
        }
    }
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

const MtDTI& cPcTouchAction::getDTI() const {
    return cPcTouchAction::DTI;
}

