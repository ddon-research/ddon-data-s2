// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmWeak.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemyWeak.h"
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

const MtDTI& uEmWeak::getDTI() const {
    return uEmWeak::DTI;
}

uEmWeak::uEmWeak() {
}

uEmWeak::~uEmWeak() {
}

__attribute__((weak)) void uEmWeak::setupActionList() {
    DDON_STUB("uEmWeak::setupActionList")
    /* stub */
}

inline uEmWeak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmWeak::MyDTI uEmWeak::DTI("uEmWeak", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmWeak::MyDTI::newInstance() const {
    return new (16u) uEmWeak;
}

