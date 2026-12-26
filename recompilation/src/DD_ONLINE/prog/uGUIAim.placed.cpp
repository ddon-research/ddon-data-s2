// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIAim.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIAim.h"
#include "rArchiveListArray.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uGUIAim::uGUIAim() : uGUIBase(0u, false) {
    mData.mpINST_Null = nullptr;
    mData.mpINST_Null_all = nullptr;
    mData.mpINST_fix_gauge00 = nullptr;
    mData.mpOBJ_fix_gauge00_f_Null_distance = nullptr;
    mData.mpOBJ_fix_gauge00_distance = nullptr;
    mData.mpOBJ_fix_gauge00_distance_shadow = nullptr;
    mData.mpOBJ_fix_gauge00_Null_blur = nullptr;
    mData.mpOBJ_fix_gauge00_base = nullptr;
    mData.mpOBJ_fix_gauge00_f_leftdown = nullptr;
    mData.mpOBJ_fix_gauge00_f_lefttop = nullptr;
    mData.mpOBJ_fix_gauge00_f_rightdown = nullptr;
    mData.mpOBJ_fix_gauge00_f_righttop = nullptr;
    mData.mpINST_seaker = nullptr;
    mData.mpINST_maker = nullptr;
    mData.mpINST_earcher_reticle = nullptr;
    mData.mpINST_fix_earcher_critical = nullptr;
    mData.mpINST_earcher_maker = nullptr;
    mData.mpINST_earcher_fullgage = nullptr;
    mpGUIRes = nullptr;
    mMode = static_cast<uGUIAim::MODE>(0);
    mTargetMarkerScales.elems[0] = 1.0f;
    mTargetMarkerScales.elems[1] = 1.0f;
    mTargetMarkerScales.elems[2] = 1.0f;
    mIsMagicBowShot = true;
    mBaseF |= 32u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIAim"), 0u, false);
}

