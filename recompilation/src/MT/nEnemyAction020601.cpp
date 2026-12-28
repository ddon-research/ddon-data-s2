// Reconstructed from the game's DWARF debug information.
#include <system_error>
#include "MtDTI.h"
#include "../DD_ONLINE/prog/cActList.h"
#include "../DD_ONLINE/prog/cEmActAttack.h"
#include "../generated/shared/nGUIExt.constants.h"
#include "../generated/shared/nGUIItem.constants.h"
#include "../generated/shared/nSound.constants.h"

namespace nEnemyAction020601 {
extern const cActList Enemy020601ActionList[6] = {
    cActList(&cEmActAtkMiddle::DTI, 257, cActParam(276, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
    cActList(&cEmActAtkMiddle::DTI, 257, cActParam(277, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
    cActList(&cEmActAtkJump::DTI, 258, cActParam(286, 287, 0, 16387, 10.0f, 35.0f, -3.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
    cActList(&cEmActAtkJumpLanding::DTI, 257, cActParam(288, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 0, 26, 4)),
    cActList(&cEmActAtkJump::DTI, 258, cActParam(292, 293, 2, 16389, 10.0f, 35.0f, -3.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 26, 16)),
    cActList(&cEmActAtkJumpLanding::DTI, 257, cActParam(294, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 0, 26, 4)),
};
}
