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

inline cpRegionStatusCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpRegionStatusCtrl::MyDTI cpRegionStatusCtrl::DTI("cpRegionStatusCtrl", &::cpComponent::DTI, 112ul, 0u, 0u);

MtObject* cpRegionStatusCtrl::MyDTI::newInstance() const {
    return new (16u) cpRegionStatusCtrl;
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

void cpRegionStatusCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpRegionStatusCtrl::updateRegionStatus() {
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpRegionStatusParamListRes == nullptr) {
        return;
    }
    if (mStatusType == nRegionStatus::REGION_C_STATUS_SCRIPT) {
        return;
    }
    if (!mpModel->isEnemy()) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    u32 priority = nRegionStatus::REGION_C_STATUS_PRIO_NONE;
    u32 statusNo = 0;
    u32 dataNum = mpRegionStatusParamListRes->getDataNum();
    for (u32 i = 0; i < dataNum; i++) {
        const cChildRegionStatusParamList* pData = mpRegionStatusParamListRes->getData(i);
        if (pData == nullptr) {
            continue;
        }
        if (pData->mStatusType == nRegionStatus::REGION_C_STATUS_SCRIPT) {
            continue;
        }
        u32 checkPrioroty = getStatusPriority(static_cast<nRegionStatus::REGION_C_STATUS_TYPE>(pData->mStatusType));
        if (priority > checkPrioroty) {
            continue;
        }
        bool isApply = false;
        switch (pData->mStatusType) {
        case nRegionStatus::REGION_C_STATUS_NORMAL:
            isApply = true;
            break;
        case nRegionStatus::REGION_C_STATUS_RAGE:
            if (pEnemy->isStatusRage()) {
                isApply = true;
            }
            break;
        case nRegionStatus::REGION_C_STATUS_SHAKED:
            if (pEnemy->isObjStatus(0x20000)) {
                isApply = true;
            }
            break;
        case nRegionStatus::REGION_C_STATUS_CHANCE_DOWN:
            if (pEnemy->isObjStatus(0x80000000)) {
                isApply = true;
            }
            break;
        case nRegionStatus::REGION_C_STATUS_EM_ORIGINAL_01:
            if (pEnemy->checkRegionStatusOriginal1()) {
                isApply = true;
            }
            break;
        case nRegionStatus::REGION_C_STATUS_EM_ORIGINAL_02:
            if (pEnemy->checkRegionStatusOriginal2()) {
                isApply = true;
            }
            break;
        }
        if (isApply) {
            statusNo = pData->mStatusNo;
            priority = checkPrioroty;
        }
    }
    if (statusNo == 0) {
        return;
    }
    changeRegionStatusNo(statusNo, nRegionStatus::REGION_C_CHANGE_TYPE_PROG);
}

void cpRegionStatusCtrl::changeRegionStatusNo(u32 statusNo, nRegionStatus::REGION_C_CHANGE_TYPE changeType) {
    if (mStatusNo == statusNo) {
        return;
    }
    if (mpModel == nullptr || mpRegionStatusParamListRes == nullptr || mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    cChildRegionStatusParamList* pList = findRegionStatusDataFromStatusNo(statusNo);
    if (pList == nullptr || pList->mpChildRegion == nullptr) {
        return;
    }
    nRegionStatus::REGION_C_STATUS_TYPE statusType = getStatusType(changeType, pList);
    if (statusType == nRegionStatus::REGION_C_STATUS_INVALID) {
        return;
    }
    mStatusNo = statusNo;
    mStatusType = statusType;
    u32 num = pList->mpChildRegion->getDataNum();
    for (u32 i = 0; i < num; i++) {
        cChildRegionStatusParam* pRegionRes = pList->mpChildRegion->getData(i);
        if (pRegionRes == nullptr) {
            continue;
        }
        cChildRegionStatus* pRegion = mpModel->getHpDamageCtrlPtr()->findChildRegionFromNo(pRegionRes->mNo);
        if (pRegion == nullptr) {
            mpModel->getHpDamageCtrlPtr()->addChildRegion(pRegionRes);
            continue;
        }
        pRegion->setParamFromRes(pRegionRes);
    }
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

const MtDTI& cpRegionStatusCtrl::getDTI() const {
    return cpRegionStatusCtrl::DTI;
}

