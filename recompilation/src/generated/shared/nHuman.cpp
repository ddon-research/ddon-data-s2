// Reconstructed from the game's DWARF debug information.
#include <system_error>
#include "../../MT/MtDTI.h"
#include "../../DD_ONLINE/prog/cActList.h"
#include "../../DD_ONLINE/prog/cHmActCatch.h"
#include "../../DD_ONLINE/prog/cHumanEnemyAction.h"
#include "nGUIExt.constants.h"
#include "nGUIItem.constants.h"
#include "nSound.constants.h"

namespace nHuman {
extern const cActList HumanCaughtActList[17] = {
    cActList(&cHmActCaughtBeardownStart::DTI, 263, cActParam(256, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtBeardownSuccess::DTI, 265, cActParam(296, 0, 0, 12290, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtBeardownLoop::DTI, 265, cActParam(286, 297, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 24, 16)),
    cActList(&cHmActCaughtBeardownFailed::DTI, 256, cActParam(298, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtBeardownEscape::DTI, 256, cActParam(298, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtBeardownCancel::DTI, 256, cActParam(298, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtStart::DTI, 263, cActParam(256, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtSuccess::DTI, 265, cActParam(303, 0, 0, 12296, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtLoop::DTI, 265, cActParam(303, 303, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 24, 16)),
    cActList(&cHmActCaughtFailed::DTI, 256, cActParam(256, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtEscape::DTI, 256, cActParam(341, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtCancel::DTI, 256, cActParam(256, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtSuccess::DTI, 265, cActParam(297, 0, 0, 12301, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtLoop::DTI, 265, cActParam(297, 297, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 24, 16)),
    cActList(&cHmActCaughtFailed::DTI, 256, cActParam(267, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtEscape::DTI, 256, cActParam(289, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
    cActList(&cHmActCaughtCancel::DTI, 256, cActParam(267, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(4, 32, 26, 16)),
};
}

namespace nHuman {
extern const cActList HumanEnemyActList[11] = {
    cActList(&cHumanActAtkHerald::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cHumanActAtkHerald::DTI, 256, cActParam(1, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cHumanActAtkHerald::DTI, 256, cActParam(2, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cHumanActAtkHerald::DTI, 256, cActParam(3, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cHumanActAtkHerald::DTI, 256, cActParam(4, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cHumanActReturnTerritoryWarp::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(5, 2, 26, 16)),
    cActList(&cHumanActEm011040Kick::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 2, 180.0f), cActNetParam(0, 2, 26, 16)),
    cActList(&cHumanActEm011040Summon::DTI, 256, cActParam(0, 0, 0, 0, 150.0f, 0.0f, 0.0f, 0.0f, 0, 0, -1.0f), cActNetParam(0, 2, 26, 16)),
    cActList(&cHumanActEm011041Magic::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 8, 21, 4)),
    cActList(&cHumanActEm011041SummonPre::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
    cActList(&cHumanActEm011041Summon::DTI, 256, cActParam(0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 4, 0, -1.0f), cActNetParam(0, 2, 26, 4)),
};
}
