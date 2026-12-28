#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtString;

namespace nStageSetUtility {
    enum PATH_FLAG
    {
        PATH_FOR_RESOURCE_CREATE = 0,
    };
}  // namespace nStageSetUtility

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;

namespace nStageSetUtility {

    MtString getStageFolderPath(u32 stageNo, PATH_FLAG pathFlags);
    MtString getStageFolderEtcPath(u32 stageNo, PATH_FLAG pathFlags);
    MtString getResPath_EtcPlusStageNo(u32 stageNo, PATH_FLAG pathFlags);
    MtString getResPath_LayoutGroupParamList(u32 stageNo, u32 lotType, PATH_FLAG pathFlags);
    MtString getResPath_LayoutGroupParam(u32 stageNo, u32 lotType, u32 groupNo, PATH_FLAG pathFlags);
    MtString getResPath_LayoutLot(u32 stageNo, u32 lotType, u32 z, u32 x, u32 group, PATH_FLAG pathFlags);
    MtString getResPath_StageInfo(u32 stageNo, PATH_FLAG pathFlags);
    MtString getResPath_StageJoint(u32 stageNo, PATH_FLAG pathFlags);
    MtString getResPath_StageCustom(u32 stageNo, PATH_FLAG pathFlags);
    MtString getVersionStringFromVersion(u32 version);
    u32 countBitsInU32MostlyZero(u32 number);
    MtString getLastTokenOfResPath(MT_CTSTR resPath, MT_CHAR delimiter);

}  // namespace nStageSetUtility

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtString.h"

inline MtString nStageSetUtility::getStageFolderEtcPath(u32 stageNo, nStageSetUtility::PATH_FLAG pathFlags) {
    MtString stageFolderEtcPath;
    stageFolderEtcPath.format("%s\\etc", getStageFolderPath(stageNo, pathFlags).ptr());
    return stageFolderEtcPath;
}

inline MtString nStageSetUtility::getStageFolderPath(u32 stageNo, nStageSetUtility::PATH_FLAG pathFlags) {
    MtString stageFolderShortPath;
    stageFolderShortPath.format("scr\\st%04d", stageNo);
    return stageFolderShortPath;
}
