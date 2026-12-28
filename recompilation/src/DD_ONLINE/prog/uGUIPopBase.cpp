// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIPopBase.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtPrimitive2D.h"
#include "cControl.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopBase::MyDTI uGUIPopBase::DTI("uGUIPopBase", &::uGUIsMenuBase::DTI, 2448ul, 0u, 1u);

MtObject* uGUIPopBase::MyDTI::newInstance() const {
    return nullptr;
}

uGUIPopBase::uGUIPopBase(u32 initFlags, bool isChatSubMenu) : uGUIsMenuBase(initFlags, isChatSubMenu) {
    mpSleepUnit = nullptr;
    mOffset = MtVector3::Zero;
    mReverse = false;
    mInit = false;
    mOutsidePriorty = 12;
    mpGUIParent = nullptr;
    mIsParentKillMode = false;
}

uGUIPopBase::~uGUIPopBase() {
    mpSleepUnit = nullptr;
    mOffset = MtVector3::Zero;
    mReverse = false;
    mInit = false;
    mOutsidePriorty = 12;
    mpGUIParent = nullptr;
    mIsParentKillMode = false;
}

void uGUIPopBase::end() {
    this->uGUIBase::end();
    if (mpSleepUnit != nullptr) {
        mpSleepUnit->setStopAllContol(false);
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
}

void uGUIPopBase::setSleepUnit(uGUIBase* p) {
    mpSleepUnit = p;
    if (p == nullptr) {
        return;
    }
    p->setStopAllContol(true);
}

void uGUIPopBase::move() {
    uGUIsMenuBase::move();
    if (!mInit && mIsEndLoadResource) {
        mInit = true;
        MtVector3 pos(getPos());
        MtVector3 offset(mOffset);
        MtSize size = getWindowSize();
        if (mReverse) {
            offset.x += getWindowSize().w;
            offset.x = -offset.x;
        }
        pos += offset;
        setPos(pos);
    }
    if (mIsParentKillMode) {
        if (mpGUIParent == nullptr) {
            kill();
        }
    }
}

void uGUIPopBase::updatePtr() {
    if (mpSleepUnit != nullptr) {
        if (!mpSleepUnit->isEnable()) {
            mpSleepUnit = nullptr;
        }
    }
    if (mpGUIParent == nullptr) {
        return;
    }
    if (mpGUIParent->isEnable()) {
        return;
    }
    mpGUIParent = nullptr;
}

const MtDTI& uGUIPopBase::getDTI() const {
    return uGUIPopBase::DTI;
}

void uGUIPopBase::kill() {
    this->uGUIBase::kill();
    updatePtr();
}

MtSize uGUIPopBase::getWindowSize() {
    MtSize result;
    result.wh = MtSize::Zero.wh;
    return result;
}

