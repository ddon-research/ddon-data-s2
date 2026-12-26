// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nNpc.h"
#include "../../MT/MtMath.h"
#include "cpEquip.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 getBankFromMotionNo(u32 motionNo); }

__attribute__((weak)) u32 nNpc::actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param) {
    DDON_STUB("nNpc::actTalkTurnInit")
    return {};
}

__attribute__((weak)) u32 nNpc::actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param) {
    DDON_STUB("nNpc::actTalkTurnMove")
    return {};
}

u32 nNpc::getBankFromMotionNo(u32 motionNo) {
    return motionNo & 0xFF00u;
}

