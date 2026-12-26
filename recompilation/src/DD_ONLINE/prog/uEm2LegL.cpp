// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm2LegL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2LegL.h"
#include "cpActionManager.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm2LegL::getDTI() const {
    return uEm2LegL::DTI;
}

uEm2LegL::uEm2LegL() {
    this->uDDOModel::mUnitId = this->uDDOModel::mUnitId | 2048u;
}

uEm2LegL::~uEm2LegL() {
}

__attribute__((weak)) void uEm2LegL::setupActionList() {
    DDON_STUB("uEm2LegL::setupActionList")
    /* stub */
}

inline uEm2LegL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm2LegL::MyDTI uEm2LegL::DTI("uEm2LegL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm2LegL::MyDTI::newInstance() const {
    return new (16u) uEm2LegL;
}

