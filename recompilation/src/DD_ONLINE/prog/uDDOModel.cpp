// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uDDOModel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cArcLoader.h"
#include "cBlowShrinkDmInfo.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDDMaterialCtrl.h"
#include "cDamageMsg.h"
#include "cDelegate.h"
#include "../../XFramework/cDraw.h"
#include "cGeneralPoint.h"
#include "cGuardInfo.h"
#include "cHitInfoAfter.h"
#include "cHitInfoAfterLocal.h"
#include "cHitNode.h"
#include "cNetGameServer.h"
#include "cOcdCustomReqInfo.h"
#include "cOcdDamageInfo.h"
#include "cOcdInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cShlNotifyInfo.h"
#include "../../XFramework/cUnit.h"
#include "cUnitDieInfo.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpActionSelect.h"
#include "cpCatchCtrl.h"
#include "cpChargeCtrl.h"
#include "cpCheckWallCliff.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpInvincibleCtrl.h"
#include "cpKeepAtkAdjust.h"
#include "cpLayout.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpModelConst.h"
#include "cpMotionHistory.h"
#include "cpMotionSe.h"
#include "cpMrlChangeRequest.h"
#include "cpNpc.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPartsCtrl.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpPivotCtrl.h"
#include "cpRegionStatusCtrl.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpSafePos.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpSoftBody.h"
#include "cpStateManager.h"
#include "cpStatusChange.h"
#include "cpTalk.h"
#include "cpWallExitCtrl.h"
#include "cpWorkRate.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nAction.h"
#include "../../generated/shared/nCatch.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nObjCollision.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rArchive.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCollNode.h"
#include "../../XFramework/rMotionList.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "sAIPawnNotice.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGeneralPoint.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sObjCollision.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "uArmor.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlBase.h"
#include "../../XFramework/uSimSoftBody.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uDDOModel::getDTI() const {
    return uDDOModel::DTI;
}

uDDOModel::uDDOModel() {
    mDDOModelFlag = 1u;
    mIsCreatedFromNewDDOModel = false;
    mIsSetupPassed = false;
    setFootAdjust(false);
    setAnkleAdjust(false);
    mIsMaster = false;
    mpCtrl = nullptr;
    setMayaScale(true);
    mInitPos = mPos;
    mOldPos = MtVector3::Zero;
    mVelocity = MtVector3::Zero;
    mAcceleration = MtVector3::Zero;
    mMoveVelocity = MtVector3::Zero;
    mpTarget = nullptr;
    mTargetPos = MtVector3::Zero;
    mTargetUIJointNo = 0;
    mTargetUIOffset = MtVector3(0.0f, 120.0f, 0.0f);
    mObjStatus = 0u;
    mObjStatusOld = 0u;
    mObjStatusExt = 0u;
    mObjStatusExtOld = 0u;
    mIsSelfDead = false;
    setSequenceCtrlPtr(nullptr);
    setHpDamageCtrlPtr(nullptr);
    setStateActionPtr(nullptr);
    setStateLivePtr(nullptr);
    mpPivotCtrl = nullptr;
    mpMotionHistory = nullptr;
    mpEquip = nullptr;
    mpRotateCtrl = nullptr;
    mpDDMrlMgr = nullptr;
    mpPartsCtrl = nullptr;
    mpEffectProvider = nullptr;
    mpSafePos = nullptr;
    mpHugeble = nullptr;
    mpCheckWallCliff = nullptr;
    mpMotionSe = nullptr;
    mpEffectStatusManager = nullptr;
    mpSoftBody = nullptr;
    mpModelConst = nullptr;
    mpTalk = nullptr;
    mpNpc = nullptr;
    mpWallExitCtrl = nullptr;
    setWorkRatePtr(nullptr);
    setObjCollisionPtr(nullptr);
    setScrCollisionPtr(nullptr);
    setActMgrPtr(nullptr);
    setInputPtr(nullptr);
    setActionSelectPtr(nullptr);
    mprCommonShlParamList = nullptr;
    mprShlParamList = nullptr;
    setLockOnPtr(nullptr);
    setChargeCtrlPtr(nullptr);
    setShlShotCtrlPtr(nullptr);
    setRegionStatusCtrlPtr(nullptr);
    setLayoutPtr(nullptr);
    setSlavePtr(nullptr);
    setLockOnTargetMgrPtr(nullptr);
    setKeepAtkAdjustPtr(nullptr);
    setPathFindingPtr(nullptr);
    setStatusChangePtr(nullptr);
    setPawnThinkPtr(nullptr);
    setAISensorPtr(nullptr);
    setOcdCtrlPtr(nullptr);
    mShlDeleteBit = 0u;
    mGpCategoy = 0u;
    mUnitId = 0u;
    mIsDDOModel = true;
    mTouchType = nDDOModel::TOUCH_NONE;
    mIsNoTouch = false;
    mpTouchTarget = nullptr;
    mTouchedArray.clear(true);
    for (u32 i = 0; i < 8; i++) {
        mTouchRelReqArray.elems[i].mpRelease = nullptr;
        mTouchRelReqArray.elems[i].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    mAsyncArc.deleteAll(true);
    mIsResetDDMrlCtrl = false;
    mIsLightNpc = false;
    mIsInitSet = true;
}

__attribute__((noinline)) uDDOModel::~uDDOModel() {
    DDON_STUB("uDDOModel::~uDDOModel")
    /* stub */
}

__attribute__((weak)) void uDDOModel::setup() {
    DDON_STUB("uDDOModel::setup")
    /* stub */
}

__attribute__((weak)) void uDDOModel::move() {
    DDON_STUB("uDDOModel::move")
    /* stub */
}

void uDDOModel::sync() {
    if (mIsMaster) {
        cContextInterface::setShlDelte(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, mShlDeleteBit);
    }
    mShlDeleteBit = 0;
    mComponentMgr.sync();
    if (getHpDamageCtrlPtr() != nullptr) {
        getHpDamageCtrlPtr()->checkCalcDamage();
    }
    if (mTouchRelReqArray.elems[0].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[0].mpRelease, mTouchRelReqArray.elems[0].mTouchReleaseType);
        mTouchRelReqArray.elems[0].mpRelease = nullptr;
        mTouchRelReqArray.elems[0].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[1].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[1].mpRelease, mTouchRelReqArray.elems[1].mTouchReleaseType);
        mTouchRelReqArray.elems[1].mpRelease = nullptr;
        mTouchRelReqArray.elems[1].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[2].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[2].mpRelease, mTouchRelReqArray.elems[2].mTouchReleaseType);
        mTouchRelReqArray.elems[2].mpRelease = nullptr;
        mTouchRelReqArray.elems[2].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[3].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[3].mpRelease, mTouchRelReqArray.elems[3].mTouchReleaseType);
        mTouchRelReqArray.elems[3].mpRelease = nullptr;
        mTouchRelReqArray.elems[3].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[4].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[4].mpRelease, mTouchRelReqArray.elems[4].mTouchReleaseType);
        mTouchRelReqArray.elems[4].mpRelease = nullptr;
        mTouchRelReqArray.elems[4].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[5].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[5].mpRelease, mTouchRelReqArray.elems[5].mTouchReleaseType);
        mTouchRelReqArray.elems[5].mpRelease = nullptr;
        mTouchRelReqArray.elems[5].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[6].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[6].mpRelease, mTouchRelReqArray.elems[6].mTouchReleaseType);
        mTouchRelReqArray.elems[6].mpRelease = nullptr;
        mTouchRelReqArray.elems[6].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
    if (mTouchRelReqArray.elems[7].mpRelease != nullptr) {
        releaseTouchTarget(mTouchRelReqArray.elems[7].mpRelease, mTouchRelReqArray.elems[7].mTouchReleaseType);
        mTouchRelReqArray.elems[7].mpRelease = nullptr;
        mTouchRelReqArray.elems[7].mTouchReleaseType = nDDOModel::TOUCH_RELEASE_NONE;
    }
}

void uDDOModel::moveAfter() {
    if (mIsResetDDMrlCtrl) {
        mIsResetDDMrlCtrl = false;
        mpDDMrlMgr->getDDMrlCtrl(0)->resetDataMaterialDefaultColors();
    }
    mComponentMgr.moveAfter();
    if (invalidGroupKill()) {
        return;
    }
    uBaseModel::moveAfter();
    updateHitStop();
    if (mpDDMrlMgr != nullptr) {
        mpDDMrlMgr->setCommonStateMrlCtrl();
    }
    if (isDDOModelFlag(2)) {
        if (getParent() != nullptr && getParent()->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pDDOModel = static_cast<uDDOModel*>(getParent());
            if (pDDOModel != nullptr) {
                if (pDDOModel->isDDOModelFlag(1)) {
                    onDDOModelFlag(1);
                } else {
                    offDDOModelFlag(1);
                }
            }
        }
    }
}

void uDDOModel::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        if (mIsMaster) {
            if (!this->mIsPlayer) {
                return;
            }
        } else {
            return;
        }
    }
    if ((mDDOModelFlag & 1u) != 0) {
        if (1.0f > mTransparency) {
            mDissolveEnable = 1;
            if ((pDraw->mContext.drawmode & 520u) != 0) {
                if ((this->mUnitId & 1026u) != 0) {
                    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
                        if ((sPlayerManager::getInstance()->getMyPlayer()->mObjStatus & 32ul) != 0) {
                            if (this != sPlayerManager::getInstance()->getMyPlayer()->getClimbEnemy()) {
                                return;
                            }
                        } else {
                            return;
                        }
                    }
                } else {
                    return;
                }
            }
        } else {
            mDissolveEnable = 0;
        }
    } else {
        return;
    }
    if (mpSoftBody != nullptr) {
        if (mpSoftBody->isSoftBodyDraw()) {
            mpSoftBody->draw(pDraw);
            return;
        }
    }
    this->uModel::draw(pDraw);
}

void uDDOModel::kill() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            mpCtrl->sendMasterParam();
            sSetManager* t0 = sSetManager::getInstance();
            t0->setReleaseMaster(cContextInterface::getUniqueId(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
            mComponentMgr.kill();
            if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
                if ((mBeFlag - 1u) <= 1u) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
                }
            }
        } else {
            mComponentMgr.kill();
            if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
                if ((mBeFlag - 1u) <= 1u) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
                }
            }
        }
    } else {
        mComponentMgr.kill();
        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
            if ((mBeFlag - 1u) <= 1u) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
            }
        }
    }
}

void uDDOModel::setModel(rModel* pmod) {
    this->uModel::setModel(pmod);
    mIsResetDDMrlCtrl = true;
}

void uDDOModel::createComponent() {
    cpComponent* pComp = new (16) cpWorkRate();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new (16) cpDDMrlMgr();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
        mpDDMrlMgr = static_cast<cpDDMrlMgr*>(pComp);
    }
    pComp = new (16) cpMrlChangeRequest();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new (16) cpEffectProvider();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new (16) cpShlShotCtrl();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    pComp = new (16) cpEffectStatusManager();
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
}

void uDDOModel::setupComponentPtr() {
    mGuardComponent.mpWorkRate = static_cast<cpWorkRate*>(mComponentMgr.getRootComponent()->find(cpWorkRate::DTI, true, true));
    mGuardComponent.mpObjCollision = static_cast<cpObjCollisionBase*>(mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
    mGuardComponent.mpScrCollision = static_cast<cpScrCollision*>(mComponentMgr.getRootComponent()->find(cpScrCollision::DTI, true, true));
    mGuardComponent.mpActMgr = static_cast<cpActionManager*>(mComponentMgr.getRootComponent()->find(cpActionManager::DTI, true, true));
    mGuardComponent.mpInput = static_cast<cpInput*>(mComponentMgr.getRootComponent()->find(cpInput::DTI, true, true));
    mGuardComponent.mpActionSelect = static_cast<cpActionSelect*>(mComponentMgr.getRootComponent()->find(cpActionSelect::DTI, true, true));
    mGuardComponent.mpActionRequest = static_cast<cpActionRequest*>(mComponentMgr.getRootComponent()->find(cpActionRequest::DTI, true, true));
    mGuardComponent.mpSequenceCtrl = static_cast<cpSequenceCtrl*>(mComponentMgr.getRootComponent()->find(cpSequenceCtrl::DTI, true, true));
    mGuardComponent.mpHpDamageCtrl = static_cast<cpHpDamageCtrl*>(mComponentMgr.getRootComponent()->find(cpHpDamageCtrl::DTI, true, true));
    mGuardComponent.mpCatchCtrl = static_cast<cpCatchCtrl*>(mComponentMgr.getRootComponent()->find(cpCatchCtrl::DTI, true, true));
    mGuardComponent.mpStateAction = static_cast<cpStateManager*>(mComponentMgr.getRootComponent()->find("StateAction", true));
    mGuardComponent.mpStateLive = static_cast<cpStateManager*>(mComponentMgr.getRootComponent()->find("StateLive", true));
    mGuardComponent.mpLockOn = static_cast<cpLockOn*>(mComponentMgr.getRootComponent()->find(cpLockOn::DTI, true, true));
    mpPivotCtrl = static_cast<cpPivotCtrl*>(mComponentMgr.getRootComponent()->find(cpPivotCtrl::DTI, true, true));
    mpEquip = static_cast<cpEquip*>(mComponentMgr.getRootComponent()->find(cpEquip::DTI, true, true));
    mpMotionHistory = static_cast<cpMotionHistory*>(mComponentMgr.getRootComponent()->find(cpMotionHistory::DTI, true, true));
    mpRotateCtrl = static_cast<cpRotateCtrl*>(mComponentMgr.getRootComponent()->find(cpRotateCtrl::DTI, true, true));
    mGuardComponent.mpChargeCtrl = static_cast<cpChargeCtrl*>(mComponentMgr.getRootComponent()->find(cpChargeCtrl::DTI, true, true));
    mpDDMrlMgr = static_cast<cpDDMrlMgr*>(mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
    mGuardComponent.mpShlShotCtrl = static_cast<cpShlShotCtrl*>(mComponentMgr.getRootComponent()->find(cpShlShotCtrl::DTI, true, true));
    mpPartsCtrl = static_cast<cpPartsCtrl*>(mComponentMgr.getRootComponent()->find(cpPartsCtrl::DTI, true, true));
    mGuardComponent.mpRegionStatusCtrl = static_cast<cpRegionStatusCtrl*>(mComponentMgr.getRootComponent()->find(cpRegionStatusCtrl::DTI, true, true));
    mGuardComponent.mpStatusChange = static_cast<cpStatusChange*>(mComponentMgr.getRootComponent()->find(cpStatusChange::DTI, true, true));
    mGuardComponent.mpLayout = static_cast<cpLayout*>(mComponentMgr.getRootComponent()->find(cpLayout::DTI, true, true));
    mpEffectProvider = static_cast<cpEffectProvider*>(mComponentMgr.getRootComponent()->find(cpEffectProvider::DTI, true, true));
    mGuardComponent.mpSlave = static_cast<cpSlave*>(mComponentMgr.getRootComponent()->find(cpSlave::DTI, true, true));
    mpSafePos = static_cast<cpSafePos*>(mComponentMgr.getRootComponent()->find(cpSafePos::DTI, true, true));
    mpHugeble = static_cast<cpHugeble*>(mComponentMgr.getRootComponent()->find(cpHugeble::DTI, true, true));
    mpCheckWallCliff = static_cast<cpCheckWallCliff*>(mComponentMgr.getRootComponent()->find(cpCheckWallCliff::DTI, true, true));
    mGuardComponent.mpLockOnTargetMgr = static_cast<cpLockOnTargetManager*>(mComponentMgr.getRootComponent()->find(cpLockOnTargetManager::DTI, true, true));
    mGuardComponent.mpKeepAtkAdjust = static_cast<cpKeepAtkAdjust*>(mComponentMgr.getRootComponent()->find(cpKeepAtkAdjust::DTI, true, true));
    mpMotionSe = static_cast<cpMotionSe*>(mComponentMgr.getRootComponent()->find(cpMotionSe::DTI, true, true));
    mGuardComponent.mpPathFinding = static_cast<cpPathFinding*>(mComponentMgr.getRootComponent()->find(cpPathFinding::DTI, true, true));
    mGuardComponent.mpPawnThink = static_cast<cpPawnThink*>(mComponentMgr.getRootComponent()->find(cpPawnThink::DTI, true, true));
    mGuardComponent.mpAISensor = static_cast<cpAISensor*>(mComponentMgr.getRootComponent()->find(cpAISensor::DTI, true, true));
    mpEffectStatusManager = static_cast<cpEffectStatusManager*>(mComponentMgr.getRootComponent()->find(cpEffectStatusManager::DTI, true, true));
    mGuardComponent.mpInvincibleCtrl = static_cast<cpInvincibleCtrl*>(mComponentMgr.getRootComponent()->find(cpInvincibleCtrl::DTI, true, true));
    mpSoftBody = static_cast<cpSoftBody*>(mComponentMgr.getRootComponent()->find(cpSoftBody::DTI, true, true));
    mGuardComponent.mpOcdCtrl = static_cast<cpOcdCtrl*>(mComponentMgr.getRootComponent()->find(cpOcdCtrl::DTI, true, true));
    mpModelConst = static_cast<cpModelConst*>(mComponentMgr.getRootComponent()->find(cpModelConst::DTI, true, true));
    mpTalk = static_cast<cpTalk*>(mComponentMgr.getRootComponent()->find(cpTalk::DTI, true, true));
    mpNpc = static_cast<cpNpc*>(mComponentMgr.getRootComponent()->find(cpNpc::DTI, true, true));
    mpWallExitCtrl = static_cast<cpWallExitCtrl*>(mComponentMgr.getRootComponent()->find(cpWallExitCtrl::DTI, true, true));
}

void uDDOModel::registDelegate() {
    cpScrCollision* pScrCollision = getScrCollisionPtr();
    if (pScrCollision == nullptr) {
        return;
    }
    if (mpWallExitCtrl == nullptr) {
        return;
    }
    pScrCollision->callbackHitWall_Init.cDelegateCore<void, void (MtObject::*)(cWallHitInfo &)>::add(static_cast<MtObject*>(mpWallExitCtrl), &::cpWallExitCtrl::callbackHitWall_Init, "");
    if (mpWallExitCtrl == nullptr) {
        return;
    }
    pScrCollision->callbackHitWall_Move.cDelegateCore<void, void (MtObject::*)(cWallHitInfo &)>::add(static_cast<MtObject*>(mpWallExitCtrl), &::cpWallExitCtrl::callbackHitWall_Move, "");
    if (mpWallExitCtrl == nullptr) {
        return;
    }
    pScrCollision->callbackHitWall_Final.cDelegateCore<void, void (MtObject::*)(cWallHitInfo &)>::add(static_cast<MtObject*>(mpWallExitCtrl), &::cpWallExitCtrl::callbackHitWall_Final, "");
}

void uDDOModel::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mComponentMgr", static_cast<MtObject*>(&mComponentMgr), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDDOModelFlag", &mDDOModelFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMaster", &mIsMaster, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOldPos", &mOldPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVelocity", &mVelocity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAcceleration", &mAcceleration, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveVelocity", &mMoveVelocity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mObjStatus", &mObjStatus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mObjStatusExt", &mObjStatusExt, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCtrl", reinterpret_cast<MtObject* *>(&mpCtrl), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMayaScale", &mMayaScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForceScale", &mForceScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "callbackPreSetMotion", &callbackPreSetMotion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "callbackSetMotion", &callbackSetMotion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTarget", reinterpret_cast<MT_MFUNC>(&::uDDOModel::getTarget), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUnitId", &this->mUnitId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "updateInput", static_cast<MtObject*>(&updateInput), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "before", static_cast<MtObject*>(&before), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "checkAction", static_cast<MtObject*>(&checkAction), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "update", static_cast<MtObject*>(&update), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "updateMotion", static_cast<MtObject*>(&updateMotion), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "callbackAfterUpdateMotion", static_cast<MtObject*>(&callbackAfterUpdateMotion), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "scrAdjust", &scrAdjust, 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "after", static_cast<MtObject*>(&after), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "updatePosition", static_cast<MtObject*>(&updatePosition), 2052u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTouchType", reinterpret_cast<s32*>(&mTouchType), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTouchTarget", reinterpret_cast<MtObject* *>(&mpTouchTarget), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNoTouch", &mIsNoTouch, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "シェル削除ビット", &mShlDeleteBit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "自己死亡フラグ", &mIsSelfDead, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetUIJointNo", &mTargetUIJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetUIOffset", &mTargetUIOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CommandCacheReset", static_cast<MT_MFUNC>(&::uDDOModel::requestCommandCacheReset), 10u);
}

void uDDOModel::setupContextParam() {
    setupContextPos(false);
    setupContextAction(false);
    setupContextCondition(false);
    setupContextEnemyClimb(false);
    setupContextTarget(false);
    setupContextStateLive(false);
    setupContextCatchCtrl(false);
    setupContextEnemyStatusChange(false);
    setupContextCorePoint(false);
}

__attribute__((weak)) void uDDOModel::setupContextPos(bool recvFlag) {
    DDON_STUB("uDDOModel::setupContextPos")
    /* stub */
}

void uDDOModel::setupContextTarget(bool recvFlag) {
    // Approximate from the ELF
    cContextInstance* t0 = mContextInterface.mpContextInstance;
    cContextCharacter* t1 = mContextInterface.mpContextCharacter;
    u32 uid = cContextInterface::getTargetUid(t0, t1);
    if (uid != 0) {
        sSetManager* t3 = sSetManager::getInstance();
        uDDOModel* p_target = static_cast<uDDOModel*>(t3->getLayoutUnit(uid));
        if ((mpTarget = p_target) != nullptr) {
            u32 t5 = p_target->getUnitParam();
            cContextInstance* t6 = mContextInterface.mpContextInstance;
            cContextCharacter* t7 = mContextInterface.mpContextCharacter;
            cContextInterface::setTargetUid(t6, t7, t5);
            cContextInstance* t11 = mContextInterface.mpContextInstance;
            cContextCharacter* t12 = mContextInterface.mpContextCharacter;
            MtVector3 frame56(cContextInterface::getTargetPos(t11, t12));
            f32 t13 = frame56.x;
            mTargetPos.x = t13;
            f32 t14 = frame56.y;
            mTargetPos.y = t14;
            f32 t15 = frame56.z;
            mTargetPos.z = t15;
            mTargetPos.pad_ = 0.0f;
            cContextInstance* t16 = mContextInterface.mpContextInstance;
            cContextCharacter* t17 = mContextInterface.mpContextCharacter;
        } else {
            cContextInstance* t8 = mContextInterface.mpContextInstance;
            cContextCharacter* t9 = mContextInterface.mpContextCharacter;
            cContextInterface::setTargetUid(t8, t9, 0u);
            cContextInstance* t11 = mContextInterface.mpContextInstance;
            cContextCharacter* t12 = mContextInterface.mpContextCharacter;
            MtVector3 frame56(cContextInterface::getTargetPos(t11, t12));
            f32 t13 = frame56.x;
            mTargetPos.x = t13;
            f32 t14 = frame56.y;
            mTargetPos.y = t14;
            f32 t15 = frame56.z;
            mTargetPos.z = t15;
            mTargetPos.pad_ = 0.0f;
            cContextInstance* t16 = mContextInterface.mpContextInstance;
            cContextCharacter* t17 = mContextInterface.mpContextCharacter;
        }
    } else {
        mpTarget = nullptr;
        cContextInstance* t8 = mContextInterface.mpContextInstance;
        cContextCharacter* t9 = mContextInterface.mpContextCharacter;
        cContextInterface::setTargetUid(t8, t9, 0u);
        cContextInstance* t11 = mContextInterface.mpContextInstance;
        cContextCharacter* t12 = mContextInterface.mpContextCharacter;
        MtVector3 frame56(cContextInterface::getTargetPos(t11, t12));
        f32 t13 = frame56.x;
        mTargetPos.x = t13;
        f32 t14 = frame56.y;
        mTargetPos.y = t14;
        f32 t15 = frame56.z;
        mTargetPos.z = t15;
        mTargetPos.pad_ = 0.0f;
        cContextInstance* t16 = mContextInterface.mpContextInstance;
        cContextCharacter* t17 = mContextInterface.mpContextCharacter;
    }
    cContextInterface::setTargetPos(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, mTargetPos);
}

void uDDOModel::setupContextStateLive(bool recvFlag) {
    switch (cContextInterface::getStateLive(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) - 512u) {
        case 0:
        {
            if ((this->mUnitId & 1026u) == 0) {
                callbackRespawn(!recvFlag);
            }
            break;
        }
        case 1:
        {
            callbackInjured(!recvFlag);
            break;
        }
        case 2:
        {
            callbackLost(!recvFlag);
            break;
        }
        case 3:
        {
            callbackLostEnd(!recvFlag);
            break;
        }
        case 4:
        {
            callbackReturnTerritory(!recvFlag);
            break;
        }
        default:
        {
            break;
        }
    }
}

void uDDOModel::setupContextCatchCtrl(bool recvFlag) {
    if (getCatchCtrlPtr() == nullptr) {
        return;
    }
    getCatchCtrlPtr()->setupContextCatchCtrl(recvFlag);
}

void uDDOModel::changeDrawModelFlag(u32 flag, bool isOn) {
    if (isOn) {
        mDDOModelFlag = flag | mDDOModelFlag;
    } else {
        mDDOModelFlag = mDDOModelFlag & (~flag);
    }
}

void uDDOModel::updatePtr() {
    // Approximate from the ELF
    mComponentMgr.updatePtr();
    if (mpTarget != nullptr) {
        if (!mpTarget->isEnable()) {
            mpTarget = nullptr;
        }
    }
    if (mpTouchTarget != nullptr) {
        if (!mpTouchTarget->isEnable()) {
            mpTouchTarget = nullptr;
        }
    }
    if (static_cast<unsigned int>(mTouchedArray.mBufferPt) != 0) {
        size_t v2_0 = mTouchedArray.mBufferPt;
        unsigned int i2_2 = 0;
        unsigned int v3_1;
        size_t v4_0;
        size_t v5_0;
        for (;;) {
            if (mTouchedArray.mBuffer[i2_2] != nullptr) {
                v5_0 = v2_0;
            } else {
                if ((i2_2 + 1u) >= static_cast<unsigned int>(v2_0)) {
                    v4_0 = v2_0;
                } else {
                    v3_1 = i2_2;
                    for (;;) {
                        mTouchedArray.mBuffer[v3_1] = mTouchedArray.mBuffer[v3_1 + 1u];
                        if ((v3_1 + 2u) < static_cast<unsigned int>(mTouchedArray.mBufferPt)) {
                            v3_1 += 1u;
                        } else {
                            v4_0 = mTouchedArray.mBufferPt;
                            break;
                        }
                    }
                }
                mTouchedArray.mBufferPt = v4_0 - 1ul;
                v5_0 = v4_0 - 1ul;
            }
            if ((i2_2 + 1u) < static_cast<unsigned int>(v5_0)) {
                v2_0 = v5_0;
                i2_2 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTouchRelReqArray.elems[0].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[0].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[0].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[1].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[1].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[1].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[2].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[2].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[2].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[3].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[3].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[3].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[4].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[4].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[4].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[5].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[5].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[5].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[6].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[6].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[6].mpRelease = nullptr;
        }
    }
    if (mTouchRelReqArray.elems[7].mpRelease != nullptr) {
        if ((mTouchRelReqArray.elems[7].mpRelease->mBeFlag - 1u) > 1u) {
            mTouchRelReqArray.elems[7].mpRelease = nullptr;
        }
    }
}

void uDDOModel::updateEfcHandle() {
    mComponentMgr.updateEfcHandle();
}

__attribute__((weak)) void uDDOModel::resetPos(const MtVector3& pos) {
    DDON_STUB("uDDOModel::resetPos")
    /* stub */
}

void uDDOModel::setMotionBlendRate(u32 type, f32 blendRate) {
    mMotion[type].mBlend = blendRate;
}

void uDDOModel::setMotionSpeed(u32 type, f32 speed) {
    mMotion[type].mSpeed = speed;
}

void uDDOModel::setMotionFrame(u32 type, f32 frame) {
    mMotion[type].mFrame = frame;
    mMotion[type].mPrevFrame = mMotion[type].mFrame;
}

f32 uDDOModel::getMotionFrame(u32 type) const {
    return mMotion[type].getFrame();
}

u32 uDDOModel::getMotionNo(u32 type) const {
    return mMotion[type].mMotionNo;
}

bool uDDOModel::isExistMotionNo(u32 motNo) {
    if (motNo != 0xFFFF) {
        if (mpMotionList[(motNo >> 8) & 15u] != nullptr) {
            return mpMotionList[(motNo >> 8) & 15u]->rMotionList::getMotionInfo(static_cast<unsigned char>(motNo)) != nullptr;
        }
    }
    return false;
}

nMotion::MOTION_INFO* uDDOModel::getMotionInfo(u32 motNo) const {
    if (motNo != 0xFFFF) {
        if (mpMotionList[(motNo >> 8) & 15u] != nullptr) {
            return mpMotionList[(motNo >> 8) & 15u]->rMotionList::getMotionInfo(static_cast<unsigned char>(motNo));
        }
    }
    return nullptr;
}

bool uDDOModel::setMotionEx(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    bool result = false;
    if (hokan < 0.0f) {
        hokan = getMotionInterFrame(mot_no);
    }
    if (hokan < 0.0f) {
        hokan = 5.0f;
    }
    result = uModel::setMotionEx(src, mot_no, hokan, frame, speed, attr);
    return result;
}

__attribute__((weak)) void uDDOModel::setDDOMotion(MOT_TYPE type, u32 motNo, bool forcible, u32 attr, f32 hokan, f32 frame, f32 speed) {
    DDON_STUB("uDDOModel::setDDOMotion")
    /* stub */
}

f32 uDDOModel::getMotionInterFrame(u32 mot_no) {
    return -1.0f;
}

void uDDOModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uModel::applyWorldOffset(offset, absolute_offset);
    mComponentMgr.applyWorldOffset(offset, absolute_offset);
    mTargetPos += offset;
    if (mpParent == nullptr) {
        mWmat.m[3] = MtVector4(mPos, 1.0f);
    }
}

bool uDDOModel::invalidGroupKill() {
    cpLayout* pCpLayout = getLayoutPtr();
    if (pCpLayout != nullptr) {
        if (pCpLayout->invalidGroupKill()) {
            if ((this->mIsEnemy || this->mIsNpc) || this->mIsHumanEnemy) {
                if (mpCtrl != nullptr) {
                    sControlManager::getInstance()->releaseUnit(mpCtrl);
                } else {
                    sControlManager::getInstance()->killUnit(this);
                }
            } else {
                if (this->mIsOmModel) {
                    cOmControl* pCtrl = sOmManager::getInstance()->getOmCtrl(getUnitParam());
                    if (pCtrl != nullptr) {
                        sOmManager::getInstance()->releaseOmCtrl(pCtrl);
                    }
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}

cContextCharacter* uDDOModel::getContext() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            return mpCtrl->getContext();
        }
    }
    return nullptr;
}

cContextInstance* uDDOModel::getContextInst() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            return mpCtrl->getContextInst();
        }
    }
    return nullptr;
}

uControlNpc* uDDOModel::getCtrlNpc() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable() && mpCtrl->isNpc()) {
            return static_cast<uControlNpc*>(mpCtrl);
        }
    }
    return nullptr;
}

void uDDOModel::setMaster(bool is_master) {
    mIsMaster = is_master;
}

void uDDOModel::throwMaster(s32 index) {
    if (!mIsMaster) {
        return;
    }
    if (!cContextInterface::getMasterChangeFlag(mContextInterface.mpContextInstance)) {
        return;
    }
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            mpCtrl->sendMasterParam();
            sSetManager* t0 = sSetManager::getInstance();
            t0->sendThrowMaster(cContextInterface::getUniqueId(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter), index);
        } else {
            sSetManager* t0 = sSetManager::getInstance();
            t0->sendThrowMaster(cContextInterface::getUniqueId(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter), index);
        }
    } else {
        sSetManager* t0 = sSetManager::getInstance();
        t0->sendThrowMaster(cContextInterface::getUniqueId(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter), index);
    }
}

bool uDDOModel::isMaster() const {
    return mIsMaster;
}

uDDOModel* uDDOModel::getTarget() {
    return mpTarget;
}

void uDDOModel::setTarget(uDDOModel* pTarget) {
    mpTarget = pTarget;
    if (pTarget != nullptr) {
        cContextInterface::setTargetUid(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pTarget->getUnitParam());
    } else {
        cContextInterface::setTargetUid(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, 0u);
    }
}

const MtVector3& uDDOModel::getTargetPos() {
    return mTargetPos;
}

void uDDOModel::setTargetPos(const MtVector3& pos) {
    mTargetPos = pos;
    cContextInterface::setTargetPos(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, mTargetPos);
}

__attribute__((weak)) const MtVector3 uDDOModel::getDefaultTargetPos() {
    DDON_STUB("uDDOModel::getDefaultTargetPos")
    __builtin_unreachable();
}

__attribute__((weak)) void uDDOModel::setShlParamList(rShlParamList* pr) {
    DDON_STUB("uDDOModel::setShlParamList")
    /* stub */
}

__attribute__((weak)) void uDDOModel::setCommonShlParamList(rShlParamList* pr) {
    DDON_STUB("uDDOModel::setCommonShlParamList")
    /* stub */
}

void uDDOModel::registShlParamList(const rShlParamList* pShlRes) {
    // Approximate from the ELF
    if (pShlRes != nullptr) {
        if (!this->mIsShlBase) {
            u32 groupNum = pShlRes->getGroupNum();
            if (groupNum != 0) {
                u32 groupN = 0;
                unsigned int i1_3;
                for (;;) {
                    const cShlGroupParam* pGroupParam = static_cast<const cShlGroupParam*>(pShlRes->mParamList.mpArray[groupN]);
                    if (pGroupParam != nullptr) {
                        unsigned int v1_10 = pGroupParam->mShlList.mLength;
                        if (v1_10 != 0) {
                            i1_3 = 0;
                            for (;;) {
                                const cShlParamBase* t0 = pGroupParam->getParam(i1_3);
                                if (t0 != nullptr) {
                                    if (t0->colCustomId <= 0) {
                                        cResource* t1 = sArchiveManager::getInstance()->createRes(rObjCollision::DTI, pGroupParam->colPath.ptr(), 128u, false);
                                        if (t1 != nullptr) {
                                            rObjCollision* pObjRes = static_cast<rObjCollision*>(t1);
                                            if (pObjRes->mpAttackParam != nullptr) {
                                                sObjCollision::getInstance()->registResFromObjCol(pObjRes);
                                                t1->release();
                                            }
                                        }
                                    }
                                }
                                if (v1_10 != (i1_3 + 1u)) {
                                    i1_3 += 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (pShlRes->getGroupNum() != (groupN + 1u)) {
                        groupN = groupN + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uDDOModel::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->checkReplaceInfo(HitInfo);
}

bool uDDOModel::isCtrlPlayer() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            return mpCtrl->isPlayer();
        }
    }
    return false;
}

bool uDDOModel::isCtrlPawn() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            return mpCtrl->isPawn();
        }
    }
    return false;
}

bool uDDOModel::isCtrlEnemy() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->isEnable()) {
            return mpCtrl->isEnemy();
        }
    }
    return false;
}

__attribute__((weak)) void uDDOModel::enableScale(uModel* pModel, bool MayaScale, bool ForceScale) {
    DDON_STUB("uDDOModel::enableScale")
    /* stub */
}

void uDDOModel::updateMatrix() {
}

void uDDOModel::callbackCreateNode(cHitNode* pHitNode) {
    sAIPawnNotice::getInstance()->reqAddHitNodeNotice(pHitNode);
}

void uDDOModel::callbackKillNode(cHitNode* pHitNode) {
}

void uDDOModel::callbackGuard(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAttackParam == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->getAttackerUnitPtr();
    if (pAttacker != nullptr) {
        pAttacker->callbackGuardedBefore(pHitInfo);
        callbackGuard_make(pHitInfo);
        callbackGuard_calc(pHitInfo);
        callbackGuard_apply(pHitInfo);
        cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
        if (pObjCollision != nullptr) {
            nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
            pObjCollision->mHitFlag.mGuardHit = pObjCollision->mHitFlag.mGuardHit | t0;
        }
    } else {
        callbackGuard_make(pHitInfo);
        callbackGuard_calc(pHitInfo);
        callbackGuard_apply(pHitInfo);
        cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
        if (pObjCollision != nullptr) {
            nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
            pObjCollision->mHitFlag.mGuardHit = pObjCollision->mHitFlag.mGuardHit | t0;
        }
    }
}

void uDDOModel::callbackGuarded(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitTestFlag.mGuardedHit = pObjCollision->mHitTestFlag.mGuardedHit | t0;
}

void uDDOModel::callbackGuardTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitTestFlag.mGuardHit = pObjCollision->mHitTestFlag.mGuardHit | t0;
}

void uDDOModel::callbackGuardedTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitTestFlag.mGuardedHit = pObjCollision->mHitTestFlag.mGuardedHit | t0;
}

void uDDOModel::callbackAttack(cHitInfo* pHitInfo) {
}

MtVector3 uDDOModel::callbackReplaceHitNormal(const MtVector3& HitNormal) {
    return HitNormal;
}

void uDDOModel::callbackAttackTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitTestFlag.mAttackHit = pObjCollision->mHitTestFlag.mAttackHit | t0;
}

void uDDOModel::callbackDamageTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitTestFlag.mDamageHit = pObjCollision->mHitTestFlag.mDamageHit | t0;
}

void uDDOModel::callbackDamage_Register(const cHitInfo* pHitLocalInfo, cDamageMsg* pDmMsg) {
    pDmMsg->makeInfoFromHitNode(pHitLocalInfo);
}

void uDDOModel::callbackDamage(cHitInfo* pHitLocalInfo) {
    if (pHitLocalInfo == nullptr) {
        return;
    }
    sOmManager::getInstance()->setShell(pHitLocalInfo->mHitPos, this);
}

void uDDOModel::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    callDamageAfterFuncs(pHitInfo, true);
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitFlag.mDamageHit = pObjCollision->mHitFlag.mDamageHit | t0;
}

void uDDOModel::callbackHealAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitFlag.mHealHit = pObjCollision->mHitFlag.mHealHit | t0;
}

void uDDOModel::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->callbackDamageAfter_make(pHitInfo);
}

void uDDOModel::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->callbackDamageAfter_calc(pHitInfo);
}

void uDDOModel::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->callbackDamageAfter_apply(pHitInfo);
}

void uDDOModel::callbackHealedAfter_make(cHitInfoAfter* pHitInfo) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->callbackHealedAfter_make(pHitInfo);
}

void uDDOModel::callbackHealedAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->callbackHealedAfter_calc(pHitInfo);
}

bool uDDOModel::callbackHealedAfter_apply(cHitInfoAfter* pHitInfo) {
    return false;
}

bool uDDOModel::callbackHealedAfter_apply_slave(cHitInfoAfter* pHitInfo) {
    return false;
}

void uDDOModel::callbackGuard_make(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->getAttackerUnitPtr();
    if (pAttacker == nullptr) {
        return;
    }
    pAttacker->makeGuardAttackInfo(pHitInfo);
    pHitInfo->mpDfdModel->makeGuardDefenceInfo(pHitInfo);
    cpHpDamageCtrl* pHpDamageCtr = getHpDamageCtrlPtr();
    if (pHpDamageCtr == nullptr) {
        return;
    }
    pHpDamageCtr->callbackGuard_make(pHitInfo);
}

void uDDOModel::callbackGuard_calc(cHitInfo* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (pHitInfo->mpAtkModel != nullptr) {
            if (pHitInfo->mpDfdModel != nullptr) {
                if (pHitInfo->mpGuardInfo != nullptr) {
                    cAttackParam* t0 = pHitInfo->getAttackParam();
                    if (t0 != nullptr) {
                        calcGuard(pHitInfo);
                        if ((t0->mGuardFlag2 & 2) != 0) {
                            pHitInfo->mpGuardInfo->mGuardDefenceResultType = 2;
                        } else {
                            if (t0->mGuardAngle == 2) {
                                pHitInfo->mpGuardInfo->mGuardDefenceResultType = 0;
                            }
                        }
                        const cAttackParam* t1 = pHitInfo->getDefendParam();
                        if (t1 != nullptr) {
                            if ((t1->mGuardFlag2 & 4) != 0) {
                                pHitInfo->mpGuardInfo->mIsSuccessNoReaction = true;
                            } else {
                                pHitInfo->mpGuardInfo->mIsSuccessNoReaction = false;
                            }
                        }
                    }
                }
            }
        }
    }
}

void uDDOModel::callbackGuard_apply(cHitInfo* pHitInfo) {
}

void uDDOModel::callbackShrink(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() != nullptr) {
        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
            if (getActionRequestPtr() != nullptr) {
                getActionRequestPtr()->mShrinkActionReq = getActionRequestPtr()->mShrinkAction;
            }
        }
    } else {
        if (getActionRequestPtr() != nullptr) {
            getActionRequestPtr()->mShrinkActionReq = getActionRequestPtr()->mShrinkAction;
        }
    }
}

void uDDOModel::callbackBlow(cHitInfoAfter* pHitInfo) {
    if (getActMgrPtr() != nullptr) {
        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_BLOW, static_cast<cHitInfoAfter*>(nullptr), false)) {
            if (getActionRequestPtr() != nullptr) {
                getActionRequestPtr()->mBlowActionReq = getActionRequestPtr()->mBlowAction;
            }
        }
    } else {
        if (getActionRequestPtr() != nullptr) {
            getActionRequestPtr()->mBlowActionReq = getActionRequestPtr()->mBlowAction;
        }
    }
}

bool uDDOModel::callbackDown(cHitInfoAfter* pHitInfo) {
    return true;
}

bool uDDOModel::callbackShake(cHitInfoAfter* pHitInfo) {
    return true;
}

bool uDDOModel::isEnableStorm(cHitInfoAfter* pHitInfo) {
    return true;
}

bool uDDOModel::isEnableQuake(cHitInfoAfter* pHitInfo) {
    return true;
}

void uDDOModel::callbackHitStopSlow(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAtkModel == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam->mHitStopTime > 0.0f) {
        if (pHitInfo->mCommonInfo.mpAttackParam->mHitSlowRate > 0.0f) {
            pHitInfo->mCommonInfo.mHitStopSlowResultType = 2;
        } else {
            pHitInfo->mCommonInfo.mHitStopSlowResultType = 1;
        }
    } else {
        pHitInfo->mCommonInfo.mHitStopSlowResultType = 0;
    }
}

void uDDOModel::callbackHitStopSlowRecv(cHitInfoAfter* pHitInfo) {
}

void uDDOModel::callbackAttackEnd(cHitInfoAfter* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitFlag.mAttackHit = pObjCollision->mHitFlag.mAttackHit | t0;
}

void uDDOModel::callbackCatch(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitFlag.mCatchHit = pObjCollision->mHitFlag.mCatchHit | t0;
}

void uDDOModel::callbackCaught(cHitInfo* pHitInfo) {
    if (getCatchCtrlPtr() != nullptr) {
        getCatchCtrlPtr()->callbackCatchHit(pHitInfo);
        cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
        if (pObjCollision != nullptr) {
            nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
            pObjCollision->mHitFlag.mCaughtHit = pObjCollision->mHitFlag.mCaughtHit | t0;
        }
    } else {
        cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
        if (pObjCollision != nullptr) {
            nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
            pObjCollision->mHitFlag.mCaughtHit = pObjCollision->mHitFlag.mCaughtHit | t0;
        }
    }
}

void uDDOModel::callbackCatchTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitTestFlag.mCatchHit = pObjCollision->mHitTestFlag.mCatchHit | t0;
}

void uDDOModel::callbackCaughtTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitTestFlag.mCaughtHit = pObjCollision->mHitTestFlag.mCaughtHit | t0;
}

void uDDOModel::callbackCheck(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitFlag.mCheckHit = pObjCollision->mHitFlag.mCheckHit | t0;
}

void uDDOModel::callbackChecked(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitFlag.mCheckedHit = pObjCollision->mHitFlag.mCheckedHit | t0;
}

void uDDOModel::callbackCheckTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitTestFlag.mCheckHit = pObjCollision->mHitTestFlag.mCheckHit | t0;
}

void uDDOModel::callbackCheckedTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitTestFlag.mCheckedHit = pObjCollision->mHitTestFlag.mCheckedHit | t0;
}

void uDDOModel::callbackHeal(cHitInfo* pHitInfo) {
}

void uDDOModel::callbackHealed(cHitInfo* pHitInfo) {
}

void uDDOModel::callbackHealedAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    callHealedAfterFuncs(pHitInfo, true);
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitFlag.mHealedHit = pObjCollision->mHitFlag.mHealedHit | t0;
}

void uDDOModel::callbackHealTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupDfd(pHitInfo);
    pObjCollision->mHitTestFlag.mHealHit = pObjCollision->mHitTestFlag.mHealHit | t0;
}

void uDDOModel::callbackHealedTest(cHitInfo* pHitInfo) {
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision == nullptr) {
        return;
    }
    nObjCollision::HIT_GROUP_BIT t0 = pObjCollision->getHitGroupAtk(pHitInfo);
    pObjCollision->mHitTestFlag.mHealedHit = pObjCollision->mHitTestFlag.mHealedHit | t0;
}

void uDDOModel::callbackPush(uDDOModel* pModel, const MtVector3& push) {
    if (pModel == nullptr) {
        return;
    }
    if (getObjCollisionPtr() == nullptr) {
        return;
    }
    if (pModel->getObjCollisionPtr() == nullptr) {
        return;
    }
    getObjCollisionPtr()->mHitFlag.mPushHit = static_cast<unsigned int>(static_cast<unsigned long>(getObjCollisionPtr()->mHitFlag.mPushHit) | (1ul << static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pModel->getObjCollisionPtr()) + 704)) & 31)));
}

void uDDOModel::callbackChangePartsBit(BitData bitData) {
}

void uDDOModel::callbackGuard_Local(cHitInfo* pHitInfo) {
}

u32 uDDOModel::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    return attr;
}

bool uDDOModel::callbackRegistInterPolateGeom(MtVector3& oldPos, const MtVector3& currentPos, f32 radius, const cHitGeom* pGeom) {
    return false;
}

void uDDOModel::callbackReqOcdEndAction(u32 actNo, nAction::ACT_PRIO priority) {
    if (getActMgrPtr() == nullptr) {
        return;
    }
    if (mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (getHpDamageCtrlPtr() != nullptr) {
        if (!getHpDamageCtrlPtr()->isDead()) {
            if (getActMgrPtr()->checkPriority(priority, static_cast<cHitInfoAfter*>(nullptr), false)) {
                getActionRequestPtr()->mRequestActionReq = actNo;
            }
        }
    } else {
        if (getActMgrPtr()->checkPriority(priority, static_cast<cHitInfoAfter*>(nullptr), false)) {
            getActionRequestPtr()->mRequestActionReq = actNo;
        }
    }
}

bool uDDOModel::isDead() const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->isDead();
    } else {
        return false;
    }
}

bool uDDOModel::isDead(u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->isDead(index);
    } else {
        return false;
    }
}

bool uDDOModel::isDeadDying() {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->isDeadDying();
    } else {
        return false;
    }
}

HP_DATATYPE uDDOModel::getHpRoot() const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getHpRoot();
    } else {
        return 0;
    }
}

HP_DATATYPE uDDOModel::getHpMaxRoot() const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getHpMaxRoot();
    } else {
        return 0;
    }
}

HP_DATATYPE uDDOModel::getHp(const u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getHp(index);
    } else {
        return 0;
    }
}

HP_DATATYPE uDDOModel::getHpMax(const u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getHpMax(index);
    } else {
        return 0;
    }
}

bool uDDOModel::isUsedPRegion(u32 index) const {
    if (index <= 9u) {
        if (getHpDamageCtrlPtr() != nullptr) {
            return getHpDamageCtrlPtr()->findParentRegionFromNo(index) != nullptr;
        }
    }
    return false;
}

f32 uDDOModel::getHpRate(u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getHpRate(index);
    } else {
        return 0.0f;
    }
}

void uDDOModel::addDamage(HP_DATATYPE damage, bool isNoDeath, u32 index) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->addDamage(damage, isNoDeath, index);
}

void uDDOModel::requestDie(bool isSelfDead) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->requestDie();
    if (!isSelfDead) {
        return;
    }
    mIsSelfDead = true;
}

f32 uDDOModel::getShP(const u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getShP(index);
    } else {
        return 0.0f;
    }
}

f32 uDDOModel::getBlP(const u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getBlP(index);
    } else {
        return 0.0f;
    }
}

f32 uDDOModel::getBlPMax(const u32 index) const {
    if (getHpDamageCtrlPtr() != nullptr) {
        return getHpDamageCtrlPtr()->getBlPMax(index);
    } else {
        return 0.0f;
    }
}

u32 uDDOModel::getLv() {
    return static_cast<u32>(cContextInterface::getLv(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
}

void uDDOModel::callDamageFuncs(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAtkModel == nullptr || !pHitInfo->mpAtkModel->isEnable()) {
        return;
    }
    if (pHitInfo->getAttackParam() != nullptr) {
        const cAttackParam* pAttackPara = pHitInfo->getAttackParam();
        if (checkCalc(pAttackPara)) {
            return;
        }
    }
    if (checkCalcDamageCancel(pHitInfo)) {
        return;
    }
    u32 AtkAttr = pHitInfo->mpAtkModel->replaceCollisionAttr(pHitInfo->mpAtkNode->getCollNode()->getAttr(), pHitInfo->mpAtkNode->getCollNode());
    if (AtkAttr & 3) {
        callbackDamage(pHitInfo);
    } else if (AtkAttr & 0x400) {
        callbackHeal(pHitInfo);
    }
    cDamageMsg dmMsg;
    callbackDamage_Register(pHitInfo, &dmMsg);
    nObjCollision::CALC_DAMADE_MODE calcMode[nObjCollision::KIND_NUM];
    uDDOModel* pAttacker = pHitInfo->mpAtkModel;
    if (pAttacker != nullptr && pAttacker->isShlBase()) {
        uShlBase* pShl = static_cast<uShlBase*>(pAttacker);
        pAttacker = pShl->getOwner();
    }
    for (u32 i = 0; i < nObjCollision::KIND_NUM; i++) {
        calcMode[i] = sObjCollision::getInstance()->getCalcMode(pAttacker, pHitInfo->mpDfdModel, static_cast<nObjCollision::CALC_DAMADE_KIND>(i));
    }
    if (AtkAttr & 3) {
        switch (calcMode[nObjCollision::KIND_CALC_DMAGE]) {
        case nObjCollision::MODE_LOCAL_ACT: {
            addDamageMsg(dmMsg);
            cContextInterface& constext = mContextInterface;
            constext.addServerDamageMsg(&dmMsg);
            constext.setIsServerDamage();
            return;
        }
        case nObjCollision::MODE_SEND:
            setDmInfoToContext(&dmMsg);
            mContextInterface.setIsSlaveDamage();
            break;
        }
    } else if (AtkAttr & 0x400) {
        if (calcMode[nObjCollision::KIND_CALC_HEAL] == nObjCollision::MODE_LOCAL_ACT) {
            addDamageMsg(dmMsg);
            return;
        }
    }
    bool isEnd = true;
    for (u32 i = nObjCollision::KIND_CALL_SE_EFF; i < nObjCollision::KIND_NUM; i++) {
        if (calcMode[i] != nObjCollision::MODE_NON) {
            isEnd = false;
            break;
        }
    }
    if (isEnd) {
        return;
    }
    cHitInfoAfter hitInfo;
    hitInfo.makeInfoFromDmMsg(&dmMsg, this);
    if (AtkAttr & 0x400) {
        callHealedAfterFuncs(&hitInfo, true);
    } else {
        callDamageAfterFuncs(&hitInfo, true);
    }
}

void uDDOModel::callDamageAfterFuncs(cHitInfoAfter* pHitInfo, bool isApply) {
    if (pHitInfo == nullptr) {
        return;
    }
    checkReplaceInfo(*pHitInfo);
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker != nullptr) {
        pAttacker->callbackAttackBefore(pHitInfo);
    }
    callbackDamageAfter_make(pHitInfo);
    callbackDamageAfter_makeEnd(pHitInfo);
    callbackDamageAfter_calc(pHitInfo);
    callbackDamageAfter_calcEnd(pHitInfo);
    if (isApply) {
        callbackDamageAfter_apply(pHitInfo);
    }
    if (pAttacker != nullptr) {
        pAttacker->callbackAttackEnd(pHitInfo);
        nObjCollision::CALC_DAMADE_MODE calcMode[nObjCollision::KIND_NUM];
        for (u32 i = 0; i < nObjCollision::KIND_NUM; i++) {
            calcMode[i] = sObjCollision::getInstance()->getCalcMode(pAttacker, pHitInfo->mCommonInfo.mpDfdModel, static_cast<nObjCollision::CALC_DAMADE_KIND>(i));
        }
        applyDamageVisual(pHitInfo, calcMode);
    }
    cpObjCollisionBase* pObjCollision = getObjCollisionPtr();
    if (pObjCollision != nullptr) {
        pObjCollision->mHitFlag.mDamageHit |= pObjCollision->getHitGroupAtk(pHitInfo);
    }
}

__attribute__((weak)) void uDDOModel::callHealedAfterFuncs(cHitInfoAfter* pHitInfo, bool isApply) {
    DDON_STUB("uDDOModel::callHealedAfterFuncs")
    /* stub */
}

void uDDOModel::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    pHitInfo->mHpDamageInfo.mAttackBasePhys = cContextInterface::getAttackBasePhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mAttackBaseMagic = cContextInterface::getAttackBaseMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mAttackWeaponPhys = cContextInterface::getAttackWepPhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mAttackWeaponMagic = cContextInterface::getAttackWepMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

void uDDOModel::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    pHitInfo->mHpDamageInfo.mAttackBasePhys = cContextInterface::getAttackBasePhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mAttackBaseMagic = cContextInterface::getAttackBaseMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mAttackWeaponPhys = cContextInterface::getAttackWepPhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mAttackWeaponMagic = cContextInterface::getAttackWepMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

void uDDOModel::makeDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    pHitInfo->mHpDamageInfo.mDefenceBasePhys = cContextInterface::getDefenceBasePhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mDefenceBaseMagic = cContextInterface::getDefenceBaseMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mDefenceWeaponPhys = cContextInterface::getDefenceWepPhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mHpDamageInfo.mDefenceWeaponMagic = cContextInterface::getDefenceWepMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

void uDDOModel::makeBlowShrinkAttackInfo(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    makeBlowShrinkAttackInfoCom(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
}

void uDDOModel::makeBlowShrinkAttackInfoShl(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    if (pInfo == nullptr) {
        return;
    }
    if (pAttacker == nullptr) {
        return;
    }
    if (pDefender == nullptr) {
        return;
    }
    makeBlowShrinkAttackInfoCom(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
}

void uDDOModel::makeBlowShrinkAttackInfoCom(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    if (pInfo == nullptr) {
        return;
    }
    if (pAttacker == nullptr) {
        return;
    }
    if (pDefender == nullptr) {
        return;
    }
    pInfo->mPower = cContextInterface::getPower(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pInfo->mShrinkWep = cContextInterface::getShrinkWep(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pInfo->mBlowWep = cContextInterface::getBlowWep(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pInfo->mDownBase = cContextInterface::getDownBase(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pInfo->mDownWep = cContextInterface::getDownWep(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pInfo->mShakeBase = cContextInterface::getShakeBase(pAttacker->mContextInterface.mpContextInstance, pAttacker->mContextInterface.mpContextCharacter);
    pInfo->mWeight = cContextInterface::getWeight(pDefender->mContextInterface.mpContextInstance, pDefender->mContextInterface.mpContextCharacter);
}

void uDDOModel::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    makeOcdAttackInfoCom(pHitInfo);
}

void uDDOModel::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    makeOcdAttackInfoCom(pHitInfo);
}

void uDDOModel::makeOcdAttackInfoCom(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    
    addOcdDamageParam(pHitInfo, pAttackParam->mBadOcdUID_1, pAttackParam->mOcdEndurance_1);
    addOcdDamageParam(pHitInfo, pAttackParam->mBadOcdUID_2, pAttackParam->mOcdEndurance_2);
    addOcdDamageParam(pHitInfo, pAttackParam->mBadOcdUID_3, pAttackParam->mOcdEndurance_3);
    addOcdDamageParam(pHitInfo, pAttackParam->mBadOcdUID_4, pAttackParam->mOcdEndurance_4);
    addOcdDamageParam(pHitInfo, pAttackParam->mBadOcdUID_5, pAttackParam->mOcdEndurance_5);
    
    const nDDOGame::ELEMENT_TYPE type = static_cast<nDDOGame::ELEMENT_TYPE>(pAttackParam->mElementType2);
    if (type >= 2) {
        cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(type);
        if (pData != nullptr) {
            pData->mSkillAttack = pAttackParam->mElement;
        }
    }
}

void uDDOModel::addOcdDamageParam(cHitInfoAfter* pHitInfo, u32 OcdUID, f32 endurance) {
    cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromUID(OcdUID);
    if (pData == nullptr) {
        return;
    }
    pData->mSkillAttack = pData->mSkillAttack + endurance;
}

__attribute__((weak)) void uDDOModel::addDamageMsg(const cDamageMsg& msg) {
    DDON_STUB("uDDOModel::addDamageMsg")
    /* stub */
}

void uDDOModel::clearDamageMsg() {
    mDamageMsgArray.deleteAll(false);
}

void uDDOModel::makeGuardAttackInfo(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->getAttackerUnitPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* pDefender = pHitInfo->mpDfdModel;
    if (pHitInfo->isAttackerShl()) {
        pAttacker->makeBlowShrinkAttackInfoShl(pHitInfo->mpGuardInfo->mpBlowShrinkInfo, pAttacker, pDefender, pHitInfo->mAtkAdjustUniqueId);
    } else {
        pAttacker->makeBlowShrinkAttackInfo(pHitInfo->mpGuardInfo->mpBlowShrinkInfo, pAttacker, pDefender, pHitInfo->mAtkAdjustUniqueId);
    }
}

void uDDOModel::makeGuardDefenceInfo(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    f32 t0 = cContextInterface::getGuardDefenceBase(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mpGuardInfo->mGuardDefenceBase = t0;
    f32 t1 = cContextInterface::getGuardDefenceWep(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
    pHitInfo->mpGuardInfo->mGuardDefenceWep = t1;
}

void uDDOModel::calcGuard(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mpGuardInfo == nullptr || pHitInfo->mpGuardInfo->mpBlowShrinkInfo == nullptr) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->getAttackParam();
    const cAttackParam* pDefendParam = pHitInfo->getDefendParam();
    if (pAttackParam == nullptr || pDefendParam == nullptr) {
        return;
    }
    const f32 baseShrink = pHitInfo->mpGuardInfo->mpBlowShrinkInfo->calcBaseShrinkAttack(pAttackParam);
    const f32 baseBlow = pHitInfo->mpGuardInfo->mpBlowShrinkInfo->calcBaseBlowAttack(pAttackParam);
    f32 baseAttackSave = 0.0f;
    uDDOModel* pAttacker = pHitInfo->mpAtkModel;
    uDDOModel* pDefender = pHitInfo->mpDfdModel;
    if (pAttacker != nullptr && pAttacker->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(pAttacker);
        const cDmJobAdjParam* pAtkDmJobAdjParam = sObjCollision::getInstance()->getDmJobAdjParam(pHuman->getJob());
        baseAttackSave = pHitInfo->mpGuardInfo->mpBlowShrinkInfo->calcSaveShrinkBlowAttack(pAtkDmJobAdjParam, pDefender);
    }
    f32 baseAttack = baseShrink > baseBlow ? baseShrink : baseBlow;
    baseAttack -= baseAttackSave;
    if (baseAttack < 1.1920929e-07f) {
        baseAttack = 0.0f;
    }
    f32 attackAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::GUARD_ATTACK_ADJ_TYPE_NUM; i++) {
        const nObjCollision::GUARD_ATTACK_ADJ_TYPE type = static_cast<nObjCollision::GUARD_ATTACK_ADJ_TYPE>(i);
        f32 adj = pHitInfo->mpGuardInfo->getGuardAttackAdj(type);
        const f32 max = sObjCollision::getInstance()->getGuardAtkAdjMax(type);
        const f32 min = sObjCollision::getInstance()->getGuardAtkAdjMin(type);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        attackAdj += adj;
    }
    const f32 atkMax = sObjCollision::getInstance()->getGuardAtkAdjMax(nObjCollision::GUARD_ATTACK_ADJ_SUM);
    const f32 atkMin = sObjCollision::getInstance()->getGuardAtkAdjMin(nObjCollision::GUARD_ATTACK_ADJ_SUM);
    if (attackAdj > atkMax) {
        attackAdj = atkMax;
    }
    if (attackAdj < atkMin) {
        attackAdj = atkMin;
    }
    attackAdj += 1.0f;
    if (attackAdj < 1.1920929e-07f) {
        attackAdj = 0.0f;
    }
    const f32 guardAttack = baseAttack * attackAdj;
    f32 baseDefence = pHitInfo->mpGuardInfo->mGuardDefenceBase + pHitInfo->mpGuardInfo->mGuardDefenceWep;
    baseDefence *= pDefendParam->mGuardActionRate;
    baseDefence += pDefendParam->mGuardDefence2;
    if (baseDefence > 1.1920929e-07f) {
        baseDefence += pHitInfo->mpGuardInfo->mPawnAdjGuardDefenceBase;
    }
    f32 defenceAdj = 0.0f;
    for (u32 i = 0; i < nObjCollision::GUARD_DEFENCE_ADJ_TYPE_NUM; i++) {
        const nObjCollision::GUARD_DEFENCE_ADJ_TYPE type = static_cast<nObjCollision::GUARD_DEFENCE_ADJ_TYPE>(i);
        f32 adj = pHitInfo->mpGuardInfo->getGuardDefenceAdj(type);
        const f32 max = sObjCollision::getInstance()->getGuardDefAdjMax(type);
        const f32 min = sObjCollision::getInstance()->getGuardDefAdjMin(type);
        if (adj > max) {
            adj = max;
        }
        if (adj < min) {
            adj = min;
        }
        defenceAdj += adj;
    }
    const f32 defMax = sObjCollision::getInstance()->getGuardDefAdjMax(nObjCollision::GUARD_DEFENCE_ADJ_SUM);
    const f32 defMin = sObjCollision::getInstance()->getGuardDefAdjMin(nObjCollision::GUARD_DEFENCE_ADJ_SUM);
    if (attackAdj > defMax) {
        defenceAdj = defMax;
    }
    if (attackAdj < defMin) {
        defenceAdj = defMin;
    }
    defenceAdj += 1.0f;
    if (defenceAdj < 1.1920929e-07f) {
        defenceAdj = 0.0f;
    }
    const f32 guardDefence = baseDefence * defenceAdj;
    if (guardDefence >= guardAttack) {
        pHitInfo->mpGuardInfo->mGuardDefenceResultType = 1;
    } else {
        pHitInfo->mpGuardInfo->mGuardDefenceResultType = 2;
    }
    pHitInfo->mpGuardInfo->mGuardAttack = guardAttack;
    pHitInfo->mpGuardInfo->mGuardDefence = guardDefence;
}

void uDDOModel::applyDamageVisual(cHitInfoAfter* pHitInfo, nObjCollision::CALC_DAMADE_MODE* mode) {
    if (pHitInfo->mIsReceiveInfo) {
        return;
    }
    if (!pHitInfo->isUseVisualEffect()) {
        return;
    }
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (mode[2] == nObjCollision::MODE_LOCAL_ACT) {
        if (pHpDamageCtrl != nullptr) {
            pHpDamageCtrl->playDamageEff(pHitInfo);
            pHpDamageCtrl->playDamageSe(pHitInfo);
        }
        cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
        if (pOcdCtrl != nullptr) {
            pOcdCtrl->callbackApplyDamageVisual(pHitInfo);
        }
    }
    if (mode[3] == nObjCollision::MODE_LOCAL_ACT && pHpDamageCtrl != nullptr) {
        pHpDamageCtrl->dispDamageGUI(pHitInfo);
    }
    if (mode[4] == nObjCollision::MODE_LOCAL_ACT) {
        checkHitStopSlow(pHitInfo);
    }
}

void uDDOModel::applyHealVisual(cHitInfoAfter* pHitInfo, nObjCollision::CALC_DAMADE_MODE* mode) {
    if (!pHitInfo->mIsReceiveInfo && pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
        sEffectExt::EfcParam param;
        param.setParent(this, 0);
        if (!mOutLineCtrl.isExecute()) {
            static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(1, 0, param, nullptr, 0u);
        }
        mOutLineCtrl.setup(this, 1u, 120.0f);
    }
}

void uDDOModel::checkHitStopSlow(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam->mHitStopTime > 0.0f) {
        if (pHitInfo->mCommonInfo.mIsAttackerShl) {
            pAttacker->callbackShlHitStop(pHitInfo);
        } else {
            pAttacker->callbackHitStopSlow(pHitInfo);
        }
        if (!pHitInfo->mCommonInfo.mpDfdModel->mIsOmModel) {
            pHitInfo->mCommonInfo.mpDfdModel->callbackHitStopSlowRecv(pHitInfo);
        }
    }
    if (pHitInfo->mHpDamageInfo.mDamage <= 0.0f && pHitInfo->mLocalInfo.isForceHitStop()) {
        pHitInfo->mCommonInfo.mHitStopSlowResultType = 3;
    }
    if (pHitInfo->mCommonInfo.mHitStopSlowResultType == 0) {
        return;
    }
    if (!pHitInfo->mCommonInfo.mIsAttackerShl || (pHitInfo->mCommonInfo.mpAttackParam->mHitStopFlag2 & 1)) {
        pAttacker->playHitStopSlow(pHitInfo);
    }
    if (!pHitInfo->mCommonInfo.mpDfdModel->mIsOmModel) {
        pHitInfo->mCommonInfo.mpDfdModel->playHitStopSlow(pHitInfo);
    }
}

void uDDOModel::attackParamReplace(cHitInfo* pHitInfo, s32 offset) const {
    const cAttackParam* pAttackParam = pHitInfo->getAttackParam();
    if (pAttackParam == nullptr) {
        return;
    }
    if ((offset + pAttackParam->mIndex) > -1) {
        const cAttackParam* pNewParam = pHitInfo->getAttackParam(static_cast<u32>(offset + pAttackParam->mIndex));
        if (pNewParam != nullptr) {
            pHitInfo->setAttackParam(pNewParam);
        }
    }
}

bool uDDOModel::checkCalcDamageCancel(cHitInfo* pHitInfo) {
    return false;
}

void uDDOModel::buildComponent() {
    if (mIsCreatedFromNewDDOModel) {
        return;
    }
    mComponentMgr.setOwner(static_cast<MtObject*>(this));
    if (!mIsCreatedFromNewDDOModel) {
        createComponent();
        mComponentMgr.setupComponentPtr();
        setupComponentPtr();
    }
    mIsCreatedFromNewDDOModel = true;
}

void uDDOModel::releaseTouchTarget(uDDOModel* pRelease, nDDOModel::TOUCH_RELEASE_TYPE type) {
    // Approximate from the ELF
    size_t v0_0 = mTouchedArray.mBufferPt;
    if (static_cast<unsigned int>(v0_0) == 0) {
        return;
    } else {
        u32 i = 0;
        size_t v2_0;
        for (;;) {
            if (pRelease != mTouchedArray.mBuffer[i]) {
                if ((i + 1u) < static_cast<unsigned int>(v0_0)) {
                    i = i + 1u;
                } else {
                    break;
                }
            } else {
                if (!mTouchedArray.mAutoDelete) {
                    v2_0 = v0_0;
                } else {
                    if (pRelease == nullptr) {
                        v2_0 = v0_0;
                    } else {
                        delete pRelease;
                        v2_0 = mTouchedArray.mBufferPt;
                    }
                }
                goto region_8de0b2;
            }
        }
        return;
        region_8de0b2:;
        size_t v3_0 = v2_0;
        u32 v3_1 = i + 1u;
        for (u32 v3_3 = i;;) {
            if (v3_1 >= static_cast<unsigned int>(v3_0)) {
                break;
            } else {
                mTouchedArray.mBuffer[v3_3] = mTouchedArray.mBuffer[v3_1];
                v3_0 = mTouchedArray.mBufferPt;
                v3_3 = v3_1;
                v3_1 += 1u;
            }
        }
        mTouchedArray.mBufferPt = v3_0 - 1ul;
        if (this == pRelease->mpTouchTarget) {
            pRelease->mpTouchTarget = nullptr;
        }
        return;
    }
}

void uDDOModel::setTouch(uDDOModel* pReqOwner, bool isTouchSave) {
    if (pReqOwner == nullptr) {
        return;
    }
    if (!isTouchSave) {
        return;
    }
    pReqOwner->mpTouchTarget = this;
    size_t t0 = mTouchedArray.mBufferPt;
    if (static_cast<unsigned int>(t0) <= 7) {
        mTouchedArray.mBufferPt = t0 + 1ul;
        mTouchedArray.mBuffer[t0] = pReqOwner;
    }
}

void uDDOModel::requestReleaseTouch(uDDOModel* pRelease, nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (pRelease != nullptr) {
        for (unsigned int i0_0 = 0; i0_0 <= 7u; i0_0 = i0_0 + 1u) {
            if (mTouchRelReqArray.elems[i0_0].mpRelease == nullptr) {
                mTouchRelReqArray.elems[i0_0].mpRelease = pRelease;
                mTouchRelReqArray.elems[i0_0].mTouchReleaseType = type;
                return;
            }
        }
    }
}

void uDDOModel::clearTouchType(nDDOModel::TOUCH_TYPE type) {
    if (type != nDDOModel::TOUCH_NONE) {
        if (mTouchType == type) {
            mTouchType = nDDOModel::TOUCH_NONE;
        }
    } else {
        mTouchType = nDDOModel::TOUCH_NONE;
    }
}

u32 uDDOModel::getScrFilter() {
    if (getScrCollisionPtr() != nullptr) {
        return getScrCollisionPtr()->getFilter();
    } else {
        if (this->mIsShlBase) {
            uShlBase* pShl = static_cast<uShlBase*>(this);
            if (pShl->getOwner() != nullptr) {
                if (pShl->getOwner()->getScrCollisionPtr() != nullptr) {
                    return pShl->getOwner()->getScrCollisionPtr()->getFilter();
                }
            }
        }
        return 0x20000000;
    }
}

cGroundAttrInfo* uDDOModel::getGroundInfoScr() {
    return (getScrCollisionPtr() == nullptr) ? static_cast<cGroundAttrInfo*>(nullptr) : (&getScrCollisionPtr()->mGroundAttrInfoScr);
}

cGroundAttrInfo* uDDOModel::getGroundInfoWaterDepth() {
    return (getScrCollisionPtr() == nullptr) ? static_cast<cGroundAttrInfo*>(nullptr) : (&getScrCollisionPtr()->mGroundAttrInfoWaterDepth);
}

bool uDDOModel::isHitLand() const {
    if (getScrCollisionPtr() != nullptr) {
        return getScrCollisionPtr()->isHitLand();
    } else {
        return false;
    }
}

bool uDDOModel::isAttackHit(u32 filter) {
    if (getObjCollisionPtr() != nullptr) {
        return getObjCollisionPtr()->isAttackHitSub(filter, false);
    } else {
        return false;
    }
}

bool uDDOModel::isAttackTestHit(u32 filter) {
    if (getObjCollisionPtr() != nullptr) {
        return getObjCollisionPtr()->isAttackHitSub(filter, true);
    } else {
        return false;
    }
}

void uDDOModel::setPivotActive(bool active) {
    if (mpPivotCtrl == nullptr) {
        return;
    }
    mpPivotCtrl->setActive(active);
}

void uDDOModel::setPivotOffset(const MtVector3& offset) {
    if (mpPivotCtrl == nullptr) {
        return;
    }
    mpPivotCtrl->setPivotOffset(offset);
}

void uDDOModel::setPivotPos(const MtVector3& pos) {
    if (mpPivotCtrl == nullptr) {
        return;
    }
    mpPivotCtrl->setPivotPos(pos);
}

MtVector3 uDDOModel::getPivotPos() {
    if (mpPivotCtrl != nullptr) {
        return mpPivotCtrl->mPivotPos;
    } else {
        return mPos;
    }
}

void uDDOModel::setFinalQuat(const MtQuaternion& FinalQuat, f32 speed) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalQuat(FinalQuat, speed);
}

void uDDOModel::setFinalQuatByFrame(const MtQuaternion& FinalQuat, f32 frame) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalQuatByFrame(FinalQuat, frame);
}

void uDDOModel::setFinalAngleY(f32 AngleY, f32 speed) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalAngleY(AngleY, speed);
}

void uDDOModel::setFinalAngleYByFrame(f32 AngleY, f32 frame) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalAngleYByFrame(AngleY, frame);
}

void uDDOModel::setFinalDir(const MtVector3& dir, f32 speed) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalDir(dir, speed);
}

void uDDOModel::setFinalDirByFrame(const MtVector3& dir, f32 frame) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalDirByFrame(dir, frame);
}

void uDDOModel::setFinalAimPos(const MtVector3& from, const MtVector3& to, f32 speed) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalAimPos(from, to, speed);
}

void uDDOModel::setFinalAimPosByFrame(const MtVector3& from, const MtVector3& to, f32 frame) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->setFinalAimPosByFrame(from, to, frame);
}

void uDDOModel::setDefaultRotateSpeed(f32 InterSpeed) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->mDefaultInterSpeed = InterSpeed;
}

void uDDOModel::setDefaultRotateFrame(f32 InterFrame) {
    if (mpRotateCtrl == nullptr) {
        return;
    }
    mpRotateCtrl->mDefaultInterFrame = InterFrame;
}

const MtQuaternion& uDDOModel::getFinalQuat() {
    if (mpRotateCtrl != nullptr) {
        return mpRotateCtrl->getFinalQuat();
    } else {
        return mQuat;
    }
}

f32 uDDOModel::getFinalAngleY() {
    if (mpRotateCtrl != nullptr) {
        return mpRotateCtrl->getFinalAngleY();
    } else {
        MtVector3 frame40(getAngle());
        return frame40.y;
    }
}

void uDDOModel::setLayoutId(const nLayout::stLayoutID& layoutID) {
    if (getLayoutPtr() == nullptr) {
        return;
    }
    getLayoutPtr()->mLayoutId.mLayoutID = layoutID.mLayoutID;
}

const nLayout::stLayoutID uDDOModel::getLayoutId() const {
    nLayout::stLayoutID layout;
    if (getLayoutPtr() != nullptr) {
        return getLayoutPtr()->mLayoutId;
    }
    return layout;
}

void uDDOModel::setSetNo(s32 no) {
    if (getLayoutPtr() == nullptr) {
        return;
    }
    getLayoutPtr()->mSetNo = no;
}

s32 uDDOModel::getSetNo() const {
    if (getLayoutPtr() != nullptr) {
        return getLayoutPtr()->getSetNo();
    } else {
        return -1;
    }
}

void uDDOModel::setSplitId(const nLayout::stSplitID& splitID) {
    if (getLayoutPtr() == nullptr) {
        return;
    }
    getLayoutPtr()->mSplitId.mSplitID = splitID.mSplitID;
}

void uDDOModel::setGroupParam(const cGroupParam* param) {
    if (getLayoutPtr() == nullptr) {
        return;
    }
    getLayoutPtr()->mpGroupParam = param;
}

const cGroupParam* uDDOModel::getGroupParam() const {
    if (getLayoutPtr() != nullptr) {
        return getLayoutPtr()->getGroupParam();
    } else {
        return nullptr;
    }
}

void uDDOModel::setQuestId(u32 QuestId) {
    if (getLayoutPtr() == nullptr) {
        return;
    }
    getLayoutPtr()->mQuestId = QuestId;
}

u32 uDDOModel::getQuestId() {
    if (getLayoutPtr() != nullptr) {
        return getLayoutPtr()->getQuestId();
    } else {
        return 0;
    }
}

void uDDOModel::callbackCreateShl(uShlBase* pShl) {
}

bool uDDOModel::chkJointForEditDelete(u32 jntNo) {
    return true;
}

void uDDOModel::requestOutline(u32 outlineType) {
    if (mpDDMrlMgr == nullptr) {
        return;
    }
    mpDDMrlMgr->requestOutline(static_cast<sEffectExt::OUTLINE>(outlineType));
}

void uDDOModel::requestCommandCacheReset() {
    mCommandCacheOffNow = true;
    if (mpEquip != nullptr) {
        uArmor* t0 = mpEquip->getArmor(0u);
        if (t0 != nullptr) {
            t0->mCommandCacheOffNow = true;
        }
        uArmor* t1 = mpEquip->getArmor(1u);
        if (t1 != nullptr) {
            t1->mCommandCacheOffNow = true;
        }
        uArmor* t2 = mpEquip->getArmor(2u);
        if (t2 != nullptr) {
            t2->mCommandCacheOffNow = true;
        }
        uArmor* t3 = mpEquip->getArmor(3u);
        if (t3 != nullptr) {
            t3->mCommandCacheOffNow = true;
        }
        uArmor* t4 = mpEquip->getArmor(4u);
        if (t4 != nullptr) {
            t4->mCommandCacheOffNow = true;
        }
        uArmor* t5 = mpEquip->getArmor(5u);
        if (t5 != nullptr) {
            t5->mCommandCacheOffNow = true;
        }
        uArmor* t6 = mpEquip->getArmor(6u);
        if (t6 != nullptr) {
            t6->mCommandCacheOffNow = true;
        }
        uWeapon* t7 = mpEquip->getWeapon(0u);
        if (t7 != nullptr) {
            t7->mCommandCacheOffNow = true;
        }
        uWeapon* t8 = mpEquip->getWeapon(1u);
        if (t8 != nullptr) {
            t8->mCommandCacheOffNow = true;
        }
        uWeapon* t9 = mpEquip->getWeapon(2u);
        if (t9 != nullptr) {
            t9->mCommandCacheOffNow = true;
        }
        uWeapon* t10 = mpEquip->getWeapon(3u);
        if (t10 != nullptr) {
            t10->mCommandCacheOffNow = true;
        }
        uArmor* t11 = mpEquip->getHair();
        uArmor* v11_9 = mpEquip->getBeard();
        uArmor* v11_10 = mpEquip->getMakeup();
        uArmor* v13_1 = mpEquip->getUnderwear();
        uArmor* v11_12 = mpEquip->getUnderwear2();
        uWeapon* v11_0 = mpEquip->getLantern();
        if (t11 != nullptr) {
            t11->mCommandCacheOffNow = true;
        }
        if (v11_9 != nullptr) {
            v11_9->mCommandCacheOffNow = true;
        }
        if (v11_10 != nullptr) {
            v11_10->mCommandCacheOffNow = true;
        }
        if (v13_1 != nullptr) {
            v13_1->mCommandCacheOffNow = true;
        }
        if (v11_12 != nullptr) {
            v11_12->mCommandCacheOffNow = true;
        }
        if (v11_0 != nullptr) {
            v11_0->mCommandCacheOffNow = true;
        }
    }
}

void uDDOModel::setInterpolateType(u32 interpolateType) {
    if (getSlavePtr() == nullptr) {
        return;
    }
    getSlavePtr()->setInterpolateType(interpolateType);
}

void uDDOModel::moveInterpolate() {
    if (getSlavePtr() == nullptr) {
        return;
    }
    getSlavePtr()->moveInterpolate();
}

void uDDOModel::updateInterpolatePos(const MtVector3& pos, bool forceSet) {
    if (getSlavePtr() == nullptr) {
        return;
    }
    getSlavePtr()->updateInterpolatePos(pos, forceSet);
}

const MtVector3& uDDOModel::getSafePos() {
    return *((mpSafePos == nullptr) ? (&MtVector3::Zero) : (&mpSafePos->mPosHistory[0]));
}

bool uDDOModel::isNowSafePos() {
    if (mpSafePos != nullptr) {
        return mpSafePos->isNowSafePos();
    } else {
        return true;
    }
}

void uDDOModel::countUpSafePosWarpLoop() {
    if (mpSafePos == nullptr) {
        return;
    }
    mpSafePos->mInfiLoopCheckCount = mpSafePos->mInfiLoopCheckCount + 1u;
}

void uDDOModel::initHugeble() {
    if (mpHugeble == nullptr) {
        return;
    }
    mpHugeble->initHugeble();
}

void uDDOModel::setInstantDeath() {
    if (mpHugeble == nullptr) {
        return;
    }
    mpHugeble->mIsInstantDeath = true;
}

bool uDDOModel::isHugebleSafePos() {
    if (mpHugeble != nullptr) {
        return mpHugeble->isSafePos();
    } else {
        return true;
    }
}

void uDDOModel::resetAtkAdjust() {
    if (getKeepAtkAdjustPtr() == nullptr) {
        return;
    }
    getKeepAtkAdjustPtr()->mActive = false;
}

void uDDOModel::setAtkAdjust(f32 atkRate, f32 blowRate, f32 shrinkRate) {
    if (getKeepAtkAdjustPtr() == nullptr) {
        return;
    }
    getKeepAtkAdjustPtr()->setAtkAdjust(atkRate, blowRate, shrinkRate);
}

void uDDOModel::setMgcAdjust(f32 atkRate) {
    if (getKeepAtkAdjustPtr() == nullptr) {
        return;
    }
    getKeepAtkAdjustPtr()->setMgcAdjust(atkRate);
}

f32 uDDOModel::getAtkRate(u16 uniqueId) {
    if (getKeepAtkAdjustPtr() != nullptr) {
        return getKeepAtkAdjustPtr()->getAtkRate(uniqueId);
    } else {
        return 0.0f;
    }
}

f32 uDDOModel::getMgcRate(u16 uniqueId) {
    if (getKeepAtkAdjustPtr() != nullptr) {
        return getKeepAtkAdjustPtr()->getMgcRate(uniqueId);
    } else {
        return 0.0f;
    }
}

f32 uDDOModel::getBlowRate(u16 uniqueId) {
    if (getKeepAtkAdjustPtr() != nullptr) {
        return getKeepAtkAdjustPtr()->getBlowRate(uniqueId);
    } else {
        return 0.0f;
    }
}

f32 uDDOModel::getShrinkRate(u16 uniqueId) {
    if (getKeepAtkAdjustPtr() != nullptr) {
        return getKeepAtkAdjustPtr()->getShrinkRate(uniqueId);
    } else {
        return 0.0f;
    }
}

u16 uDDOModel::getAtkAdjustUniqueId() {
    if (getKeepAtkAdjustPtr() != nullptr) {
        return getKeepAtkAdjustPtr()->getCurrentUniqueId();
    } else {
        return 0;
    }
}

u16 uDDOModel::getNowAtkAdjustUniqueId() {
    if (getKeepAtkAdjustPtr() != nullptr) {
        return getKeepAtkAdjustPtr()->getNowUniqueId();
    } else {
        return 0;
    }
}

void uDDOModel::setNowAtkAdjustUniqueId(u16 uniqueId) {
    if (getKeepAtkAdjustPtr() == nullptr) {
        return;
    }
    getKeepAtkAdjustPtr()->mNowUniqueId = uniqueId;
}

nCatch::CATCH_TYPE uDDOModel::getCatchType() {
    if (getCatchCtrlPtr() != nullptr) {
        return static_cast<nCatch::CATCH_TYPE>(getCatchCtrlPtr()->mCatchType);
    } else {
        return nCatch::CATCH_TYPE_NOTHING;
    }
}

void uDDOModel::clearHitEffectFlag(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mEffectFlag2 = HitInfo.mCommonInfo.mpAttackParam->mEffectFlag2 | 6;
}

void uDDOModel::clearHitSEFlag(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mSeFlag2 = HitInfo.mCommonInfo.mpAttackParam->mSeFlag2 | 3;
}

void uDDOModel::clearHitStop(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mHitStopTime = 0.0f;
    HitInfo.mCommonInfo.mpAttackParam->mHitSlowRate = 0.0f;
}

void uDDOModel::clearPhysAttack(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mPhysAttack2 = 0;
    HitInfo.mCommonInfo.mpAttackParam->mPhysAttackRate = 0.0f;
    HitInfo.mCommonInfo.mpAttackParam->mWeaponBadStatusRate = 0.0f;
}

void uDDOModel::clearMgcAttack(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mMgcAttack2 = 0;
    HitInfo.mCommonInfo.mpAttackParam->mMgcAttackRate = 0.0f;
}

void uDDOModel::clearShrinkDamage(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mShrinkRate = 0.0f;
}

void uDDOModel::clearBlowDamage(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mBlowRate = 0.0f;
}

void uDDOModel::clearDownDamage(cHitInfoAfter& HitInfo) {
    HitInfo.mCommonInfo.mpAttackParam->mDownRate = 0.0f;
}

void uDDOModel::setAnyFlag(cHitInfoAfter& HitInfo, u64 flag) {
    HitInfo.mCommonInfo.mpAttackParam->mFlag3 = flag;
}

void uDDOModel::addInvType(nObjCollision::UNIT_INV_TYPE type) {
    if (getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    getInvincibleCtrlPtr()->addInvType(type);
}

void uDDOModel::removeInvType(nObjCollision::UNIT_INV_TYPE type) {
    if (getInvincibleCtrlPtr() == nullptr) {
        return;
    }
    getInvincibleCtrlPtr()->removeInvType(type);
}

bool uDDOModel::isInvTypeActive(nObjCollision::UNIT_INV_TYPE type) const {
    if (getInvincibleCtrlPtr() != nullptr) {
        return getInvincibleCtrlPtr()->isInvTypeActive(type);
    } else {
        return false;
    }
}

bool uDDOModel::isDamageAttrActive(u32 attr) const {
    if (getInvincibleCtrlPtr() != nullptr) {
        return getInvincibleCtrlPtr()->isDamageAttrActive(attr);
    } else {
        return false;
    }
}

bool uDDOModel::isDamageAttrOldActive(u32 attr) const {
    if (getInvincibleCtrlPtr() != nullptr) {
        return getInvincibleCtrlPtr()->isDamageAttrOldActive(attr);
    } else {
        return false;
    }
}

bool uDDOModel::isDamageAttrActive_Through(nObjCollision::DAMAGE_ATTR_ENUM attrEnum, nObjCollision::UNIT_INV_THROUGH_TYPE type) const {
    if (getInvincibleCtrlPtr() != nullptr) {
        return getInvincibleCtrlPtr()->isDamageAttrActive_Through(attrEnum, type);
    } else {
        return false;
    }
}

s32 uDDOModel::getActionStateNo() const {
    if (getStateActionPtr() != nullptr) {
        return getStateActionPtr()->getStateNo();
    } else {
        return 256;
    }
}

cState* uDDOModel::getActionState() const {
    if (getStateActionPtr() != nullptr) {
        return getStateActionPtr()->mpCurrentState;
    } else {
        return nullptr;
    }
}

void uDDOModel::catchAbnormalCondition(u32 condition, f32 activeTime, nObjCondition::OCD_REASON reason, f32 cacheTime, bool isItem, nObjCondition::IMMUNE_BOOST_LV boostLv) {
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    if (!pOcdCtrl) {
        return;
    }
    
    cOcdCustomReqInfo reqInfo;
    reqInfo.mActiveTime = activeTime;
    reqInfo.mImmuneBoostLv = boostLv;
    
    if (isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(this);
        if (isItem) {
            bool isUseAbility = false;
            f32 useParam = 0.0f;
            s32 level = 0;
            s32 param = 0;
            if (pHm->getContextPlayerInfo() &&
                pHm->getContextPlayerInfo()->checkAbility(static_cast<nAbility::ABILITY_ID>(0xed), level, param, 0)) {
                useParam = static_cast<f32>(param) / 100.0f;
                isUseAbility = true;
            }
    
            s32 level2 = 0;
            s32 param2 = 0;
            if (pHm->getContextPlayerInfo() &&
                pHm->getContextPlayerInfo()->checkAbility(static_cast<nAbility::ABILITY_ID>(0x1c6), level2, param2, 0) &&
                level < level2) {
                useParam = static_cast<f32>(param2) / 100.0f;
                isUseAbility = true;
            }
            if (isUseAbility) {
                reqInfo.mActiveTime *= useParam;
            }
        }
        if (!pHm->cheackCanReqOcd(condition)) {
            return;
        }
    }
    pOcdCtrl->reqOcdApplyCustom(condition, reqInfo, reason, cacheTime, 0);
}

void uDDOModel::catchAbnormalCondition(u32 condition, nObjCondition::OCD_REASON reason, f32 cacheTime, bool isForce) {
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    if (pOcdCtrl == nullptr) {
        return;
    }
    if (this->mIsHuman) {
        if (static_cast<uHuman*>(this)->cheackCanReqOcd(condition)) {
            if (isForce) {
                pOcdCtrl->reqOcdApply(condition, reason, cacheTime, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
            } else {
                pOcdCtrl->reqOcdApplyForce(condition, reason, cacheTime);
            }
        }
    } else {
        if (isForce) {
            pOcdCtrl->reqOcdApply(condition, reason, cacheTime, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
        } else {
            pOcdCtrl->reqOcdApplyForce(condition, reason, cacheTime);
        }
    }
}

void uDDOModel::recoverAbnormalCondition(u32 condition) {
    if (getOcdCtrlPtr() == nullptr) {
        return;
    }
    getOcdCtrlPtr()->reqOcdCure(condition);
}

bool uDDOModel::isAbnormalConditionActive(u32 condition) const {
    if (getOcdCtrlPtr() != nullptr) {
        return getOcdCtrlPtr()->isOcdActive(condition);
    } else {
        return false;
    }
}

bool uDDOModel::healHp(HP_DATATYPE healHp, bool isWhiteHeal, u32 regionNo) {
    return false;
}

void uDDOModel::registAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->registAbsorpReqMsg(srcMsg);
}

void uDDOModel::receiveAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->receiveAbsorpReqNetMsg(srcMsg);
}

void uDDOModel::registSoulAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->registSoulAbsorpReqMsg(srcMsg);
}

void uDDOModel::receiveSoulAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg) {
    if (getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    getHpDamageCtrlPtr()->receiveSoulAbsorpReqNetMsg(srcMsg);
}

void uDDOModel::registShlRequest(const nHuman::stShellRequestMsg& msg) {
    if (getShlShotCtrlPtr() == nullptr) {
        return;
    }
    getShlShotCtrlPtr()->registShellRequestMsg(msg);
}

u32 uDDOModel::getHitLightToModel() {
    return 4;
}

void uDDOModel::setGpCategory(s32 category) {
    if (getLockOnPtr() != nullptr) {
        getLockOnPtr()->setGpCategory(category);
    }
    mGpCategoy = static_cast<u32>(category);
}

__attribute__((weak)) void uDDOModel::getGeneralPointAll(MtTypedArray<cGeneralPoint>& dst) {
    DDON_STUB("uDDOModel::getGeneralPointAll")
    /* stub */
}

__attribute__((weak)) cGeneralPoint* uDDOModel::getGeneralPointFast() {
    DDON_STUB("uDDOModel::getGeneralPointFast")
    return nullptr;
}

void uDDOModel::releaseAsyncArc() {
    for (u32 i = 0; i < mAsyncArc.length(); i++) {
        cAsyncArc* pAR = mAsyncArc[i];
        pAR->releaseArc();
        pAR->cancelArc();
    }
    mAsyncArc.deleteAll(true);
}

void uDDOModel::setArcPtr(rArchive* ptr, ARC_TAGID tag) {
    if (ptr != nullptr) {
        cAsyncArc* pAA = new (16u) cAsyncArc;
        pAA->setArcPtr(ptr, tag, 0u);
        mAsyncArc.add(pAA);
    }
}

bool uDDOModel::checkCalc(const cAttackParam* pAtkParam) {
    return false;
}

inline uDDOModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOModel::MyDTI uDDOModel::DTI("uDDOModel", &::uModel::DTI, 9328ul, 0u, 0u);

MtObject* uDDOModel::MyDTI::newInstance() const {
    return new (16u) uDDOModel;
}

void uDDOModel::cOutLineController::setup(uDDOModel* pParent, u32 outlineNo, f32 Timer) {
    mpParent = pParent;
    mOutLineNo = outlineNo;
    mTimer = Timer;
}

template MtTypedArray<cAsyncArc>::~MtTypedArray();

