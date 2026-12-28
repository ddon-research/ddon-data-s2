// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdCommonEnemy.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cOcdBase.h"
#include "cpEmParamCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cOcdParamChangeEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdParamChangeEnemy::MyDTI cOcdParamChangeEnemy::DTI("cOcdParamChangeEnemy", &::cOcdBase::DTI, 480ul, 0u, 0u);

MtObject* cOcdParamChangeEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdParamChangeEnemy;
}

void cOcdParamChangeEnemy::init(bool initFlag) {
    cOcdBase::init(initFlag);
    if (mpModel != nullptr && mpModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
        if (pEnemy->mpEmParamCtrl != nullptr) {
            pEnemy->mpEmParamCtrl->calcSetStatus(cpEmParamCtrl::TYPE_ALL, nEnemy::PARAM_RESET_TYPE_OCD);
        }
    }
}

void cOcdParamChangeEnemy::final() {
    cOcdBase::final();
    if (mpModel != nullptr && mpModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
        if (pEnemy->mpEmParamCtrl != nullptr) {
            pEnemy->mpEmParamCtrl->calcSetStatus(cpEmParamCtrl::TYPE_ALL, nEnemy::PARAM_RESET_TYPE_OCD);
        }
    }
}

const MtDTI& cOcdParamChangeEnemy::getDTI() const {
    return cOcdParamChangeEnemy::DTI;
}

