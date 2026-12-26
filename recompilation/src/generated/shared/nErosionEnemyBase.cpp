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
    // Approximate from the ELF
    if (pOwner != nullptr) {
        if (!pOwner->mIsEnemy) {
            return static_cast<unsigned int>(14ul - (static_cast<unsigned long>((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(pOwner) + 8040)) & 1024) >> 10));
        }
    }
    return 14;
}

