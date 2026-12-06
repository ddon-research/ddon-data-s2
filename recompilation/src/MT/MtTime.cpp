// Reconstructed from the game's DWARF debug information.
#include <new>
#include <time.h>
#include "MtTime.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtTime::MtTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 sec) {
    DDON_STUB("MtTime::MtTime")
    /* stub */
}

__attribute__((weak)) MtTime MtTime::getCurrent() {
    DDON_STUB("MtTime::getCurrent")
    __builtin_unreachable();
}

__attribute__((weak)) void MtTime::updateDate(t64 utc_time) {
    DDON_STUB("MtTime::updateDate")
    /* stub */
}

t64 MtTime::mTmTime;

