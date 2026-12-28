// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEfcFootSmoke.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "cpSequenceCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEfcFootSmoke::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEfcFootSmoke::MyDTI cpEfcFootSmoke::DTI("cpEfcFootSmoke", &::cpComponent::DTI, 80ul, 0u, 0u);

MtObject* cpEfcFootSmoke::MyDTI::newInstance() const {
    return new (16u) cpEfcFootSmoke;
}

void* cpEfcFootSmoke::operator new(size_t sz, u32 align) {
    return cpEfcFootSmoke::getAllocator()->memAlloc(sz, align, cpEfcFootSmoke::DTI.getID());
}

void cpEfcFootSmoke::callbackSequenceTrigger(cpSequenceCtrl* pSeqCtrl, u32 page, u32 bit, u16 work) {
    if (page != nMotion::SEQ_PAGE02) {
        return;
    }
    uDDOModel* pParent = static_cast<uDDOModel*>(getOwner());
    s32 jointId = -1;
    switch (bit) {
    case nMotion::SEQ_WORK02:
    case nMotion::SEQ_WORK03:
    case nMotion::SEQ_WORK04:
    case nMotion::SEQ_WORK05:
        jointId = bit - nMotion::SEQ_WORK02;
        break;
    }
    if (jointId == -1) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setFootSmokeEffect(pParent, jointId, nullptr);
}

void cpEfcFootSmoke::updatePtr() {
    this->cpComponent::updatePtr();
}

cpEfcFootSmoke::cpEfcFootSmoke() {
}

cpEfcFootSmoke::~cpEfcFootSmoke() {
}

const MtDTI& cpEfcFootSmoke::getDTI() const {
    return cpEfcFootSmoke::DTI;
}

