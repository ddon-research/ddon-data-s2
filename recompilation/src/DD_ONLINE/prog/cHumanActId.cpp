// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cHumanActId.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 cHumanActId::getCustomSkillActNo(nHuman::CUSTOM_SKILL_ENUM id, nHuman::JOB_ENUM job) {
    if (id > nHuman::CUSTOM_SKILL_ID_NUM || job > nHuman::JOB_ID_NUM) {
        return 0xffffffff;
    }
    const ACT_ID_TBL* tbl = getActIdJobTbl(job);
    if (tbl == nullptr) {
        return 0xffffffff;
    }
    for (int i = 0; i < id - 1; i++) {
        tbl++;
    }
    return tbl->mActNo;
}

nHuman::HM_SKILL_LV cHumanActId::getCustomSkillLvMax(nHuman::CUSTOM_SKILL_ENUM id, nHuman::JOB_ENUM job) {
    if (id > nHuman::CUSTOM_SKILL_ID_NUM || job > nHuman::JOB_ID_NUM) {
        return nHuman::HM_SKILL_LV_NONE;
    }
    const ACT_ID_TBL* tbl = getActIdJobTbl(job);
    if (tbl == nullptr) {
        return nHuman::HM_SKILL_LV_NONE;
    }
    for (int i = 0; i < id - 1; i++) {
        tbl++;
    }
    return tbl->mMaxLv;
}

nHuman::CUSTOM_SKILL_ENUM cHumanActId::getCustomSkillId(u32 actNo, nHuman::JOB_ENUM job) {
    if (job > nHuman::JOB_ID_NUM) {
        return nHuman::CUSTOM_SKILL_ID_NONE;
    }
    const ACT_ID_TBL* tbl = getActIdJobTbl(job);
    if (tbl == nullptr) {
        return nHuman::CUSTOM_SKILL_ID_NONE;
    }
    for (int id = nHuman::CUSTOM_SKILL_ID_TOP; id <= nHuman::CUSTOM_SKILL_ID_NUM; id++) {
        if (tbl->mActNo == actNo) {
            return static_cast<nHuman::CUSTOM_SKILL_ENUM>(id);
        }
        tbl++;
    }
    return nHuman::CUSTOM_SKILL_ID_NONE;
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

