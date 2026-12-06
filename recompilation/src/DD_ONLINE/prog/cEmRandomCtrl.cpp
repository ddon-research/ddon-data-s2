// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cEmRandomCtrl.h"
#include "nObjCollision.h"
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

__attribute__((weak)) void cEmRandomCtrl::randomDamageVec(nObjCollision::stDmageVecInfo& vecInfo, uCharacter* pEnemy) {
    DDON_STUB("cEmRandomCtrl::randomDamageVec")
    /* stub */
}

__attribute__((weak)) f32 cEmRandomCtrl::makeRandomDownTime(uCharacter* pEnemy) {
    DDON_STUB("cEmRandomCtrl::makeRandomDownTime")
    return {};
}

__attribute__((weak)) f32 cEmRandomCtrl::makeRandomErosionTime(f32 time, uCharacter* pEnemy) {
    DDON_STUB("cEmRandomCtrl::makeRandomErosionTime")
    return {};
}

__attribute__((weak)) f32 cEmRandomCtrl::makeRandomErosionScale(f32 scaleMax, f32 scaleMin, uCharacter* pEnemy) {
    DDON_STUB("cEmRandomCtrl::makeRandomErosionScale")
    return {};
}

