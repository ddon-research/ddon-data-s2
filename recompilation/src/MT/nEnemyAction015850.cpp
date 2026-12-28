// Reconstructed from the game's DWARF debug information.
#include <system_error>
#include "MtDTI.h"
#include "../DD_ONLINE/prog/cActList.h"
#include "../DD_ONLINE/prog/cEmAct015850.h"
#include "../generated/shared/nGUIExt.constants.h"
#include "../generated/shared/nGUIItem.constants.h"
#include "../generated/shared/nSound.constants.h"

namespace nEnemyAction015850 {
extern const cActList Enemy015850ActionList[3] = {
    cActList(&cEmAct015850AtkDashMove::DTI, 257, cActParam(296, 297, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 21, 16)),
    cActList(&cEmAct015850AtkDashEnd::DTI, 257, cActParam(298, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
    cActList(&cEmAct015850AtkDashFinish::DTI, 257, cActParam(299, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
};
}
