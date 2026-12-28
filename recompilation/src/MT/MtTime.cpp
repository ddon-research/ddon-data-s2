// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <time.h>
#include "MtTime.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

t64 MtTime::mTmTime;

MtTime::MtTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 sec) {
    tm t;
    memset(&t, 0, sizeof(t));
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_sec = sec;
    t.tm_isdst = 0;
    mTime = mktime(&t);
}

MtTime MtTime::getCurrent() {
    t64 tmp_time = 0;
    ::time(&tmp_time);
    return MtTime(tmp_time);
}

void MtTime::updateDate(t64 utc_time) {
    tm* ptm = localtime(&utc_time);
    if (ptm != nullptr) {
        mTm = *ptm;
        mTmTime = utc_time;
    }
}

