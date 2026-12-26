// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cHumanActId.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) u32 cHumanActId::getCustomSkillActNo(nHuman::CUSTOM_SKILL_ENUM id, nHuman::JOB_ENUM job) {
    DDON_STUB("cHumanActId::getCustomSkillActNo")
    return {};
}

__attribute__((weak)) nHuman::HM_SKILL_LV cHumanActId::getCustomSkillLvMax(nHuman::CUSTOM_SKILL_ENUM id, nHuman::JOB_ENUM job) {
    DDON_STUB("cHumanActId::getCustomSkillLvMax")
    return {};
}

__attribute__((weak)) nHuman::CUSTOM_SKILL_ENUM cHumanActId::getCustomSkillId(u32 actNo, nHuman::JOB_ENUM job) {
    DDON_STUB("cHumanActId::getCustomSkillId")
    return {};
}

nHuman::GROW_NORMAL_SKILL_ENUM cHumanActId::getNormalSkillId(u32 actNo, nHuman::JOB_ENUM job) {
    if (job >= nHuman::JOB_ID_END || actNo == 0xffffffff) {
        return nHuman::GROW_NORMAL_SKILL_ID_NONE;
    }
    const ACT_ID_TBL* tbl = getNormalActIdJobTbl(job);
    if (tbl != nullptr) {
        for (int id = nHuman::GROW_NORMAL_SKILL_ID_TOP; id <= nHuman::GROW_NORMAL_SKILL_ID_NUM; id++) {
            if (tbl[nHuman::getNormalSkillIdArrayIndex(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(id))].mActNo == actNo) {
                return static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(id);
            }
        }
    }
    return nHuman::GROW_NORMAL_SKILL_ID_NONE;
}

