// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEnemyLocalEst.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpEnemyEffect.h"
#include "cpEnemyLocalShel.h"
#include "cpEnemyMaterial.h"
#include "cpEnemySound.h"
#include "cpStatusChange.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEnemyLocalEst.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEnemyLocalEst::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyLocalEst::MyDTI cpEnemyLocalEst::DTI("cpEnemyLocalEst", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpEnemyLocalEst::MyDTI::newInstance() const {
    return new (16u) cpEnemyLocalEst;
}

void* cpEnemyLocalEst::operator new(size_t sz, u32 align) {
    return cpEnemyLocalEst::getAllocator()->memAlloc(sz, align, cpEnemyLocalEst::DTI.getID());
}

cpEnemyLocalEst::cpEnemyLocalEst() {
    mpEnemyLocalEstTableRes = nullptr;
}

cpEnemyLocalEst::~cpEnemyLocalEst() {
    if (mpEnemyLocalEstTableRes == nullptr) {
        return;
    }
    mpEnemyLocalEstTableRes->release();
    mpEnemyLocalEstTableRes = nullptr;
}

void cpEnemyLocalEst::setup() {
    this->cpComponent::setup();
}

void cpEnemyLocalEst::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpEnemyLocalEst::checkStatusPartsNo(uDDOModel* pDDoModel, bool setUp) {
    // Approximate from the ELF
    if (pDDoModel != nullptr) {
        if (mpEnemyLocalEstTableRes != nullptr) {
            if (mpEnemyLocalEstTableRes->getDataNum() != 0) {
                if (!setUp) {
                    for (unsigned int i3_3 = 0;;) {
                        cEnemyLocalEstTable* t1 = mpEnemyLocalEstTableRes->getData(i3_3);
                        if (t1 != nullptr) {
                            if (t1->mStatus == 10) {
                                if (!(!t1->mCheckBit && (((pDDoModel->mPartsDisp[t1->mBitNo >> 5] >> (t1->mBitNo & 31u)) & 1u) == 0))) {
                                    if ((!t1->mCheckBit || (((pDDoModel->mPartsDisp[t1->mBitNo >> 5] >> (t1->mBitNo & 31u)) & 1u) == 0)) == false) {
                                        setPlay(t1, false);
                                    }
                                } else {
                                    setPlay(t1, false);
                                }
                            }
                        }
                        if ((i3_3 + 1u) < mpEnemyLocalEstTableRes->getDataNum()) {
                            i3_3 += 1u;
                        } else {
                            break;
                        }
                    }
                } else {
                    for (unsigned int i0_3 = 0;;) {
                        cEnemyLocalEstTable* t0 = mpEnemyLocalEstTableRes->getData(i0_3);
                        if (t0 != nullptr) {
                            if (!t0->mSetUpOff) {
                                if (t0->mStatus == 10) {
                                    if (!(!t0->mCheckBit && (((pDDoModel->mPartsDisp[t0->mBitNo >> 5] >> (t0->mBitNo & 31u)) & 1u) == 0))) {
                                        if ((!t0->mCheckBit || (((pDDoModel->mPartsDisp[t0->mBitNo >> 5] >> (t0->mBitNo & 31u)) & 1u) == 0)) == false) {
                                            setPlay(t0, true);
                                        }
                                    } else {
                                        setPlay(t0, true);
                                    }
                                }
                            }
                        }
                        if ((i0_3 + 1u) < mpEnemyLocalEstTableRes->getDataNum()) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cpEnemyLocalEst::setPlay(cEnemyLocalEstTable* pResData, bool setUp) {
    if (pResData == nullptr) {
        return;
    }
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return;
    }
    if (!p_owner->isEnemy()) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(p_owner);
    switch (pResData->mControlType) {
    case cEnemyLocalEstTable::CTRL_TYPE_SOUND:
        if (pEnemy->mpEnemySound != nullptr) {
            pEnemy->mpEnemySound->playSoundIdx(pResData->mControlIndex);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_EFFECT:
        if (pEnemy->mpEnemyEffect != nullptr) {
            pEnemy->mpEnemyEffect->playEffectResTableIdx(pResData->mControlIndex);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_MATERIAL:
        if (pEnemy->mpEnemyMaterial != nullptr) {
            pEnemy->mpEnemyMaterial->playResTableIdx(pResData->mControlIndex);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_SHELL:
        if (!setUp) {
            if (pEnemy->mpEnemyLocalShel != nullptr) {
                pEnemy->mpEnemyLocalShel->playResTableIdx(pResData->mControlIndex);
            }
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_REGEION:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(2, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_COLLISION:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(3, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_PARTS:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(4, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_MONTAGE:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(10, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_WORKRATE:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(5, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_SCALE:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(7, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_LOCAL:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(8, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_LOCAL2:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(9, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    case cEnemyLocalEstTable::CTRL_TYPE_STATUS_SYNCBIT:
        if (p_owner->getStatusChangePtr() != nullptr) {
            p_owner->getStatusChangePtr()->setChangeStatusBit(11, pResData->mControlIndex, pResData->mBitContrlCommand);
        }
        break;
    default:
        break;
    }
}

__attribute__((weak)) void cpEnemyLocalEst::checkStatusBit(u32 checkStatus, BitData nowBit, BitData oldBit, bool setUp) {
    DDON_STUB("cpEnemyLocalEst::checkStatusBit")
    /* stub */
}

void cpEnemyLocalEst::setResource(rEnemyLocalEst* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpEnemyLocalEstTableRes != nullptr) {
        mpEnemyLocalEstTableRes->release();
        mpEnemyLocalEstTableRes = nullptr;
    }
    mpEnemyLocalEstTableRes = pRes;
    pRes->addRef();
}

const MtDTI& cpEnemyLocalEst::getDTI() const {
    return cpEnemyLocalEst::DTI;
}

