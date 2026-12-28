// Reconstructed from the game's DWARF debug information.
#include <system_error>
#include "MtDTI.h"
#include "../DD_ONLINE/prog/cActList.h"
#include "../DD_ONLINE/prog/cEmAct015720.h"
#include "../DD_ONLINE/prog/cEmActDamage.h"
#include "../DD_ONLINE/prog/cEmActNormal.h"
#include "../generated/shared/nGUIExt.constants.h"
#include "../generated/shared/nGUIItem.constants.h"
#include "../generated/shared/nSound.constants.h"

namespace nEnemyAction015720 {
extern const cActList Enemy015720ActionList[20] = {
    cActList(&cEmAct015720ToDown::DTI, 257, cActParam(539, 0, 0, 16385, 16386.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 26, 16)),
    cActList(&cEmAct015720ChanceDown::DTI, 257, cActParam(552, 0, 0, 16389, 60.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 24, 0)),
    cActList(&cEmAct015720ActDead::DTI, 261, cActParam(575, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 52, 26, 16)),
    cActList(&cEmAct015720FallToDown::DTI, 258, cActParam(69, 0, 0, 16388, 1.0f, 0.0f, -1.2f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 52, 26, 16)),
    cActList(&cEmAct015720CrushLandingToDown::DTI, 257, cActParam(580, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 0, 26, 4)),
    cActList(&cEmAct015720ChanceDownPreGetup::DTI, 257, cActParam(1025, 0, 0, 16390, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 26, 16)),
    cActList(&cEmAct015720GetupFromChanceDown::DTI, 257, cActParam(565, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 26, 16)),
    cActList(&cEmActShrink::DTI, 257, cActParam(1024, 0, 0, 0, 2.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 52, 26, 16)),
    cActList(&cEmAct015720ToDown::DTI, 257, cActParam(540, 0, 0, 16393, 16394.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 26, 16)),
    cActList(&cEmAct015720ChanceDown::DTI, 257, cActParam(554, 0, 0, 16397, 60.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 24, 0)),
    cActList(&cEmAct015720ActDead::DTI, 261, cActParam(575, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 52, 26, 16)),
    cActList(&cEmAct015720FallToDown::DTI, 258, cActParam(69, 0, 0, 16396, 1.0f, 0.0f, -1.2f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 52, 26, 16)),
    cActList(&cEmAct015720CrushLandingToDown::DTI, 257, cActParam(580, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 0, 26, 4)),
    cActList(&cEmAct015720ChanceDownPreGetup::DTI, 257, cActParam(1026, 0, 0, 16398, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 26, 16)),
    cActList(&cEmAct015720GetupFromChanceDown::DTI, 257, cActParam(568, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 2, 26, 16)),
    cActList(&cEmActNmlTraceMove::DTI, 257, cActParam(11, 12, 0, 0, 1.0f, 50.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 25, 0)),
    cActList(&cEmActNmlTraceMove::DTI, 257, cActParam(36, 37, 0, 0, 1.0f, 50.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 25, 0)),
    cActList(&cEmActNmlTraceMove::DTI, 257, cActParam(39, 40, 0, 0, 1.0f, 50.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 25, 0)),
    cActList(&cEmActNmlTraceMove::DTI, 257, cActParam(42, 43, 0, 0, 1.0f, 50.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(2, 2, 25, 0)),
    cActList(&cEmActShrink::DTI, 257, cActParam(1027, 0, 0, 0, 2.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(1, 52, 26, 16)),
};
}
