// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpStatusCheck.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cComponentManager.h"
#include "../../XFramework/cResource.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rStatusCheck.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpStatusCheck::getDTI() const {
    return cpStatusCheck::DTI;
}

void* cpStatusCheck::operator new(size_t sz, u32 align) {
    return cpStatusCheck::getAllocator()->memAlloc(sz, align, cpStatusCheck::DTI.getID());
}

cpStatusCheck::cpStatusCheck() {
    mpStatusCheckRes = nullptr;
    mResultCount = 0;
    mResult[6] = -1;
    mResult[7] = -1;
    mResult[4] = -1;
    mResult[5] = -1;
    mResult[2] = -1;
    mResult[3] = -1;
    mResult[0] = -1;
    mResult[1] = -1;
}

cpStatusCheck::~cpStatusCheck() {
    if (mpStatusCheckRes == nullptr) {
        return;
    }
    mpStatusCheckRes->release();
    mpStatusCheckRes = nullptr;
}

void cpStatusCheck::setup() {
    this->cpComponent::setup();
}

void cpStatusCheck::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpStatusCheck::setResource(rStatusCheck* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpStatusCheckRes != nullptr) {
        mpStatusCheckRes->release();
        mpStatusCheckRes = nullptr;
    }
    mpStatusCheckRes = pRes;
    pRes->addRef();
}

__attribute__((weak)) u32 cpStatusCheck::checkSelectGroupType(s32 groupNo) {
    DDON_STUB("cpStatusCheck::checkSelectGroupType")
    return {};
}

__attribute__((weak)) bool cpStatusCheck::checkType(cStatusCheck* pResData) {
    DDON_STUB("cpStatusCheck::checkType")
    return {};
}

inline cpStatusCheck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpStatusCheck::MyDTI cpStatusCheck::DTI("cpStatusCheck", &::cpComponent::DTI, 128ul, 0u, 0u);

MtObject* cpStatusCheck::MyDTI::newInstance() const {
    return new (16u) cpStatusCheck;
}

