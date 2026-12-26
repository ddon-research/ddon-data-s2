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

__attribute__((weak)) u32 nGUIActionPalette::getMsgIdxNormalSkill(uHuman* pPlayer, u32 uMsgIdx) {
    DDON_STUB("nGUIActionPalette::getMsgIdxNormalSkill")
    return {};
}

