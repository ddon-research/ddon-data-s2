// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIEntryBoardInfo.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "nDDOUtility.h"
#include "rArchiveListArray.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uGUIEntryBoardInfo::uGUIEntryBoardInfo() : uGUIsMenuBase(4u, false) {
    memset(static_cast<void*>(&mDataInst), 0, 360ul);
    mDataArray.mAutoDelete = true;
    mFirst = true;
    mReqChangeWindow = false;
    mReqCancel = false;
    mIsExecuteCtrl = true;
    mTblGuide[0].mIsIgnoreModifier = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3417) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 3421) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3423) = 0;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3396) = 0;
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_BLANK;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mEndType = 0;
    mpVCtrl = nullptr;
    mpButtonCtrl = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIEntryBoardInfo"), 0u, false);
    mOpenSeNo = 36;
}

