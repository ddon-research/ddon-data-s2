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

const MtDTI& cOcdParamChangeEnemy::getDTI() const {
    return cOcdParamChangeEnemy::DTI;
}

__attribute__((weak)) void cOcdParamChangeEnemy::init(bool initFlag) {
    DDON_STUB("cOcdParamChangeEnemy::init")
    /* stub */
}

__attribute__((weak)) void cOcdParamChangeEnemy::final() {
    DDON_STUB("cOcdParamChangeEnemy::final")
    /* stub */
}

inline cOcdParamChangeEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdParamChangeEnemy::MyDTI cOcdParamChangeEnemy::DTI("cOcdParamChangeEnemy", &::cOcdBase::DTI, 480ul, 0u, 0u);

MtObject* cOcdParamChangeEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdParamChangeEnemy;
}

