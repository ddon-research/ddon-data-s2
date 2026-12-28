// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nErosionEnemyBase.h"
#include "nGUIExt.constants.h"
#include "nGUIItem.constants.h"
#include "nSound.constants.h"
#include "../../DD_ONLINE/prog/uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 nErosionEnemyBase::getErosionColBank(uDDOModel* pOwner) {
    u32 bank;
    if (pOwner == nullptr) {
        bank = nHuman::COL_BANK_HMEM_ATK;
    } else if (pOwner->isEnemy()) {
        bank = nHuman::COL_BANK_HMEM_ATK;
    } else if (pOwner->isHumanEnemy()) {
        bank = nHuman::COL_BANK_EROSION;
    } else {
        bank = nHuman::COL_BANK_HMEM_ATK;
    }
    return bank;
}

