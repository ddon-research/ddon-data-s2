// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpPartsCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cBitCtrl.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "rPartsCtrlTable.h"
#include "../../XFramework/uBaseModel.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpPartsCtrl::getDTI() const {
    return cpPartsCtrl::DTI;
}

void* cpPartsCtrl::operator new(size_t sz, u32 align) {
    return cpPartsCtrl::getAllocator()->memAlloc(sz, align, cpPartsCtrl::DTI.getID());
}

cpPartsCtrl::cpPartsCtrl() {
    mpPartsCrtlTableRes = nullptr;
    mpBitCtrl = nullptr;
    mpModel = nullptr;
}

cpPartsCtrl::~cpPartsCtrl() {
    if (mpBitCtrl != nullptr) {
        delete mpBitCtrl;
        mpBitCtrl = nullptr;
    }
    if (mpPartsCrtlTableRes == nullptr) {
        return;
    }
    mpPartsCrtlTableRes->release();
    mpPartsCrtlTableRes = nullptr;
}

void cpPartsCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    mpBitCtrl = new (16u) cBitCtrl;
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpPartsCtrl::before, "");
            pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpPartsCtrl::update, "");
        }
    }
}

void cpPartsCtrl::before() {
}

void cpPartsCtrl::update() {
}

void cpPartsCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpPartsCtrl::changePartsBit(u32 index, u32 commandSet) {
    if (mpModel == nullptr) {
        return;
    }
    if (mpBitCtrl == nullptr) {
        return;
    }
    if (mpPartsCrtlTableRes == nullptr) {
        return;
    }
    setPartsBit(mpBitCtrl->doBitCommand(index, commandSet));
}

__attribute__((weak)) void cpPartsCtrl::setPartsBit(u64 data) {
    DDON_STUB("cpPartsCtrl::setPartsBit")
    /* stub */
}

void cpPartsCtrl::setBitTableRes(rBitTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpBitCtrl == nullptr) {
        return;
    }
    mpBitCtrl->setResource(pRes);
}

void cpPartsCtrl::setPartsCrtlTableRes(rPartsCtrlTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpPartsCrtlTableRes != nullptr) {
        mpPartsCrtlTableRes->release();
        mpPartsCrtlTableRes = nullptr;
    }
    mpPartsCrtlTableRes = pRes;
    pRes->addRef();
}

inline cpPartsCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPartsCtrl::MyDTI cpPartsCtrl::DTI("cpPartsCtrl", &::cpComponent::DTI, 104ul, 0u, 0u);

MtObject* cpPartsCtrl::MyDTI::newInstance() const {
    return new (16u) cpPartsCtrl;
}

