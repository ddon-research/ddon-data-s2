#pragma once

#include <cstdint>
#include <cstddef>

namespace nHumanArchive {
    enum HUMAN_ARC_JOB_BASE
    {
        HUMAN_ARC_JOB01_BASE = 0,
        HUMAN_ARC_JOB02_BASE = 1,
        HUMAN_ARC_JOB03_BASE = 2,
        SHL_JOB03_GR0 = 3,
        SHL_JOB03_GR1 = 4,
        HUMAN_ARC_JOB04_BASE = 5,
        SHL_JOB04_GR0 = 6,
        SHL_JOB04_GR1 = 7,
        SHL_JOB04_GR12 = 8,
        HUMAN_ARC_JOB05_BASE = 9,
        SHL_JOB05_GR0 = 10,
        SHL_JOB05_GR1 = 11,
        SHL_JOB05_GR3 = 12,
        HUMAN_ARC_JOB06_BASE = 13,
        SHL_JOB06_GR0 = 14,
        SHL_JOB06_GR1 = 15,
        HUMAN_ARC_JOB07_BASE = 16,
        HUMAN_ARC_JOB08_BASE = 17,
        SHL_JOB08_GR0 = 18,
        SHL_JOB08_GR1 = 19,
        SHL_JOB08_GR2 = 20,
        SHL_JOB08_GR3 = 21,
        HUMAN_ARC_JOB09_BASE = 22,
        HUMAN_ARC_JOB10_BASE = 23,
        HUMAN_ARC_BASE_MAX = 24,
        HUMAN_ARC_JOB01_NUM = 1,
        HUMAN_ARC_JOB02_NUM = 1,
        HUMAN_ARC_JOB03_NUM = 3,
        HUMAN_ARC_JOB04_NUM = 4,
        HUMAN_ARC_JOB05_NUM = 4,
        HUMAN_ARC_JOB06_NUM = 3,
        HUMAN_ARC_JOB07_NUM = 1,
        HUMAN_ARC_JOB08_NUM = 5,
        HUMAN_ARC_JOB09_NUM = 1,
        HUMAN_ARC_JOB10_NUM = 1,
    };
}  // namespace nHumanArchive

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;

namespace nHumanArchive {

    u32 getJobBaseArcBeginIndex(u32 job);
    u32 getJobBaseArcNum(u32 job);
    MT_CTSTR getCustomSkillArcTag(u32 job, u32 index);

}  // namespace nHumanArchive
