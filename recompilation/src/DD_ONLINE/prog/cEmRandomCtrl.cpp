// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmRandomCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
#include "sObjCollision.h"
#include "uCharacter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cEmRandomCtrl::cEmRandomCtrl() {
    mRandomX = 0xCAB55256;
    mRandomY = 0x8501947;
    mRandomZ = 0x5C500E44;
    mRandomW = 0xD9A8FDA2;
}

void cEmRandomCtrl::randomDamageVec(nObjCollision::stDmageVecInfo& vecInfo, uCharacter* pEnemy) {
    if (pEnemy == nullptr) {
        return;
    }
    init(pEnemy->getUnitParam());
    nrand();
    nrand();
    nrand();
    f32 rateMax = sObjCollision::getInstance()->getSystemParam(sObjCollision::EM_BLOW_RANDOM_DIS_MAX);
    f32 rateMin = sObjCollision::getInstance()->getSystemParam(sObjCollision::EM_BLOW_RANDOM_DIS_MIN);
    f32 rate = rateMin + (rateMax - rateMin) * randomF32();
    vecInfo.mSpeedY *= rate;
    vecInfo.mSpeedXZ *= rate;
}

f32 cEmRandomCtrl::makeRandomDownTime(uCharacter* pEnemy) {
    if (pEnemy == nullptr) {
        return 0.0f;
    }
    init(pEnemy->getUnitParam());
    nrand();
    nrand();
    nrand();
    f32 maxTime = sObjCollision::getInstance()->getSystemParam(sObjCollision::EM_BLOW_RANDOM_TIME_MAX);
    return maxTime * randomF32();
}

f32 cEmRandomCtrl::makeRandomErosionTime(f32 time, uCharacter* pEnemy) {
    if (pEnemy == nullptr) {
        return 0.0f;
    }
    init(pEnemy->getUnitParam());
    nrand();
    nrand();
    nrand();
    f32 rateMax = sObjCollision::getInstance()->getSystemParam(sObjCollision::EM_BLOW_RANDOM_DIS_MAX);
    f32 rateMin = sObjCollision::getInstance()->getSystemParam(sObjCollision::EM_BLOW_RANDOM_DIS_MIN);
    f32 rate = rateMin + (rateMax - rateMin) * randomF32();
    return rate * time;
}

f32 cEmRandomCtrl::makeRandomErosionScale(f32 scaleMax, f32 scaleMin, uCharacter* pEnemy) {
    if (pEnemy != nullptr) {
        init(pEnemy->getUnitParam());
        nrand();
        nrand();
        f32 rate = (scaleMax - scaleMin) * randomF32() + scaleMin;
        return rate;
    }
    return 1.0f;
}

