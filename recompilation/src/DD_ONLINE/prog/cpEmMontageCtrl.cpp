// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEmMontageCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rDDOModelMontageEm.h"
#include "../../XFramework/sArea.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEmMontageCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEmMontageCtrl::MyDTI cpEmMontageCtrl::DTI("cpEmMontageCtrl", &::cpComponent::DTI, 96ul, 0u, 0u);

MtObject* cpEmMontageCtrl::MyDTI::newInstance() const {
    return new (16u) cpEmMontageCtrl;
}

void* cpEmMontageCtrl::operator new(size_t sz, u32 align) {
    return cpEmMontageCtrl::getAllocator()->memAlloc(sz, align, cpEmMontageCtrl::DTI.getID());
}

cpEmMontageCtrl::cpEmMontageCtrl() {
    mpEmMontage = nullptr;
    mDisableMotSeq = false;
}

cpEmMontageCtrl::~cpEmMontageCtrl() {
    if (mpEmMontage == nullptr) {
        return;
    }
    mpEmMontage->release();
    mpEmMontage = nullptr;
}

void cpEmMontageCtrl::setup() {
    this->cpComponent::setup();
}

void cpEmMontageCtrl::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpEmMontageCtrl::seqPartsOff() {
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->mbFsmEventPlay) {
        return;
    }
    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
    if (pModel == nullptr) {
        return;
    }
    if (mpEmMontage == nullptr) {
        return;
    }
    for (u32 seq = 11; seq < 13; ++seq) {
        uModel::Motion* pMot = pModel->getMotion(MOT_BASE);
        u32 montage = pMot->getSequenceWork(1, seq);
        if (pMot->getSequence(1) & (1 << seq)) {
            mpEmMontage->applyMontage(pModel, montage, rDDOModelMontageEm::PARTS_OFF, false);
        }
    }
}

void cpEmMontageCtrl::setEmMontage(rDDOModelMontageEm* pRes) {
    if (pRes == mpEmMontage) {
        return;
    }
    if (mpEmMontage != nullptr) {
        mpEmMontage->release();
        mpEmMontage = nullptr;
    }
    mpEmMontage = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

const MtDTI& cpEmMontageCtrl::getDTI() const {
    return cpEmMontageCtrl::DTI;
}

