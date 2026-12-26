// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIEntryBoardSearch.h"
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "nDDOUtility.h"
#include "rArchiveListArray.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uGUIEntryBoardSearch::uGUIEntryBoardSearch() : uGUIsMenuBase(0u, false) {
    memset(static_cast<void*>(&mDataInst), 0, 516ul);
    mTextBoxId = TEXTBOX_NUM;
    mTblGuide[0].mIsIgnoreModifier = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 8049) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 8053) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 8055) = 0;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 8028) = 0;
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_BLANK;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTabType = 0;
    mEndType = 0;
    mpTabCtrl = nullptr;
    mpClickCtrk = nullptr;
    mpHCtrl = nullptr;
    mpVCtrl = nullptr;
    mpButtonCtrl = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIEntryBoardSearch"), 0u, false);
}

