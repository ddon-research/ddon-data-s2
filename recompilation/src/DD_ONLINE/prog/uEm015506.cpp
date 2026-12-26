// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm015506.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpActionManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEm2LegL.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm015506::getDTI() const {
    return uEm015506::DTI;
}

__attribute__((weak)) void uEm015506::setupActionList() {
    DDON_STUB("uEm015506::setupActionList")
    /* stub */
}

inline uEm015506::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015506::MyDTI uEm015506::DTI("uEm015506", &::uEm2LegL::DTI, 23744ul, 0u, 0u);

MtObject* uEm015506::MyDTI::newInstance() const {
    return new (16u) uEm015506;
}

