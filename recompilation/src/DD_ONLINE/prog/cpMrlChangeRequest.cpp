// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpMrlChangeRequest.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "../../generated/shared/nDDOGame.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpMrlChangeRequest::getDTI() const {
    return cpMrlChangeRequest::DTI;
}

void* cpMrlChangeRequest::operator new(size_t sz, u32 align) {
    return cpMrlChangeRequest::getAllocator()->memAlloc(sz, align, cpMrlChangeRequest::DTI.getID());
}

cpMrlChangeRequest::cpMrlChangeRequest() {
    DDON_STUB("cpMrlChangeRequest::cpMrlChangeRequest")
    /* stub */
}

cpMrlChangeRequest::~cpMrlChangeRequest() {
}

void cpMrlChangeRequest::setup() {
    this->cpComponent::setup();
}

__attribute__((weak)) void cpMrlChangeRequest::move() {
    DDON_STUB("cpMrlChangeRequest::move")
    /* stub */
}

void cpMrlChangeRequest::requestChangeElementMaterial(nDDOGame::ELEMENT_TYPE elemType) {
    mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_ENCHANT;
    mCEMReqInfo.mElemType = elemType;
}

void cpMrlChangeRequest::requestResetMaterial() {
    if (mCEMReqInfo.mRequestType != cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_NONE) {
        return;
    }
    mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_RESET;
}

void cpMrlChangeRequest::requestEnemyChangeElementMaterial(nDDOGame::ELEMENT_TYPE elemType) {
    // Approximate from the ELF
    if (elemType == nDDOGame::ELEMENT_TYPE_INIT) {
        if (mCEMReqInfo.mRequestType == cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_NONE) {
            mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_ENCHANT_EM;
            mCEMReqInfo.mElemType = elemType;
        }
    } else {
        mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_ENCHANT_EM;
        mCEMReqInfo.mElemType = elemType;
    }
}

inline cpMrlChangeRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMrlChangeRequest::MyDTI cpMrlChangeRequest::DTI("cpMrlChangeRequest", &::cpComponent::DTI, 88ul, 0u, 0u);

__attribute__((weak)) MtObject* cpMrlChangeRequest::MyDTI::newInstance() const {
    DDON_STUB("cpMrlChangeRequest::MyDTI::newInstance")
    return nullptr;
}

