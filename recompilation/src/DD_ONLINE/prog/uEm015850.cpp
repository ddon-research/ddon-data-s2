// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm015850.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpActionManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEm2LegL.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm015850::getDTI() const {
    return uEm015850::DTI;
}

void uEm015850::setupBeforeContext(bool initSet) {
    this->uEnemy::setupBeforeContext(initSet);
}

__attribute__((weak)) void uEm015850::setupActionList() {
    DDON_STUB("uEm015850::setupActionList")
    /* stub */
}

inline uEm015850::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015850::MyDTI uEm015850::DTI("uEm015850", &::uEm2LegL::DTI, 23744ul, 0u, 0u);

MtObject* uEm015850::MyDTI::newInstance() const {
    return new (16u) uEm015850;
}

