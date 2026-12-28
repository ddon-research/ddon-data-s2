// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpTinyChain.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpSequenceCtrl.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCnsTinyChain.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCnsTinyChain.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpTinyChain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpTinyChain::MyDTI cpTinyChain::DTI("cpTinyChain", &::cpComponent::DTI, 120ul, 0u, 0u);

MtObject* cpTinyChain::MyDTI::newInstance() const {
    return new (16u) cpTinyChain;
}

void* cpTinyChain::operator new(size_t sz, u32 align) {
    return cpTinyChain::getAllocator()->memAlloc(sz, align, cpTinyChain::DTI.getID());
}

cpTinyChain::cpTinyChain() {
    mIsActiveSequence = false;
    mpSequenceCtrl = nullptr;
    mpCnsTinyChain = nullptr;
    mprCnsTinyChain = nullptr;
    mBlendSpeedChain = 0.1f;
    mCheckSeqPageNo = 0;
    mCheckSeqIndex = 0;
}

cpTinyChain::~cpTinyChain() {
}

void cpTinyChain::setup() {
    mpSequenceCtrl = static_cast<cpSequenceCtrl*>(getRootComponent()->find(cpSequenceCtrl::DTI, true, true));
}

void cpTinyChain::move() {
}

void cpTinyChain::kill() {
    if (mprCnsTinyChain != nullptr) {
        mprCnsTinyChain->release();
        mprCnsTinyChain = nullptr;
    }
    if (mpCnsTinyChain == nullptr) {
        return;
    }
    mpCnsTinyChain->kill();
    mpCnsTinyChain = nullptr;
}

void cpTinyChain::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpCnsTinyChain == nullptr) {
        return;
    }
    if (mpCnsTinyChain->isEnable()) {
        return;
    }
    mpCnsTinyChain = nullptr;
}

void cpTinyChain::setActive(bool isActive) {
    if (mpCnsTinyChain == nullptr) {
        return;
    }
    if (isActive) {
        mpCnsTinyChain->update();
        mpCnsTinyChain->setPri(800u);
    } else {
        mpCnsTinyChain->remove();
    }
}

void cpTinyChain::setCnsTinyChain(uModel* pModel, rCnsTinyChain* pResource) {
    if (pResource == nullptr) {
        return;
    }
    setResource(pResource);
    if (mpCnsTinyChain == nullptr) {
        pModel->updateWorldMatrix();
        mpCnsTinyChain = new (16u) uCnsTinyChain;
        mpCnsTinyChain->setStabilizeNum(20);
        s32 parentMoveLine = pModel->getMoveLine();
        if (sUnit::getInstance()->getMoveLineOrder(parentMoveLine) == 0) {
            if (mpCnsTinyChain != nullptr) {
                delete mpCnsTinyChain;
                mpCnsTinyChain = nullptr;
            }
        } else {
            sUnit* t0 = sUnit::getInstance();
            t0->addBottom(static_cast<MOVE_LINE>(t0->getPrevMoveLineId(parentMoveLine)), mpCnsTinyChain, sUnitExt::GPT_SUB_ALL1);
        }
    }
    if (mpCnsTinyChain != nullptr) {
        mpCnsTinyChain->setModel(pModel);
        mpCnsTinyChain->setCnsTinyChainRes(pResource);
        mpCnsTinyChain->remove();
    }
}

void cpTinyChain::reset() {
    if (mpCnsTinyChain == nullptr) {
        return;
    }
    mpCnsTinyChain->mStabilizeNum = 200;
}

void cpTinyChain::resetForEvent(u32 stabilizeNum) {
    if (mpCnsTinyChain == nullptr) {
        return;
    }
    mpCnsTinyChain->restart();
    mpCnsTinyChain->mStabilizeNum = stabilizeNum;
}

void cpTinyChain::initActiveSequence(s32 pageNo, s32 indexNo, f32 blendSpeed) {
    mCheckSeqPageNo = pageNo;
    mCheckSeqIndex = indexNo;
    mBlendSpeedChain = blendSpeed;
    mIsActiveSequence = true;
}

void cpTinyChain::updateActiveSequence() {
    float j0;
    if (!isActive()) {
        return;
    }
    if (!mIsActiveSequence) {
        return;
    }
    if (mpCnsTinyChain == nullptr) {
        return;
    }
    if (!mpSequenceCtrl->checkSequence(static_cast<u32>(mCheckSeqIndex), static_cast<u32>(mCheckSeqPageNo), MOT_BASE)) {
        j0 = 1.0f;
    } else {
        j0 = 0.0f;
    }
    f32 t0 = mBlendSpeedChain;
    mpCnsTinyChain->mBlend = j0;
    mpCnsTinyChain->mBlendSpeed = t0;
}

const MtDTI& cpTinyChain::getDTI() const {
    return cpTinyChain::DTI;
}

