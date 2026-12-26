// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm4Leg.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy4Leg.h"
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

const MtDTI& uEm4Leg::getDTI() const {
    return uEm4Leg::DTI;
}

uEm4Leg::uEm4Leg() {
}

__attribute__((weak)) void uEm4Leg::setupActionList() {
    DDON_STUB("uEm4Leg::setupActionList")
    /* stub */
}

inline uEm4Leg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm4Leg::MyDTI uEm4Leg::DTI("uEm4Leg", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm4Leg::MyDTI::newInstance() const {
    return new (16u) uEm4Leg;
}

