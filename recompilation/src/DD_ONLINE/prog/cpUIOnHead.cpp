// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpUIOnHead.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cGUIUtility.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "sOmManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uDDOModel.h"
#include "uGUIGaugeNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpUIOnHead::getDTI() const {
    return cpUIOnHead::DTI;
}

void* cpUIOnHead::operator new(size_t sz, u32 align) {
    return cpUIOnHead::getAllocator()->memAlloc(sz, align, cpUIOnHead::DTI.getID());
}

cpUIOnHead::cpUIOnHead() {
    mIsCreateGUI = false;
    mpGUI = nullptr;
    mpModel = nullptr;
}

cpUIOnHead::~cpUIOnHead() {
}

void cpUIOnHead::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
    mIsCreateGUI = true;
}

void cpUIOnHead::kill() {
    if (mpGUI == nullptr) {
        return;
    }
    mpGUI->kill();
    mpGUI = nullptr;
}

__attribute__((weak)) void cpUIOnHead::move() {
    DDON_STUB("cpUIOnHead::move")
    /* stub */
}

void cpUIOnHead::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpGUI == nullptr) {
        return;
    }
    if (mpGUI->isEnable()) {
        return;
    }
    mpGUI = nullptr;
}

__attribute__((weak)) void cpUIOnHead::setupOmUI(MT_CTSTR title) {
    DDON_STUB("cpUIOnHead::setupOmUI")
    /* stub */
}

inline cpUIOnHead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpUIOnHead::MyDTI cpUIOnHead::DTI("cpUIOnHead", &::cpComponent::DTI, 104ul, 0u, 0u);

MtObject* cpUIOnHead::MyDTI::newInstance() const {
    return new (16u) cpUIOnHead;
}

