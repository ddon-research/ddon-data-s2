// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmWorkRateCtrl.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nStatusEnemy.h"
#include "rEmWorkRateTable.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEmWorkRateCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmWorkRateCtrl::MyDTI cEmWorkRateCtrl::DTI("cEmWorkRateCtrl", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cEmWorkRateCtrl::MyDTI::newInstance() const {
    return new (16u) cEmWorkRateCtrl;
}

cEmWorkRateCtrl::cEmWorkRateCtrl() {
    mpEmWorkRateTableRes = nullptr;
    mpEnemy = nullptr;
    mStatusNo = 0xFFFFFFFF;
    mStatusType = nStatusEnemy::WORKRATE_STATUS_NONE;
    mStatusPriority = 1;
}

cEmWorkRateCtrl::~cEmWorkRateCtrl() {
    if (mpEmWorkRateTableRes == nullptr) {
        return;
    }
    mpEmWorkRateTableRes->release();
    mpEmWorkRateTableRes = nullptr;
}

void cEmWorkRateCtrl::setOwner(uEnemy* pEnemy) {
    mpEnemy = pEnemy;
}

void cEmWorkRateCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "現在の状態番号", &mStatusNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "現在の状態優先度", &mStatusPriority, 0u, 0u);
}

void cEmWorkRateCtrl::updateEmWorkRate() {
    if (!mpEnemy->isMaster()) {
        return;
    }
    if (mpEmWorkRateTableRes == nullptr) {
        return;
    }
    if (mStatusType == nStatusEnemy::WORKRATE_STATUS_SCRIPT) {
        return;
    }
    if (!mpEnemy->isEnemy()) {
        return;
    }
    uEnemy* pEnemy = mpEnemy;
    u32 priority = 1;
    u32 statusNo = INVALID_STATUS_NO;
    u32 dataNum = mpEmWorkRateTableRes->getDataNum();
    for (u32 i = 0; i < dataNum; i++) {
        const cEmWorkRateTable* pData = mpEmWorkRateTableRes->getData(i);
        if (pData == nullptr) {
            continue;
        }
        nStatusEnemy::WORKRATE_STATUS_TYPE statusType = static_cast<nStatusEnemy::WORKRATE_STATUS_TYPE>(pData->getWorkRateStatus());
        if (statusType == nStatusEnemy::WORKRATE_STATUS_SCRIPT) {
            continue;
        }
        u32 checkPrioroty = getStatusPriority(statusType);
        if (priority > checkPrioroty) {
            continue;
        }
        bool isApply = false;
        switch (statusType) {
        case nStatusEnemy::WORKRATE_STATUS_NORMAL:
            isApply = true;
            break;
        case nStatusEnemy::WORKRATE_STATUS_RAGE:
            isApply = pEnemy->isStatusRage();
            break;
        }
        if (isApply) {
            statusNo = i;
            priority = checkPrioroty;
        }
    }
    if (statusNo != INVALID_STATUS_NO) {
        changeWorkRateNo(statusNo, nStatusEnemy::WORKRATE_CHANGE_TYPE_PROG);
    }
}

void cEmWorkRateCtrl::changeWorkRateNo(u32 statusNo, nStatusEnemy::WORKRATE_CHANGE_TYPE changeType) {
    if (mStatusNo == statusNo) {
        return;
    }
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEmWorkRateTableRes == nullptr) {
        return;
    }
    if (mpEnemy->mGuardComponent.mpHpDamageCtrl == nullptr) {
        return;
    }
    if (statusNo < mpEmWorkRateTableRes->getDataNum()) {
        const cEmWorkRateTable* pWorkRateData = mpEmWorkRateTableRes->getData(statusNo);
        if (pWorkRateData != nullptr) {
            if (changeType != nStatusEnemy::WORKRATE_CHANGE_TYPE_SETUP) {
                if (static_cast<unsigned int>(changeType - 1) <= 2) {
                    nStatusEnemy::WORKRATE_STATUS_TYPE statusType = static_cast<nStatusEnemy::WORKRATE_STATUS_TYPE>(pWorkRateData->getWorkRateStatus());
                    if (statusType != nStatusEnemy::WORKRATE_STATUS_INVALID) {
                        mStatusNo = statusNo;
                        mStatusType = statusType;
                        cpWorkRate* pCpWorkRate = mpEnemy->getWorkRatePtr();
                        if (pCpWorkRate != nullptr) {
                            if (mpEmWorkRateTableRes != nullptr) {
                                if (statusNo < mpEmWorkRateTableRes->getDataNum()) {
                                    cEmWorkRateTable* pResDataWRate = mpEmWorkRateTableRes->getData(statusNo);
                                    if (pResDataWRate != nullptr) {
                                        pCpWorkRate->setSpeed(pResDataWRate->getWorkRate(), cpWorkRate::STATUS_CHEANGE);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                mStatusNo = statusNo;
                mStatusType = nStatusEnemy::WORKRATE_STATUS_SETUP;
                cpWorkRate* pCpWorkRate = mpEnemy->getWorkRatePtr();
                if (pCpWorkRate != nullptr) {
                    if (mpEmWorkRateTableRes != nullptr) {
                        if (statusNo < mpEmWorkRateTableRes->getDataNum()) {
                            cEmWorkRateTable* pResDataWRate = mpEmWorkRateTableRes->getData(statusNo);
                            if (pResDataWRate != nullptr) {
                                pCpWorkRate->setSpeed(pResDataWRate->getWorkRate(), cpWorkRate::STATUS_CHEANGE);
                            }
                        }
                    }
                }
            }
        }
    }
}

void cEmWorkRateCtrl::setEmWorkRateRes(rEmWorkRateTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpEmWorkRateTableRes != nullptr) {
        mpEmWorkRateTableRes->release();
        mpEmWorkRateTableRes = nullptr;
    }
    mpEmWorkRateTableRes = pRes;
    pRes->addRef();
}

const MtDTI& cEmWorkRateCtrl::getDTI() const {
    return cEmWorkRateCtrl::DTI;
}

