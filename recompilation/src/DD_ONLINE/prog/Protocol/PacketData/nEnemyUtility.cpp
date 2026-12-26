// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "Enemy.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#include "../../nEnemyID.h"
#include "../../../../generated/shared/nGUIExt.constants.h"
#include "../../../../generated/shared/nGUIItem.constants.h"
#include "../../../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool nEnemy::isEnemyGroup(nEnemy::ENEMY_GROUP grp, nEnemy::ENEMY_ID enemyID) {
    switch (grp) {
        case nEnemy::EM_GRP_INIT:
        {
            return static_cast<unsigned int>(enemyID) <= 55;
        }
        case nEnemy::EM_GRP_WOLF:
        {
            return static_cast<unsigned int>(enemyID - 56) <= 10;
        }
        case nEnemy::EM_GRP_SKELTON:
        {
            return static_cast<unsigned int>(enemyID - 67) <= 24;
        }
        case nEnemy::EM_GRP_SAURIAN:
        {
            return static_cast<unsigned int>(enemyID - 92) <= 10;
        }
        case nEnemy::EM_GRP_UNDEAD:
        {
            return static_cast<unsigned int>(enemyID - 103) <= 18;
        }
        case nEnemy::EM_GRP_HARPY:
        {
            return static_cast<unsigned int>(enemyID - 122) <= 9;
        }
        case nEnemy::EM_GRP_WORM:
        {
            return (enemyID & -4) == 132;
        }
        case nEnemy::EM_GRP_SLIME:
        {
            return static_cast<unsigned int>(enemyID - 136) <= 12;
        }
        case nEnemy::EM_GRP_HUMAN:
        {
            return static_cast<unsigned int>(enemyID - 149) <= 56;
        }
        case nEnemy::EM_GRP_INSECT:
        {
            return static_cast<unsigned int>(enemyID - 206) <= 2;
        }
        case nEnemy::EM_GRP_CYCLOPS:
        {
            return static_cast<unsigned int>(enemyID - 211) <= 25;
        }
        case nEnemy::EM_GRP_GOLEM:
        {
            return static_cast<unsigned int>(enemyID - 237) <= 4;
        }
        case nEnemy::EM_GRP_CHIMERA:
        {
            return static_cast<unsigned int>(enemyID - 242) <= 8;
        }
        case nEnemy::EM_GRP_GRIFFIN:
        {
            return static_cast<unsigned int>(enemyID - 251) <= 15;
        }
        case nEnemy::EM_GRP_EVIL_EYE:
        {
            return static_cast<unsigned int>(enemyID - 267) <= 9;
        }
        case nEnemy::EM_GRP_OGRE:
        {
            return static_cast<unsigned int>(enemyID - 277) <= 9;
        }
        case nEnemy::EM_GRP_WIGHT:
        {
            return static_cast<unsigned int>(enemyID - 287) <= 4;
        }
        case nEnemy::EM_GRP_DRAKE:
        {
            return static_cast<unsigned int>(enemyID - 292) <= 21;
        }
        case nEnemy::EM_GRP_ORC:
        {
            return static_cast<unsigned int>(enemyID - 314) <= 19;
        }
        case nEnemy::EM_GRP_OM:
        {
            return static_cast<unsigned int>(enemyID - 382) <= 3;
        }
        default:
        {
            return false;
        }
    }
}

MT_CTSTR nEnemy::makeAltPath(u32 enemyId, MT_CHAR* path) {
    sprintf(path, "EM%06X", enemyId);
    return path;
}

