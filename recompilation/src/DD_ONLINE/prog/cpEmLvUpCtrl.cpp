// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEmLvUpCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEmParamCtrl.h"
#include "../../generated/shared/nEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEmLvUpParam.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEmLvUpCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEmLvUpCtrl::MyDTI cpEmLvUpCtrl::DTI("cpEmLvUpCtrl", &::cpComponent::DTI, 104ul, 0u, 0u);

MtObject* cpEmLvUpCtrl::MyDTI::newInstance() const {
    return new (16u) cpEmLvUpCtrl;
}

void* cpEmLvUpCtrl::operator new(size_t sz, u32 align) {
    return cpEmLvUpCtrl::getAllocator()->memAlloc(sz, align, cpEmLvUpCtrl::DTI.getID());
}

cpEmLvUpCtrl::cpEmLvUpCtrl() {
    mpModel = nullptr;
    mpResource = nullptr;
    mpLvUpParam = nullptr;
    mpLvUpParam = new (16u) cEmLvUpParam;
}

cpEmLvUpCtrl::~cpEmLvUpCtrl() {
    if (mpLvUpParam != nullptr) {
        delete mpLvUpParam;
        mpLvUpParam = nullptr;
    }
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void cpEmLvUpCtrl::setup() {
    this->cpComponent::setup();
}

void cpEmLvUpCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpEmLvUpCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpEmLvUpCtrl::setResource(rEmLvUpParam* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    mpResource = pRes;
    pRes->addRef();
}

void cpEmLvUpCtrl::changeLv(u32 Lv, nEnemy::PARAM_RESET_TYPE resetType) {
    if (mpResource == nullptr) {
        return;
    }
    if (mpLvUpParam == nullptr) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->mIsEnemy) {
        return;
    }
    calcEmLvUpParam(Lv);
    uEnemy* pEnemy = static_cast<uEnemy*>(t0);
    cpEmParamCtrl* pEmParamCtrl = pEnemy->mpEmParamCtrl;
    if (pEmParamCtrl == nullptr) {
        return;
    }
    pEmParamCtrl->calcSetStatus(cpEmParamCtrl::TYPE_ALL, resetType);
}

void cpEmLvUpCtrl::calcEmLvUpParam(u32 Lv) {
    if (mpResource == nullptr) {
        return;
    }
    u32 dataNum = mpResource->getDataNum();
    const cEmLvUpParam* pUpperParam = nullptr;
    const cEmLvUpParam* pLowerParam = nullptr;
    for (u32 i = 0; i < dataNum; ++i) {
        const cEmLvUpParam* pData = mpResource->getData(i);
        if (pData == nullptr) {
            return;
        }
        if (pData->mLv == Lv) {
            mpLvUpParam->copy(pData);
            return;
        }
        if (pData->mLv > Lv) {
            pUpperParam = pData;
            pLowerParam = mpResource->getData(i - 1);
            break;
        }
    }
    if (pUpperParam == nullptr || pLowerParam == nullptr) {
        return;
    }
    f32 upperWeight = 0.0f;
    f32 diffLvMax = static_cast<f32>(pUpperParam->mLv - pLowerParam->mLv);
    f32 diffLv = static_cast<f32>(Lv - pLowerParam->mLv);
    if (diffLvMax < 1.1920929e-07f) {
        return;
    }
    upperWeight = diffLv / diffLvMax;
    weightCopy(mpLvUpParam, upperWeight, pUpperParam, pLowerParam);
}

const MtDTI& cpEmLvUpCtrl::getDTI() const {
    return cpEmLvUpCtrl::DTI;
}

