// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtLogisticMap.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

f32 MtLogisticMapCycle::update(f32 DeltaTime) {
    f32 cycle = mCycle + DeltaTime * mCycleAdd;
    if (cycle < 0.0f) {
        cycle = -cycle;
        cycle = 1.0f - (cycle - static_cast<f32>(static_cast<s32>(cycle)));
        updateAmpValue();
    } else if (cycle > 1.0f) {
        cycle = cycle - static_cast<f32>(static_cast<s32>(cycle));
        updateAmpValue();
    }
    mCycle = cycle;
    return getAmpValue() * MtMath::sinT(cycle * 6.28318548f);
}

