// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpMrlChangeRequest.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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
}

cpMrlChangeRequest::~cpMrlChangeRequest() {
}

void cpMrlChangeRequest::setup() {
    this->cpComponent::setup();
}

void cpMrlChangeRequest::move() {
    uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
    if (pModel == nullptr) {
        return;
    }
    if (pModel->mpDDMrlMgr == nullptr) {
        return;
    }
    if (mCEMReqInfo.mRequestType != cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_ENCHANT_EM) {
        if (mCEMReqInfo.mRequestType == cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_RESET) {
            pModel->mpDDMrlMgr->resetEnchantMaterialAnimation();
            mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_NONE;
        } else {
            if (mCEMReqInfo.mRequestType == cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_ENCHANT) {
                pModel->mpDDMrlMgr->requestEnchantMaterialAnimation(static_cast<u32>(mCEMReqInfo.mElemType));
                mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_NONE;
            }
        }
    } else {
        pModel->mpDDMrlMgr->requestElementEmMode(static_cast<u32>(mCEMReqInfo.mElemType));
        mCEMReqInfo.mRequestType = cpMrlChangeRequest::cChangeElementMaterialRequsetInfo::REQ_TYPE_NONE;
    }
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

MtObject* cpMrlChangeRequest::MyDTI::newInstance() const {
    return new (16u) cpMrlChangeRequest;
}

