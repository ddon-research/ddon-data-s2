// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uEnemy.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cAIPathTrace.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkDmInfo.h"
#include "cBlowShrinkInfo.h"
#include "cCharParamEnemy.h"
#include "cChildRegionStatus.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEvaluation.h"
#include "cGuardInfo.h"
#include "cHitInfoAfter.h"
#include "cHitNode.h"
#include "cNetGameServer.h"
#include "cOcdBase.h"
#include "cOcdCustomReqInfo.h"
#include "cOcdDamageInfo.h"
#include "cOcdInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cState.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cUnitDieInfo.h"
#include "cpAIPawnEmChecker.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpContentsEnemy.h"
#include "cpCorePointCtrl.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEmDmgTimer.h"
#include "cpEmLvUpCtrl.h"
#include "cpEmMontageCtrl.h"
#include "cpEmParamCtrl.h"
#include "cpEmWarpCtrl.h"
#include "cpEnemyBloodStain.h"
#include "cpEnemyEffect.h"
#include "cpEnemyLocalEst.h"
#include "cpEnemyLocalShel.h"
#include "cpEnemyMaterial.h"
#include "cpEnemyReact.h"
#include "cpEnemySound.h"
#include "cpEnemyThink.h"
#include "cpErosionEnemy.h"
#include "cpErosionEnemyBase.h"
#include "cpErosionEnemySmall.h"
#include "cpFlightCtrl.h"
#include "cpFsmCtrl.h"
#include "cpHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpIKCtrl.h"
#include "cpInvincibleCtrl.h"
#include "cpJointEx2.h"
#include "cpJointOrder.h"
#include "cpLayout.h"
#include "cpLegCtrl.h"
#include "cpLockOn.h"
#include "cpModelConst.h"
#include "cpMotionCamera.h"
#include "cpMotionHistory.h"
#include "cpMotionSe.h"
#include "cpNpc.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPartsCtrl.h"
#include "cpPathFinding.h"
#include "cpReaction.h"
#include "cpRegionStatusCtrl.h"
#include "cpReturnTerritory.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShakeCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpSoftBody.h"
#include "cpStateManager.h"
#include "cpStatusChange.h"
#include "cpStatusChangeEx.h"
#include "cpStatusCheck.h"
#include "cpTalk.h"
#include "cpTinyChain.h"
#include "cpTransparencyCtrl.h"
#include "cpVibration.h"
#include "cpWallExitCtrl.h"
#include "cpWallMaria.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nEnemy.h"
#include "nEnemyID.h"
#include "../../generated/shared/nErosionEnemy.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "nLayout.h"
#include "nObjCollision.h"
#include "nRegionStatus.h"
#include "rAIPawnEmParam.h"
#include "rAISensor.h"
#include "rArchiveListArray.h"
#include "rAttackParam.h"
#include "rBitTable.h"
#include "rCameraParamList.h"
#include "rCatchInfoParam.h"
#include "rCaughtInfoParam.h"
#include "rCharParamEnemy.h"
#include "../../XFramework/rCnsTinyChain.h"
#include "rCollNode.h"
#include "rDDOModelMontageEm.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "rEffectProvider.h"
#include "rEmDamageDirInfo.h"
#include "rEmDmgTimerTbl.h"
#include "rEmEffectTable.h"
#include "rEmLvUpParam.h"
#include "rEmScaleTable.h"
#include "rEmScrAdjust.h"
#include "rEmSoundTable.h"
#include "rEmStatusAdj.h"
#include "rEmWarpParam.h"
#include "rEmWeakSafe.h"
#include "rEmWorkRateTable.h"
#include "rEnemyBloodStain.h"
#include "rEnemyLocalEst.h"
#include "rEnemyLocalShelTable.h"
#include "rEnemyMaterialTable.h"
#include "rEnemyReactResEx.h"
#include "rEnemyStatusChange.h"
#include "rErosionRegion.h"
#include "rErosionRegionScaleChange.h"
#include "rEvaluationTable.h"
#include "rHeadCtrl.h"
#include "rIKCtrl.h"
#include "rJointEx2.h"
#include "rJointInfo.h"
#include "rJointOrder.h"
#include "rLayoutGroupParam.h"
#include "rLegCtrl.h"
#include "../../XFramework/rMaterial.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "rMotionParam.h"
#include "rObjCollision.h"
#include "rOcdElectricParam.h"
#include "rOcdParam.h"
#include "rPartsCtrlTable.h"
#include "rReaction.h"
#include "rRegionStatusParam.h"
#include "rShakeCtrl.h"
#include "rShlParamList.h"
#include "rShotReqInfo.h"
#include "rShotReqInfo2.h"
#include "rSoundAttributeSe.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "rStatusCheck.h"
#include "../../XFramework/rVibration.h"
#include "res_ptr.h"
#include "rkThinkData.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uCnsBoneScale.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlEnchant.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEnemy::getDTI() const {
    return uEnemy::DTI;
}

uEnemy::uEnemy() {
    DDON_STUB("uEnemy::uEnemy")
    /* stub */
}

uEnemy::~uEnemy() {
}

__attribute__((weak)) void uEnemy::createComponent() {
    DDON_STUB("uEnemy::createComponent")
    /* stub */
}

void uEnemy::setupComponentPtr() {
    this->uCharacter::setupComponentPtr();
    mpEnemyThink = static_cast<cpEnemyThink*>(mComponentMgr.getRootComponent()->find(cpEnemyThink::DTI, true, true));
    mGuardComponent.mpObjCollision = static_cast<cpObjCollisionBase*>(mComponentMgr.find(cpObjCollisionBase::DTI, true));
    mpEnemyLocalEst = static_cast<cpEnemyLocalEst*>(mComponentMgr.getRootComponent()->find(cpEnemyLocalEst::DTI, true, true));
    mpEnemySound = static_cast<cpEnemySound*>(mComponentMgr.getRootComponent()->find(cpEnemySound::DTI, true, true));
    mpEnemyEffect = static_cast<cpEnemyEffect*>(mComponentMgr.getRootComponent()->find(cpEnemyEffect::DTI, true, true));
    mpEnemyMaterial = static_cast<cpEnemyMaterial*>(mComponentMgr.getRootComponent()->find(cpEnemyMaterial::DTI, true, true));
    mpEnemyLocalShel = static_cast<cpEnemyLocalShel*>(mComponentMgr.getRootComponent()->find(cpEnemyLocalShel::DTI, true, true));
    mpTransparencyCtrl = static_cast<cpTransparencyCtrl*>(mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true));
    mpFlightCtrl = static_cast<cpFlightCtrl*>(mComponentMgr.getRootComponent()->find(cpFlightCtrl::DTI, true, true));
    mpEmLvUpCtrl = static_cast<cpEmLvUpCtrl*>(mComponentMgr.getRootComponent()->find(cpEmLvUpCtrl::DTI, true, true));
    mpEmDmgTimer = static_cast<cpEmDmgTimer*>(mComponentMgr.getRootComponent()->find(cpEmDmgTimer::DTI, true, true));
    mpReaction = static_cast<cpReaction*>(mComponentMgr.getRootComponent()->find(cpReaction::DTI, true, true));
    mpEmWarpCtrl = static_cast<cpEmWarpCtrl*>(mComponentMgr.getRootComponent()->find(cpEmWarpCtrl::DTI, true, true));
    mpEmParamCtrl = static_cast<cpEmParamCtrl*>(mComponentMgr.getRootComponent()->find(cpEmParamCtrl::DTI, true, true));
    mpMontageCtrl = static_cast<cpEmMontageCtrl*>(mComponentMgr.getRootComponent()->find(cpEmMontageCtrl::DTI, true, true));
    mpShakeCtrl = static_cast<cpShakeCtrl*>(mComponentMgr.getRootComponent()->find("CnsShakeDamage", true));
    mpShakeCtrl2 = static_cast<cpShakeCtrl*>(mComponentMgr.getRootComponent()->find("CnsShakeShake", true));
    mpVibration = static_cast<cpVibration*>(mComponentMgr.getRootComponent()->find(cpVibration::DTI, true, true));
    mpCorePointCtrl = static_cast<cpCorePointCtrl*>(mComponentMgr.getRootComponent()->find(cpCorePointCtrl::DTI, true, true));
    mpEnemyReact = static_cast<cpEnemyReact*>(mComponentMgr.getRootComponent()->find(cpEnemyReact::DTI, true, true));
    mpStatusCheck = static_cast<cpStatusCheck*>(mComponentMgr.getRootComponent()->find(cpStatusCheck::DTI, true, true));
    if (mpShakeCtrl != nullptr) {
        if (mpIKCtrl != nullptr) {
            mpShakeCtrl->mpIKCtrl = mpIKCtrl;
        }
    }
    if (mpShakeCtrl2 != nullptr) {
        if (mpIKCtrl != nullptr) {
            mpShakeCtrl2->mpIKCtrl = mpIKCtrl;
        }
    }
    mpEnemyBloodStain = static_cast<cpEnemyBloodStain*>(mComponentMgr.getRootComponent()->find(cpEnemyBloodStain::DTI, true, true));
    if ((mpErosionEnemy = static_cast<cpErosionEnemyBase*>(mComponentMgr.getRootComponent()->find(cpErosionEnemy::DTI, true, true))) == nullptr) {
        mpErosionEnemy = static_cast<cpErosionEnemyBase*>(mComponentMgr.getRootComponent()->find(cpErosionEnemySmall::DTI, true, true));
    }
    mpWallMaria = static_cast<cpWallMaria*>(mComponentMgr.getRootComponent()->find(cpWallMaria::DTI, true, true));
}

void uEnemy::sync() {
    mIsShakeSign = false;
    mIsResetSign = false;
    this->uCharacter::sync();
}

__attribute__((weak)) void uEnemy::setup() {
    DDON_STUB("uEnemy::setup")
    /* stub */
}

void uEnemy::kill() {
    this->uCharacter::kill();
    if (mpCharParamEnemy != nullptr) {
        mpCharParamEnemy->release();
        mpCharParamEnemy = nullptr;
    }
    if (mpEmStatusAdjRes == nullptr) {
        return;
    }
    mpEmStatusAdjRes->release();
    mpEmStatusAdjRes = nullptr;
}

void uEnemy::setMaster(bool is_master) {
    this->uDDOModel::setMaster(is_master);
    if (mpEnemyThink != nullptr) {
        mpEnemyThink->setActive(isMaster());
    }
    if (getSlavePtr() == nullptr) {
        return;
    }
    getSlavePtr()->setActive(!isMaster());
}

void uEnemy::callbackMoveBegin() {
    if (mpShakeCtrl2 == nullptr) {
        return;
    }
    mpShakeCtrl2->setActive(true);
}

__attribute__((weak)) void uEnemy::before() {
    DDON_STUB("uEnemy::before")
    /* stub */
}

void uEnemy::updatePtr() {
    this->uCharacter::updatePtr();
    if (mpEnemyThink != nullptr) {
        mpEnemyThink->updatePtr();
    }
    mCnsBoneScaleCtrl[0].updatePtr();
    mCnsBoneScaleCtrl[1].updatePtr();
    mCnsBoneScaleCtrl[2].updatePtr();
    mCnsBoneScaleCtrl[3].updatePtr();
    mCnsBoneScaleCtrl[4].updatePtr();
    mcEvaluation.updatePtr();
}

void uEnemy::updateObjStatus() {
    this->uCharacter::updateObjStatus();
    if (((mObjStatus >> 8) & 2ul) != 0) {
        if ((mObjStatus & 0x80000ul) != 0) {
            mDownDir = nEnemy::DOWN_DIR_UTSUBUSE;
        } else {
            if ((mObjStatus & 0x100000ul) != 0) {
                mDownDir = nEnemy::DOWN_DIR_AOMUKE;
            } else {
                if ((mObjStatus & 0x400000ul) != 0) {
                    mDownDir = nEnemy::DOWN_DIR_LEFT;
                } else {
                    if ((mObjStatus & 0x200000ul) != 0) {
                        mDownDir = nEnemy::DOWN_DIR_RIGHT;
                    }
                }
            }
        }
    } else {
        mDownDir = nEnemy::DOWN_DIR_NOTHING;
    }
}

__attribute__((weak)) void uEnemy::update() {
    DDON_STUB("uEnemy::update")
    /* stub */
}

void uEnemy::callbackUpdateAfter() {
    this->uCharacter::callbackUpdateAfter();
    if (getStatusChangePtr() != nullptr) {
        getStatusChangePtr()->updateMethodConstantMgr();
    }
    updateEnchantColInfo();
}

__attribute__((weak)) void uEnemy::after() {
    DDON_STUB("uEnemy::after")
    /* stub */
}

__attribute__((weak)) void uEnemy::registDelegate() {
    DDON_STUB("uEnemy::registDelegate")
    /* stub */
}

void uEnemy::setTouch(uDDOModel* pReqOwner, bool isTouchSave) {
    // Approximate from the ELF
    this->uDDOModel::setTouch(pReqOwner, isTouchSave);
    if (pReqOwner == nullptr) {
        return;
    }
    cpComponent* pComp = mComponentMgr.getRootComponent();
    if (pComp == nullptr) {
        return;
    }
    cpTalk* pCp = static_cast<cpTalk*>(pComp->find(cpTalk::DTI, true, true));
    if (pCp == nullptr) {
        return;
    }
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCp) + 0);
    unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t3) + 144);
    pCp->setTouch(pReqOwner);
}

__attribute__((weak)) void uEnemy::updateMatrix() {
    DDON_STUB("uEnemy::updateMatrix")
    /* stub */
}

__attribute__((weak)) void uEnemy::calcWorldMatrix(u32 mode, bool debug_disp, MtColor col) {
    DDON_STUB("uEnemy::calcWorldMatrix")
    /* stub */
}

__attribute__((weak)) void uEnemy::updateHeadCtrl() {
    DDON_STUB("uEnemy::updateHeadCtrl")
    /* stub */
}

void uEnemy::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ターゲットタイプ", &mTargetType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UIが大きいか", &mIsBigUI, 0u, 0u);
}

__attribute__((weak)) void uEnemy::setupBeforeContext(bool initSet) {
    DDON_STUB("uEnemy::setupBeforeContext")
    /* stub */
}

void uEnemy::setupContextParam() {
    this->uDDOModel::setupContextParam();
}

void uEnemy::setupContextCondition(bool recvFlag) {
    this->uCharacter::setupContextCondition(recvFlag);
}

void uEnemy::setupContextEnemyStatusChange(bool recvFlag) {
    // Approximate from the ELF
    cpStatusChange* pcStatusChange = getStatusChangePtr();
    if (pcStatusChange != nullptr) {
        cContextCharacter* v1_4;
        cContextInstance* v1_5;
        if (cContextInterface::getEnemyStatusGroupNum(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter) == 0) {
            v1_4 = mContextInterface.mpContextCharacter;
            v1_5 = mContextInterface.mpContextInstance;
        } else {
            unsigned int i0_3 = 0;
            cContextCharacter* v0_4 = mContextInterface.mpContextCharacter;
            for (cContextInstance* v0_5 = mContextInterface.mpContextInstance;;) {
                u32 t0 = cContextInterface::getEnemyStatusGroup(v0_5, v0_4, i0_3);
                pcStatusChange->setGroup_SubGroup(t0, cContextInterface::getEnemyStatusSubGroup(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, i0_3));
                if ((i0_3 + 1u) < cContextInterface::getEnemyStatusGroupNum(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter)) {
                    i0_3 += 1u;
                    v0_4 = mContextInterface.mpContextCharacter;
                    v0_5 = mContextInterface.mpContextInstance;
                } else {
                    v1_4 = mContextInterface.mpContextCharacter;
                    v1_5 = mContextInterface.mpContextInstance;
                    break;
                }
            }
        }
        pcStatusChange->setEnemyStatusChange(3u, cContextInterface::getEnemyBitCtrlCollision(v1_5, v1_4));
        pcStatusChange->setEnemyStatusChange(2u, cContextInterface::getEnemyCtrRegionSelectNo(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
        pcStatusChange->setEnemyStatusChange(4u, cContextInterface::getEnemyBitCtrParts(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
        pcStatusChange->setEnemyStatusChange(5u, cContextInterface::getEnemyWorkRate(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
        pcStatusChange->setEnemyStatusChange(7u, cContextInterface::getEnemyScale(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
        pcStatusChange->setEnemyStatusChange(10u, cContextInterface::getEnemyBitCtrlMontage(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
        pcStatusChange->setEnemyStatusChange(11u, cContextInterface::getEnemyBitCtrlSyncBit(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
        if (!recvFlag) {
            pcStatusChange->checkStatusChangeBit(true);
            pcStatusChange->copyStatusOldBit();
            if (mpEffectStatusManager != nullptr) {
                mpEffectStatusManager->after();
                return;
            }
        }
    }
}

void uEnemy::setupContextCorePoint(bool recvFlag) {
    if (mpCorePointCtrl == nullptr) {
        return;
    }
    mpCorePointCtrl->receiveCorePointMsg(recvFlag);
}

__attribute__((weak)) void uEnemy::setupEnemyScale() {
    DDON_STUB("uEnemy::setupEnemyScale")
    /* stub */
}

void uEnemy::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uCharacter::applyWorldOffset(offset, absolute_offset);
}

u32 uEnemy::getEnemyID() const {
    return mEnemyID;
}

bool uEnemy::isCategoryActive(nEnemy::ENEMY_CATEGORY category) const {
    return sEnemyManager::getInstance()->isCategoryActive(category, mEnemyID);
}

__attribute__((weak)) bool uEnemy::loadFsm(MT_CTSTR filePath) {
    DDON_STUB("uEnemy::loadFsm")
    return {};
}

void uEnemy::setFsmTarget(uDDOModel* pTargetModel, const MtVector3& targetPos, s32 jointId) {
    mIsSetFsmTarget = true;
    mpFsmTargetModel = pTargetModel;
    mFsmTargetPos = targetPos;
    mFsmTargetJointId = jointId;
}

cpErosionEnemy* uEnemy::getErosionEnemy() const {
    if ((getErosionEnemyBase() != nullptr) && getErosionEnemyBase()->isErosionEnemy()) {
        return static_cast<cpErosionEnemy*>(getErosionEnemyBase());
    }
    return nullptr;
}

cpErosionSuperEnemy* uEnemy::getErosionEnemySuper() const {
    if ((getErosionEnemyBase() != nullptr) && getErosionEnemyBase()->isErosionEnemySuper()) {
        return static_cast<cpErosionSuperEnemy*>(getErosionEnemyBase());
    }
    return nullptr;
}

__attribute__((weak)) void uEnemy::callbackFall() {
    if (isDead()) {
        getActionRequestPtr()->mFallAction = static_cast<u32>(-1);
    }
    if (isMaster() && (mObjStatus & 0x4ul) != 0) {
        u32 actNo = getOcdCtrlPtr() != nullptr ? getOcdCtrlPtr()->getFallReaction() : static_cast<u32>(-1);
        if (actNo != static_cast<u32>(-1)) {
            getActionRequestPtr()->mFallAction = 0x2067u;
            getActionRequestPtr()->mLandAction = actNo;
        } else if ((mObjStatus & 0x80000000ul) != 0) {
            getActionRequestPtr()->mFallAction = 0x2067u;
            actNo = mpReaction != nullptr ? mpReaction->callbackDown(nullptr) : static_cast<u32>(-1);
            if (actNo == static_cast<u32>(-1)) {
                actNo = subActSelectDmgChanceDown(nullptr);
            // workaround
            } else if ((reinterpret_cast<const u8*>(mpReaction)[0x70] & cpReaction::FLG_TURN_TO_ATTAKER) != 0) {
                decideDamageReactionOnlyFront(nullptr, actNo, true);
            }
            getActionRequestPtr()->mLandAction = actNo;
        } else if ((mObjStatus & 0x20000ul) != 0) {
            getActionRequestPtr()->mFallAction = 0x2067u;
            actNo = mpReaction != nullptr ? mpReaction->callbackShake(nullptr) : static_cast<u32>(-1);
            if (actNo == static_cast<u32>(-1)) {
                actNo = subActSelectDmgShake(nullptr);
            }
            getActionRequestPtr()->mLandAction = actNo;
        }
    }
    uCharacter::callbackFall();
    if (mpEnemyThink != nullptr) {
        mpEnemyThink->mcThink.startMainThinkTbl();
    }
}

void uEnemy::callbackAltitudeFall() {
    // Approximate from the ELF
    this->uCharacter::callbackAltitudeFall();
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_ALTITUDE_FALL, static_cast<cHitInfoAfter*>(nullptr), false)) {
        return;
    }
    if (getActionRequestPtr() != nullptr) {
        if (static_cast<unsigned int>(mEnemyResID) <= 385) {
            if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                if (((19ul >> static_cast<unsigned long>(static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1ul) != 0) {
                    getActionRequestPtr()->mFallAction = 52;
                    getActionRequestPtr()->mFallActionReq = 52;
                } else {
                    getActionRequestPtr()->mFallAction = 8228;
                    getActionRequestPtr()->mFallActionReq = 8228;
                }
            } else {
                getActionRequestPtr()->mFallAction = 8228;
                getActionRequestPtr()->mFallActionReq = 8228;
            }
        } else {
            getActionRequestPtr()->mFallAction = 8228;
            getActionRequestPtr()->mFallActionReq = 8228;
        }
    }
    if (mpEnemyThink == nullptr) {
        return;
    }
    mpEnemyThink->mcThink.startMainThinkTbl();
}

void uEnemy::callbackAltitudeFallLand() {
    this->uCharacter::callbackAltitudeFallLand();
    addDamage(100ul, false, 0u);
}

__attribute__((weak)) void uEnemy::callbackChanceDown() {
    DDON_STUB("uEnemy::callbackChanceDown")
    /* stub */
}

void uEnemy::callbackGetUpFromChanceDown() {
    if (getErosionEnemyBase() == nullptr) {
        return;
    }
    if (!getErosionEnemyBase()->isErosionEnemySuper()) {
        return;
    }
    static_cast<cpErosionSuperEnemy*>(getErosionEnemyBase())->callbackGetUpFromChanceDown();
}

__attribute__((weak)) void uEnemy::callbackGuard(cHitInfo* pHitInfo) {
    DDON_STUB("uEnemy::callbackGuard")
    /* stub */
}

void uEnemy::callbackAttack(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttack(pHitInfo);
    callbackAttackEva(pHitInfo);
}

__attribute__((weak)) void uEnemy::callbackDamage(cHitInfo* pHitInfo) {
    DDON_STUB("uEnemy::callbackDamage")
    /* stub */
}

__attribute__((weak)) void uEnemy::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    
    cHitInfoAfterCommon& info = pHitInfo->mCommonInfo;
    if (info.mpAttackParam != nullptr && checkCalc(info.mpAttackParam)) {
        return;
    }
    
    uDDOModel::callbackDamageAfter(pHitInfo);
    callbackDamageAfterEva(pHitInfo);
    
    if (getStatusChangePtr() != nullptr && info.mpParentRegion[0] != nullptr &&
        info.mpParentRegion[0]->isDead()) {
        getStatusChangePtr()->callbackChangeStatus(
            static_cast<nStatusEnemy::CHECK_STATUS_TYPE>(4),
            *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(info.mpParentRegion[0]) + 0x8),
            *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(info.mpParentRegion[0]) + 0x8),
            0.0f, 0.0f);
    }
    
    if (mpReaction != nullptr) {
        u32 ActNo = mpReaction->callbackRegionHit(pHitInfo);
        if (ActNo == static_cast<u32>(-1)) {
            ActNo = mpReaction->callbackDamageAfter(pHitInfo);
        }
        if (ActNo != static_cast<u32>(-1)) {
            getActionRequestPtr()->mRequestActionReq = ActNo;
            if (mpEnemyThink != nullptr) {
                mpEnemyThink->mcThink.startMainThinkTbl();
            }
        }
    }
    
    if (mpEnemyReact != nullptr) {
        mpEnemyReact->checkReaction(4u, this, pHitInfo, nullptr);
    }
}

void uEnemy::callbackDamageAfter_makeEnd(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::callbackDamageAfter_makeEnd(pHitInfo);
    applyOcdAdjEm(pHitInfo);
}

void uEnemy::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (isMaster()) {
        if (!isReturnTerritoryFlag()) {
            mThinkMode = 1;
        }
    }
    this->uCharacter::callbackDamageAfter_calc(pHitInfo);
}

void uEnemy::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::callbackDamageAfter_apply(pHitInfo);
    if (mpErosionEnemy == nullptr) {
        return;
    }
    if (!mpErosionEnemy->isErosionEnemy()) {
        return;
    }
    static_cast<cpErosionEnemy*>(mpErosionEnemy)->callbackDamageAfter_apply(pHitInfo);
}

void uEnemy::callbackGuard_make(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    this->uDDOModel::callbackGuard_make(pHitInfo);
    if (mpEnemyThink == nullptr) {
        return;
    }
    if (!mpEnemyThink->mIsRage) {
        return;
    }
    if (mpEmStatusAdjRes == nullptr) {
        return;
    }
    if (mpEmStatusAdjRes->getDataNum() == 0) {
        return;
    }
    cEmStatusAdj* t0 = mpEmStatusAdjRes->getData(0u);
    if (t0 == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    pHitInfo->mpGuardInfo->mSaminaDamageAdj[0] = t0->mStaminaDamageAtkAdj + pHitInfo->mpGuardInfo->mSaminaDamageAdj[0];
}

__attribute__((weak)) void uEnemy::callbackGuard_apply(cHitInfo* pHitInfo) {
    DDON_STUB("uEnemy::callbackGuard_apply")
    /* stub */
}

void uEnemy::callbackChecked(cHitInfo* pHitInfo) {
    this->uCharacter::callbackChecked(pHitInfo);
    if (getErosionEnemyBase() != nullptr) {
        getErosionEnemyBase()->callbackChecked(pHitInfo);
    }
    callbackCheckedSubNode(pHitInfo);
}

void uEnemy::callbackFlick(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID == 8) {
        return;
    }
    if (mpShakeCtrl == nullptr) {
        return;
    }
    if (!isMoveFreeze()) {
        mpShakeCtrl->shake(pHitInfo, false, 0);
    }
}

void uEnemy::callbackFlickLocal(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam() == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam()->mAttackID == 8) {
        if (mpShakeCtrl2 != nullptr) {
            mpShakeCtrl2->shake(pHitInfo, true, 0);
        }
    } else {
        if (mpShakeCtrl != nullptr) {
            if (!isMoveFreeze()) {
                mpShakeCtrl->shake(pHitInfo, false, 0);
            }
        }
    }
}

__attribute__((weak)) void uEnemy::callbackShrink(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::callbackShrink")
    /* stub */
}

__attribute__((weak)) void uEnemy::callbackBlow(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::callbackBlow")
    /* stub */
}

__attribute__((weak)) bool uEnemy::callbackDown(cHitInfoAfter* pHitInfo) {
    if (!uCharacter::callbackDown(pHitInfo)) {
        return false;
    }
    if (getActMgrPtr() == nullptr) {
        return false;
    }
    if (getActionRequestPtr() == nullptr) {
        return false;
    }
    bool ret = false;
    if (!getActMgrPtr()->checkPriority(static_cast<nAction::ACT_PRIO>(18), pHitInfo, false)) {
        return ret;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return false;
    }
    
    u32 ActNo = mpReaction != nullptr ? mpReaction->callbackDown(pHitInfo) : static_cast<u32>(-1);
    // workaround
    if (ActNo == static_cast<u32>(-1)) {
        ActNo = subActSelectDmgChanceDown(pHitInfo);
    } else if ((reinterpret_cast<const u8*>(mpReaction)[0x70] & cpReaction::FLG_TURN_TO_ATTAKER) != 0) {
        decideDamageReactionOnlyFront(pHitInfo, ActNo, true);
    }
    getActionRequestPtr()->mDamageAction = ActNo;
    getActionRequestPtr()->mDamageActionReq = ActNo;
    getOcdCtrlPtr()->reqOcdCure(0x1003u);
    
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (pHpDamageCtrl != nullptr) {
        if (mpCharParamEnemy != nullptr) {
            if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                    pHpDamageCtrl->cancelShrinkBounusInfo(pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY_OTHER_DAMAGE);
                    getOcdCtrlPtr()->reqOcdCure(0x4003u);
                }
            }
        }
        pHpDamageCtrl->mRageShrinkInfo.reset();
    }
    if (mpEnemyThink == nullptr) {
        return false;
    }
    mpEnemyThink->mcThink.startMainThinkTbl();
    ret = true;
    if (mpEnemyReact != nullptr) {
        mpEnemyReact->checkReaction(3u, this, pHitInfo, nullptr);
    }
    return ret;
}

__attribute__((weak)) bool uEnemy::callbackShake(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::callbackShake")
    return {};
}

void uEnemy::callbackQuake(cHitInfoAfter* pHitInfo) {
    getActionRequestPtr()->mDamageAction = 8260;
    getActionRequestPtr()->mDamageActionReq = 8260;
    mForceDmgActTimer = 30.0f;
    if (getHpDamageCtrlPtr() != nullptr) {
        if (mpCharParamEnemy != nullptr) {
            if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                    getHpDamageCtrlPtr()->cancelShrinkBounusInfo(pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY_OTHER_DAMAGE);
                }
            }
        }
    }
    if (mpEnemyThink == nullptr) {
        return;
    }
    mpEnemyThink->mcThink.startMainThinkTbl();
}

void uEnemy::callbackStorm(cHitInfoAfter* pHitInfo) {
    u32 ActNo = decideDamageReaction(pHitInfo, 8259u, 8259u, 8259u, 8259u, nObjCollision::REACTION_STORM, 0u);
    getActionRequestPtr()->mDamageAction = ActNo;
    getActionRequestPtr()->mDamageActionReq = ActNo;
    mForceDmgActTimer = 30.0f;
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (pHpDamageCtrl != nullptr) {
        if (mpCharParamEnemy != nullptr) {
            if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                    pHpDamageCtrl->cancelShrinkBounusInfo(pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY_OTHER_DAMAGE);
                }
            }
        }
    }
    if (mpEnemyThink == nullptr) {
        return;
    }
    mpEnemyThink->mcThink.startMainThinkTbl();
}

bool uEnemy::isEnableStorm(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (this->uCharacter::isEnableStorm(pHitInfo)) {
        if (mGuardComponent.mpActMgr != nullptr) {
            if (mGuardComponent.mpActionRequest != nullptr) {
                if ((mObjStatus & 514ul) == 0) {
                    if ((mObjStatus & 0x200000000ul) != 0) {
                        if (mForceDmgActTimer > 0.0f) {
                        } else {
                            if (isHitLand()) {
                                const cEmDamageDirInfo* t0 = sObjCollision::getInstance()->getEmDamageDirStormInfo(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType, static_cast<bool>((mObjStatus & 2ul) >> 1));
                                if (t0 != nullptr) {
                                    if (t0->mIsAdjustDir) {
                                        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
                                            if (getHpDamageCtrlPtr() != nullptr) {
                                                if (getHpDamageCtrlPtr()->mIsRequestDie) {
                                                    return false;
                                                }
                                            }
                                            return true;
                                        }
                                    }
                                }
                                return false;
                            }
                        }
                    } else {
                        if (isHitLand()) {
                            const cEmDamageDirInfo* t0 = sObjCollision::getInstance()->getEmDamageDirStormInfo(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType, static_cast<bool>((mObjStatus & 2ul) >> 1));
                            if (t0 != nullptr) {
                                if (t0->mIsAdjustDir) {
                                    if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
                                        if (getHpDamageCtrlPtr() != nullptr) {
                                            if (getHpDamageCtrlPtr()->mIsRequestDie) {
                                                return false;
                                            }
                                        }
                                        return true;
                                    }
                                }
                            }
                            return false;
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool uEnemy::isEnableQuake(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (this->uCharacter::isEnableQuake(pHitInfo)) {
        if (mGuardComponent.mpActMgr != nullptr) {
            if (mGuardComponent.mpActionRequest != nullptr) {
                if ((mObjStatus & 514ul) == 0) {
                    if ((mObjStatus & 0x200000000ul) != 0) {
                        if (mForceDmgActTimer > 0.0f) {
                        } else {
                            if (isHitLand()) {
                                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType) <= 11) {
                                    if (((21ul >> static_cast<unsigned long>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType & 31)) & 1ul) != 0) {
                                        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
                                            if (getHpDamageCtrlPtr() != nullptr) {
                                                if (getHpDamageCtrlPtr()->mIsRequestDie) {
                                                    return false;
                                                }
                                            }
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (isHitLand()) {
                            if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType) <= 11) {
                                if (((21ul >> static_cast<unsigned long>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType & 31)) & 1ul) != 0) {
                                    if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
                                        if (getHpDamageCtrlPtr() != nullptr) {
                                            if (getHpDamageCtrlPtr()->mIsRequestDie) {
                                                return false;
                                            }
                                        }
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void uEnemy::callbackRegionBreak(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::callbackRegionBreak")
    /* stub */
}

void uEnemy::callbackRegionBreakSlave(u32 regionNo) {
    callbackRegionBreakMasterSlave(regionNo);
}

__attribute__((weak)) void uEnemy::callbackReqOcdAction(cOcdInfo& OcdInfo, bool initFlag) {
    DDON_STUB("uEnemy::callbackReqOcdAction")
    /* stub */
}

void uEnemy::callbackRegionBreakMasterSlave(u32 regionNo) {
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (pHpDamageCtrl == nullptr) {
        return;
    }
    cParentRegionStatus* pRegion = pHpDamageCtrl->findParentRegionFromNo(regionNo);
    if (pRegion == nullptr) {
        return;
    }
    nRegionStatus::P_REGION_CATEGORY category = pRegion->getRegionCategory();
    if (nErosionEnemy::isErosionRegion(category)) {
        cpErosionEnemyBase* pErosionEnemy = getErosionEnemyBase();
        if (pErosionEnemy != nullptr) {
            pErosionEnemy->callbackBreakErosionRegion(category);
        }
        if (getStatusChangePtr() != nullptr) {
            getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_REGION_BREAK, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, regionNo, 0u, 0.0f, 0.0f);
        }
    } else {
        if (getStatusChangePtr() != nullptr) {
            getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_REGION_BREAK, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, regionNo, 0u, 0.0f, 0.0f);
        }
    }
}

void uEnemy::callbackRegionRegenerateMasterSlave(u32 regionNo, nRegionStatus::P_REGION_CATEGORY category) {
    if (nErosionEnemy::isErosionRegion(category)) {
        if (getErosionEnemyBase() != nullptr) {
            getErosionEnemyBase()->callbackRegenerateErosionRegion(category);
        }
    }
    if (getStatusChangePtr() == nullptr) {
        return;
    }
    getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_REGION_REGENERATE, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, regionNo, 0u, 0.0f, 0.0f);
}

void uEnemy::callbackCheck(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackCheck(pHitInfo);
    uDDOModel* t0 = pHitInfo->mpDfdModel;
    if (t0 != nullptr) {
        if (t0->isMaster()) {
            if ((t0->mUnitId & 8u) != 0) {
                const cCollNode* pNode = pHitInfo->mpAtkNode->getCollNode();
                if (pNode != nullptr) {
                    if (pNode->mNodeID == 8) {
                        mIsResetSign = true;
                    } else {
                        if (pNode->mNodeID == 7) {
                            if ((pHitInfo->mpDfdModel->mObjStatus & 32ul) != 0) {
                                mIsShakeSign = true;
                            }
                        }
                    }
                }
                if (isMoveFreeze()) {
                    mIsShakeSign = false;
                    mIsResetSign = false;
                }
            } else {
                if (isMoveFreeze()) {
                    mIsShakeSign = false;
                    mIsResetSign = false;
                }
            }
        } else {
            if (isMoveFreeze()) {
                mIsShakeSign = false;
                mIsResetSign = false;
            }
        }
    } else {
        if (isMoveFreeze()) {
            mIsShakeSign = false;
            mIsResetSign = false;
        }
    }
}

__attribute__((weak)) void uEnemy::callbackExceptiveAirShrink(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::callbackExceptiveAirShrink")
    /* stub */
}

__attribute__((weak)) void uEnemy::applyOcdAdjEm(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    cAttackParam* t0 = pHitInfo->mCommonInfo.mpAttackParam;
    if (t0 != nullptr) {
        cChildRegionStatus* t1 = pHitInfo->mCommonInfo.mpChildRegion;
        if (t1 != nullptr) {
            cpOcdCtrl* t2 = getOcdCtrlPtr();
            if (t2 != nullptr) {
                if (t2->isUseSleepChangeTime()) {
                    if (t2->isOcdActive(4099u)) {
                        if ((mObjStatus & 0x10000000ul) != 0) {
                            if (!t2->isOcdActive(4122u)) {
                                if (mpCorePointCtrl != nullptr) {
                                    if (t0->mAttackID == 8) {
                                        if (mpCharParamEnemy != nullptr) {
                                            if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                                                bool t3 = mpCharParamEnemy->getCharParamEnemy()->mIsDispDownGuage;
                                                f32 t5 = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_SHAKE);
                                                if (t3) {
                                                    pHitInfo->mBlowShrinkDmInfo.mDownDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mDownDefenceAdj[3] + t5;
                                                } else {
                                                    pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + t5;
                                                }
                                            } else {
                                                f32 t6 = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_SHAKE);
                                                pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + t6;
                                            }
                                        } else {
                                            f32 t6 = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_SHAKE);
                                            pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + t6;
                                        }
                                    } else {
                                        if (mpCorePointCtrl->isCorePointActive(t1->mNo, nRegionStatus::CORE_POINT_TYPE_CORE_POINT)) {
                                            if (mpCharParamEnemy != nullptr) {
                                                if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                                                    bool t4 = mpCharParamEnemy->getCharParamEnemy()->mIsDispDownGuage;
                                                    f32 t5 = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_CORE);
                                                    if (t4) {
                                                        pHitInfo->mBlowShrinkDmInfo.mDownDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mDownDefenceAdj[3] + t5;
                                                    } else {
                                                        pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + t5;
                                                    }
                                                } else {
                                                    f32 t6 = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_CORE);
                                                    pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + t6;
                                                }
                                            } else {
                                                f32 t6 = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_CORE);
                                                pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShakeDefenceAdj[3] + t6;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (t2->isOcdActive(4105u)) {
                    f32 t7 = t2->getOcdFreeParam(4105u, 0u);
                    if (t7 > 1.1920929e-7f) {
                        pHitInfo->mBlowShrinkDmInfo.mShrinkDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mShrinkDefenceAdj[3] + (-1.0f + (1.0f / t7));
                        pHitInfo->mBlowShrinkDmInfo.mBlowDefenceAdj[3] = pHitInfo->mBlowShrinkDmInfo.mBlowDefenceAdj[3] + (-1.0f + (1.0f / t7));
                    }
                }
            }
        }
    }
}

void uEnemy::callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel) {
    if (getStatusChangePtr() == nullptr) {
        return;
    }
    getStatusChangePtr()->callbackChangeStatus(nStatusEnemy::TYPE_EROSION_LINPUN_LEVEL, static_cast<u32>(level), 0u, 0.0f, 0.0f);
}

void uEnemy::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel) {
    // Approximate from the ELF
    cpStatusChange* pStatusChange = getStatusChangePtr();
    if (pStatusChange != nullptr) {
        pStatusChange->callbackChangeStatus(nStatusEnemy::TYPE_EROSION_REAL_LEVEL, static_cast<u32>(level), 0u, 0.0f, 0.0f);
        cContextInstance* t0 = getContextInst();
        if (t0 != nullptr) {
            if ((this->uDDOModel::mUnitId & 2u) != 0) {
                if (!static_cast<cContextInstEm*>(t0)->mFirstErosionAction) {
                    if (static_cast<int>(oldLevel) < static_cast<int>(level)) {
                        static_cast<cContextInstEm*>(t0)->mFirstErosionAction = true;
                    }
                }
            }
        }
    } else {
        cContextInstance* t0 = getContextInst();
        if (t0 != nullptr) {
            if ((this->uDDOModel::mUnitId & 2u) != 0) {
                if (!static_cast<cContextInstEm*>(t0)->mFirstErosionAction) {
                    if (static_cast<int>(oldLevel) < static_cast<int>(level)) {
                        static_cast<cContextInstEm*>(t0)->mFirstErosionAction = true;
                    }
                }
            }
        }
    }
}

void uEnemy::callbackCreateNode(cHitNode* pHitNode) {
    this->uDDOModel::callbackCreateNode(pHitNode);
    if (pHitNode == nullptr) {
        return;
    }
    callbackCreateNodeEva(pHitNode);
}

__attribute__((weak)) void uEnemy::callbackMoveFreeze_On() {
    DDON_STUB("uEnemy::callbackMoveFreeze_On")
    /* stub */
}

void uEnemy::callbackMoveFreeze_Update() {
    this->uCharacter::callbackMoveFreeze_Update();
    if (mpShakeCtrl2 == nullptr) {
        return;
    }
    mpShakeCtrl2->setActive(false);
}

void uEnemy::callbackMoveFreeze_Off() {
    this->uCharacter::callbackMoveFreeze_Off();
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->setActive(true);
    }
    if (mpHeadCtrl != nullptr) {
        mpHeadCtrl->setActive(true);
    }
    if (mpShakeCtrl2 != nullptr) {
        mpShakeCtrl2->setActive(true);
    }
    if (mpTinyChain != nullptr) {
        mpTinyChain->setActive(true);
    }
    if (mpSoftBody != nullptr) {
        mpSoftBody->mIsStop = false;
        mpSoftBody->mIsResetRestart = mpSoftBody->mIsResetRestartSave;
    }
    if (getStatusChangePtr() == nullptr) {
        return;
    }
    getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_MOVE_FREEZE_OFF, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, 0u, 0u, 0.0f, 0.0f);
}

void uEnemy::hitInstantDeath(bool isFall, bool isWall) {
    if (!isMaster()) {
        return;
    }
    this->uCharacter::hitInstantDeath(isFall, isWall);
    if (getActMgrPtr() != nullptr) {
        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_ABYSS, static_cast<cHitInfoAfter*>(nullptr), false)) {
            if (getActionRequestPtr() != nullptr) {
                getActionRequestPtr()->mDamageAction = 62;
                getActionRequestPtr()->mDamageActionReq = 62;
            }
        }
    } else {
        if (getActionRequestPtr() != nullptr) {
            getActionRequestPtr()->mDamageAction = 62;
            getActionRequestPtr()->mDamageActionReq = 62;
        }
    }
}

void uEnemy::setHugebleDeath() {
    if (!isMaster()) {
        return;
    }
    if (getActMgrPtr() != nullptr) {
        if (getActMgrPtr()->checkPriority(nAction::PRIO_DMG_HUGEBLE, static_cast<cHitInfoAfter*>(nullptr), false)) {
            if (getActionRequestPtr() != nullptr) {
                getActionRequestPtr()->mDamageAction = 62;
                getActionRequestPtr()->mDamageActionReq = 62;
            }
            initHugeble();
        }
    } else {
        if (getActionRequestPtr() != nullptr) {
            getActionRequestPtr()->mDamageAction = 62;
            getActionRequestPtr()->mDamageActionReq = 62;
        }
        initHugeble();
    }
}

void uEnemy::moveInsuranceWarp() {
    // Approximate from the ELF
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            return;
        }
    }
    if (getCtrl() != nullptr) {
        if (getCtrl()->isNpc()) {
            return;
        }
    }
    if (!isDead()) {
        getActMgrPtr()->getActionNo();
        if (mpHugeble != nullptr) {
            if (mpHugeble->isHugeble()) {
                mInsuranceTimer = 0.0f;
            }
        }
        if ((mObjStatus & 6144ul) != 0) {
            mInsuranceTimer = 0.0f;
        }
        if (getStateActionPtr()->getStateNo() == 264) {
            mInsuranceTimer = 0.0f;
        }
        if (getStateActionPtr()->getStateNo() == 265) {
            mInsuranceTimer = 0.0f;
        }
        if (getScrCollisionPtr()->mIsHitLand) {
            mInsuranceTimer = 0.0f;
        } else {
            mInsuranceTimer = getDeltaTime() + mInsuranceTimer;
        }
        if (getEnemyID() != 0x22000) {
            if (getEnemyID() != 0x80400) {
                if (mInsuranceTimer >= 300.0f) {
                    mInsuranceTimer = 0.0f;
                    if (getActionRequestPtr() != nullptr) {
                        getActionRequestPtr()->mDamageAction = 62;
                        getActionRequestPtr()->mDamageActionReq = 62;
                        return;
                    } else {
                        return;
                    }
                } else {
                    return;
                }
            }
        }
        mInsuranceTimer = 0.0f;
    }
}

__attribute__((weak)) u32 uEnemy::subActSelectShrinkActNo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::subActSelectShrinkActNo")
    return {};
}

__attribute__((weak)) u32 uEnemy::subActSelectBlowActNo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::subActSelectBlowActNo")
    return {};
}

u32 uEnemy::subActSelectDmgShake(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (((mObjStatus >> 8) & 24ul) == 0) {
        if ((mObjStatus & 2ul) != 0) {
            if (static_cast<unsigned int>(mEnemyResID) <= 385) {
                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
                    if (((53ul >> static_cast<unsigned long>(static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1ul) != 0) {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                            return (((19ul >> static_cast<unsigned long>(static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1ul) == 0) ? 8301u : 8207u;
                        } else {
                            return 8301;
                        }
                    } else {
                        return 8204;
                    }
                } else {
                    return 8204;
                }
            } else {
                return 8204;
            }
        } else {
            return 8202;
        }
    } else {
        return 8207;
    }
}

u32 uEnemy::subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
            if (((53ul >> static_cast<unsigned long>(static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1ul) != 0) {
                if ((mObjStatus & 6144ul) == 0) {
                    if ((mObjStatus & 2ul) != 0) {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                            return static_cast<unsigned int>((((19ul >> static_cast<unsigned long>(static_cast<unsigned char>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType + 254) & 31)) & 1ul) * 2ul) ^ 8299ul);
                        } else {
                            return 8299;
                        }
                    } else {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 4) <= 2) {
                            if (pHitInfo != nullptr) {
                                return decideDamageReaction2DirLR(pHitInfo, 8233u, 8232u, true);
                            } else {
                                return 8232;
                            }
                        } else {
                            if (pHitInfo != nullptr) {
                                return decideDamageReaction2DirFB(pHitInfo, 8231u, 8230u, true);
                            } else {
                                return 8231;
                            }
                        }
                    }
                } else {
                    return 8297;
                }
            } else {
                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 4) <= 2) {
                    if (pHitInfo != nullptr) {
                        return decideDamageReaction2DirLR(pHitInfo, 8233u, 8232u, true);
                    } else {
                        return 8232;
                    }
                } else {
                    if (pHitInfo != nullptr) {
                        return decideDamageReaction2DirFB(pHitInfo, 8231u, 8230u, true);
                    } else {
                        return 8231;
                    }
                }
            }
        } else {
            if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 4) <= 2) {
                if (pHitInfo != nullptr) {
                    return decideDamageReaction2DirLR(pHitInfo, 8233u, 8232u, true);
                } else {
                    return 8232;
                }
            } else {
                if (pHitInfo != nullptr) {
                    return decideDamageReaction2DirFB(pHitInfo, 8231u, 8230u, true);
                } else {
                    return 8231;
                }
            }
        }
    } else {
        if (pHitInfo != nullptr) {
            return decideDamageReaction2DirFB(pHitInfo, 8231u, 8230u, true);
        } else {
            return 8231;
        }
    }
}

void uEnemy::callbackHpZero() {
    if (getLockOnPtr() != nullptr) {
        getLockOnPtr()->requestLockOnTargetAllOff();
    }
    if (getStatusChangePtr() == nullptr) {
        return;
    }
    getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_DEAD, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, 0u, 0u, 0.0f, 0.0f);
}

__attribute__((weak)) void uEnemy::callbackDie(cUnitDieInfo& dieInfo) {
    DDON_STUB("uEnemy::callbackDie")
    /* stub */
}

__attribute__((weak)) u32 uEnemy::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    DDON_STUB("uEnemy::replaceCollisionAttr")
    return {};
}

cpEnemyThink* uEnemy::findcpEnemyThink() const {
    if (isEnable()) {
        if (mComponentMgr.getRootComponent() != nullptr) {
            return static_cast<cpEnemyThink*>(mComponentMgr.getRootComponent()->find(cpEnemyThink::DTI, true, true));
        }
    }
    return nullptr;
}

bool uEnemy::isHangedEnemy() const {
    if (static_cast<unsigned int>(mEnemyResID) > 385) {
        return false;
    } else {
        return nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].hangType == nEnemy::HANG_TYPE_CLIMBED;
    }
}

bool uEnemy::isEnemyGroup(nEnemy::ENEMY_GROUP grp) {
    return nEnemy::isEnemyGroup(grp, mEnemyResID);
}

bool uEnemy::is4LegEnemy() const {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mEnemyResID) > 385) {
        return false;
    } else {
        return static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 4) <= 2;
    }
}

bool uEnemy::isFlyEnemy() const {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
            return static_cast<bool>((19ul >> static_cast<unsigned long>(static_cast<unsigned char>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType + 254) & 31)) & 1ul);
        }
    }
    return false;
}

bool uEnemy::isFloatEnemy() const {
    if (static_cast<unsigned int>(mEnemyResID) > 385) {
        return false;
    } else {
        return nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType == nEnemy::EM_CLASS_FLOAT;
    }
}

bool uEnemy::isBigEnemy() const {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
            return static_cast<bool>((53ul >> static_cast<unsigned long>(static_cast<unsigned char>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType + 255) & 31)) & 1ul);
        }
    }
    return false;
}

bool uEnemy::isAnimal() const {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) <= 4) {
            return static_cast<bool>((19ul >> static_cast<unsigned long>(static_cast<unsigned char>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType + 248) & 31)) & 1ul);
        }
    }
    return false;
}

bool uEnemy::isAnimal(nEnemy::ENEMY_ID emId) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(emId) <= 385) {
        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(emId)].classType - 8) <= 4) {
            return static_cast<bool>((19ul >> static_cast<unsigned long>(static_cast<unsigned char>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(emId)].classType + 248) & 31)) & 1ul);
        }
    }
    return false;
}

bool uEnemy::isShakedActionEnemy() const {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            return mpCharParamEnemy->getCharParamEnemy()->mIsShakedActionEnemy;
        }
    }
    return false;
}

bool uEnemy::isStatusRage() const {
    if (mpEnemyThink != nullptr) {
        return mpEnemyThink->mIsRage;
    } else {
        return false;
    }
}

bool uEnemy::isRageNow() const {
    if (mpEnemyThink != nullptr) {
        if (mpEnemyThink->mIsRage && ((mObjStatus & 0x80000000ul) == 0)) {
            return (mObjStatus & 0x20000ul) == 0;
        }
    }
    return false;
}

bool uEnemy::isSwitchShakeToDown() const {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            return mpCharParamEnemy->getCharParamEnemy()->mIsDispDownGuage;
        }
    }
    return false;
}

cBlowShrinkInfo* uEnemy::getShakInfoForGuage() const {
    if (getHpDamageCtrlPtr() != nullptr) {
        if (mpCharParamEnemy != nullptr) {
            if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                if (mpCharParamEnemy->getCharParamEnemy()->mIsDispDownGuage) {
                    return &getHpDamageCtrlPtr()->mDownInfo;
                }
            }
        }
        return &getHpDamageCtrlPtr()->mShakeInfo;
    } else {
        return nullptr;
    }
}

bool uEnemy::isUseAdvBgmEnemy() const {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            return !mpCharParamEnemy->getCharParamEnemy()->mIsNoneAdbantageBGM;
        }
    }
    return false;
}

nEnemy::ENEMY_MODE uEnemy::getEnemyMode() const {
    if (getCtrl() != nullptr) {
        return static_cast<nEnemy::ENEMY_MODE>(getCtrl()->isNpc());
    } else {
        return nEnemy::ENEMY_MODE_NORMAL;
    }
}

__attribute__((weak)) f32 uEnemy::getEnemyGuiDispRate() const {
    DDON_STUB("uEnemy::getEnemyGuiDispRate")
    return {};
}

cCharParamEnemy* uEnemy::getCharaParamEnemyObj() const {
    if (mpCharParamEnemy != nullptr) {
        return mpCharParamEnemy->getCharParamEnemy();
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void uEnemy::registOcdList(bool initSet) {
    DDON_STUB("uEnemy::registOcdList")
    /* stub */
}

__attribute__((weak)) void uEnemy::registResource(bool initSet) {
    DDON_STUB("uEnemy::registResource")
    /* stub */
}

__attribute__((weak)) void uEnemy::setResource(u32 resType, cResource* pResource, bool initSet) {
    DDON_STUB("uEnemy::setResource")
    /* stub */
}

nEnemy::ENEMY_BODY_SIZE uEnemy::getBodySize() {
    return static_cast<nEnemy::ENEMY_BODY_SIZE>(cContextInterface::getBodySize(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
}

void uEnemy::setLv(u32 Lv) {
    cContextInterface::setLv(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<s32>(Lv));
}

bool uEnemy::setStatusChangeCnsBoneScale(u32 no, u32 param0, f32 param1, f32 param2, f32 param3, f32 param4) {
    // Approximate from the ELF
    for (unsigned int i0_0 = 0; i0_0 <= 4u; i0_0 = i0_0 + 1u) {
        if (mCnsBoneScaleCtrl[i0_0].isEnable()) {
            if (mCnsBoneScaleCtrl[i0_0].mJointNo == param0) {
                return mCnsBoneScaleCtrl[i0_0].setScaleCtrl(no, static_cast<uModel*>(this), param0, param2, param3, param4, param1, 1000u);
            }
        }
    }
    for (unsigned int i3_0 = 0; i3_0 <= 4u; i3_0 = i3_0 + 1u) {
        if (!mCnsBoneScaleCtrl[i3_0].mbEnable) {
            mCnsBoneScaleCtrl[i3_0].setScaleCtrl(no, static_cast<uModel*>(this), param0, param2, param3, param4, param1, 1000u);
            return true;
        }
    }
    return false;
}

bool uEnemy::setStatusChangeCnsBoneScale(u32 no, u32 jointNo, const MtVector3& initScale, const MtVector3& endScale, f32 frame) {
    // Approximate from the ELF
    for (unsigned int i0_1 = 0; i0_1 <= 4u; i0_1 = i0_1 + 1u) {
        if (mCnsBoneScaleCtrl[i0_1].isEnable()) {
            if (mCnsBoneScaleCtrl[i0_1].mJointNo == jointNo) {
                return mCnsBoneScaleCtrl[i0_1].setScaleCtrl(no, static_cast<uModel*>(this), jointNo, initScale, endScale, frame, 1000u);
            }
        }
    }
    for (unsigned int i3_0 = 0; i3_0 <= 4u; i3_0 = i3_0 + 1u) {
        if (!mCnsBoneScaleCtrl[i3_0].mbEnable) {
            mCnsBoneScaleCtrl[i3_0].setScaleCtrl(no, static_cast<uModel*>(this), jointNo, initScale, endScale, frame, 1000u);
            return true;
        }
    }
    return false;
}

void uEnemy::setEmParamFromResToContext(const cCharParamEnemy* pEmParam) {
    if (pEmParam == nullptr) {
        return;
    }
    cContextInterface::setAttackBasePhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mAttackBasePhys);
    cContextInterface::setAttackBaseMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mAttackBaseMagic);
    cContextInterface::setAttackWepPhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mAttackWepPhys);
    cContextInterface::setAttackWepMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mAttackWepMagic);
    cContextInterface::setDefenceBasePhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mDefenceBasePhys);
    cContextInterface::setDefenceBaseMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mDefenceBaseMagic);
    cContextInterface::setDefenceWepPhys(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mDefenceWepPhys);
    cContextInterface::setDefenceWepMagic(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mDefenceWepMagic);
    cContextInterface::setPower(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mPower);
    cContextInterface::setWeight(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mWeight);
    cContextInterface::setGuardAttackBase(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mGuardAttackBase);
    cContextInterface::setGuardDefenceBase(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mGuardDefenceBase);
    cContextInterface::setGuardDefenceWep(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mGuardDefenceWep);
    cContextInterface::setWeaponTypeSe(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mWeaponTypeSe);
    cContextInterface::setBodySize(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, pEmParam->mEnemyBodySizeSe);
}

void uEnemy::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::makeDamageAttackInfo(pHitInfo);
    makeDamageStatusAdj(pHitInfo);
}

void uEnemy::makeDamageDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::makeDamageDefenceInfo(pHitInfo);
    if (getOcdCtrlPtr() != nullptr) {
        if (mpErosionEnemy != nullptr) {
            if (mpErosionEnemy->isErosionEnemy()) {
                if (getOcdCtrlPtr()->isOcdActive(16386u)) {
                    pHitInfo->mHpDamageInfo.addDamageDefenceAdj(nObjCollision::HP_DAMAGE_DEFENCE_ADJ_STATUS, getOcdCtrlPtr()->getOcdFreeParam(16386u, 0u));
                }
            }
        }
    }
    if (getErosionEnemyBase() == nullptr) {
        return;
    }
    if (!getErosionEnemyBase()->isErosionEnemySuper()) {
        return;
    }
    static_cast<cpErosionSuperEnemy*>(getErosionEnemyBase())->makeDamageDefenceInfo(*pHitInfo);
}

void uEnemy::makeBlowShrinkAttackInfo(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender, u32 atkAdjustUniqueId) {
    if (pInfo == nullptr) {
        return;
    }
    if (pAttacker == nullptr) {
        return;
    }
    if (pDefender == nullptr) {
        return;
    }
    this->uCharacter::makeBlowShrinkAttackInfo(pInfo, pAttacker, pDefender, atkAdjustUniqueId);
}

__attribute__((weak)) void uEnemy::makeBlowShrinkDefenceInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::makeBlowShrinkDefenceInfo")
    /* stub */
}

void uEnemy::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeOcdAttackInfo(pHitInfo);
    makeOcdAttackInfoCom(pHitInfo);
}

void uEnemy::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::makeOcdAttackInfoShl(pHitInfo);
    makeOcdAttackInfoCom(pHitInfo);
}

__attribute__((weak)) void uEnemy::makeOcdAttackInfoCom(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::makeOcdAttackInfoCom")
    /* stub */
}

void uEnemy::callbackAttackBefore(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mIsAttackerShl) {
        return;
    }
    if (mpCharParamEnemy == nullptr) {
        return;
    }
    const cCharParamEnemy* pCharaParamEnemy = mpCharParamEnemy->getCharParamEnemy();
    if (pCharaParamEnemy == nullptr) {
        return;
    }
    if (!pCharaParamEnemy->mIsUseEnchant) {
        return;
    }
    if (!pHitInfo->checkAttackParamFlag(0x2000000ul)) {
        return;
    }
    if (pCharaParamEnemy->mEnchantType > 1u) {
        if (pHitInfo->mCommonInfo.mpAttackParam != nullptr) {
            pHitInfo->mCommonInfo.mpAttackParam->mElementType2 = static_cast<unsigned char>(pCharaParamEnemy->mEnchantType);
        }
    }
}

void uEnemy::callbackGuardedBefore(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpAttackParam == nullptr) {
        return;
    }
    if (pHitInfo->isAttackerShl()) {
        return;
    }
    if (mpCharParamEnemy == nullptr) {
        return;
    }
    if (mpCharParamEnemy->getCharParamEnemy() == nullptr) {
        return;
    }
    if (!mpCharParamEnemy->getCharParamEnemy()->mIsUseEnchant) {
        return;
    }
    if ((pHitInfo->getAttackParam()->mFlag3 & 0x2000000ul) == 0) {
        return;
    }
    if (mpCharParamEnemy->getCharParamEnemy()->mEnchantType > 1u) {
        pHitInfo->getAttackParam()->mElementType2 = static_cast<unsigned char>(mpCharParamEnemy->getCharParamEnemy()->mEnchantType);
    }
}

void uEnemy::makeGuardAttackInfo(cHitInfo* pHitInfo) {
    // Approximate from the ELF
    this->uDDOModel::makeGuardAttackInfo(pHitInfo);
    if (mpEnemyThink == nullptr) {
        return;
    }
    if (!mpEnemyThink->mIsRage) {
        return;
    }
    if (mpEmStatusAdjRes == nullptr) {
        return;
    }
    if (mpEmStatusAdjRes->getDataNum() == 0) {
        return;
    }
    cEmStatusAdj* t0 = mpEmStatusAdjRes->getData(0u);
    if (t0 == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    pHitInfo->mpGuardInfo->mSaminaDamageAdj[0] = t0->mStaminaDamageAtkAdj + pHitInfo->mpGuardInfo->mSaminaDamageAdj[0];
}

void uEnemy::makeGuardDefenceInfo(cHitInfo* pHitInfo) {
    this->uDDOModel::makeGuardDefenceInfo(pHitInfo);
}

void uEnemy::makeHitSeInfo_Attack(cDamageSeInfo* pSeInfo) {
    if (pSeInfo == nullptr) {
        return;
    }
    pSeInfo->mEnemyWeaponType = cContextInterface::getWeaponTypeSe(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

__attribute__((weak)) void uEnemy::makeDamageStatusAdj(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (pHitInfo != nullptr) {
        if (mpEnemyThink != nullptr) {
            if (mpEnemyThink->mIsRage) {
                if (mpEmStatusAdjRes != nullptr) {
                    if (mpEmStatusAdjRes->getDataNum() != 0) {
                        const cEmStatusAdj* pAdjData = mpEmStatusAdjRes->getData(0u);
                        if (pAdjData != nullptr) {
                            pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_STATUS, pAdjData->mDamageAtkAdj);
                            pHitInfo->mBlowShrinkDmInfo.mShrinkAttackAdj[3] = pAdjData->mShrinkAtkAdj + pHitInfo->mBlowShrinkDmInfo.mShrinkAttackAdj[3];
                            pHitInfo->mBlowShrinkDmInfo.mBlowAttackAdj[3] = pAdjData->mBlowAtkAdj + pHitInfo->mBlowShrinkDmInfo.mBlowAttackAdj[3];
                            for (unsigned int i0_3 = 0; i0_3 != 31; i0_3 += 1u) {
                                cOcdDamageInfo::stDamageData* t0 = pHitInfo->mOcdDamageInfo.getOcdDataFromIndex(i0_3);
                                if (t0 != nullptr) {
                                    t0->mOcdAttackAdj[3] = pAdjData->mOcdAtkAdj + t0->mOcdAttackAdj[3];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 uEnemy::getThinkMode() {
    if (!mIsWaitting) {
        return mThinkMode;
    } else {
        return 0;
    }
}

void uEnemy::setThinkMode(u32 thinkmode) {
    mThinkMode = thinkmode;
}

cEvaluationName::cEvaluation* uEnemy::getEvaluation() {
    return &mcEvaluation;
}

__attribute__((weak)) u32 uEnemy::decideDamageReaction(cHitInfoAfter* pHitInfo, u32 ActNoF, u32 ActNoB, u32 ActNoL, u32 ActNoR, nObjCollision::REACTION_TYPE reactionType, u32 detailType) {
    DDON_STUB("uEnemy::decideDamageReaction")
    return {};
}

bool uEnemy::callbackMotRateCheck(uModel::Motion* pMotion) {
    // Approximate from the ELF
    if (mpEnemyThink != nullptr) {
        u32 v0_1 = mpEnemyThink->mRage.mLength;
        if (v0_1 == 0) {
            return false;
        } else {
            MtObject* * v0_3 = mpEnemyThink->mRage.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_2)]) + 20)) == 1) {
                    return true;
                } else {
                    if ((i0_2 + 1u) < v0_1) {
                        i0_2 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return false;
}

void uEnemy::receiveCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& msg) {
    if (mpCorePointCtrl == nullptr) {
        return;
    }
    mpCorePointCtrl->receiveCorePointSlaveMsg(msg);
}

void uEnemy::callSwayedSuccessSe() {
    if ((mObjStatusOld & 0x20000ul) == 0) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 502u, static_cast<MtObject*>(this));
    }
}

bool uEnemy::checkCalc(const cAttackParam* pAtkParam) {
    // Approximate from the ELF
    if (pAtkParam->mAttackID == 5) {
        if (!sEnemyManager::getInstance()->isCategoryActive(nEnemy::EM_CATEGORY_ZOMBIE, mEnemyID)) {
            if (!sEnemyManager::getInstance()->isCategoryActive(nEnemy::EM_CATEGORY_GHOST, mEnemyID) && !sEnemyManager::getInstance()->isCategoryActive(nEnemy::EM_CATEGORY_SKELETON, mEnemyID)) {
                return true;
            }
        }
    }
    return false;
}

void uEnemy::setLODData() {
    sEnemyManager::getInstance()->setLODDist(static_cast<uBaseModel*>(this));
}

__attribute__((weak)) void uEnemy::setDefNPCMotAct(u32 noHokan) {
    uControl* pCtrl = getCtrl();
    if (pCtrl == nullptr) {
        return;
    }
    if (!pCtrl->isNpc()) {
        return;
    }
    uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
    u8 category = static_cast<u8>(pCtrlNpc->getDefNPCMotCategory());
    if (category != 3) {
        return;
    }
    s8 defMotNo = *reinterpret_cast<s8*>(reinterpret_cast<char*>(pCtrlNpc) + 0x2aa);
    if (defMotNo < 0) {
        return;
    }
    cpComponent* pActReqCp = (*reinterpret_cast<cpComponent* const*>(reinterpret_cast<const char*>(&mComponentMgr) + 0x8))->find(cpActionRequest::DTI, true, true);
    static_cast<cpActionRequest*>(pActReqCp)->mRequestActionReq = 92u;
    static_cast<cpActionRequest*>(pActReqCp)->mIsArgument = true;
    static_cast<cpActionRequest*>(pActReqCp)->mUparam0 = category;
    static_cast<cpActionRequest*>(pActReqCp)->mUparam1 = static_cast<u32>(defMotNo);
    static_cast<cpActionRequest*>(pActReqCp)->mUparam2 = noHokan;
    static_cast<cpActionRequest*>(pActReqCp)->mUparam3 = 0u;
    static_cast<cpActionRequest*>(pActReqCp)->mFparam0 = 0.0f;
    static_cast<cpActionRequest*>(pActReqCp)->mFparam1 = 0.0f;
    static_cast<cpActionRequest*>(pActReqCp)->mFparam2 = 0.0f;
    static_cast<cpActionRequest*>(pActReqCp)->mFparam3 = 0.0f;
}

__attribute__((weak)) void uEnemy::setTalkMotAct(s16 talkMotNo) {
    DDON_STUB("uEnemy::setTalkMotAct")
    /* stub */
}

void uEnemy::lockOnTarget_off() {
    if (getLockOnPtr() == nullptr) {
        return;
    }
    getLockOnPtr()->requestLockOnTargetAllOff();
}

void uEnemy::requesutPartsAllOff() {
    mIsReqPartsAllOff = true;
}

bool uEnemy::isErosionEnemy() const {
    return mpErosionEnemy != nullptr;
}

bool uEnemy::isErosionBigEnemy() const {
    if (mpErosionEnemy != nullptr) {
        return mpErosionEnemy->isErosionEnemy();
    } else {
        return false;
    }
}

bool uEnemy::isErosionSmallEnemy() const {
    if (mpErosionEnemy != nullptr) {
        return mpErosionEnemy->isErosionEnemySmall();
    } else {
        return false;
    }
}

bool uEnemy::isErosionSuperEnemy() const {
    if (mpErosionEnemy != nullptr) {
        return mpErosionEnemy->isErosionEnemySuper();
    } else {
        return false;
    }
}

bool uEnemy::isErosionInitZero() const {
    // Approximate from the ELF
    if (((nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].enemyFlag >> 8) & 2u) == 0) {
        return static_cast<bool>((nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].enemyFlag & 4u) >> 2);
    } else {
        return true;
    }
}

bool uEnemy::isActiveRageShrink() const {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                if (mpEnemyThink != nullptr) {
                    if (mpEnemyThink->mIsRage) {
                        if (!isDead() && ((mObjStatus & 0x20000ul) == 0)) {
                            return (mObjStatus & 0x80000000ul) == 0;
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool uEnemy::isRageShrinkInvisible() const {
    // Approximate from the ELF
    if ((getInvincibleCtrlPtr() != nullptr) && getInvincibleCtrlPtr()->isDamageAttrActive(96u)) {
        return true;
    }
    return false;
}

bool uEnemy::isActiveShakeChanceTime() const {
    // Approximate from the ELF
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                if (mpEnemyThink != nullptr) {
                    if (mpEnemyThink->mIsRage) {
                        if (!isDead()) {
                            if ((mObjStatus & 0x80020000ul) != 0) {
                                return false;
                            } else {
                                unsigned int i0_1 = 0;
                                for (const bool* v0_3 = &mShakeChanceInfo[0].mIsActive; i0_1 <= 1u; i0_1 += 1u, v0_3 += 8) {
                                    if (*v0_3) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool uEnemy::isActiveShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE chanceType) const {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                if (mpEnemyThink != nullptr) {
                    if (mpEnemyThink->mIsRage) {
                        if (!isDead() && ((mObjStatus & 0x80020000ul) == 0)) {
                            return mShakeChanceInfo[chanceType].mIsActive;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void uEnemy::activateShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE chanceType) {
    if (mpCharParamEnemy == nullptr) {
        return;
    }
    if (mpCharParamEnemy->getCharParamEnemy() == nullptr) {
        return;
    }
    if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) == 0) {
        return;
    }
    if (mpEnemyThink == nullptr) {
        return;
    }
    if (!mpEnemyThink->mIsRage) {
        return;
    }
    if (isDead()) {
        return;
    }
    if ((mObjStatus & 0x80020000ul) != 0) {
        return;
    }
    mShakeChanceInfo[chanceType].mIsActive = true;
    if (5.0f > mShakeChanceInfo[chanceType].mTimer) {
        mShakeChanceInfo[chanceType].mTimer = 5.0f;
    }
}

__attribute__((weak)) void uEnemy::updateShakeChanceTime() {
    DDON_STUB("uEnemy::updateShakeChanceTime")
    /* stub */
}

__attribute__((weak)) void uEnemy::updateMotionBlendKeyFrame() {
    DDON_STUB("uEnemy::updateMotionBlendKeyFrame")
    /* stub */
}

__attribute__((weak)) void uEnemy::callbackCheckedSubNode(cHitInfo* pHitInfo) {
    DDON_STUB("uEnemy::callbackCheckedSubNode")
    /* stub */
}

bool uEnemy::isEnemyFreeEnchant() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)]) + 12)) & 32) >> 5);
}

__attribute__((weak)) void uEnemy::updateEnchantColInfo() {
    // Approximate from the ELF
    if (mEnchaColUidListIndex < mEnchaColUidListBottom) {
        s32 i;
        if (mEnchaColUidListIndex <= -1) {
            i = mEnchaColUidListBottom;
        } else {
            for (int i0_0 = 0;;) {
                f32 t0 = mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime;
                if (t0 > 0.0f) {
                    f32 t1 = mDeltaTime;
                    mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime = t0 - t1;
                    if (0.0f > mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime) {
                        mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantIntervalTime = 0.0f;
                    }
                }
                bool t2 = mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantArea;
                mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantAreaOld = t2;
                mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mEnchantArea = false;
                if (!t2) {
                    mEnchantColList.elems[(static_cast<unsigned int>(i0_0) <= 15) ? i0_0 : 0].mCanReEnchant = true;
                }
                if (i0_0 < mEnchaColUidListIndex) {
                    i0_0 = i0_0 + 1;
                } else {
                    break;
                }
            }
            i = mEnchaColUidListBottom;
        }
        if (i <= 15) {
            for (s32 v4_0 = i;;) {
                f32 t3 = mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime;
                if (t3 > 0.0f) {
                    f32 t4 = mDeltaTime;
                    mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime = t3 - t4;
                    if (0.0f > mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime) {
                        mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantIntervalTime = 0.0f;
                    }
                }
                bool t5 = mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantArea;
                mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantAreaOld = t5;
                mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mEnchantArea = false;
                if (!t5) {
                    mEnchantColList.elems[(static_cast<unsigned int>(v4_0) <= 15) ? static_cast<unsigned int>(v4_0) : 0u].mCanReEnchant = true;
                }
                if ((v4_0 + 1) != 16) {
                    v4_0 += 1;
                } else {
                    break;
                }
            }
        }
    } else {
        for (s32 v7_1 = mEnchaColUidListIndex;;) {
            f32 t6 = mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime;
            if (t6 > 0.0f) {
                f32 t7 = mDeltaTime;
                mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime = t6 - t7;
                if (0.0f > mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime) {
                    mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantIntervalTime = 0.0f;
                }
            }
            bool t8 = mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantArea;
            mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantAreaOld = t8;
            mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mEnchantArea = false;
            if (!t8) {
                mEnchantColList.elems[(static_cast<unsigned int>(v7_1) <= 15) ? static_cast<unsigned int>(v7_1) : 0u].mCanReEnchant = true;
            }
            if (mEnchaColUidListBottom < v7_1) {
                v7_1 += -1;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) bool uEnemy::registerEnchantUid(u32 uid, f32 interval_time) {
    DDON_STUB("uEnemy::registerEnchantUid")
    return {};
}

bool uEnemy::checkRegionStatusOriginal1() const {
    return false;
}

bool uEnemy::checkRegionStatusOriginal2() const {
    return false;
}

f32 uEnemy::getJob05ProvokeExtendDist() const {
    // Approximate from the ELF
    u32 t0 = getEnemyID();
    if (static_cast<int>(t0) <= 139263) {
        if ((t0 - 0x15720u) > 1u) {
            return 0.0f;
        } else {
            return sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST);
        }
    } else {
        if (static_cast<int>(t0) <= 461135) {
            if (t0 == 0x22000) {
                return sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST);
            } else {
                return 0.0f;
            }
        } else {
            if (t0 != 0x70950) {
                if (t0 != 0x80400) {
                    if (t0 == 0x80600) {
                        return sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST);
                    } else {
                        return 0.0f;
                    }
                } else {
                    return sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST);
                }
            } else {
                return sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST);
            }
        }
    }
}

inline uEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEnemy::MyDTI uEnemy::DTI("uEnemy", &::uCharacter::DTI, 23744ul, 0u, 1u);

MtObject* uEnemy::MyDTI::newInstance() const {
    return nullptr;
}

