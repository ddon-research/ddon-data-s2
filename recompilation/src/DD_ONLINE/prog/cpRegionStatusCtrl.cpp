// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpRegionStatusCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cChildRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpHpDamageCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rRegionStatusParam.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpRegionStatusCtrl::getDTI() const {
    return cpRegionStatusCtrl::DTI;
}

void* cpRegionStatusCtrl::operator new(size_t sz, u32 align) {
    return cpRegionStatusCtrl::getAllocator()->memAlloc(sz, align, cpRegionStatusCtrl::DTI.getID());
}

cpRegionStatusCtrl::cpRegionStatusCtrl() {
    mStatusNo = 0;
    mStatusType = nRegionStatus::REGION_C_STATUS_NONE;
    mpRegionStatusParamListRes = nullptr;
    mpModel = nullptr;
    mStatusPriority = 1;
}

cpRegionStatusCtrl::~cpRegionStatusCtrl() {
    if (mpRegionStatusParamListRes == nullptr) {
        return;
    }
    mpRegionStatusParamListRes->release();
    mpRegionStatusParamListRes = nullptr;
}

void cpRegionStatusCtrl::setup() {
    this->cpComponent::setup();
}

void cpRegionStatusCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpRegionStatusCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

__attribute__((weak)) void cpRegionStatusCtrl::changeRegionStatusNo(u32 statusNo, nRegionStatus::REGION_C_CHANGE_TYPE changeType) {
    DDON_STUB("cpRegionStatusCtrl::changeRegionStatusNo")
    /* stub */
}

void cpRegionStatusCtrl::setRegionStatusParamListRes(rChildRegionStatusParamList* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpRegionStatusParamListRes != nullptr) {
        mpRegionStatusParamListRes->release();
        mpRegionStatusParamListRes = nullptr;
    }
    mpRegionStatusParamListRes = pRes;
    pRes->addRef();
}

__attribute__((weak)) void cpRegionStatusCtrl::updateRegionStatus() {
    DDON_STUB("cpRegionStatusCtrl::updateRegionStatus")
    /* stub */
}

inline cpRegionStatusCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpRegionStatusCtrl::MyDTI cpRegionStatusCtrl::DTI("cpRegionStatusCtrl", &::cpComponent::DTI, 112ul, 0u, 0u);

MtObject* cpRegionStatusCtrl::MyDTI::newInstance() const {
    return new (16u) cpRegionStatusCtrl;
}

