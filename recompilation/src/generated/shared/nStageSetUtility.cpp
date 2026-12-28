// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nStageSetUtility.h"
#include "../../MT/MtString.h"
#include "../../DD_ONLINE/prog/rLayout.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtString nStageSetUtility::getResPath_LayoutGroupParamList(u32 stageNo, u32 lotType, nStageSetUtility::PATH_FLAG pathFlags) {
    MtString gplPath;
    gplPath.format("%s\\st%04d%s%s", getStageFolderEtcPath(stageNo, pathFlags).ptr(), stageNo, rLayout::typeKeyWord[lotType], "");
    return gplPath;
}

u32 nStageSetUtility::countBitsInU32MostlyZero(u32 number) {
    u32 count = 0;
    while (number != 0) {
        number &= number - 1;
        count++;
    }
    return count;
}

