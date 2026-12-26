// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmFloat.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemyFloat.h"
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

const MtDTI& uEmFloat::getDTI() const {
    return uEmFloat::DTI;
}

uEmFloat::uEmFloat() {
}

__attribute__((weak)) void uEmFloat::setupActionList() {
    DDON_STUB("uEmFloat::setupActionList")
    /* stub */
}

inline uEmFloat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmFloat::MyDTI uEmFloat::DTI("uEmFloat", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmFloat::MyDTI::newInstance() const {
    return new (16u) uEmFloat;
}

