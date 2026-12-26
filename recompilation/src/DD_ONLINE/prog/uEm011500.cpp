// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm011500.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm4Leg.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm011500::getDTI() const {
    return uEm011500::DTI;
}

u32 uEm011500::subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo) {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 8944);
    decideDamageReactionOnlyFront(pHitInfo, ((t0 & 2u) * 2u) + 8303u, true);
    return ((t0 & 2u) * 2u) + 8303u;
}

__attribute__((weak)) void uEm011500::registOcdList(bool initSet) {
    DDON_STUB("uEm011500::registOcdList")
    /* stub */
}

inline uEm011500::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm011500::MyDTI uEm011500::DTI("uEm011500", &::uEm4Leg::DTI, 23744ul, 0u, 0u);

MtObject* uEm011500::MyDTI::newInstance() const {
    return new (16u) uEm011500;
}

