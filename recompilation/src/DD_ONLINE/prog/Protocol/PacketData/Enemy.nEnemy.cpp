// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Enemy.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#include "../../nEnemyID.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nEnemy::ENEMY_ID nEnemy::findEnemyEnumID(u32 id) {
    u32 i = 0;
    const nEnemy::EM_BASIC_INFO* p2 = nEnemy::emBaseInfoTbl;
    do {
        if (p2->id == id) {
            return static_cast<nEnemy::ENEMY_ID>(i);
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i <= 385u);
    return nEnemy::EM_INVALID_ID;
}

