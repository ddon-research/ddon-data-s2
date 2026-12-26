// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm4LegFlyL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy4LegFlyL.h"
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

const MtDTI& uEm4LegFlyL::getDTI() const {
    return uEm4LegFlyL::DTI;
}

__attribute__((weak)) void uEm4LegFlyL::setupActionList() {
    DDON_STUB("uEm4LegFlyL::setupActionList")
    /* stub */
}

inline uEm4LegFlyL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm4LegFlyL::MyDTI uEm4LegFlyL::DTI("uEm4LegFlyL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm4LegFlyL::MyDTI::newInstance() const {
    return new (16u) uEm4LegFlyL;
}

