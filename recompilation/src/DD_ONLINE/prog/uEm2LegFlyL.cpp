// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm2LegFlyL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2LegFlyL.h"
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

const MtDTI& uEm2LegFlyL::getDTI() const {
    return uEm2LegFlyL::DTI;
}

uEm2LegFlyL::uEm2LegFlyL() {
    this->uDDOModel::mUnitId = this->uDDOModel::mUnitId | 2048u;
}

__attribute__((weak)) void uEm2LegFlyL::setupActionList() {
    DDON_STUB("uEm2LegFlyL::setupActionList")
    /* stub */
}

inline uEm2LegFlyL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm2LegFlyL::MyDTI uEm2LegFlyL::DTI("uEm2LegFlyL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm2LegFlyL::MyDTI::newInstance() const {
    return new (16u) uEm2LegFlyL;
}

