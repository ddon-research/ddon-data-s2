// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm4LegL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy4LegL.h"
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

const MtDTI& uEm4LegL::getDTI() const {
    return uEm4LegL::DTI;
}

uEm4LegL::uEm4LegL() {
    this->uDDOModel::mUnitId = this->uDDOModel::mUnitId | 2048u;
}

__attribute__((weak)) void uEm4LegL::setupActionList() {
    DDON_STUB("uEm4LegL::setupActionList")
    /* stub */
}

inline uEm4LegL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm4LegL::MyDTI uEm4LegL::DTI("uEm4LegL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm4LegL::MyDTI::newInstance() const {
    return new (16u) uEm4LegL;
}

