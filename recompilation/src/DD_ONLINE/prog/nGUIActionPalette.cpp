// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nGUIActionPalette.h"
#include "cContextPlayerInfo.h"
#include "cHumanActId.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "sPadExt.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nGUIActionPalette { void getActTableEx(nHuman::JOB_ENUM jobId, const nGUIActionPalette::stActDataEx* & pTable, u32& tableSize); }
using u32 = unsigned int;
namespace nGUIActionPalette { u32 getMsgIdxNormalSkill(uHuman* pPlayer, u32 uMsgIdx); }
using u32 = unsigned int;
namespace nGUIActionPalette { void getCustomSkillActTable(nHuman::JOB_ENUM jobId, const nGUIActionPalette::stActData* & pTable, u32& tableSize); }
using u32 = unsigned int;
namespace nGUIActionPalette { void getNormalSkillActTable(nHuman::JOB_ENUM jobId, const nGUIActionPalette::stActData* & pTable, u32& tableSize); }

__attribute__((weak)) void nGUIActionPalette::getNormalSkillActTable(nHuman::JOB_ENUM jobId, const nGUIActionPalette::stActData* & pTable, u32& tableSize) {
    DDON_STUB("nGUIActionPalette::getNormalSkillActTable")
    /* stub */
}

__attribute__((weak)) void nGUIActionPalette::getCustomSkillActTable(nHuman::JOB_ENUM jobId, const nGUIActionPalette::stActData* & pTable, u32& tableSize) {
    DDON_STUB("nGUIActionPalette::getCustomSkillActTable")
    /* stub */
}

__attribute__((weak)) void nGUIActionPalette::getActTableEx(nHuman::JOB_ENUM jobId, const nGUIActionPalette::stActDataEx* & pTable, u32& tableSize) {
    DDON_STUB("nGUIActionPalette::getActTableEx")
    /* stub */
}

u32 nGUIActionPalette::getMsgIdxNormalSkill(uHuman* pPlayer, u32 uMsgIdx) {
    if (pPlayer == nullptr) {
        return uMsgIdx;
    }
    switch (pPlayer->getJob()) {
    case nHuman::JOB_ID_01:
        if (uMsgIdx == 2 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 3;
        }
        break;
    case nHuman::JOB_ID_02:
        if (uMsgIdx == 2 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 3;
        } else if (uMsgIdx == 12 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 13;
        }
        break;
    case nHuman::JOB_ID_04:
        if (uMsgIdx == 1 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_01) > 0) {
            return 2;
        } else if (uMsgIdx == 3 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 4;
        }
        break;
    case nHuman::JOB_ID_05:
        if (uMsgIdx == 2 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_01) > 0) {
            return 3;
        } else if (uMsgIdx == 8 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_03) > 0) {
            return 9;
        }
        break;
    case nHuman::JOB_ID_07:
        if (uMsgIdx == 2 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 3;
        }
        break;
    case nHuman::JOB_ID_09: {
        u32 lv = pPlayer->getNormalSkillLv(cHumanActId::getNormalSkillId(nHuman::ACT_JOB_09_SP_ALCHEMY_START, nHuman::JOB_ID_09));
        if (uMsgIdx == 4 && lv > 0) {
            return 5;
        } else if (uMsgIdx == 10 && lv > 0) {
            return 11;
        }
        break;
    }
    case nHuman::JOB_ID_10:
        if (uMsgIdx == 4 && pPlayer->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > 0) {
            return 5;
        }
        break;
    default:
        break;
    }
    return uMsgIdx;
}

