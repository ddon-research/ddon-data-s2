// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
#include "cOmControl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtSynchronize.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cDDMaterialCtrl.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cOmComponent.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneLayout.h"
#include "cZoneUnitCtrl.h"
#include "cpComponent.h"
#include "cpLayout.h"
#include "cpOmGather.h"
#include "cpRootComponent.h"
#include "cpTransparencyCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rAIFSM.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rGUIMessage.h"
#include "rLayoutGroupParam.h"
#include "rOmParam.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uOmInstancing.h"
#include "uOmModel.h"
#include "uOmSwingModel.h"
#include "uPlayer.h"
#include "uSoundGenerator.h"
#include "uSoundZoneBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cOmControl::InputLot::MyDTI::newInstance() const {
    return new (16u) cOmControl::InputLot;
}

cOmControl::InputLot::InputLot() {
    mOmID = -1;
    mPos = MtVector3::Zero;
    mQuat = MtQuaternion::Identity;
    mScale = MtVector3::One;
    mLayoutId = nLayout::stLayoutID(1023u, 65535u);
    mSetNo = -1;
    mpGroupParam = nullptr;
    mSplitId = nLayout::stSplitID(0u, 0u);
    mUniqueId = 0;
    mbOffAutoEFF = false;
    mbOffOnlyAutoEFF = false;
    mbOpenFlag = false;
    mbEnableSyncLight = false;
    mbEnableZone = true;
    mInitMtnNo = 0;
    mAreaMasterNo = 0;
    mWarpPointId = 0;
    mKeyNo = 0;
    mQuestFlag = 0;
    mAreaReleaseNo = 0;
    mAreaReleaseON = false;
    mAreaReleaseOFF = false;
    mHeight = 5;
    mKeyItemNo = 0;
    mWallType = 0;
    MtVector3 extent(50.0f, 50.0f, 50.0f);
    mNavOBB.initialize(extent, MtMatrix::Identity);
    mNavOBBExtent = extent;
    mStageNo[0] = 0;
    mStageNo[1] = 0;
    mStageNo[2] = 0;
    mStartPosNo[0] = 0;
    mStartPosNo[1] = 0;
    mStartPosNo[2] = 0;
    mQuestNo[0] = 0;
    mQuestNo[1] = 0;
    mQuestNo[2] = 0;
    mQuestFlagNo[0] = 0;
    mQuestFlagNo[1] = 0;
    mQuestFlagNo[2] = 0;
    mSpotId[0] = 0;
    mSpotId[1] = 0;
    mSpotId[2] = 0;
    mIsQuest = false;
    mGatheringType = 0;
    mIsGatherEnemy = false;
    mGatherEnemyUID = 0;
    mListStat = 0;
    mBoardID = 0;
    mDropId = 0;
    mQuestId = 0;
    mUID[0] = 0;
    mUID[1] = 0;
    mUID[2] = 0;
    mUID[3] = 0;
    mTransition[0] = 0;
    mTransition[1] = 0;
    mTransition[2] = 0;
    mTransition[3] = 0;
    mState[0] = 0;
    mState[1] = 0;
    mState[2] = 0;
    mState[3] = 0;
    for (u32 cnt = 0; cnt < 4; cnt++) {
        mCamEvNo[cnt] = -1;
    }
    mPLCount = 1;
    mbPRT = false;
    mPRTPos = MtVector3::Zero;
    mPRTScale = 1.0f;
    mQuestID = 0;
    mBreakUID = 0;
    mFallHeight = 800.0f;
    mRange = 400.0f;
    mGrp = 0;
    mIsAll = true;
    mIsOneTime = true;
    mbReqLever = false;
    mLeverCamEvNo = -1;
    mTextNo = 0;
    mTextQuestNo = 0;
    mTextType = 0;
    mStoneLevel = 0;
    mbWaitBowlOfLife = true;
    mbFullBowlOfLife = false;
    mbSetEM = false;
    mbInvisible = false;
    mHealType = 0;
    mAddGroupNo = -1;
    mAddSubGroupNo = -1;
    mBadRadius = 10.0f;
    mBadHeight = 10.0f;
    mBadPos = MtVector3::Zero;
    mBreakHitNum = 1;
    mbNoSbc = false;
    mbMyQuest = false;
    memset(mWarpPos, 0, sizeof(mWarpPos));
}

cOmControl::InputLot::~InputLot() {
}

MtVector3 cOmControl::getWorldPos() const {
    uBaseModel* pub = this->mpuModel;
    if (pub != nullptr) {
        return pub->getWorldPos();
    }
    return MtVector3(this->mLot.mPos);
}

const cOmParam* cOmControl::getOmParam() const {
    return sOmManager::getInstance()->findOmParam(mOmID);
}

void cOmControl::updateSbc(MtMatrix& mtx) {
    if (!mbEnableSBC) {
        return;
    }
    sCollision::getInstance()->lockSystem();
    for (u32 type = 0; type < 2; type++) {
        for (u32 index = 0; index < 2; index++) {
            sCollision::SBC_HANDLE handle = mhSbc[type][index];
            if (handle != sCollision::INVALID_HANDLE) {
                sCollision::getInstance()->setMatrixAll(handle, &mtx, true);
                u32 ctype;
                switch (type) {
                case 0:
                    ctype = sCollision::TYPE_00;
                    break;
                case 1:
                    ctype = sCollision::TYPE_01;
                    break;
                default:
                    ctype = 0;
                    break;
                }
                sCollision::getInstance()->setType(handle, ctype);
            }
        }
    }
    sCollision::getInstance()->unlockSystem();
}

__attribute__((weak)) void cOmControl::initSbc() {
    DDON_STUB("cOmControl::initSbc")
    /* stub */
}

void cOmControl::setActiveAllSbcParts(bool act) {
    unsigned int v0_10 = mhSbc[0][0];
    if (v0_10 != 0xFFFFFFFFu) {
        sCollision* t0 = sCollision::getInstance();
        if (v0_10 < t0->getSbcSize()) {
            if (t0->mSbcArray.mpArray[v0_10] != nullptr) {
                u32 num = static_cast<sCollision::Sbc*>(t0->mSbcArray.mpArray[v0_10])->getPartsNum();
                if (num != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v0_10, i0_3, act);
                        if (num != (i0_3 + 1u)) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    unsigned int v2_10 = mhSbc[0][1];
    if (v2_10 != 0xFFFFFFFFu) {
        sCollision* t1 = sCollision::getInstance();
        if (v2_10 < t1->getSbcSize()) {
            if (t1->mSbcArray.mpArray[v2_10] != nullptr) {
                u32 v2_11 = static_cast<sCollision::Sbc*>(t1->mSbcArray.mpArray[v2_10])->getPartsNum();
                if (v2_11 != 0) {
                    for (unsigned int i2_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v2_10, i2_3, act);
                        if (v2_11 != (i2_3 + 1u)) {
                            i2_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    unsigned int v4_10 = mhSbc[1][0];
    if (v4_10 != 0xFFFFFFFFu) {
        sCollision* t2 = sCollision::getInstance();
        if (v4_10 < t2->getSbcSize()) {
            if (t2->mSbcArray.mpArray[v4_10] != nullptr) {
                u32 v4_11 = static_cast<sCollision::Sbc*>(t2->mSbcArray.mpArray[v4_10])->getPartsNum();
                if (v4_11 != 0) {
                    for (unsigned int i4_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v4_10, i4_3, act);
                        if (v4_11 != (i4_3 + 1u)) {
                            i4_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    unsigned int v6_11 = mhSbc[1][1];
    if (v6_11 != 0xFFFFFFFFu) {
        sCollision* t3 = sCollision::getInstance();
        if (v6_11 < t3->getSbcSize()) {
            if (t3->mSbcArray.mpArray[v6_11] != nullptr) {
                u32 v6_10 = static_cast<sCollision::Sbc*>(t3->mSbcArray.mpArray[v6_11])->getPartsNum();
                if (v6_10 != 0) {
                    for (unsigned int i6_3 = 0;;) {
                        sCollision::getInstance()->setPartsActive(v6_11, i6_3, act);
                        if (v6_10 != (i6_3 + 1u)) {
                            i6_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cOmControl::setActiveSbc(bool act, u32 type, u32 index, u32 parts) {
    if (type >= 2 || index >= 2) {
        return;
    }
    sCollision::SBC_HANDLE handle = mhSbc[type][index];
    if (handle == 0xFFFFFFFFu) {
        return;
    }
    sCollision::getInstance()->setPartsActiveID(handle, parts, act);
}

void cOmControl::eraseSbc() {
    if (!mbEnableSBC) {
        return;
    }
    if (!mLot.mbNoSbc) {
        sCollision::getInstance()->lockSystem();
        if (mhSbc[0][0] != 0xFFFFFFFFu) {
            sCollision::getInstance()->unregistResource(mhSbc[0][0]);
            mhSbc[0][0] = 0xFFFFFFFF;
        }
        mprSbc[0][0].res_ptr<rCollision>::releasePtr();
        if (mhSbc[0][1] != 0xFFFFFFFFu) {
            sCollision::getInstance()->unregistResource(mhSbc[0][1]);
            mhSbc[0][1] = 0xFFFFFFFF;
        }
        mprSbc[0][1].res_ptr<rCollision>::releasePtr();
        if (mhSbc[1][0] != 0xFFFFFFFFu) {
            sCollision::getInstance()->unregistResource(mhSbc[1][0]);
            mhSbc[1][0] = 0xFFFFFFFF;
        }
        mprSbc[1][0].res_ptr<rCollision>::releasePtr();
        if (mhSbc[1][1] != 0xFFFFFFFFu) {
            sCollision::getInstance()->unregistResource(mhSbc[1][1]);
            mhSbc[1][1] = 0xFFFFFFFF;
        }
        mprSbc[1][1].res_ptr<rCollision>::releasePtr();
        mbEnableSBC = false;
        sCollision::getInstance()->unlockSystem();
    }
}

void cOmControl::moveSbc() {
    if (!mbEnableSBC) {
        return;
    }
    if (mLot.mbNoSbc) {
        return;
    }
    const cOmParam* pparam = getOmParam();
    if (pparam != nullptr) {
        if (pparam->mUseComponent & 0xA040000) {
            mbDirty = true;
            return;
        }
    }
    if (mbDirty) {
        bool isupdate = true;
        for (u32 type = 0; type < 2; type++) {
            for (u32 index = 0; index < 2; index++) {
                if (!mprSbc[type][index].isNull() && mhSbc[type][index] == static_cast<sCollision::SBC_HANDLE>(-1)) {
                    isupdate = false;
                }
            }
        }
        if (isupdate) {
            mDirtyCount++;
            if (!(mDirtyCount < 2)) {
                MtMatrix mat;
                mat.setScale(mLot.mScale);
                mat.setRotateQuaternion(mLot.mQuat);
                mat.m[3] = MtVector4(sWorldOffset::getInstance()->getOffsetPos(mLot.mPos), 1.0f);
                updateSbc(mat);
                mbDirty = false;
            }
        }
    }
    cOmControl* pctrl = this;
    bool isOK = false;
    if (mLot.mAreaMasterNo == 0) {
        if (mLot.mbOpenFlag) {
            isOK = true;
        }
    } else {
        isOK = static_cast<sQuestManagerExt*>(sQuestManagerExt::getInstance())->isAreaRelease(mLot.mAreaMasterNo);
    }
    if (isOK) {
        if (mLot.mQuestID != 0 && mLot.mQuestFlag != 0) {
            isOK = sOmManager::getInstance()->isQuestFlag(pctrl, mLot.mQuestFlag, nQuest::QUEST_ID(mLot.mQuestID));
        }
    }
    if (pparam != nullptr) {
        if (pparam->mUseComponent & 2) {
            u32 rno = mPacket.getRno();
            if (rno == 19) {
                isOK = true;
            }
            if (isOK) {
                setActiveAllSbcParts(false);
                setActiveSbc(true, 0, 0, 1);
                setActiveSbc(true, 1, 0, 1);
                if (mOmID == 510380) {
                    if (mPacket.getOpposite() == 0) {
                        setActiveSbc(true, 0, 0, 21);
                        setActiveSbc(true, 1, 0, 21);
                    } else {
                        setActiveSbc(true, 0, 0, 22);
                        setActiveSbc(true, 1, 0, 22);
                    }
                }
            }
        }
    }
    switch (mOmID) {
    case 502832:
    case 502843:
    case 510270:
    case 511233:
    case 522420:
    case 522421:
    case 522422:
    case 522423:
    case 522424:
    case 522470:
    case 522480:
    case 522490:
        if (!isOK) {
            uBaseModel* pubm = getUnit();
            if (pubm != nullptr) {
                pubm->setPartsDispAll(false);
                pubm->setPartsDisp(true, 1);
                pubm->setPartsDisp(true, 11);
            }
            setActiveAllSbcParts(false);
            setActiveSbc(true, 0, 0, 1);
            setActiveSbc(true, 1, 0, 1);
            setActiveSbc(true, 0, 0, 11);
            setActiveSbc(true, 1, 0, 11);
        } else {
            uBaseModel* pubm = getUnit();
            if (pubm != nullptr) {
                pubm->setPartsDispAll(false);
                pubm->setPartsDisp(true, 1);
                pubm->setPartsDisp(true, 21);
            }
            setActiveAllSbcParts(false);
            setActiveSbc(true, 0, 0, 1);
            setActiveSbc(true, 1, 0, 1);
            setActiveSbc(true, 0, 0, 21);
            setActiveSbc(true, 1, 0, 21);
            mbMapNone = true;
        }
        break;
    }
}

void cOmControl::setActiveScrSbc(bool act) {
    if (mhSbc[0][0] == 0xFFFFFFFFu) {
        return;
    }
    sCollision::getInstance()->setPartsActiveID(mhSbc[0][0], 0xFFFFFFFFu, act);
}

void cOmControl::setActiveEfcSbc(bool act) {
    if (mhSbc[1][0] == 0xFFFFFFFFu) {
        return;
    }
    sCollision::getInstance()->setPartsActiveID(mhSbc[1][0], 0xFFFFFFFFu, act);
}

bool cOmControl::isEnableCtrl() const {
    return mRnoState == 0;
}

MtObject* cOmTreeControl::MyDTI::newInstance() const {
    return new (16u) cOmTreeControl;
}

void* cOmTreeControl::operator new(size_t sz, u32 align) {
    return cOmTreeControl::getAllocator()->memAlloc(sz, align, cOmTreeControl::DTI.getID());
}

cOmTreeControl::cOmTreeControl() {
    mbEnableArc = false;
    mbOmInsAdd = false;
    for (u32 type = 0; type < 2; type++) {
        for (u32 index = 0; index < 2; index++) {
            mprSbc[type][index] = nullptr;
            mhSbc[type][index] = -1;
        }
    }
    mbEnableSBC = false;
    mhZoneScr = cZoneLayout::INVALID_HANDLE;
    mhZoneEfc = cZoneLayout::INVALID_HANDLE;
    mOmID = InvalidOmID;
    mpOmParam = nullptr;
    mUniqueId = 0;
    mbDirty = true;
    mDirtyCount = 0;
}

cOmTreeControl::~cOmTreeControl() {
    eraseSbc();
}

void cOmTreeControl::eraseSbc() {
    if (!mbEnableSBC) {
        return;
    }
    sCollision::getInstance()->lockSystem();
    if (mhSbc[0][0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->unregistResource(mhSbc[0][0]);
        mhSbc[0][0] = 0xFFFFFFFF;
    }
    mprSbc[0][0].res_ptr<rCollision>::releasePtr();
    if (mhSbc[0][1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->unregistResource(mhSbc[0][1]);
        mhSbc[0][1] = 0xFFFFFFFF;
    }
    mprSbc[0][1].res_ptr<rCollision>::releasePtr();
    if (mhSbc[1][0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->unregistResource(mhSbc[1][0]);
        mhSbc[1][0] = 0xFFFFFFFF;
    }
    mprSbc[1][0].res_ptr<rCollision>::releasePtr();
    if (mhSbc[1][1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->unregistResource(mhSbc[1][1]);
        mhSbc[1][1] = 0xFFFFFFFF;
    }
    mprSbc[1][1].res_ptr<rCollision>::releasePtr();
    sCollision::getInstance()->unlockSystem();
    mbEnableSBC = false;
}

MtObject* cOmControl::MyDTI::newInstance() const {
    return new (16u) cOmControl;
}

void* cOmControl::operator new(size_t sz, u32 align) {
    return cOmControl::getAllocator()->memAlloc(sz, align, cOmControl::DTI.getID());
}

cOmControl::cOmControl() {
    mOmID = InvalidOmID;
    mpOmParam = nullptr;
    mpuModel = nullptr;
    mpuModel2 = nullptr;
    mpuSndGen = nullptr;
    mbOmIns = false;
    mbTree = false;
    mbOmInsAdd = false;
    mRnoState = 0;
    mCtrlType = 0;
    mCtrlRno = 0;
    mIsQuest = false;
    mbEnableArc = false;
    mbMoveArc = false;
    mLoadLen = 0.0f;
    mbHasCtrl = false;
    mCtrlState = 0;
    mbHasLink = false;
    mCommunicateData.mbReceive = false;
    mCommunicateData.mbUseItem = false;
    mCommunicateData.mbWarpReq = false;
    mCommunicateData.mbWarpOK = false;
    mbBreak = false;
    mPacket.setU32(0);
    mQuestNo = 0;
    mStageNo = -1;
    mbEnableSBC = false;
    for (u32 type = 0; type < 2; type++) {
        for (u32 index = 0; index < 2; index++) {
            mprSbc[type][index] = nullptr;
            mhSbc[type][index] = -1;
        }
    }
    mbDisableTimeSplit = true;
    mRnoTS = 0;
    mbCalledItemBreak = false;
    mbItemBreak = false;
    mbItemUsed = false;
    mbMapNone = false;
    mbBeacon = false;
    mbBeaconTime = 0;
    mMapIcon = 0;
    mbDirty = true;
    mDirtyCount = 0;
    mRnoIns = 0;
    mbSaveInsSync = false;
    mpCtrlBreak = nullptr;
    mFloorGroupNo = -1;
}

cOmControl::~cOmControl() {
    eraseSbc();
    if (getOmID() == 603000 || getOmID() == 603001 || getOmID() == 522350) {
        sOmManager::getInstance()->remove603000(this);
    }
    killUnit();
    killInsUnit();
    if (mbEnableArc) {
        mbEnableArc = false;
        sOmManager::getInstance()->releaseOmArcLoaderLock(mOmID, static_cast<u32>(reinterpret_cast<uintptr>(this)));
    }
    const cOmParam* param = getOmParam();
    if (param != nullptr && (param->mUseComponent & 0x400) != 0) {
        sOmManager::getInstance()->deleteWarpList(this);
    }
}

void cOmControl::killUnit() {
    eraseZone();
    nDDOUtility::updateUnitPtr(&mpuModel);
    nDDOUtility::updateUnitPtr(&mpuModel2);
    if (mpuModel == nullptr) {
        return;
    }
    mpuModel->kill();
    mpuModel = nullptr;
    if (mpuModel2 != nullptr) {
        mpuModel2->kill();
        mpuModel2 = nullptr;
    }
    if (mpuSndGen != nullptr) {
        mpuSndGen->kill();
        mpuSndGen = nullptr;
    }
}

void cOmControl::killInsUnit() {
    if (!mbOmInsAdd) {
        return;
    }
    
    mCS.lock();
    uOmSwingInstancing* puins = mbTree
        ? sOmManager::getInstance()->getTreeInsUnit(mOmID)
        : sOmManager::getInstance()->getOmInsUnit(mOmID);
    if (puins != nullptr) {
        bool remain = puins->delInstance(mLot.mUniqueId);
        if (!remain) {
            if (mbTree) {
                sOmManager::getInstance()->deleteTreeInsUnit(puins);
            } else {
                sOmManager::getInstance()->deleteOmInsUnit(puins);
            }
        }
    }
    mCS.unlock();
    eraseSbc();
    mbOmInsAdd = false;
}

void cOmControl::initLot() {
    mOmID = mLot.mOmID;
        switch (mOmID) {
        case 522350:
            if (!mLot.mbWaitBowlOfLife) {
                sOmManager::getInstance()->add603000(this);
            }
            break;
        case 603000:
        case 603001:
            sOmManager::getInstance()->add603000(this);
            break;
    }
    const cOmParam* param = getOmParam();
    if (param != nullptr && (param->mUseComponent & 0x400) != 0) {
        sOmManager::getInstance()->addWarpList(this);
    }
    switch (mLot.mOmID) {
        case 522550:
            mbHasCtrl = true;
            sOmManager::getInstance()->linkControl(this);
            break;
        case 510430:
        case 510431:
        case 510432:
            mbHasLink = true;
            sOmManager::getInstance()->linkLink(this);
            break;
    }
}

void cOmControl::moveMapIcon() {
    const cOmParam* pparam = getOmParam();
    if (pparam == nullptr) {
        return;
    }
    cOmControl* pctrl = this;
    bool isOK = false;
    if (mLot.mAreaMasterNo == 0) {
        if (mLot.mbOpenFlag) {
            isOK = true;
        }
    } else {
        isOK = static_cast<sQuestManagerExt*>(sQuestManagerExt::getInstance())->isAreaRelease(mLot.mAreaMasterNo);
    }
    if (isOK) {
        if (mLot.mQuestID != 0 && mLot.mQuestFlag != 0) {
            isOK = sOmManager::getInstance()->isQuestFlag(pctrl, mLot.mQuestFlag, nQuest::QUEST_ID(mLot.mQuestID));
        }
    }
    bool isBlock = false;
    bool isBadStatus = false;
    switch (mOmID) {
    case 512124:
    case 512126:
        isBlock = true;
        break;
    case 522232:
    case 522233:
    case 522234:
    case 522235:
    case 522236:
        isBadStatus = true;
        break;
    case 502832:
    case 502843:
    case 510270:
    case 511233:
    case 522420:
    case 522421:
    case 522422:
    case 522423:
    case 522424:
    case 522470:
    case 522480:
    case 522490:
        if (isOK) {
            mbMapNone = true;
        } else {
            mbMapNone = false;
        }
        break;
    }
    if (pparam->mUseComponent & 2) {
        mMapIcon = 2;
        if (mPacket.getRno() == 19) {
            mMapIcon = 2;
        } else {
            if (mLot.mKeyNo != 0) {
                mMapIcon = 3;
            }
            if (mLot.mAreaMasterNo != 0) {
                bool isOK = static_cast<sQuestManagerExt*>(sQuestManagerExt::getInstance())->isAreaRelease(mLot.mAreaMasterNo);
                if (!isOK) {
                    mMapIcon = 3;
                }
            }
        }
        if (sOmManager::getInstance()->isCtrled(this)) {
            mMapIcon = 3;
            if (mPacket.getRno() == 6) {
                mMapIcon = 2;
            }
            if (mPacket.getRno() == 19) {
                mMapIcon = 2;
            }
            if (mbBeacon) {
                mMapIcon = 38;
                if (mbBeaconTime >= 3) {
                    mbBeacon = false;
                }
                mbBeaconTime++;
            }
        }
    }
    if (isBlock) {
        mMapIcon = 5;
        if (sOmManager::getInstance()->isCtrled(this)) {
            if (mPacket.getRno() == 3) {
                mMapIcon = 0;
            }
            if (mbBeacon) {
                mMapIcon = 38;
                if (mbBeaconTime >= 3) {
                    mbBeacon = false;
                }
                mbBeaconTime++;
            }
        }
    }
    if (mOmID >= 510441 && mOmID <= 510446) {
        mMapIcon = 5;
        if (sOmManager::getInstance()->isCtrled(this)) {
            if (mPacket.getRno() == 3) {
                mMapIcon = 0;
            }
            if (mbBeacon) {
                mMapIcon = 38;
                if (mbBeaconTime >= 3) {
                    mbBeacon = false;
                }
                mbBeaconTime++;
            }
        }
    }
    if (mOmID == 510470) {
        mMapIcon = 5;
        if (sOmManager::getInstance()->isCtrled(this)) {
            if (mPacket.getRno() == 3) {
                mMapIcon = 0;
            }
            if (mbBeacon) {
                mMapIcon = 38;
                if (mbBeaconTime >= 3) {
                    mbBeacon = false;
                }
                mbBeaconTime++;
            }
        }
    }
    if (mOmID == 510448) {
        mMapIcon = 5;
        if (sOmManager::getInstance()->isCtrled(this)) {
            if (mPacket.getRno() == 3) {
                mMapIcon = 0;
            }
            if (mbBeacon) {
                mMapIcon = 38;
                if (mbBeaconTime >= 3) {
                    mbBeacon = false;
                }
                mbBeaconTime++;
            }
        }
    }
    if (mOmID == 510447 || mOmID == 510471) {
        mMapIcon = 4;
        if (sOmManager::getInstance()->isCtrled(this)) {
            if (mPacket.getRno() == 6) {
                mMapIcon = 0;
            }
            if (mbBeacon) {
                mMapIcon = 38;
                if (mbBeaconTime >= 3) {
                    mbBeacon = false;
                }
                mbBeaconTime++;
            }
        }
    }
    if (mOmID >= 510430 && mOmID <= 510432) {
        mMapIcon = 3;
        if (mPacket.getRno() == 2) {
            mMapIcon = 2;
        }
        if (mPacket.getRno() == 4) {
            mMapIcon = 2;
        }
        if (mbBeacon) {
            mMapIcon = 38;
            if (mbBeaconTime >= 3) {
                mbBeacon = false;
            }
            mbBeaconTime++;
        }
    }
    if (isBadStatus) {
        mMapIcon = 37;
        if (mPacket.getRno() == 3) {
            mMapIcon = 0;
        }
    }
    if (pparam->mUseComponent & 0x380005) {
        switch (mLot.mListStat) {
        case 3:
        case 255:
            mbMapNone = true;
            break;
        }
    }
}

void cOmControl::moveCtrlEmKill() {
    const cOmParam* pparam = getOmParam();
    if (pparam == nullptr) {
        return;
    }
    if (mPacket.getGimmick()) {
        return;
    }
    bool isOK = false;
    if (pparam->mUseComponent & 2) {
        isOK = true;
    } else {
        switch (pparam->mOmID) {
        case 510441:
        case 510442:
        case 510443:
        case 510444:
        case 510445:
        case 510446:
        case 510447:
        case 510448:
        case 510470:
        case 510471:
        case 512124:
        case 512126:
            isOK = true;
            break;
        }
    }
    if (isOK) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 455), 0, nullptr, nullptr, 0, 0, true);
        mbBeacon = true;
    }
    if (pparam->mOmID == 512124 || pparam->mOmID == 512126) {
        if (mpuModel == nullptr) {
            u32 rno = 3;
            InsValue pack;
            stInsValue::Data data;
            data.mU32 = mPacket.getU32();
            data.mRno = rno;
            data.mGimmick = 1;
            pack.setU32(data.mU32);
            sendPacket(pack);
        }
    }
    if (pparam->mOmID >= 510441 && pparam->mOmID <= 510446) {
        if (mpuModel == nullptr) {
            u32 rno = 3;
            InsValue pack;
            stInsValue::Data data;
            data.mU32 = mPacket.getU32();
            data.mRno = rno;
            data.mGimmick = 1;
            pack.setU32(data.mU32);
            sendPacket(pack);
        }
    }
    if (pparam->mOmID == 510470) {
        if (mpuModel == nullptr) {
            u32 rno = 3;
            InsValue pack;
            stInsValue::Data data;
            data.mU32 = mPacket.getU32();
            data.mRno = rno;
            data.mGimmick = 1;
            pack.setU32(data.mU32);
            sendPacket(pack);
        }
    }
    if (pparam->mOmID == 510448) {
        if (mpuModel == nullptr) {
            u32 rno = 3;
            InsValue pack;
            stInsValue::Data data;
            data.mU32 = mPacket.getU32();
            data.mRno = rno;
            data.mGimmick = 1;
            pack.setU32(data.mU32);
            sendPacket(pack);
        }
    }
    if (pparam->mOmID == 510447 || pparam->mOmID == 510471) {
        if (mpuModel == nullptr) {
            u32 rno = 6;
            InsValue pack;
            stInsValue::Data data;
            data.mU32 = mPacket.getU32();
            data.mRno = rno;
            data.mGimmick = 1;
            pack.setU32(data.mU32);
            sendPacket(pack);
        }
    }
    if (pparam->mUseComponent & 2) {
        if (mpuModel == nullptr) {
            u32 rno = 19;
            InsValue pack;
            stInsValue::Data data;
            data.mU32 = mPacket.getU32();
            data.mRno = rno;
            data.mGimmick = 1;
            pack.setU32(data.mU32);
            sendPacket(pack);
        }
    }
}

void cOmControl::sendPacket(InsValue packet) {
    const u32 PacketU32 = reinterpret_cast<const u32&>(packet);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isSessionOnline(0)) {
        COmData value;
        value.m_ulKey = mLot.mUniqueId;
        value.m_ulValue = PacketU32;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOmInstantKeyValue(value);
        mCommunicateData.mbReceive = true;
        mPacket = packet;
    }
}

void cOmControl::moveCtrlNext(cOmControl* ph) {
    if (ph == nullptr) {
        return;
    }
    cOmControl* ph_next = ph;
    const cOmParam* pparam = ph_next->getOmParam();
    if (pparam == nullptr) {
        return;
    }
    if (mPacket.getGimmick()) {
        return;
    }
    if ((pparam->mUseComponent & 0x10000) != 0) {
        InsValue pack;
        stInsValue::Data data;
        data.mU32 = mPacket.getU32();
        data.mGimmick = 1;
        pack.setU32(data.mU32);
        sendPacket(pack);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 455), 0, nullptr, nullptr, 0, 0, true);
    }
}

void cOmControl::moveCtrl() {
    if (mbHasCtrl) {
        for (u32 cnt = 0; cnt < 3; cnt++) {
            u32 uniqueID = mLot.mUID[cnt];
            u32 uniqueID2 = mLot.mUID[cnt + 1];
            cOmControl* ph = sOmManager::getInstance()->getOmCtrl(uniqueID);
            cOmControl* ph_next = sOmManager::getInstance()->getOmCtrl(uniqueID2);
            if (mLot.mTransition[cnt] == 3) {
                u32 group = nLayout::getUniqueIDLayoutGroup(uniqueID);
                u32 id = nLayout::getUniqueIDLayoutID(uniqueID);
                if (mLot.mIsQuest) {
                    nLayout::stUniqueID qstId(uniqueID);
                    group = qstId.mQstLayoutGroup;
                    id = qstId.mQstLayoutId;
                }
                if (sSetManager::getInstance()->isKilledEnemy(group, id)) {
                    if (mLot.mState[cnt] == 5 && mLot.mAddGroupNo != -1 && mLot.mAddSubGroupNo != -1) {
                        sSetManager::getInstance()->requestSubGroupSetList(mLot.mAddGroupNo, mLot.mAddSubGroupNo);
                    }
                    if (ph_next && ph_next->getCtrlState() != 6) {
                        ph_next->setCtrlState(mLot.mState[cnt]);
                        ph_next->moveCtrlEmKill();
                    }
                    mLot.mTransition[cnt] = 6;
                }
            } else if (mLot.mTransition[cnt] == 4) {
                u32 group = nLayout::getUniqueIDLayoutGroup(uniqueID);
                if (mLot.mIsQuest) {
                    nLayout::stUniqueID qstId(uniqueID);
                    group = qstId.mQstLayoutGroup;
                }
                if (sSetManager::getInstance()->isKilledEnemyGroup(group)) {
                    if (mLot.mState[cnt] == 5 && mLot.mAddGroupNo != -1 && mLot.mAddSubGroupNo != -1) {
                        sSetManager::getInstance()->requestSubGroupSetList(mLot.mAddGroupNo, mLot.mAddSubGroupNo);
                    }
                    if (ph_next && ph_next->getCtrlState() != 6) {
                        ph_next->setCtrlState(mLot.mState[cnt]);
                        ph_next->moveCtrlEmKill();
                    }
                    mLot.mTransition[cnt] = 6;
                }
            }
            if (ph) {
                if (ph->getCtrlState() == mLot.mTransition[cnt] && mLot.mCamEvNo[cnt] >= 0 && sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_NORMAL && !mPacket.getGimmick()) {
                    static_cast<aStage*>(sArea::getInstance()->getArea(2))->addFSMCamEvFromName(sGame::getInstance()->getStageNo(), mLot.mCamEvNo[cnt]);
                    InsValue pack;
                    stInsValue::Data data;
                    data.mU32 = mPacket.getU32();
                    data.mGimmick = 1;
                    pack.setU32(data.mU32);
                    sendPacket(pack);
                }
                if (ph_next && ph->getCtrlState() == mLot.mTransition[cnt]) {
                    ph->setCtrlState(6);
                    if (ph_next->getCtrlState() != 6) {
                        ph_next->setCtrlState(mLot.mState[cnt]);
                        ph_next->moveCtrlNext(ph);
                    }
                }
            }
        }
    }
}

u32 cOmControl::getCtrlState() {
    return mCtrlState;
}

void cOmControl::setCtrlState(u32 v) {
    mCtrlState = v;
}

void cOmControl::moveLink() {
    if (!mbHasLink) {
        return;
    }
    bool isOK = true;
    for (u32 cnt = 0; cnt < 4; cnt++) {
        u32 uid = mLot.mUID[cnt];
        cOmControl* pctrl = sOmManager::getInstance()->getOmCtrl(uid);
        if (pctrl != nullptr) {
            switch (pctrl->mOmID) {
            case 510433:
            case 510434:
            case 510435: {
                const u32 PacketRno = pctrl->mPacket.getRno();
                if (PacketRno < 2) {
                    isOK = false;
                }
                break;
            }
            }
        }
    }
    if (isOK) {
        switch (mOmID) {
        case 510430:
        case 510431:
        case 510432: {
            const u32 PacketRno = mPacket.getRno();
            if (PacketRno < 2) {
                {
                    InsValue pack;
                    stInsValue::Data data;
                    data.mU32 = mPacket.getU32();
                    data.mRno = 2;
                    pack.setU32(data.mU32);
                    sendPacket(pack);
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 455), 0, nullptr, nullptr, 0, 0, true);
                mbBeacon = true;
                for (u32 cnt = 0; cnt < 4; cnt++) {
                    u32 uid = mLot.mUID[cnt];
                    cOmControl* pctrl = sOmManager::getInstance()->getOmCtrl(uid);
                    if (pctrl != nullptr) {
                        switch (pctrl->mOmID) {
                        case 510433:
                        case 510434:
                        case 510435: {
                            InsValue pack;
                            stInsValue::Data data;
                            data.mU32 = pctrl->mPacket.getU32();
                            data.mRno = 4;
                            pack.setU32(data.mU32);
                            pctrl->sendPacket(pack);
                            break;
                        }
                        }
                    }
                }
            }
            break;
        }
        }
    }
}

void cOmControl::exchangePacket(InsValue packet) {
    const u32 PacketU32 = reinterpret_cast<const u32&>(packet);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isSessionOnline(0)) {
        COmData value;
        value.m_ulKey = mLot.mUniqueId;
        value.m_ulValue = PacketU32;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->exchangeOmInstantKeyValue(value);
    }
}

cGatherItemList* cOmControl::getGatherItemList() {
    if (mpuModel != nullptr) {
        const MtDTI& t0 = mpuModel->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<uOmModel*>(mpuModel)->getGatherItemList();
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return nullptr;
}

u32 cOmControl::getItemGetInfoNum() {
    if (mpuModel != nullptr) {
        const MtDTI& t0 = mpuModel->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<uOmModel*>(mpuModel)->getItemGetInfoNum();
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return 0;
}

ItemGetInfo* cOmControl::getItemGetInfo(u32 idx) {
    if (mpuModel != nullptr) {
        const MtDTI& t0 = mpuModel->getDTI();
        MT_CTSTR v0_1 = uOmModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                return static_cast<uOmModel*>(mpuModel)->getItemGetInfo(idx);
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    return nullptr;
}

cpOmGather* cOmControl::getcpOmGather() {
    if (mpuModel == nullptr) {
        return nullptr;
    }
    if (!mpuModel->isKindOf(uOmModel::DTI)) {
        return nullptr;
    }
    uOmModel* puom = static_cast<uOmModel*>(mpuModel);
    cpOmGather* pcp = nullptr;
    if (puom->getRootComponent() != nullptr) {
        pcp = static_cast<cpOmGather*>(puom->getRootComponent()->find(cpOmGather::DTI, true, true));
    }
    return pcp;
}

void cOmControl::reqKillCtrl() {
    if (mRnoState != 0) {
        return;
    }
    mRnoState = 1;
}

bool cOmControl::hasSBC() {
    if (mpOmParam == nullptr) {
        return false;
    }
    if ((mpOmParam->mUseComponent & 0xA040000) != 0) {
        return false;
    }
    if (mLot.mbNoSbc) {
        return false;
    }
    bool hasSBC = false;
    for (u32 index = 0; index < 2; index++) {
        u64 rid = mpOmParam->mrCollision[0][index].getResId();
        if (rid != 0) {
            hasSBC = true;
            break;
        }
    }
    return hasSBC;
}

void cOmTreeControl::initSbc() {
    if (mbEnableSBC) {
        return;
    }
    mbDirty = true;
    mDirtyCount = 0;
    const cOmParam* pparam = mpOmParam;
    if (pparam == nullptr) {
        return;
    }
    if (!sOmManager::getInstance()->isEnableArc(pparam->mOmID)) {
        return;
    }
    sCollision::getInstance()->lockSystem();
    u64 rid = pparam->mrCollision[0][0].cResPathBase::getResId();
    rCollision* prc = static_cast<rCollision*>(sArchiveManager::getInstance()->createRes(rid, 1u, false));
    mprSbc[0][0].res_ptr<rCollision>::setPtr(prc);
    if (prc != nullptr) {
        mhSbc[0][0] = sCollision::getInstance()->registResource(prc, 4u, static_cast<u8>(0), true, false);
        prc->release();
        cResource* t0 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[0][1].cResPathBase::getResId(), 1u, false);
        mprSbc[0][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t0));
        if (t0 != nullptr) {
            mhSbc[0][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t0), 4u, static_cast<u8>(0), true, false);
            t0->release();
            cResource* t1 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][0].cResPathBase::getResId(), 1u, false);
            mprSbc[1][0].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t1));
            if (t1 != nullptr) {
                mhSbc[1][0] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t1), 8u, static_cast<u8>(0), true, false);
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            }
        } else {
            cResource* t1 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][0].cResPathBase::getResId(), 1u, false);
            mprSbc[1][0].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t1));
            if (t1 != nullptr) {
                mhSbc[1][0] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t1), 8u, static_cast<u8>(0), true, false);
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            }
        }
    } else {
        cResource* t0 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[0][1].cResPathBase::getResId(), 1u, false);
        mprSbc[0][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t0));
        if (t0 != nullptr) {
            mhSbc[0][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t0), 4u, static_cast<u8>(0), true, false);
            t0->release();
            cResource* t1 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][0].cResPathBase::getResId(), 1u, false);
            mprSbc[1][0].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t1));
            if (t1 != nullptr) {
                mhSbc[1][0] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t1), 8u, static_cast<u8>(0), true, false);
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            }
        } else {
            cResource* t1 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][0].cResPathBase::getResId(), 1u, false);
            mprSbc[1][0].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t1));
            if (t1 != nullptr) {
                mhSbc[1][0] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t1), 8u, static_cast<u8>(0), true, false);
                t1->release();
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            } else {
                cResource* t2 = sArchiveManager::getInstance()->createRes(pparam->mrCollision[1][1].cResPathBase::getResId(), 1u, false);
                mprSbc[1][1].res_ptr<rCollision>::setPtr(static_cast<rCollision*>(t2));
                if (t2 != nullptr) {
                    mhSbc[1][1] = sCollision::getInstance()->registResource(static_cast<rCollision*>(t2), 8u, static_cast<u8>(0), true, false);
                    t2->release();
                }
                sCollision::getInstance()->unlockSystem();
            }
        }
    }
    mbEnableSBC = true;
}

void cOmTreeControl::updateSbc(MtMatrix& mtx) {
    if (!mbEnableSBC) {
        return;
    }
    
    sCollision::getInstance()->lockSystem();
    for (u32 type = 0; type < 2; ++type) {
        const u32 ctype = type == 0 ? sCollision::TYPE_00 : sCollision::TYPE_01;
        for (u32 index = 0; index < 2; ++index) {
            const sCollision::SBC_HANDLE handle = mhSbc[type][index];
            if (handle != sCollision::INVALID_HANDLE) {
                sCollision::getInstance()->setMatrixAll(handle, &mtx, true);
                sCollision::getInstance()->setType(handle, ctype);
            }
        }
    }
    sCollision::getInstance()->unlockSystem();
}

void cOmTreeControl::moveSbc() {
    if (!mbEnableSBC) {
        return;
    }
    if (!mbDirty) {
        return;
    }
    bool isupdate = true;
    for (u32 type = 0; type < 2; type++) {
        for (u32 index = 0; index < 2; index++) {
            if (!mprSbc[type][index].isNull() && mhSbc[type][index] == sCollision::INVALID_HANDLE) {
                isupdate = false;
            }
        }
    }
    if (isupdate) {
        mDirtyCount++;
        if (mDirtyCount >= 2) {
            MtMatrix mat;
            mat.setRotateQuaternion(mQuat);
            mat.m[3] = MtVector4(sWorldOffset::getInstance()->getOffsetPos(mPos), 1.0f);
            updateSbc(mat);
            mbDirty = false;
        }
    }
}

__attribute__((weak)) void cOmControl::moveArc(bool isIns) {
    DDON_STUB("cOmControl::moveArc")
    /* stub */
}

bool cOmControl::isNoZonePL(bool isLoad) {
    bool nozone = false;
    uPlayer* pupl = sPlayerManager::getInstance()->getMyPlayer();
    MtVector3 plpos = MtVector3::Zero;
    if (pupl != nullptr) {
        plpos = sWorldOffset::getInstance()->getRealPos(pupl->getPos());
    }
    f32 plstoplensq = sOmManager::getInstance()->mPLNoZoneLen * sOmManager::getInstance()->mPLNoZoneLen * 100.0f * 100.0f;
    if ((mLot.mPos - plpos).lengthSq() < plstoplensq) {
        nozone = true;
    }
    const cOmParam* pparam = getOmParam();
    if (pparam != nullptr) {
        if ((mLot.mPos - plpos).lengthSq() < 25000000.0f) {
            if (pparam->mOmID == 522232) {
                nozone = true;
            }
            if (pparam->mOmID == 522233) {
                nozone = true;
            }
            if (pparam->mOmID == 522234) {
                nozone = true;
            }
            if (pparam->mOmID == 522235) {
                nozone = true;
            }
            if (pparam->mOmID == 522236) {
                nozone = true;
            }
        }
    }
    return nozone;
}

__attribute__((weak)) void cOmTreeControl::moveArc(bool isIns) {
    DDON_STUB("cOmTreeControl::moveArc")
    /* stub */
}

void cOmTreeControl::move() {
    moveArc(true);
    bool isLoadPos = false;
    MtVector3 cpos;
    if (sArea::getInstance()->getArea(2) != nullptr) {
        isLoadPos = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getLoadPos(cpos);
    }
    bool mbOmIns = true;
    if (!isLoadPos) {
        reqkillInsUnit();
        return;
    }
    f32 killLength = mpOmParam->mKillLength * 100.0f;
    if (sOmManager::getInstance()->mbAQCtrl) {
        killLength += sOmManager::getInstance()->mAQCKillLength * 100.0f;
        if (killLength < 0.1f) {
            killLength = 0.1f;
        }
    }
    killLength *= sOmManager::getInstance()->mAQCScale;
    f32 len = 0.0f;
    if (killLength > 0.0f) {
        MtVector3 upos = sWorldOffset::getInstance()->getOffsetPos(mPos);
        MtVector3 vec = upos - cpos;
        len = vec.length();
        if (len > killLength) {
            mbOmIns = false;
        }
    }
    if (!mbOmIns) {
        reqkillInsUnit();
        return;
    }
    if (killLength < 0.1f) {
        MtVector3 pos = mPos;
        u32 areaNo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getJointAreaNo(pos);
        if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEnableJointArea(areaNo)) {
            mbOmIns = false;
        }
    }
    if (mbOmIns) {
        initSbc();
        moveSbc();
        if (killLength > 0.0f) {
            if (len < killLength - 100.0f) {
                createInsUnit();
            }
        } else {
            createInsUnit();
        }
    } else {
        reqkillInsUnit();
    }
}

void cOmTreeControl::createInsUnit() {
    if (mbOmInsAdd) {
        return;
    }
    if (mpOmParam == nullptr) {
        return;
    }
    if (!sOmManager::getInstance()->isCreatableUnit()) {
        return;
    }
    if (!sOmManager::getInstance()->isEnableArc(mOmID)) {
        return;
    }
    uOmSwingInstancing * puins;
    cOmTreeControl::mCS.lock();
    bool mbTree;
    puins = sOmManager::getInstance()->getTreeInsUnit(mOmID);
    if (puins == nullptr) {
        puins = sOmManager::getInstance()->createTreeInsUnit(mOmID);
    }
    cOmTreeControl::mCS.unlock();
    if (puins != nullptr) {
        puins->mpTree = this;
        MtMatrix mat;
        mat.setRotateQuaternion(mQuat);
        mat.m[3] = MtVector4(mPos, 1.0f);
        mUniqueId = reinterpret_cast<uintptr>(this);
        bool isFade = mpOmParam->isOmStatus(32768);
        cOmTreeControl::mCS.lock();
        puins->addInstance(&mat, 1, mUniqueId, isFade);
        cOmTreeControl::mCS.unlock();
        mbOmInsAdd = true;
    }
}

void cOmTreeControl::killInsUnit() {
    if (!mbOmInsAdd) {
        return;
    }
    mCS.lock();
    uOmSwingInstancing* puins = sOmManager::getInstance()->getTreeInsUnit(mOmID);
    if (puins != nullptr) {
        bool remain = puins->delInstance(mUniqueId);
        if (!remain) {
            sOmManager::getInstance()->deleteTreeInsUnit(puins);
        }
    }
    mCS.unlock();
    eraseSbc();
    mbOmInsAdd = false;
}

__attribute__((weak)) void cOmControl::move() {
    DDON_STUB("cOmControl::move")
    /* stub */
}

void cOmControl::reqkillUnit() {
    (sWeatherManager::mpInstance)->sWeatherManager::eraseZoneIndoorRes(mhZone);
    if (mpuSndGen != nullptr) {
        mpuSndGen->kill();
        mpuSndGen = nullptr;
    }
    uBaseModel* v1_4;
    if (mpuModel == nullptr) {
        v1_4 = nullptr;
    } else {
        if (mpuModel->isEnable()) {
            v1_4 = mpuModel;
        } else {
            mpuModel = nullptr;
            v1_4 = nullptr;
        }
    }
    if (mpuModel2 != nullptr) {
        if (!mpuModel2->isEnable()) {
            mpuModel2 = nullptr;
        }
    }
    if (v1_4 != nullptr) {
        const MtDTI& t0 = v1_4->getDTI();
        uBaseModel* v3_3 = mpuModel;
        if (t0.getID() == uOmModel::DTI.mID) {
            uOmModel* puom = static_cast<uOmModel*>(v3_3);
            puom->mOmComp.mbReqKill = true;
            if (puom->mOmComp.mpOmModel != nullptr) {
                cpComponent* t2 = puom->mOmComp.mpOmModel->mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true);
                if (t2 != nullptr) {
                    static_cast<cpTransparencyCtrl*>(t2)->startChangeTrp(1.0f, 0.0f, 15.0f);
                }
            }
        } else {
            if (v3_3 != nullptr) {
                v3_3->kill();
            } else {
                if (mpuModel2 != nullptr) {
                    mpuModel2->reqKill();
                    mpuModel2 = nullptr;
                    goto region_3b1e7d;
                } else {
                    goto region_3b1e7d;
                }
            }
        }
        mpuModel = nullptr;
        if (mpuModel2 != nullptr) {
            mpuModel2->reqKill();
            mpuModel2 = nullptr;
        }
        region_3b1e7d:;
        if (mpuSndGen != nullptr) {
            mpuSndGen->kill();
            mpuSndGen = nullptr;
        }
    }
}

void cOmControl::createInsUnit() {
    if (mbOmInsAdd) {
        return;
    }
    if (!mpOmParam) {
        return;
    }
    if (!sOmManager::getInstance()->isCreatableUnit()) {
        return;
    }
    if (!sOmManager::getInstance()->isEnableArc(mOmID)) {
        return;
    }
    uOmSwingInstancing* puins;
    mCS.lock();
    if (mbTree) {
        puins = sOmManager::getInstance()->getTreeInsUnit(mOmID);
    } else {
        puins = sOmManager::getInstance()->getOmInsUnit(mOmID);
    }
    if (!puins) {
        if (mbTree) {
            puins = sOmManager::getInstance()->createTreeInsUnit(mOmID);
        } else {
            puins = sOmManager::getInstance()->createOmInsUnit(mOmID);
        }
    }
    mCS.unlock();
    if (puins) {
        puins->mpControl = this;
        puins->mOmComp.mpOmControl = this;
        MtMatrix mat;
        mat.setRotateQuaternion(mLot.mQuat);
        mat.m[3] = MtVector4(mLot.mPos, 1.0f);
        if (mbTree) {
            mLot.mUniqueId = reinterpret_cast<uintptr>(this);
        }
        bool isFade = mpOmParam->isOmStatus(0x8000);
        mCS.lock();
        puins->addInstance(&mat, 1, mLot.mUniqueId, isFade);
        mCS.unlock();
        mbOmInsAdd = true;
    }
    initSbc();
}

__attribute__((weak)) void cOmControl::createUnit() {
    DDON_STUB("cOmControl::createUnit")
    /* stub */
}

void cOmControl::initZone() {
    const cOmParam* pparam = getOmParam();
    if (pparam == nullptr) {
        return;
    }
    rZone* pr = static_cast<rZone*>(sArchiveManager::getInstance()->createRes(pparam->mrZone.getResId(), 1, false));
    if (pr != nullptr) {
        mhZone = sWeatherManager::getInstance()->addZoneIndoorRes(pr, nullptr, nullptr, sWorldOffset::getInstance()->getOffsetPos(mLot.mPos), mLot.mQuat);
        pr->release();
    }
    pr = static_cast<rZone*>(sArchiveManager::getInstance()->createRes(pparam->mrOmZone.getResId(), 1, false));
    if (pr != nullptr) {
        if (mpuSndGen != nullptr) {
            mpuSndGen->kill();
            mpuSndGen = nullptr;
        }
        mpuSndGen = new (16u) uSoundGenerator;
        if (mpuSndGen != nullptr) {
            mpuSndGen->setupFromResource(pr, sWorldOffset::getInstance()->getOffsetPos(mLot.mPos));
            mpuSndGen->setQuat(mLot.mQuat);
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_SOUND_GENERATOR), mpuSndGen, sUnitExt::GPT_SOUND);
        }
        pr->release();
    }
}

const MtDTI& cOmControl::InputLot::getDTI() const {
    return cOmControl::InputLot::DTI;
}

const MtDTI& cOmTreeControl::getDTI() const {
    return cOmTreeControl::DTI;
}

const MtDTI& cOmControl::getDTI() const {
    return cOmControl::DTI;
}

inline cOmControl::InputLot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOmControl::InputLot::MyDTI cOmControl::InputLot::DTI("cOmControl::InputLot", &::MtObject::DTI, 656ul, 0u, 0u);

inline cOmTreeControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOmTreeControl::MyDTI cOmTreeControl::DTI("cOmTreeControl", &::MtObject::DTI, 192ul, 0u, 0u);

inline cOmControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOmControl::MyDTI cOmControl::DTI("cOmControl", &::MtObject::DTI, 928ul, 0u, 0u);

