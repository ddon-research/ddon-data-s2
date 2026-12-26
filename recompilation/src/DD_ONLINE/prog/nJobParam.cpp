// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nJobParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nJobParam::cHumanBaseInfo::setFinalMaxHP(f32 hp) {
    setFinalMaxHPPrivate(hp);
    setFinalMaxHPCheatCheck(hp);
}

f32 nJobParam::cHumanBaseInfo::getFinalMaxHP() const {
    return mFinalMaxHP_pri;
}

f32 nJobParam::cHumanBaseInfo::getFinalMaxHPCheatCheck() const {
    return static_cast<float>(~getFinalMaxHPCheatCheckPrivate());
}

const MtDTI& nJobParam::cJobInfo::getDTI() const {
    return nJobParam::cJobInfo::DTI;
}

