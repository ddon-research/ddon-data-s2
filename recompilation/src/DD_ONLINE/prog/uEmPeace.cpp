// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmPeace.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemyPeace.h"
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

const MtDTI& uEmPeace::getDTI() const {
    return uEmPeace::DTI;
}

__attribute__((weak)) void uEmPeace::setupActionList() {
    DDON_STUB("uEmPeace::setupActionList")
    /* stub */
}

inline uEmPeace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmPeace::MyDTI uEmPeace::DTI("uEmPeace", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmPeace::MyDTI::newInstance() const {
    return new (16u) uEmPeace;
}

