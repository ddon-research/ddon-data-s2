// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpInputKeyboard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "cKeyCustom.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIGaugeArts.h"
#include "uGUIGaugeArtsV01_03.h"
#include "uGUIGaugeSorcery.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpInputKeyboard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpInputKeyboard::MyDTI cpInputKeyboard::DTI("cpInputKeyboard", &::cpComponent::DTI, 104ul, 0u, 0u);

MtObject* cpInputKeyboard::MyDTI::newInstance() const {
    return new (16u) cpInputKeyboard;
}

void* cpInputKeyboard::operator new(size_t sz, u32 align) {
    return cpInputKeyboard::getAllocator()->memAlloc(sz, align, cpInputKeyboard::DTI.getID());
}

cpInputKeyboard::cpInputKeyboard() : mTrgMove(), mOnMove() {
    mDashKey = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTrgDash = false;
    mOnDash = false;
    mRelDash = false;
    mDashRno = 0;
    mDashKeyTimer = 0.0f;
}

cpInputKeyboard::~cpInputKeyboard() {
}

void cpInputKeyboard::setup() {
    this->cpComponent::setup();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            if (pModel->getInputPtr() != nullptr) {
                pModel->getInputPtr()->updateInputInfo.cDelegateCore<void, void (MtObject::*)(cpInput *)>::add(static_cast<MtObject*>(this), &::cpInputKeyboard::updateInputInfo, "");
            }
        }
    }
}

__attribute__((weak)) void cpInputKeyboard::updateInputInfo(cpInput* pInput) {
    DDON_STUB("cpInputKeyboard::updateInputInfo")
    /* stub */
}

void cpInputKeyboard::updatePtr() {
    this->cpComponent::updatePtr();
}

__attribute__((weak)) void cpInputKeyboard::checkDash(cpInput::unBtnInfo trg) {
    DDON_STUB("cpInputKeyboard::checkDash")
    /* stub */
}

const MtDTI& cpInputKeyboard::getDTI() const {
    return cpInputKeyboard::DTI;
}

