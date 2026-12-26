// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpInputPad.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpInputPad::getDTI() const {
    return cpInputPad::DTI;
}

void* cpInputPad::operator new(size_t sz, u32 align) {
    return cpInputPad::getAllocator()->memAlloc(sz, align, cpInputPad::DTI.getID());
}

cpInputPad::cpInputPad() {
}

cpInputPad::~cpInputPad() {
}

void cpInputPad::setup() {
    this->cpComponent::setup();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            if (pModel->getInputPtr() != nullptr) {
                pModel->getInputPtr()->updateInputInfo.cDelegateCore<void, void (MtObject::*)(cpInput *)>::add(static_cast<MtObject*>(this), &::cpInputPad::updateInputInfo, "");
            }
        }
    }
}

void cpInputPad::updatePtr() {
    this->cpComponent::updatePtr();
}

__attribute__((weak)) void cpInputPad::updateInputInfo(cpInput* pInput) {
    DDON_STUB("cpInputPad::updateInputInfo")
    /* stub */
}

inline cpInputPad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpInputPad::MyDTI cpInputPad::DTI("cpInputPad", &::cpComponent::DTI, 80ul, 0u, 0u);

MtObject* cpInputPad::MyDTI::newInstance() const {
    return new (16u) cpInputPad;
}

