// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUIPopBase.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtPrimitive2D.h"
#include "cControl.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopBase::getDTI() const {
    return uGUIPopBase::DTI;
}

uGUIPopBase::~uGUIPopBase() {
    DDON_STUB("uGUIPopBase::~uGUIPopBase")
    /* stub */
}

__attribute__((weak)) void uGUIPopBase::move() {
    DDON_STUB("uGUIPopBase::move")
    /* stub */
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

void uGUIPopBase::kill() {
    this->uGUIBase::kill();
    updatePtr();
}

void uGUIPopBase::end() {
    // Approximate from the ELF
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

MtSize uGUIPopBase::getWindowSize() {
    MtSize result;
    result.wh = MtSize::Zero.wh;
    return result;
}

inline uGUIPopBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopBase::MyDTI uGUIPopBase::DTI("uGUIPopBase", &::uGUIsMenuBase::DTI, 2448ul, 0u, 1u);

MtObject* uGUIPopBase::MyDTI::newInstance() const {
    return nullptr;
}

