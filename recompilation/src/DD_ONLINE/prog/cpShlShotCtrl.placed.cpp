// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpShlShotCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "cpComponent.h"
#include "nDDOUtility.h"
#include "nHumanMsg.h"
#include "rShotReqInfo2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cpShlShotCtrl::cpShlShotCtrl() {
    mShotCnt = 0;
    mFastShotCnt = 0;
    mpShlOwner = nullptr;
    mprShlParamList = nullptr;
    mpCommonShlParamList = nullptr;
    mprShotReqInfo = nullptr;
    mprShotReqInfo2 = nullptr;
    mShlShotReqArray.clear(true);
    mShlShotReqArray.setAutoDelete(true);
    mpModel = nullptr;
    mTargetUId = 0;
    mLockOnIndex = 0;
    mPawnTargetUId = 0;
    mPawnLockOnIndex = 0;
}

