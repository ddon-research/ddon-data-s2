#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtFile;
namespace MtNet { namespace PS4Psn { class Context; } }
class MtNetStorageInfo;
class MtString;
class cGUIUtility;
class cQuestTaskParam;
class sCaplinkManager;
class sCraftManager;
class sNetworkExt;
class sQuestManagerExt;
struct tm;

// Declarations
class MtTime;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
using SceFiosDate = uint64_t;
using s32 = int;
using time_t = long int;
using t64 = time_t;

class MtTime
{
    friend class MtFile;
    friend class MtNet::PS4Psn::Context;
    friend class MtNetStorageInfo;
    friend class cGUIUtility;
    friend class cQuestTaskParam;
    friend class sCaplinkManager;
    friend class sCraftManager;
    friend class sNetworkExt;
    friend class sQuestManagerExt;
public:
    MtTime();
    MtTime(t64 utc_time);
    static MtTime convertSceFiosDateToMtTime(SceFiosDate);
    MtTime(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 sec);
    ~MtTime();
    bool operator==(const MtTime&) const;
    bool operator!=(const MtTime&) const;
    bool operator<(const MtTime& s) const;
    bool operator<=(const MtTime&) const;
    bool operator>(const MtTime&) const;
    bool operator>=(const MtTime& s) const;
    static MtTime getCurrent();
    s32 getDay();
    s32 getHour();
    s32 getMinute();
    s32 getMonth();
    s32 getYear();
    s32 getSecond();
    s32 getDayOfWeek();
    t64 getTime() const;
    MtString format(MT_CTSTR fmt);
    MtString formatGmt(MT_CTSTR fmt);
    void trace();
private:
    void updateDate(t64 utc_time);
private:
    t64 mTime;  // offset: 0x0
    static tm mTm;
    static t64 mTmTime;
};

inline MtTime::~MtTime() {
}

inline bool MtTime::operator<(const MtTime& s) const {
    return this->mTime < s.mTime;
}

inline t64 MtTime::getTime() const {
    return this->mTime;
}

#include <time.h>
inline MtTime::MtTime() {
    // unproven
    mTime = 0;
}

inline MtTime::MtTime(t64 utc_time) {
    mTime = utc_time;
}

inline s32 MtTime::getDay() {
    if (mTmTime != mTime) {
        updateDate(mTime);
    }
    return mTm.tm_mday;
}

inline s32 MtTime::getHour() {
    if (mTmTime != mTime) {
        updateDate(mTime);
    }
    return mTm.tm_hour;
}

inline s32 MtTime::getMinute() {
    if (mTmTime != mTime) {
        updateDate(mTime);
    }
    return mTm.tm_min;
}

inline s32 MtTime::getMonth() {
    if (mTmTime != mTime) {
        updateDate(mTime);
    }
    return mTm.tm_mon + 1;
}

inline s32 MtTime::getSecond() {
    if (mTmTime != mTime) { updateDate(mTime); }
    return mTm.tm_sec;
}

inline s32 MtTime::getYear() {
    if (mTmTime != mTime) { updateDate(mTime); }
    return mTm.tm_year + 1900;
}

inline bool MtTime::operator>=(const MtTime& s) const {
    return mTime >= s.mTime;
}
