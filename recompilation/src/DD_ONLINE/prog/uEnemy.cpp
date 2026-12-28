// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "cEnemyAction.h"
#include "cEvaluation.h"
#include "cGuardInfo.h"
#include "cHitGeom.h"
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
#include "cStateEnemy.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nObjCollision.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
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
#include "rCollGeom.h"
#include "rCollNode.h"
#include "rConstModelParam.h"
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

inline uEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEnemy::MyDTI uEnemy::DTI("uEnemy", &::uCharacter::DTI, 23744ul, 0u, 1u);

MtObject* uEnemy::MyDTI::newInstance() const {
    return nullptr;
}

void uEnemy::createComponent() {
    uCharacter::createComponent();
    
    cpComponent* pComp;
    
    pComp = new (16u) cpAISensor;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemyThink;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpLayout;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpPathFinding;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_EST_EX) {
        pComp = new (16u) cpStatusChangeEx;
    } else {
        pComp = new (16u) cpStatusChange;
    }
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpStatusCheck;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEmDmgTimer;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemyLocalEst;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemySound;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemyEffect;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemyMaterial;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemyLocalShel;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpTransparencyCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEmLvUpCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEmParamCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpHeadCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpLegCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpShakeCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
        pComp->setName("CnsShakeDamage");
    }
    
    pComp = new (16u) cpShakeCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
        pComp->setName("CnsShakeShake");
    }
    
    pComp = new (16u) cpIKCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpJointOrder;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpVibration;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
        cpVibration* pVib = static_cast<cpVibration*>(pComp);
        pVib->setOwnerModel(this);
        pVib->setViewModel(sPlayerManager::getInstance()->getMyPlayer());
        pVib->setSeqVibReqType(cpVibration::SEQ_VIB_REQ_TYPE_DISTANCE);
    }
    
    pComp = new (16u) cpCorePointCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEmMontageCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpReturnTerritory;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEnemyReact;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpModelConst;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    if (mIsEnemyLarge) {
        pComp = new (16u) cpWallExitCtrl;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    }
    
    pComp = new (16u) cpEnemyBloodStain;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpReaction;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    pComp = new (16u) cpEmWarpCtrl;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_EROSION) {
        pComp = new (16u) cpErosionEnemy;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    } else if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_EROSION_SMALL) {
        pComp = new (16u) cpErosionEnemySmall;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    } else if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_EROSION_SUPER) {
        pComp = new (16u) cpErosionSuperEnemy;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    } else if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_EROSION_SUPER_SMALL) {
        pComp = new (16u) cpErosionSuperEnemySmall;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    }
    
    pComp = new (16u) cpWallMaria;
    if (pComp != nullptr) {
        pComp->setParent(getRootComponent());
        pComp->setOwner(this);
    }
    
    if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow() || sQuestManagerExt::getInstance()->isEndContentsPlayNow()) {
        pComp = new (16u) cpContentsEnemy;
        if (pComp != nullptr) {
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    }
    
    if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_USE_FLIGHT) {
        pComp = new (16u) cpFlightCtrl;
        if (pComp != nullptr) {
            mpFlightCtrl = static_cast<cpFlightCtrl*>(pComp);
            pComp->setParent(getRootComponent());
            pComp->setOwner(this);
        }
    }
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

uEnemy::uEnemy() : mpEnemyThink(nullptr), mpTransparencyCtrl(nullptr), mpFlightCtrl(nullptr), mpEmLvUpCtrl(nullptr), mpEmDmgTimer(nullptr), mpEnemyLocalEst(nullptr), mpEnemySound(nullptr), mpEnemyEffect(nullptr), mpEnemyMaterial(nullptr), mpEnemyLocalShel(nullptr), mpEmParamCtrl(nullptr), mpShakeCtrl2(nullptr), mpCorePointCtrl(nullptr), mpEnemyReact(nullptr), mpStatusCheck(nullptr), mpMontageCtrl(nullptr), mpReaction(nullptr), mpEmWarpCtrl(nullptr), mEnemyResID(static_cast<nEnemy::ENEMY_ID>(-1)), mEnemyID(0xffffffff), mpCharParamEnemy(nullptr), mpEmStatusAdjRes(nullptr), mEmReactNo(2), mIsSetFsmTarget(false), mpFsmTargetModel(nullptr), mFsmTargetPos(MtVector3::Zero), mFsmTargetJointId(-1), mIsShakeSign(false), mIsResetSign(false), mThinkTbl_Select(0), mIsWaitting(false), mIsStartWait(false), mIsShakeChance(false), mShakeChanceIndex(0), mTraceEnd(false), mTraceExist(false) {
    mIsEnemy = true;
    mKeyFrameNum = 8;
    mSeqWorkParamHokan = 0;
    mSeqWorkParamHokan_Ang = 0;
    mSeqWorkParamXaxisHokan = 0;
    mSeqWorkParamXaxisHokan_Ang = 0;
    mSeqWorkParamDistHokan = 0;
    mSeqWorkParamDistHokan_Add = 0;
    mEnemyName = "NO_NAME";
    mThinkMode = 0;
    mDownDir = nEnemy::DOWN_DIR_NOTHING;
    mInsuranceTimer = 0.0f;
    mContinuousGuardCnt = 0;
    mContinuousGuardTimer = 0.0f;
    mpWallMaria = nullptr;
    mIsReqPartsAllOff = false;
    mTraceExistWarpTimer = 0.0f;
    mpErosionEnemy = nullptr;
    mpEnemyBloodStain = nullptr;
    mKeyFrameBlendNo = 0xffffffff;
    stEnchantInfo info = {0xffffffff, -1.0f, false, false, true};
    mEnchantColList.fill(info);
    mEnchaColUidListIndex = 0;
    mEnchaColUidListBottom = 0;
    mIsActorDead = false;
}

uEnemy::~uEnemy() {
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

void uEnemy::setupContextParam() {
    this->uDDOModel::setupContextParam();
}

void uEnemy::setupContextCondition(bool recvFlag) {
    this->uCharacter::setupContextCondition(recvFlag);
}

void uEnemy::setupContextEnemyStatusChange(bool recvFlag) {
    cpStatusChange* pcStatusChange = getStatusChangePtr();
    if (pcStatusChange != nullptr) {
        for (u32 i = 0; i < mContextInterface.getEnemyStatusGroupNum(); i++) {
            pcStatusChange->setGroup_SubGroup(mContextInterface.getEnemyStatusGroup(i), mContextInterface.getEnemyStatusSubGroup(i));
        }
        pcStatusChange->setEnemyStatusChange(3, mContextInterface.getEnemyBitCtrlCollision());
        pcStatusChange->setEnemyStatusChange(2, mContextInterface.getEnemyCtrRegionSelectNo());
        pcStatusChange->setEnemyStatusChange(4, mContextInterface.getEnemyBitCtrParts());
        pcStatusChange->setEnemyStatusChange(5, mContextInterface.getEnemyWorkRate());
        pcStatusChange->setEnemyStatusChange(7, mContextInterface.getEnemyScale());
        pcStatusChange->setEnemyStatusChange(10, mContextInterface.getEnemyBitCtrlMontage());
        pcStatusChange->setEnemyStatusChange(11, mContextInterface.getEnemyBitCtrlSyncBit());
        if (!recvFlag) {
            pcStatusChange->checkStatusChangeBit(true);
            pcStatusChange->copyStatusOldBit();
            if (mpEffectStatusManager != nullptr) {
                mpEffectStatusManager->after();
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

void uEnemy::setupEnemyScale() {
    if (mpCharParamEnemy == nullptr) {
        return;
    }
    cCharParamEnemy* pEnemyParam = mpCharParamEnemy->getCharParamEnemy();
    if (pEnemyParam == nullptr) {
        return;
    }
    f32 base = pEnemyParam->mEnemyScaleBase;
    if (base < 0.1f || base > 3.0f) {
        return;
    }
    MtVector3 scl(base, base, base);
    scl = scl * mNamedScaleRate;
    if (isErosionSmallEnemy()) {
        cpErosionEnemySmall* pErosionEnemy = static_cast<cpErosionEnemySmall*>(mpErosionEnemy);
        scl *= pErosionEnemy->getEnemyErosionScaleRate();
    }
    setScale(scl);
    f32 thinkScale = pEnemyParam->mcThinkMgrScaleParam * mNamedScaleRate;
    if (isErosionSmallEnemy()) {
        cpErosionEnemySmall* pErosionEnemy = static_cast<cpErosionEnemySmall*>(mpErosionEnemy);
        thinkScale *= pErosionEnemy->getEnemyErosionScaleRate();
    }
    if (mpEnemyThink != nullptr) {
        mpEnemyThink->mcThink.setTableScale(thinkScale, true);
    }
    if (mpWallMaria != nullptr && scl.x > 0.0f) {
        mpWallMaria->setSphereScale(scl.x);
    }
}

bool uEnemy::isErosionSmallEnemy() const {
    if (mpErosionEnemy != nullptr) {
        return mpErosionEnemy->isErosionEnemySmall();
    } else {
        return false;
    }
}

bool uEnemy::setStatusChangeCnsBoneScale(u32 no, u32 param0, f32 param1, f32 param2, f32 param3, f32 param4) {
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

void uEnemy::setupBeforeContext(bool initSet) {
    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
        mEnemyID = nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].id;
        registOcdList(initSet);
        registResource(initSet);
        cpEmLvUpCtrl* t0 = mpEmLvUpCtrl;
        if (t0 != nullptr) {
            t0->changeLv(static_cast<u32>(cContextInterface::getLv(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter)), static_cast<nEnemy::PARAM_RESET_TYPE>(!initSet));
            cpErosionEnemyBase* pErosionEnemy = getErosionEnemyBase();
            if (pErosionEnemy != nullptr) {
                pErosionEnemy->setupBeforeContext(initSet);
            }
            if (mpEnemyBloodStain != nullptr) {
                mpEnemyBloodStain->setUpResourceAfter();
            }
            if (mGuardComponent.mpStatusChange != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEvent) {
                    u32 t1 = nLayout::getUniqueIDLayoutID(getCtrl()->getUniqueId());
                    getStatusChangePtr()->applyMontageFirstSet(t1 % 5u);
                } else {
                    u32 t2 = cContextInterface::getMontageFixNo(mContextInterface.mpContextInstance);
                    if (t2 == 0) {
                        u32 t3 = cContextInterface::getMontageRandom(mContextInterface.mpContextInstance);
                        s32 t4 = getSetNo();
                        getStatusChangePtr()->applyMontageFirstSet((t3 + t4) + (((t3 + t4) / 5u) * 0xFFFFFFFBu));
                    } else {
                        getStatusChangePtr()->applyMontageFirstSet(t2 % 5u);
                    }
                }
            }
        } else {
            cpErosionEnemyBase* pErosionEnemy = getErosionEnemyBase();
            if (pErosionEnemy != nullptr) {
                pErosionEnemy->setupBeforeContext(initSet);
            }
            if (mpEnemyBloodStain != nullptr) {
                mpEnemyBloodStain->setUpResourceAfter();
            }
            if (mGuardComponent.mpStatusChange != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEvent) {
                    u32 t1 = nLayout::getUniqueIDLayoutID(getCtrl()->getUniqueId());
                    getStatusChangePtr()->applyMontageFirstSet(t1 % 5u);
                } else {
                    u32 t2 = cContextInterface::getMontageFixNo(mContextInterface.mpContextInstance);
                    if (t2 == 0) {
                        u32 t3 = cContextInterface::getMontageRandom(mContextInterface.mpContextInstance);
                        s32 t4 = getSetNo();
                        getStatusChangePtr()->applyMontageFirstSet((t3 + t4) + (((t3 + t4) / 5u) * 0xFFFFFFFBu));
                    } else {
                        getStatusChangePtr()->applyMontageFirstSet(t2 % 5u);
                    }
                }
            }
        }
    } else {
        registOcdList(initSet);
        registResource(initSet);
        cpEmLvUpCtrl* t0 = mpEmLvUpCtrl;
        if (t0 != nullptr) {
            t0->changeLv(static_cast<u32>(cContextInterface::getLv(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter)), static_cast<nEnemy::PARAM_RESET_TYPE>(!initSet));
            cpErosionEnemyBase* pErosionEnemy = getErosionEnemyBase();
            if (pErosionEnemy != nullptr) {
                pErosionEnemy->setupBeforeContext(initSet);
            }
            if (mpEnemyBloodStain != nullptr) {
                mpEnemyBloodStain->setUpResourceAfter();
            }
            if (mGuardComponent.mpStatusChange != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEvent) {
                    u32 t1 = nLayout::getUniqueIDLayoutID(getCtrl()->getUniqueId());
                    getStatusChangePtr()->applyMontageFirstSet(t1 % 5u);
                } else {
                    u32 t2 = cContextInterface::getMontageFixNo(mContextInterface.mpContextInstance);
                    if (t2 == 0) {
                        u32 t3 = cContextInterface::getMontageRandom(mContextInterface.mpContextInstance);
                        s32 t4 = getSetNo();
                        getStatusChangePtr()->applyMontageFirstSet((t3 + t4) + (((t3 + t4) / 5u) * 0xFFFFFFFBu));
                    } else {
                        getStatusChangePtr()->applyMontageFirstSet(t2 % 5u);
                    }
                }
            }
        } else {
            cpErosionEnemyBase* pErosionEnemy = getErosionEnemyBase();
            if (pErosionEnemy != nullptr) {
                pErosionEnemy->setupBeforeContext(initSet);
            }
            if (mpEnemyBloodStain != nullptr) {
                mpEnemyBloodStain->setUpResourceAfter();
            }
            if (mGuardComponent.mpStatusChange != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEvent) {
                    u32 t1 = nLayout::getUniqueIDLayoutID(getCtrl()->getUniqueId());
                    getStatusChangePtr()->applyMontageFirstSet(t1 % 5u);
                } else {
                    u32 t2 = cContextInterface::getMontageFixNo(mContextInterface.mpContextInstance);
                    if (t2 == 0) {
                        u32 t3 = cContextInterface::getMontageRandom(mContextInterface.mpContextInstance);
                        s32 t4 = getSetNo();
                        getStatusChangePtr()->applyMontageFirstSet((t3 + t4) + (((t3 + t4) / 5u) * 0xFFFFFFFBu));
                    } else {
                        getStatusChangePtr()->applyMontageFirstSet(t2 % 5u);
                    }
                }
            }
        }
    }
}

void uEnemy::registOcdList(bool initSet) {
    if (static_cast<u32>(mEnemyResID) > nEnemy::EM_SPIRIT_DRAGON_ATTAKER_OM) {
        return;
    }
    cpOcdCtrl* pOcdCtrl = getOcdCtrlPtr();
    if (pOcdCtrl == nullptr) {
        return;
    }
    switch (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType) {
        case nEnemy::EM_CLASS_2LEG:
        case nEnemy::EM_CLASS_4LEG:
        case nEnemy::EM_CLASS_PEACE:
        case nEnemy::EM_CLASS_WEAK:
            pOcdCtrl->setOcdList(nObjCondition::OCD_BANK_GOOD, nEnemy::EnemyGoodStatusList, 27);
            getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_BAD, nEnemy::EnemyBadStatusList, 31);
            break;
        case nEnemy::EM_CLASS_2LEGL:
        case nEnemy::EM_CLASS_4LEGL:
            pOcdCtrl->setOcdList(nObjCondition::OCD_BANK_GOOD, nEnemy::BigEnemyGoodStatusList, 27);
            getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_BAD, nEnemy::BigEnemyBadStatusList, 31);
            break;
        case nEnemy::EM_CLASS_2LEG_FLYS:
            pOcdCtrl->setOcdList(nObjCondition::OCD_BANK_GOOD, nEnemy::FlyEnemyGoodStatusList, 27);
            getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_BAD, nEnemy::FlyEnemyBadStatusList, 31);
            break;
        case nEnemy::EM_CLASS_FLOAT:
            pOcdCtrl->setOcdList(nObjCondition::OCD_BANK_GOOD, nEnemy::FloatEnemyGoodStatusList, 27);
            getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_BAD, nEnemy::FloatEnemyBadStatusList, 31);
            break;
        case nEnemy::EM_CLASS_2LEG_FLYL:
        case nEnemy::EM_CLASS_4LEG_FLYL:
            pOcdCtrl->setOcdList(nObjCondition::OCD_BANK_GOOD, nEnemy::FlyBigEnemyGoodStatusList, 27);
            getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_BAD, nEnemy::FlyBigEnemyBadStatusList, 31);
            break;
        case nEnemy::EM_CLASS_OM:
            pOcdCtrl->setOcdList(nObjCondition::OCD_BANK_GOOD, nEnemy::EnemyGoodStatusList, 27);
            break;
        default:
            break;
    }
    if (isBigEnemy()) {
        getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_ENEMY, nEnemy::BigEnemyEnemyList, 3);
    }
    if (isErosionBigEnemy()) {
        getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_ENEMY, nEnemy::ErosionEnemyOrgOcdList, 3);
    }
    if ((nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_USE_ENCHANT_ADV) != 0) {
        getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_ENCHANT, nEnemy::EnemyOcdEnchantList, 5);
    }
}

bool uEnemy::isBigEnemy() const {
    if (static_cast<u32>(mEnemyResID) >= nEnemy::EM_ALL_NUM) {
        return false;
    }
    nEnemy::EM_CLASS_TYPE type = nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType;
    switch (type) {
    case nEnemy::EM_CLASS_2LEGL:
    case nEnemy::EM_CLASS_2LEG_FLYL:
    case nEnemy::EM_CLASS_4LEGL:
    case nEnemy::EM_CLASS_4LEG_FLYL:
        return true;
    default:
        return false;
    }
}

bool uEnemy::isErosionBigEnemy() const {
    if (mpErosionEnemy != nullptr) {
        return mpErosionEnemy->isErosionEnemy();
    } else {
        return false;
    }
}

__attribute__((weak)) void uEnemy::setup() {
    DDON_STUB("uEnemy::setup")
    /* stub */
}

bool uEnemy::isFlyEnemy() const {
    if (static_cast<u32>(mEnemyResID) >= sizeof(nEnemy::emBaseInfoTbl) / sizeof(nEnemy::emBaseInfoTbl[0])) {
        return false;
    }
    nEnemy::EM_CLASS_TYPE type = nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType;
    switch (type) {
        case nEnemy::EM_CLASS_2LEG_FLYS:
        case nEnemy::EM_CLASS_2LEG_FLYL:
        case nEnemy::EM_CLASS_4LEG_FLYL:
            return true;
        default:
            break;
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

void uEnemy::callbackHpZero() {
    if (getLockOnPtr() != nullptr) {
        getLockOnPtr()->requestLockOnTargetAllOff();
    }
    if (getStatusChangePtr() == nullptr) {
        return;
    }
    getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_DEAD, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, 0u, 0u, 0.0f, 0.0f);
}

void uEnemy::registDelegate() {
    this->uDDOModel::registDelegate();
    if (getCpTinyChain() == nullptr) {
        return;
    }
    this->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(getCpTinyChain()), &::cpTinyChain::updateActiveSequence, "");
}

void uEnemy::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ターゲットタイプ", &mTargetType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UIが大きいか", &mIsBigUI, 0u, 0u);
}

void uEnemy::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uCharacter::applyWorldOffset(offset, absolute_offset);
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

void uEnemy::callbackMoveBegin() {
    if (mpShakeCtrl2 == nullptr) {
        return;
    }
    mpShakeCtrl2->setActive(true);
}

void uEnemy::before() {
    uCharacter::before();
    moveInsuranceWarp();
    mcEvaluation.calcAllEvaValue();
    if (mpEnemyThink != nullptr) {
        bool isRage = false;
        if (mpEnemyThink->isChangeRage()) {
            getHpDamageCtrlPtr()->resetEndurance_RageStart();
        }
        isRage = mpEnemyThink->mIsRage;
        mpEnemyThink->mcThink.setUserFlg(30, isRage);
        if (!disableRageEffect() && getHpDamageCtrlPtr() != nullptr && !getHpDamageCtrlPtr()->isDead()) {
            if (isRageNow()) {
                requestOutline(sEffectExt::OUTLINE_ENEMY_ANGRY);
            }
            if (getStatusChangePtr() != nullptr && isRage) {
                if (mpDDMrlMgr != nullptr) {
                    mpDDMrlMgr->requestMaterialAnimationAngry();
                }
            }
        }
    }
    if (getStatusChangePtr() != nullptr) {
        getStatusChangePtr()->updateChangeStatus();
    }
    if (isReturnTerritoryFlag()) {
        if (isMaster()) {
            mThinkMode = nEnemy::EM_THINK_MODE_NORMAL;
        }
        mcEvaluation.deleteCategory(cEvaluationName::cEvaluationPoint::CAT_ENEMY_SENSER);
    } else {
        bool isSencerEnable = true;
        if (mThinkMode != nEnemy::EM_THINK_MODE_BATTLE) {
            if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType == nEnemy::EM_CLASS_PEACE || nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType == nEnemy::EM_CLASS_WEAK) {
                isSencerEnable = false;
            }
        }
        if (isSencerEnable) {
            cpAISensor* p_sensor = getAISensorPtr();
            if (p_sensor == nullptr) {
                return;
            }
            cAISensorGetParam param;
            param.setCategory(1);
            if (getThinkMode() == nEnemy::EM_THINK_MODE_NORMAL) {
                p_sensor->setActiveGroupOnly(1);
            } else {
                p_sensor->setActiveGroupOnly(2);
            }
            MtTypedArray<uDDOModel> enemys;
            p_sensor->searchSensor(enemys, param);
            u32 num = enemys.length();
            if (num != 0) {
                bool enable = false;
                for (u32 i = 0; i < num; i++) {
                    if (!enemys[i]->isDead()) {
                        enable = true;
                    }
                }
                if (enable) {
                    if (isMaster()) {
                        mThinkMode = nEnemy::EM_THINK_MODE_BATTLE;
                    }
                    for (u32 i = 0; i < num; i++) {
                        mcEvaluation.addEvaluation(enemys[i], cEvaluationName::cEvaluationPoint::CAT_ENEMY_SENSER, 1.0f, 0.0f, true, true, 0.0f, false);
                    }
                } else {
                    mcEvaluation.deleteCategory(cEvaluationName::cEvaluationPoint::CAT_ENEMY_SENSER);
                }
            } else {
                mcEvaluation.deleteCategory(cEvaluationName::cEvaluationPoint::CAT_ENEMY_SENSER);
            }
        }
    }
    if (isMaster()) {
        if (getThinkMode() == nEnemy::EM_THINK_MODE_NORMAL) {
            mContextInterface.subCommonWork(2);
        } else {
            mContextInterface.addCommonWork(2);
        }
    } else {
        if (mContextInterface.isCommonWork(2)) {
            mThinkMode = nEnemy::EM_THINK_MODE_BATTLE;
        } else {
            mThinkMode = nEnemy::EM_THINK_MODE_NORMAL;
        }
    }
}

void uEnemy::moveInsuranceWarp() {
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

bool uEnemy::isRageNow() const {
    if (mpEnemyThink != nullptr) {
        if (mpEnemyThink->mIsRage && ((mObjStatus & 0x80000000ul) == 0)) {
            return (mObjStatus & 0x20000ul) == 0;
        }
    }
    return false;
}

__attribute__((weak)) void uEnemy::update() {
    DDON_STUB("uEnemy::update")
    /* stub */
}

void uEnemy::updateShakeChanceTime() {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                if (mpEnemyThink != nullptr) {
                    if (mpEnemyThink->mIsRage) {
                        if (!isDead()) {
                            if ((mObjStatus & 0x80020000ul) == 0) {
                                if (mShakeChanceInfo[0].mIsActive) {
                                    f32 t0 = sWorkRate::getInstance()->calc(3u);
                                    mShakeChanceInfo[0].mTimer = mShakeChanceInfo[0].mTimer - t0;
                                    if (0.0f >= mShakeChanceInfo[0].mTimer) {
                                        mShakeChanceInfo[0].mIsActive = false;
                                        mShakeChanceInfo[0].mTimer = 0.0f;
                                    }
                                }
                                if (mShakeChanceInfo[1].mIsActive) {
                                    f32 t1 = sWorkRate::getInstance()->calc(3u);
                                    mShakeChanceInfo[1].mTimer = mShakeChanceInfo[1].mTimer - t1;
                                    if (0.0f >= mShakeChanceInfo[1].mTimer) {
                                        mShakeChanceInfo[1].mIsActive = false;
                                        mShakeChanceInfo[1].mTimer = 0.0f;
                                    }
                                }
                                if ((mMotion[0].mSequence[1] & 256u) != 0) {
                                    if (mpCharParamEnemy != nullptr) {
                                        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
                                            if ((mpCharParamEnemy->getCharParamEnemy()->mDamageBounisFlag & 2u) != 0) {
                                                if (mpEnemyThink != nullptr) {
                                                    if (mpEnemyThink->mIsRage) {
                                                        if (!isDead()) {
                                                            if ((mObjStatus & 0x80020000ul) == 0) {
                                                                mShakeChanceInfo[0].mIsActive = true;
                                                                if (5.0f > mShakeChanceInfo[0].mTimer) {
                                                                    mShakeChanceInfo[0].mTimer = 5.0f;
                                                                    return;
                                                                } else {
                                                                    return;
                                                                }
                                                            } else {
                                                                return;
                                                            }
                                                        } else {
                                                            return;
                                                        }
                                                    } else {
                                                        return;
                                                    }
                                                } else {
                                                    return;
                                                }
                                            } else {
                                                return;
                                            }
                                        } else {
                                            return;
                                        }
                                    } else {
                                        return;
                                    }
                                } else {
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    mShakeChanceInfo[0].mIsActive = false;
    mShakeChanceInfo[0].mTimer = 0.0f;
    mShakeChanceInfo[1].mIsActive = false;
    mShakeChanceInfo[1].mTimer = 0.0f;
}

void uEnemy::lockOnTarget_off() {
    if (getLockOnPtr() == nullptr) {
        return;
    }
    getLockOnPtr()->requestLockOnTargetAllOff();
}

void uEnemy::updateMotionBlendKeyFrame() {
    if (mKeyFrameBlendNo == 0xFFFFFFFFu) {
        return;
    }
    if (mKeyFrameBlendNo < mBlendNum) {
        if (mMotion[0].mMotionNo != 0xFFFF) {
            f32 t0 = mMotion[0].getKeyFrameF32(4u);
            u32 work = mMotion[0].getKeyFrameWork(4u);
            MOT_TYPE type = static_cast<MOT_TYPE>(mKeyFrameBlendNo);
            if (static_cast<unsigned short>(work) != 0) {
                setDDOMotion(type, (static_cast<unsigned short>(work) <= 9999) ? static_cast<unsigned short>(work) : static_cast<unsigned int>(static_cast<unsigned short>(work) - 10000), false, 0u, -1.0f, 0.0f, 1.0f);
                if (static_cast<unsigned short>(work) > 9999) {
                    setMotionFrame(static_cast<u32>(type), mMotion[0].getFrame());
                }
                setMotionBlendRate(static_cast<u32>(type), t0);
            } else {
                if (getMotionNo(static_cast<u32>(type)) != 0xFFFF) {
                    setDDOMotion(type, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
                    setMotionBlendRate(static_cast<u32>(type), 1.0f);
                }
            }
        }
    }
}

void uEnemy::callbackUpdateAfter() {
    this->uCharacter::callbackUpdateAfter();
    if (getStatusChangePtr() != nullptr) {
        getStatusChangePtr()->updateMethodConstantMgr();
    }
    updateEnchantColInfo();
}

void uEnemy::updateEnchantColInfo() {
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

void uEnemy::after() {
    uCharacter::after();
    if (getStatusChangePtr() != nullptr) {
        getStatusChangePtr()->checkStatusChangeBit(false);
        if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEventPlay()) {
            getStatusChangePtr()->applyMontagePartsDisp();
        }
        if (mpMontageCtrl != nullptr && !mpMontageCtrl->isDisableMotSeq()) {
            if (mMotion[0].mMotionNo != 0xFFFF) {
                u32 seqFlag = mMotion[0].getSequence(1);
                setSequencePartsOff(seqFlag, SEQ_NO_PARTSOFF_A);
                setSequencePartsOff(seqFlag, SEQ_NO_PARTSOFF_B);
            }
        }
        if (mpMontageCtrl != nullptr) {
            mpMontageCtrl->seqPartsOff();
        }
        getStatusChangePtr()->afterMethodConstantMgr();
    }
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->after();
    }
    mIsShakeChance = false;
    if (sPlayerManager::getInstance()->isEnableNewBattleFlow() && !isSwitchShakeToDown()) {
        bool isChanceOutLine = false;
        if (isRageNow()) {
            if (getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_FAINT) || getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_BLIND)
                || getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SOFT_BODY)) {
                isChanceOutLine = true;
            }
            uModel::Motion* pMot = &mMotion[0];
            u32 seq = pMot->mSequence[1];
            if (seq & (1 << SEQ_NO_SHAKE_CHANCE)) {
                mIsShakeChance = true;
                mShakeChanceIndex = pMot->getSequenceWork(1, SEQ_NO_SHAKE_CHANCE);
            }
            if (isChanceOutLine) {
                requestOutline(sEffectExt::OUTLINE_OCD_SHAKE_CHANE);
            }
        }
    }
    if (mpWallMaria != nullptr) {
        mpWallMaria->after();
    }
}

bool uEnemy::isSwitchShakeToDown() const {
    if (mpCharParamEnemy != nullptr) {
        if (mpCharParamEnemy->getCharParamEnemy() != nullptr) {
            return mpCharParamEnemy->getCharParamEnemy()->mIsDispDownGuage;
        }
    }
    return false;
}

void uEnemy::updateMatrix() {
    updateLocalMatrix();
    if (mpIKCtrl != nullptr) {
        if (mpLegCtrl != nullptr) {
            u32 IKFlag = 0;
            for (u32 i = 0; i < mBlendNum; i++) {
                u32 MotNo = getMotionNo(i);
                if (MotNo != 0xFFFF) {
                    u32 bank = (MotNo >> 8) & 0xF;
                    rMotionParam* pMotParam = getMotionParam(bank);
                    if (pMotParam != nullptr) {
                        cMotionParam* pData = pMotParam->getData(MotNo & 0xFF);
                        if (pData != nullptr) {
                            IKFlag |= pData->mIKFlag;
                        }
                    }
                }
            }
            if (IKFlag & cMotionParam::IK_LEG_ON) {
                mpLegCtrl->setActive(true);
            } else {
                mpLegCtrl->setActive(false);
            }
        }
        if (mpShakeCtrl != nullptr) {
            mpShakeCtrl->enableConstraint(false);
        }
        if (mpShakeCtrl2 != nullptr) {
            mpShakeCtrl2->enableConstraint(false);
        }
        if (mpIKCtrl != nullptr) {
            mpIKCtrl->enableConstraint(false);
        }
        if (mpLegCtrl != nullptr) {
            mpLegCtrl->enableConstraint(false);
        }
        calcWorldMatrix(2, false, MtColor::Green);
        if (mpIKCtrl != nullptr) {
            mpIKCtrl->updateChestMatrix(mpIKCtrl->mChestMat);
        }
        cIKHandle* pIKHandle;
        for (u32 i = 0; i < 5; i++) {
            pIKHandle = mpIKCtrl->getIKHandle(static_cast<nIKCtrl::IK_TYPE>(i));
            pIKHandle->setIKActive(false);
        }
        bool ik = false;
        if (mpLegCtrl != nullptr) {
            ik = mpLegCtrl->updateLegCtrl();
        }
        if (!ik) {
            for (u32 i = 0; i < 5; i++) {
                pIKHandle = mpIKCtrl->getIKHandle(static_cast<nIKCtrl::IK_TYPE>(i));
                uModel::Joint* pJnt = getJointFromNo(pIKHandle->getEffectorJoint());
                if (pJnt != nullptr) {
                    pIKHandle->setEffector(pJnt->mWmat);
                }
            }
        }
        if (mpShakeCtrl != nullptr) {
            mpShakeCtrl->enableConstraint(true);
        }
        if (mpShakeCtrl2 != nullptr) {
            mpShakeCtrl2->enableConstraint(true);
        }
        if (mpIKCtrl != nullptr) {
            mpIKCtrl->enableConstraint(true);
        }
        if (mpLegCtrl != nullptr) {
            mpLegCtrl->enableConstraint(true);
        }
    }
    updateHeadCtrl();
    updateShakeCtrl();
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->updateIKHandle();
    }
    updateWorldMatrix();
    if (mpShakeCtrl != nullptr) {
        mpShakeCtrl->enableConstraint(false);
    }
    if (mpShakeCtrl2 != nullptr) {
        mpShakeCtrl2->enableConstraint(false);
    }
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->enableConstraint(false);
    }
    if (mpLegCtrl != nullptr) {
        mpLegCtrl->enableConstraint(false);
    }
}

void uEnemy::updateHeadCtrl() {
    if (mpHeadCtrl == nullptr) {
        return;
    }
    
    if (mIsSetFsmTarget) {
        if (mpFsmTargetModel != nullptr) {
            if (mFsmTargetJointId == -1) {
                mpHeadCtrl->setTargetPos(MtVector3(mpFsmTargetModel->mWmat.m[3]));
                mpHeadCtrl->setActive(true);
            } else {
                uModel::Joint* pJoint = mpFsmTargetModel->getJointFromNo(mFsmTargetJointId);
                if (pJoint != nullptr) {
                    mpHeadCtrl->setTargetPos(MtVector3(pJoint->mWmat.m[3]));
                    mpHeadCtrl->setActive(true);
                }
            }
        } else {
            mpHeadCtrl->setTargetPos(mFsmTargetPos);
            mpHeadCtrl->setActive(true);
        }
    
        mIsSetFsmTarget = false;
        mpFsmTargetModel = nullptr;
        mFsmTargetPos = MtVector3::Zero;
        mFsmTargetJointId = -1;
    } else {
        uDDOModel* pTarget = getTarget();
        if (pTarget != nullptr) {
            bool updateTarget = true;
            if (getOcdCtrlPtr() != nullptr) {
                if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_FREEZE)) {
                    updateTarget = false;
                }
                if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_STONE)) {
                    updateTarget = false;
                }
                if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
                    updateTarget = false;
                }
            }
            if (updateTarget) {
                MtVector3 pos = pTarget->getDefaultTargetPos();
                mpHeadCtrl->setTargetPos(pos);
            }
            mpHeadCtrl->offFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
            mpHeadCtrl->setActive(true);
        } else {
            mpHeadCtrl->onFlag(cpHeadCtrl::FLAG_DISABLE_SEQUENCE);
            mpHeadCtrl->setActive(false);
        }
    }
    
    mpHeadCtrl->updateHeadCtrl();
}

void uEnemy::calcWorldMatrix(u32 mode, bool debug_disp, MtColor col) {
    if (mJointNum == 0) {
        uBaseModel::updateWorldMatrix();
        return;
    }
    rJointOrder* pJointOrderRes = nullptr;
    cJointOrder* pJointOrder = nullptr;
    bool calc = false;
    if (mpJointOrder != nullptr && (pJointOrderRes = mpJointOrder->getResource()) != nullptr && mode != 0) {
        pJointOrder = pJointOrderRes->getData(mode);
        if (pJointOrder != nullptr && pJointOrder->mpJointTable != nullptr) {
            uBaseModel::updateWorldMatrix();
            updateJointWorldMatrixEx(pJointOrder->mpJointTable, pJointOrder->mNum, 0);
            calc = true;
        }
    }
    if (!calc) {
        uCharacter::calcWorldMatrix(0, debug_disp, MtColor::Green);
    }
}

bool uEnemy::loadFsm(MT_CTSTR filePath) {
    if (filePath == nullptr || MtString() == filePath) {
        return false;
    }
    cpComponent* pRootCp = getRootComponent();
    if (pRootCp == nullptr) {
        return false;
    }
    cpFsmCtrl* pFsmCtrl = static_cast<cpFsmCtrl*>(pRootCp->find(cpFsmCtrl::DTI, true, true));
    if (pFsmCtrl == nullptr) {
        pFsmCtrl = new (16u) cpFsmCtrl;
        pFsmCtrl->setParent(pRootCp);
    }
    pFsmCtrl->setOwner(this);
    return pFsmCtrl->setupFSM(filePath);
}

void uEnemy::setFsmTarget(uDDOModel* pTargetModel, const MtVector3& targetPos, s32 jointId) {
    mIsSetFsmTarget = true;
    mpFsmTargetModel = pTargetModel;
    mFsmTargetPos = targetPos;
    mFsmTargetJointId = jointId;
}

void uEnemy::callbackFall() {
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
    uCharacter::callbackAltitudeFall();
    if (getActMgrPtr()->checkPriority(nAction::PRIO_ALTITUDE_FALL, nullptr, false)) {
        if (getActionRequestPtr() != nullptr) {
            if (isFlyEnemy()) {
                getActionRequestPtr()->setFallAction(52);
            } else {
                getActionRequestPtr()->setFallAction(8228);
            }
            getActionRequestPtr()->reqFallAction();
        }
        if (mpEnemyThink != nullptr) {
            mpEnemyThink->getcThink()->startMainThinkTbl();
        }
    }
}

void uEnemy::callbackAltitudeFallLand() {
    this->uCharacter::callbackAltitudeFallLand();
    addDamage(100ul, false, 0u);
}

cpEnemyThink* uEnemy::findcpEnemyThink() const {
    if (isEnable()) {
        if (mComponentMgr.getRootComponent() != nullptr) {
            return static_cast<cpEnemyThink*>(mComponentMgr.getRootComponent()->find(cpEnemyThink::DTI, true, true));
        }
    }
    return nullptr;
}

__attribute__((weak)) void uEnemy::registResource(bool initSet) {
    DDON_STUB("uEnemy::registResource")
    /* stub */
}

void uEnemy::setResource(u32 resType, cResource* pResource, bool initSet) {
    using namespace nEnemy;
    switch (resType) {
    case MODEL_RES:
        if (auto* pModel = static_cast<rModel*>(pResource)) {
            setModel(pModel);
        }
        break;
    case MATERIAL_CHANGE:
        if (auto* pMaterial = static_cast<rMaterial*>(pResource)) {
            setMaterialIndexDirect(true);
            setMaterialData(pMaterial);
        }
        break;
    case MOTION_RES_CO:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 0);
        }
        break;
    case MOTION_RES_AT:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 1);
        }
        break;
    case MOTION_RES_AT1:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 3);
        }
        break;
    case MOTION_RES_DM:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 2);
        }
        break;
    case MOTION_RES_EX:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 4);
        }
        break;
    case MOTION_RES_NP:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 5);
        }
        break;
    case MOTION_RES_CO2:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 12);
        }
        break;
    case MOTION_RES_AT2:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 13);
        }
        break;
    case MOTION_RES_DM2:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 14);
        }
        break;
    case MOTION_RES_EX2:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 15);
        }
        break;
    case MOTION_RES_WEP_CO:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 8);
        }
        break;
    case MOTION_RES_WEP_AT:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 9);
        }
        break;
    case MOTION_RES_WEP_DM:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 10);
        }
        break;
    case MOTION_RES_WEP_EX:
        if (auto* pMotionList = static_cast<rMotionList*>(pResource)) {
            setMotionList(pMotionList, 11);
        }
        break;
    case MOTION_PARAM_CO:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 0);
        }
        break;
    case MOTION_PARAM_AT:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 1);
        }
        break;
    case MOTION_PARAM_AT1:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 3);
        }
        break;
    case MOTION_PARAM_DM:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 2);
        }
        break;
    case MOTION_PARAM_EX:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 4);
        }
        break;
    case MOTION_PARAM_CO2:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 12);
        }
        break;
    case MOTION_PARAM_AT2:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 13);
        }
        break;
    case MOTION_PARAM_DM2:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 14);
        }
        break;
    case MOTION_PARAM_EX2:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 15);
        }
        break;
    case MOTION_PARAM_WEP_CO:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 8);
        }
        break;
    case MOTION_PARAM_WEP_AT:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 9);
        }
        break;
    case MOTION_PARAM_WEP_DM:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 10);
        }
        break;
    case MOTION_PARAM_WEP_EX:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 11);
        }
        break;
    case MOTION_PARAM_NP:
        if (auto* pMotionParam = static_cast<rMotionParam*>(pResource)) {
            setMotionParam(pMotionParam, 5);
        }
        break;
    case RKTHINK_RES:
        if (auto* pThink = static_cast<rkThinkData*>(pResource)) {
            cThinkMgrName::cThinkMgr* pThinkMgr = mpEnemyThink->getcThink();
            pThinkMgr->getThinkTblList()->setThinkTblList(pThink);
            pThinkMgr->setThinkTbl(getStartThinkTbl(), true);
            pThinkMgr->setResetThinkTbl(getStartThinkTbl());
            pThinkMgr->setMainThinkTbl(getStartThinkTbl());
        }
        break;
    case OBJCOL_RES: {
        auto* pObjCollision = static_cast<rObjCollision*>(pResource);
        if (getObjCollisionPtr() && pObjCollision) {
            getObjCollisionPtr()->setResource(pObjCollision, 0);
        }
        break;
    }
    case ATKCOL_RES: {
        auto* pObjCollision = static_cast<rObjCollision*>(pResource);
        if (getObjCollisionPtr() && pObjCollision) {
            getObjCollisionPtr()->setResource(pObjCollision, 1);
        }
        break;
    }
    case OBJCOLPROG_RES: {
        auto* pObjCollision = static_cast<rObjCollision*>(pResource);
        if (getObjCollisionPtr() && pObjCollision) {
            getObjCollisionPtr()->setResource(pObjCollision, nErosionEnemyBase::getErosionColBank(this));
        }
        break;
    }
    case SHELL_PARAM_LIST:
    case SHELL_PARAM_GROUP_0: {
        auto* pShlParamList = static_cast<rShlParamList*>(pResource);
        setShlParamList(pShlParamList);
        if (getShlShotCtrlPtr()) {
            getShlShotCtrlPtr()->setShlParamList(pShlParamList);
        }
        break;
    }
    case SHOT_REQ_INFO:
        if (auto* pShotReqInfo = static_cast<rShotReqInfo*>(pResource)) {
            if (getShlShotCtrlPtr()) {
                getShlShotCtrlPtr()->setShotReqInfo(pShotReqInfo);
            }
        }
        break;
    case SHOT_REQ_INFO2:
        if (auto* pShotReqInfo2 = static_cast<rShotReqInfo2*>(pResource)) {
            if (getShlShotCtrlPtr()) {
                getShlShotCtrlPtr()->setShotReqInfo2(pShotReqInfo2);
            }
        }
        break;
    case CATCH_INFO_PARAM:
        if (auto* pCatchInfoParam = static_cast<rCatchInfoParam*>(pResource)) {
            if (getCatchCtrlPtr()) {
                getCatchCtrlPtr()->setResource(pCatchInfoParam);
            }
        }
        break;
    case CAUGHT_INFO_PARAM:
        if (auto* pCaughtInfoParam = static_cast<rCaughtInfoParam*>(pResource)) {
            if (getCatchCtrlPtr()) {
                getCatchCtrlPtr()->setResource(pCaughtInfoParam);
            }
        }
        break;
    case EM_DMG_TIMER_TBL:
        if (auto* pEmDmgTimerTbl = static_cast<rEmDmgTimerTbl*>(pResource)) {
            if (mpEmDmgTimer) {
                mpEmDmgTimer->setResource(pEmDmgTimerTbl);
            }
        }
        break;
    case STATUS_CHANGE_RES:
        if (auto* pStatusChange = static_cast<rEnemyStatusChange*>(pResource)) {
            getStatusChangePtr()->setEnemyStatusChangeRes(pStatusChange);
        }
        break;
    case STATUS_LOCALEST_RES:
        if (auto* pStatusLocalChange = static_cast<rEnemyLocalEst*>(pResource)) {
            mpEnemyLocalEst->setResource(pStatusLocalChange);
        }
        break;
    case TABLE_EMSOUND:
        if (auto* pEmSoundTable = static_cast<rEmSoundTable*>(pResource)) {
            mpEnemySound->setResource(pEmSoundTable);
        }
        break;
    case TABLE_EMEFFECT:
        if (auto* pEmEffectTable = static_cast<rEmEffectTable*>(pResource)) {
            mpEnemyEffect->setResource(pEmEffectTable);
        }
        break;
    case TABLE_EMMATERIAL:
        if (auto* pEmMaterialTable = static_cast<rEnemyMaterialTable*>(pResource)) {
            mpEnemyMaterial->setResource(pEmMaterialTable);
        }
        break;
    case RES_EM_LOCAL_SHEL:
        if (auto* pEmLocalShelTable = static_cast<rEnemyLocalShelTable*>(pResource)) {
            mpEnemyLocalShel->setResource(pEmLocalShelTable);
        }
        break;
    case AI_SENSOR_RES: {
        auto* p_sensor = static_cast<cpAISensor*>(getRootComponent()->find(cpAISensor::DTI, true, true));
        if (p_sensor) {
            auto* p_sensor_res = static_cast<rAISensor*>(pResource);
            p_sensor->setSensorRes(p_sensor_res);
        }
        break;
    }
    case C_REGION_PARAM:
        if (getHpDamageCtrlPtr()) {
            if (auto* pParam = static_cast<rChildRegionStatusParamList*>(pResource)) {
                getRegionStatusCtrlPtr()->setRegionStatusParamListRes(pParam);
                getRegionStatusCtrlPtr()->changeRegionStatusNo(1, nRegionStatus::REGION_C_CHANGE_TYPE_SETUP);
            }
        }
        break;
    case P_REGION_PARAM:
        if (getHpDamageCtrlPtr()) {
            if (auto* pParam = static_cast<rParentRegionStatusParam*>(pResource)) {
                getHpDamageCtrlPtr()->setResParentRegion(pParam, initSet);
            }
        }
        break;
    case CHARA_PARAM:
        if (mpCharParamEnemy) {
            mpCharParamEnemy->release();
            mpCharParamEnemy = nullptr;
        }
        if (auto* prCharParamEnemy = static_cast<rCharParamEnemy*>(pResource)) {
            mpCharParamEnemy = prCharParamEnemy;
            mpCharParamEnemy->addRef();
            cCharParamEnemy* pEnemyParam = prCharParamEnemy->getCharParamEnemy();
            if (pEnemyParam) {
                setEmParamFromResToContext(pEnemyParam);
                if (mpAltitudeFallCtrl) {
                    mpAltitudeFallCtrl->setCharParamEnemy(pEnemyParam);
                }
                if (mpFlightCtrl) {
                    mpFlightCtrl->setCharParamEnemyFly(pEnemyParam);
                }
            }
        }
        break;
    case LOCK_ON:
        if (getLockOnPtr()) {
            if (auto* pJoint = static_cast<rJointInfo*>(pResource)) {
                getLockOnPtr()->setResource(pJoint);
                setGpCategory(2);
            }
        }
        break;
    case BIT_COL:
        if (getObjCollisionPtr()) {
            if (auto* pBitTable = static_cast<rBitTable*>(pResource)) {
                getObjCollisionPtr()->setBitTableRes(pBitTable);
            }
        }
        break;
    case BIT_PARTS:
        if (mpPartsCtrl) {
            if (auto* pTable = static_cast<rBitTable*>(pResource)) {
                mpPartsCtrl->setBitTableRes(pTable);
            }
        }
        break;
    case BIT_SCALE:
        if (getStatusChangePtr()) {
            if (auto* pTable = static_cast<rBitTable*>(pResource)) {
                getStatusChangePtr()->setScaleBit(pTable);
            }
        }
        break;
    case BIT_LOCAL:
        if (getStatusChangePtr()) {
            if (auto* pTable = static_cast<rBitTable*>(pResource)) {
                getStatusChangePtr()->setLocalBit(pTable);
            }
        }
        break;
    case BIT_LOCAL2:
        if (getStatusChangePtr()) {
            if (auto* pTable = static_cast<rBitTable*>(pResource)) {
                getStatusChangePtr()->setLocalBit2(pTable);
            }
        }
        break;
    case BIT_SYNCBIT:
        if (auto* pTable = static_cast<rBitTable*>(pResource)) {
            getStatusChangePtr()->setSyncBit(pTable);
        }
        break;
    case BIT_MONTAGE:
        if (getStatusChangePtr()) {
            if (auto* pTable = static_cast<rBitTable*>(pResource)) {
                getStatusChangePtr()->setEmMotageBit(pTable);
            }
        }
        break;
    case TABLE_PARTS:
        if (mpPartsCtrl) {
            if (auto* pTable = static_cast<rPartsCtrlTable*>(pResource)) {
                mpPartsCtrl->setPartsCrtlTableRes(pTable);
            }
        }
        break;
    case TABLE_WORKRATE:
        if (getStatusChangePtr()) {
            if (auto* pTable = static_cast<rEmWorkRateTable*>(pResource)) {
                getStatusChangePtr()->setWorkRateTable(pTable);
            }
        }
        break;
    case TABLE_SCALE:
        if (getStatusChangePtr()) {
            if (auto* pTable = static_cast<rEmScaleTable*>(pResource)) {
                getStatusChangePtr()->setScaleTable(pTable);
            }
        }
        break;
    case TABLE_RAGE:
        if (mpEnemyThink) {
            if (auto* pTable = static_cast<rRageTable*>(pResource)) {
                mpEnemyThink->setResourceRage(pTable);
            }
        }
        break;
    case SOUNDREQ_SE: {
        auto* pCpMotSe = static_cast<cpMotionSe*>(mComponentMgr.find(cpMotionSe::DTI, true));
        auto* pReSe = static_cast<rSoundRequest*>(pResource);
        if (pCpMotSe && pReSe) {
            pCpMotSe->setRequest(pReSe, 0);
        }
        break;
    }
    case SOUNDREQ_VO_A:
    case SOUNDREQ_VO_B:
    case SOUNDREQ_VO_END: {
        auto* pCpMotSe = static_cast<cpMotionSe*>(mComponentMgr.find(cpMotionSe::DTI, true));
        auto* pReVo = static_cast<rSoundRequest*>(pResource);
        if (pCpMotSe && pReVo) {
            pCpMotSe->setRequest(pReVo, 1);
        }
        break;
    }
    case MOTIONSE_VO: {
        auto* pCpMotSe = static_cast<cpMotionSe*>(mComponentMgr.find(cpMotionSe::DTI, true));
        auto* pMotSe = static_cast<rSoundMotionSe*>(pResource);
        if (pCpMotSe && pMotSe) {
            pCpMotSe->setMotionSe(pMotSe);
        }
        break;
    }
    case EFFECT_COMMON: {
        auto* pEffPro = static_cast<rEffectProvider*>(pResource);
        if (pEffPro && mpEffectProvider) {
            mpEffectProvider->setResource(pEffPro, cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        }
        break;
    }
    case EFFECT_ORIGINAL: {
        auto* pEffPro = static_cast<rEffectProvider*>(pResource);
        if (pEffPro && mpEffectProvider) {
            mpEffectProvider->setResource(pEffPro, cpEffectProvider::EPV_TYPE_ORIGINAL);
        }
        break;
    }
    case EFFECT_ORIGINAL_EX: {
        cpEffectProvider::EPV_TYPE epvtype = cpEffectProvider::EPV_TYPE_ORIGINAL2;
        auto* pEffPro = static_cast<rEffectProvider*>(pResource);
        if (pEffPro && mpEffectProvider) {
            mpEffectProvider->setResource(pEffPro, epvtype);
        }
        break;
    }
    case SHELL_SE: {
        auto* pCpMotSe = static_cast<cpMotionSe*>(mComponentMgr.find(cpMotionSe::DTI, true));
        auto* pShellSe = static_cast<rSoundRequest*>(pResource);
        if (pCpMotSe && pShellSe) {
            pCpMotSe->setRequest(pShellSe, 10);
        }
        break;
    }
    case OCD_STATUS_PARAM:
        if (getOcdCtrlPtr()) {
            if (auto* pStatusRes = static_cast<rOcdStatusParamRes*>(pResource)) {
                getOcdCtrlPtr()->setStatusParamRes(pStatusRes);
            }
        }
        break;
    case OCD_IMMUNE_PARAM:
        if (getOcdCtrlPtr()) {
            if (auto* pImmuneRes = static_cast<rOcdImmuneParamRes*>(pResource)) {
                getOcdCtrlPtr()->setImmuneParamRes(pImmuneRes);
            }
        }
        break;
    case LV_UP_PARAM:
        if (mpEmLvUpCtrl) {
            if (auto* pRes = static_cast<rEmLvUpParam*>(pResource)) {
                mpEmLvUpCtrl->setResource(pRes);
            }
        }
        break;
    case JOINTEX2:
        if (mpJointEx2) {
            if (auto* pJointEx2 = static_cast<rJointEx2*>(pResource)) {
                mpJointEx2->setResource(pJointEx2);
            }
        }
        break;
    case TINYCHAIN:
        if (mpTinyChain) {
            if (auto* pCnsTinyChain = static_cast<rCnsTinyChain*>(pResource)) {
                mpTinyChain->setCnsTinyChain(this, pCnsTinyChain);
                mpTinyChain->setActive(false);
            }
        }
        break;
    case CAMERA_PARAM_LIST: {
        auto* pCpMotCam = static_cast<cpMotionCamera*>(mComponentMgr.find(cpMotionCamera::DTI, true));
        auto* pCamera = static_cast<rCameraParamList*>(pResource);
        if (pCpMotCam && pCamera) {
            pCpMotCam->setCameraParamList(pCamera);
        }
        break;
    }
    case AIPAWNEM_PARAM: {
        auto* p_ai_pw_em_prm = static_cast<rAIPawnEmParam*>(pResource);
        auto* p_ai_pawn_em_checker = static_cast<cpAIPawnEmChecker*>(mComponentMgr.find(cpAIPawnEmChecker::DTI, true));
        if (p_ai_pawn_em_checker && p_ai_pw_em_prm) {
            p_ai_pawn_em_checker->setAIPawnEmParam(p_ai_pw_em_prm);
        }
        break;
    }
    case MONTAGE:
        if (auto* pmon = static_cast<rDDOModelMontageEm*>(pResource)) {
            if (getStatusChangePtr()) {
                getStatusChangePtr()->setEmMotageResource(pmon);
            }
            auto* pMonCtrl = static_cast<cpEmMontageCtrl*>(mComponentMgr.find(cpEmMontageCtrl::DTI, true));
            if (pMonCtrl) {
                pMonCtrl->setEmMontage(pmon);
            }
        }
        break;
    case JOINT_ORDER:
        if (mpJointOrder) {
            if (auto* pRes = static_cast<rJointOrder*>(pResource)) {
                mpJointOrder->setResource(pRes);
            }
        }
        break;
    case HEAD_CTRL:
        if (mpHeadCtrl) {
            if (auto* pRes = static_cast<rHeadCtrl*>(pResource)) {
                mpHeadCtrl->setResource(pRes);
            }
        }
        break;
    case LEG_CTRL:
        if (mpLegCtrl) {
            if (auto* pRes = static_cast<rLegCtrl*>(pResource)) {
                mpLegCtrl->setResource(pRes);
            }
        }
        break;
    case SHAKE_CTRL_DAMAGE:
        if (mpShakeCtrl) {
            if (auto* pRes = static_cast<rShakeCtrl*>(pResource)) {
                mpShakeCtrl->setResource(pRes, 0);
            }
        }
        break;
    case SHAKE_CTRL_SHAKE:
        if (mpShakeCtrl2) {
            if (auto* pRes = static_cast<rShakeCtrl*>(pResource)) {
                mpShakeCtrl2->setResource(pRes, 0);
            }
        }
        break;
    case IK_CTRL:
        if (mpIKCtrl) {
            if (auto* pRes = static_cast<rIKCtrl*>(pResource)) {
                mpIKCtrl->setResource(pRes);
            }
        }
        break;
    case RES_SOFT_BODY: {
        auto* pSoftBodyRes = static_cast<rDeformWeightMap*>(pResource);
        if (mpSoftBody) {
            mpSoftBody->setSoftBody(this, pSoftBodyRes, 1);
            mpSoftBody->setActive(true);
        }
        break;
    }
    case RES_VIBLATION_ONLY:
        if (auto* pResViblation = static_cast<rVibration*>(pResource)) {
            if (mpVibration) {
                mpVibration->setSeqCtrl(true);
                mpVibration->setSeqCtrlModel(this);
                mpVibration->setVibration(pResViblation, 1);
            }
        }
        break;
    case RES_OCD_ELECTRIC:
        if (auto* pResOcdElec = static_cast<rOcdElectricParam*>(pResource)) {
            if (getOcdCtrlPtr()) {
                getOcdCtrlPtr()->setOcdElectricRes(pResOcdElec);
            }
        }
        break;
    case RES_STATUS_ADJ: {
        auto* pEmStatusAdjRes = static_cast<rEmStatusAdj*>(pResource);
        setEmStatusAdjRes(pEmStatusAdjRes);
        break;
    }
    case RES_EM_REACT_RES00:
    case RES_EM_REACT_RES01:
    case RES_EM_REACT_RES02:
    case RES_EM_REACT_RES03:
    case RES_EM_REACT_RES04:
    case RES_EM_REACT_RES05:
    case RES_EM_REACT_RES06:
    case RES_EM_REACT_RES07: {
        auto* pEmReactResEx = static_cast<rEnemyReactResEx*>(pResource);
        if (mpEnemyReact) {
            mpEnemyReact->setResource(resType - RES_EM_REACT_RES00, pEmReactResEx);
        }
        break;
    }
    case RES_REACTION: {
        auto* pReactRes = static_cast<rReaction*>(pResource);
        if (mpReaction) {
            mpReaction->setResource(pReactRes);
        }
        break;
    }
    case RES_EM_WARP_PARAM: {
        auto* pEmWarpParamRes = static_cast<rEmWarpParam*>(pResource);
        if (mpEmWarpCtrl) {
            mpEmWarpCtrl->setResource(pEmWarpParamRes);
        }
        break;
    }
    case RES_CONST_MODEL_PARAM:
        if (auto* pConstModelParam = static_cast<rConstModelParam*>(pResource)) {
            if (mpModelConst) {
                mpModelConst->setConstModelRes(pConstModelParam);
            }
        }
        break;
    case RES_EM_STATUS_CHECK:
        if (auto* pStatusCheck = static_cast<rStatusCheck*>(pResource)) {
            mpStatusCheck->setResource(pStatusCheck);
        }
        break;
    case RES_EM_EROSION_INFO:
        if (auto* pErosionInfo = static_cast<rErosionInfoRes*>(pResource)) {
            cpErosionEnemy* pErosionEnemy = getErosionEnemy();
            if (pErosionEnemy) {
                pErosionEnemy->setErosionInfoRes(pErosionInfo);
            }
        }
        break;
    case RES_EM_EROSION_SMALL_INFO:
        if (auto* pErosionInfo = static_cast<rErosionSmallInfoRes*>(pResource)) {
            cpErosionEnemySmall* pErosionEnemy = getErosionEnemySmall();
            if (pErosionEnemy) {
                pErosionEnemy->setErosionSmallInfoRes(pErosionInfo);
            }
        }
        break;
    case RES_EM_EROSION_SUPER_INFO:
        if (auto* pErosionInfo = static_cast<rErosionSuperInfoRes*>(pResource)) {
            cpErosionSuperEnemy* pErosionEnemy = getErosionEnemySuper();
            if (pErosionEnemy) {
                pErosionEnemy->setErosionSuperInfoRes(pErosionInfo);
            }
        }
        break;
    case RES_EM_EROSION_REGION:
        if (auto* pErosionRegion = static_cast<rErosionRegion*>(pResource)) {
            cpErosionEnemy* pErosionEnemy = getErosionEnemy();
            if (pErosionEnemy) {
                pErosionEnemy->setErosionRegionRes(pErosionRegion);
            }
        }
        break;
    case RES_EM_EROSION_ATTACK_0:
        if (auto* pAttackParam = static_cast<rAttackParam*>(pResource)) {
            if (mpErosionEnemy) {
                mpErosionEnemy->setErosionAttackParam(pAttackParam, nErosionEnemyBase::EROSION_LEVEL_NONE);
            }
        }
        break;
    case RES_EM_EROSION_ATTACK_1:
        if (auto* pAttackParam = static_cast<rAttackParam*>(pResource)) {
            if (mpErosionEnemy) {
                mpErosionEnemy->setErosionAttackParam(pAttackParam, nErosionEnemyBase::EROSION_LEVEL_1);
            }
        }
        break;
    case RES_EM_EROSION_ATTACK_2:
        if (auto* pAttackParam = static_cast<rAttackParam*>(pResource)) {
            if (mpErosionEnemy) {
                mpErosionEnemy->setErosionAttackParam(pAttackParam, nErosionEnemyBase::EROSION_LEVEL_2);
            }
        }
        break;
    case RES_EM_EROSION_ATTACK_3:
        if (auto* pAttackParam = static_cast<rAttackParam*>(pResource)) {
            if (mpErosionEnemy) {
                mpErosionEnemy->setErosionAttackParam(pAttackParam, nErosionEnemyBase::EROSION_LEVEL_3);
            }
        }
        break;
    case RES_EM_EROSION_ATTACK_4:
        if (auto* pAttackParam = static_cast<rAttackParam*>(pResource)) {
            if (mpErosionEnemy) {
                mpErosionEnemy->setErosionAttackParam(pAttackParam, nErosionEnemyBase::EROSION_LEVEL_4);
            }
        }
        break;
    case RES_EM_EROSION_SUPER_SOUND:
        if (auto* pSoundRes = static_cast<rSoundRequest*>(pResource)) {
            cpErosionSuperEnemy* pErosionSuperEnemy = getErosionEnemySuper();
            if (pErosionSuperEnemy) {
                pErosionSuperEnemy->setErosionSuperSoundRes(pSoundRes);
            }
        }
        break;
    case RES_EM_EROSION_SOUND:
        if (auto* pSoundRes = static_cast<rSoundRequest*>(pResource)) {
            if (mpErosionEnemy) {
                mpErosionEnemy->setErosionSoundRes(pSoundRes);
            }
        }
        break;
    case RES_EM_BLOOD_STAIN:
        if (auto* pBloodStainRes = static_cast<rEnemyBloodStain*>(pResource)) {
            if (mpEnemyBloodStain) {
                mpEnemyBloodStain->setBloodStainRes(pBloodStainRes);
            }
        }
        break;
    case RES_EM_WALL_MARIA: {
        auto* pWeakSafe = static_cast<rEmWeakSafe*>(pResource);
        if (pWeakSafe && mpWallMaria) {
            mpWallMaria->setResource(pWeakSafe);
        }
        break;
    }
    default:
        break;
    }
}

cpErosionEnemy* uEnemy::getErosionEnemy() const {
    if ((getErosionEnemyBase() != nullptr) && getErosionEnemyBase()->isErosionEnemy()) {
        return static_cast<cpErosionEnemy*>(getErosionEnemyBase());
    }
    return nullptr;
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

cpErosionSuperEnemy* uEnemy::getErosionEnemySuper() const {
    if ((getErosionEnemyBase() != nullptr) && getErosionEnemyBase()->isErosionEnemySuper()) {
        return static_cast<cpErosionSuperEnemy*>(getErosionEnemyBase());
    }
    return nullptr;
}

bool uEnemy::is4LegEnemy() const {
    if (static_cast<unsigned int>(mEnemyResID) > 385) {
        return false;
    } else {
        return static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 4) <= 2;
    }
}

bool uEnemy::isAnimal() const {
    return isAnimal(mEnemyResID);
}

bool uEnemy::isAnimal(nEnemy::ENEMY_ID emId) {
    if (static_cast<u32>(emId) >= nEnemy::EM_ALL_NUM) {
        return false;
    }
    nEnemy::EM_CLASS_TYPE type = nEnemy::emBaseInfoTbl[static_cast<u32>(emId)].classType;
    switch (type) {
    case nEnemy::EM_CLASS_PEACE:
    case nEnemy::EM_CLASS_WEAK:
    case nEnemy::EM_CLASS_WEAK_AGGRESSIVE:
        return true;
    default:
        return false;
    }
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

void uEnemy::callbackAttack(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttack(pHitInfo);
    callbackAttackEva(pHitInfo);
}

void uEnemy::callbackGuard(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || !isCtrlEnemy() || pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    uCharacter::callbackGuard(pHitInfo);
    if (mpEnemyReact != nullptr && mpEnemyReact->checkReaction(5u, this, nullptr, pHitInfo)) {
        return;
    }
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 1u) {
        return;
    }
    
    sEffectExt::EfcParam param;
    MtVector3 guardPos = pHitInfo->mHitPos;
    param.setPos(guardPos);
    typedef float t0 __attribute__((vector_size(16)));
    const MtVector4& row = this->getWorldMatrix(-1).m[2];
    f32 rate = 1.0f / __builtin_sqrtf(row.x * row.x + row.y * row.y + row.z * row.z + row.w * row.w);
    t0 dir = *reinterpret_cast<const t0*>(&row) * (t0){rate, rate, rate, rate};
    param.setDir(MtVector3(dir[0], dir[1], dir[2]), 6u);
    param.setAngle(getAngle());
    static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(4, 0, param, this, 0u);
}

void uEnemy::callbackGuard_make(cHitInfo* pHitInfo) {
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

void uEnemy::callbackGuard_apply(cHitInfo* pHitInfo) {
    // workaround
    enum {
        ACT_GUARD_BREAK = 8262,
        ACT_GUARD_HIT = 8261,
    };
    // workaround
    enum {
        ACT_GUARD_COUNTER = 4156,
    };
    if (pHitInfo == nullptr || pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    
    uCharacter::callbackGuard_apply(pHitInfo);
    
    u32 ActNo = 0;
    
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType == 2) {
        if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_GUARD_BREAK, nullptr, false)) {
            return;
        }
        ActNo = ACT_GUARD_BREAK;
    } else {
        if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_GUARD_BREAK, nullptr, false)) {
            return;
        }
        if (pHitInfo->mpGuardInfo->mIsSuccessNoReaction) {
            if (mpShakeCtrl != nullptr && !isMoveFreeze()) {
                mpShakeCtrl->shake(pHitInfo, false, 0);
                cpMotionSe* pCpMotSe = mpMotionSe;
                if (pCpMotSe != nullptr) {
                    rSoundRequest* pSoundRes = pCpMotSe->getRequest(0);
                    if (pSoundRes != nullptr) {
                        s32 jointNo = -1;
                        if (pHitInfo->mpDfdGeom != nullptr && pHitInfo->mpDfdGeom->mpSrcGeom != nullptr) {
                            jointNo = pHitInfo->mpDfdGeom->mpSrcGeom->mJnt0;
                        }
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pSoundRes, 0x258, this, this, jointNo);
                    }
                }
            }
            return;
        }
        if (mpReaction != nullptr) {
            ActNo = mpReaction->callbackGuard(pHitInfo);
            if (ActNo != static_cast<u32>(-1)) {
                getActionRequestPtr()->requestAction(ActNo);
                if (mpEnemyThink != nullptr) {
                    mpEnemyThink->getcThink()->startMainThinkTbl();
                }
                return;
            }
        }
        ActNo = ACT_GUARD_HIT;
        if (mpCharParamEnemy != nullptr) {
            cCharParamEnemy* pEnemyParam = mpCharParamEnemy->getCharParamEnemy();
            if (pEnemyParam != nullptr) {
                s32 index = -1;
                for (s32 i = 0; i < 10; ++i) {
                    if (pEnemyParam->mGuardCounter[i].mTimes == 0) {
                        continue;
                    }
                    if (mContinuousGuardCnt < static_cast<u32>(pEnemyParam->mGuardCounter[i].mTimes - 1)) {
                        continue;
                    }
                    if (index < 0) {
                        index = i;
                    } else if (pEnemyParam->mGuardCounter[i].mTimes > pEnemyParam->mGuardCounter[index].mTimes) {
                        index = i;
                    }
                }
                if (index >= 0) {
                    if (MtRandom::getInstance().randomU32() % 100 <= pEnemyParam->mGuardCounter[index].mPercent) {
                        if (!getActMgrPtr()->checkPriority(nAction::PRIO_REACTION, nullptr, false)) {
                            return;
                        }
                        ActNo = ACT_GUARD_COUNTER;
                    }
                }
            }
        }
    }
    
    getActionRequestPtr()->setDamageAction(ActNo);
    getActionRequestPtr()->reqDamageAction();
}

void uEnemy::callbackChecked(cHitInfo* pHitInfo) {
    this->uCharacter::callbackChecked(pHitInfo);
    if (getErosionEnemyBase() != nullptr) {
        getErosionEnemyBase()->callbackChecked(pHitInfo);
    }
    callbackCheckedSubNode(pHitInfo);
}

void uEnemy::callbackCheckedSubNode(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAtk = pHitInfo->mpAtkModel;
    if (pAtk == nullptr || !pAtk->isEnable()) {
        return;
    }
    u16 nodeID = pHitInfo->mpAtkNode->getCollNode()->mNodeID;
    if (nodeID != 2) {
        return;
    }
    if (pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pAtk->getObjCollisionPtr() == nullptr) {
        return;
    }
    if (pHitInfo->mpDfdModel->getObjCollisionPtr() == nullptr) {
        return;
    }
    if ((nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & 32u) == 0) {
        return;
    }
    bool IsFriend = cpObjCollisionBase::isFriendHitAttr(pAtk->getObjCollisionPtr()->getHitGroup(), pHitInfo->mpDfdModel->getObjCollisionPtr()->getHitGroup());
    if (IsFriend) {
        if (pAtk->isShlBase()) {
            uShlEnchant* pShl = static_cast<uShlEnchant*>(pAtk);
            u32 uid = pHitInfo->mpAtkNode->getUID();
            if (registerEnchantUid(uid, pShl->getEnchantIntervalTime())) {
                cContextInterface& pInterface = mContextInterface;
                pInterface.setEnchantRate(pShl->getEnchantRate() - 1.0f);
                pInterface.setAilmentDamage(pShl->getAilmentDamage());
                nDDOGame::ELEMENT_TYPE elementType = pShl->getElementType();
                u32 enchantType = sObjCondition::getInstance()->convertElementToOcd(elementType);
                cOcdCustomReqInfo reqInfo;
                reqInfo.mActiveTime = pShl->getEnchantTime();
                if (getOcdCtrlPtr()->isOcdActive(enchantType)) {
                    cOcdStatusParam* pOcdParam = getOcdCtrlPtr()->getStatusParam(enchantType);
                    if (pOcdParam != nullptr && pOcdParam->getActiveTime() < reqInfo.mActiveTime) {
                        pOcdParam->setActiveTime(reqInfo.mActiveTime);
                        pOcdParam->setActiveTimeMax(reqInfo.mActiveTime);
                    }
                } else {
                    getOcdCtrlPtr()->reqOcdApplyCustom(enchantType, reqInfo, static_cast<nObjCondition::OCD_REASON>(1), 60.0f, 0);
                }
            }
        }
    }
}

bool uEnemy::registerEnchantUid(u32 uid, f32 interval_time) {
    u32 index = 0xffffffff;
    if (mEnchaColUidListIndex < mEnchaColUidListBottom) {
        for (s32 i = 0; i <= mEnchaColUidListIndex; i++) {
            if (mEnchantColList[i].mEnchantColUID == uid) {
                index = i;
            }
        }
        for (s32 i = mEnchaColUidListBottom; i < 16; i++) {
            if (mEnchantColList[i].mEnchantColUID == uid) {
                index = i;
            }
        }
    } else {
        for (s32 i = mEnchaColUidListIndex; i >= mEnchaColUidListBottom; i--) {
            if (mEnchantColList[i].mEnchantColUID == uid) {
                index = i;
            }
        }
    }
    if (index != 0xffffffff) {
        if (mEnchantColList[index].mEnchantIntervalTime < 0.0f) {
            return false;
        }
        mEnchantColList[index].mEnchantArea = true;
        if (mEnchantColList[index].mEnchantIntervalTime > 0.0f) {
            return false;
        }
        if (mEnchantColList[index].mCanReEnchant) {
            mEnchantColList[index].mEnchantIntervalTime = interval_time;
            mEnchantColList[index].mCanReEnchant = false;
            return true;
        }
        return false;
    }
    mEnchantColList[mEnchaColUidListIndex].mEnchantColUID = uid;
    mEnchantColList[mEnchaColUidListIndex].mEnchantIntervalTime = interval_time;
    mEnchantColList[mEnchaColUidListIndex].mEnchantArea = true;
    mEnchantColList[mEnchaColUidListIndex].mEnchantAreaOld = false;
    mEnchantColList[mEnchaColUidListIndex].mCanReEnchant = false;
    mEnchaColUidListIndex++;
    if (mEnchaColUidListIndex >= 16) {
        mEnchaColUidListIndex = 0;
    }
    if (mEnchaColUidListIndex == mEnchaColUidListBottom) {
        mEnchaColUidListBottom++;
        if (mEnchaColUidListBottom >= 16) {
            mEnchaColUidListBottom = 0;
        }
    }
    return true;
}

cCharParamEnemy* uEnemy::getCharaParamEnemyObj() const {
    if (mpCharParamEnemy != nullptr) {
        return mpCharParamEnemy->getCharParamEnemy();
    } else {
        return nullptr;
    }
}

void uEnemy::callbackDamage(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam() != nullptr && checkCalc(pHitInfo->getAttackParam())) {
        return;
    }
    bool flick = !isMaster();
    if (pHitInfo->getAttackParam() != nullptr) {
        if (pHitInfo->getAttackParam()->mAttackID == 8) {
            flick = true;
        }
    }
    if (flick) {
        callbackFlickLocal(pHitInfo);
    }
    uDDOModel::callbackDamage(pHitInfo);
}

void uEnemy::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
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

void uEnemy::applyOcdAdjEm(cHitInfoAfter* pHitInfo) {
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

void uEnemy::callbackShrink(cHitInfoAfter* pHitInfo) {
    uCharacter::callbackShrink(pHitInfo);
    if (pHitInfo == nullptr || getActMgrPtr() == nullptr || getActionRequestPtr() == nullptr) {
        return;
    }
    switch (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType) {
    case nEnemy::EM_CLASS_2LEG:
    case nEnemy::EM_CLASS_2LEG_FLYS:
    case nEnemy::EM_CLASS_4LEG:
    case nEnemy::EM_CLASS_FLOAT:
        if (isObjStatus(4) && isObjStatus(2)) {
            if (isDamageAttrActive(cpInvincibleCtrl::DAMAGE_ATTR_NO_SHRINK_REACT_AIR) ||
                isDamageAttrOldActive(cpInvincibleCtrl::DAMAGE_ATTR_NO_SHRINK_REACT_AIR)) {
                return;
            }
            uCharacter::callbackShrinkSub(pHitInfo);
            callbackExceptiveAirShrink(pHitInfo);
            return;
        }
        break;
    default:
        break;
    }
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, pHitInfo, false)) {
        return;
    }
    if (getHpDamageCtrlPtr() != nullptr && getHpDamageCtrlPtr()->mIsRequestDie) {
        return;
    }
    u32 ActNo = actSelectShrinkActNo(pHitInfo);
    checkErosionCancel(pHitInfo, ActNo, nObjCollision::REACTION_SHRINK);
    getActionRequestPtr()->setDamageAction(ActNo);
    getActionRequestPtr()->reqDamageAction();
    getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_BAD_SLEEP);
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (pHpDamageCtrl != nullptr) {
        pHpDamageCtrl->startReactionRestraint(cpHpDamageCtrl::RESTRAINT_SHRINK, 9.0f);
    }
    if (mpEnemyThink == nullptr) {
        return;
    }
    mpEnemyThink->getcThink()->startMainThinkTbl();
    if (getStatusChangePtr() != nullptr && pHitInfo->mCommonInfo.mpParentRegion[1] != nullptr) {
        getStatusChangePtr()->callbackChangeStatus(
            nStatusEnemy::TYPE_REGION_STATUS_BEND,
            pHitInfo->mCommonInfo.mpParentRegion[1]->getNo(),
            0, 0.0f, 0.0f);
    }
    if (mpEnemyReact != nullptr) {
        mpEnemyReact->checkReaction(1, this, pHitInfo, nullptr);
    }
}

void uEnemy::callbackExceptiveAirShrink(cHitInfoAfter* pHitInfo) {
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_BLOW, pHitInfo, false)) {
        return;
    }
    u32 ActNo = actSelectExceptiveAirShrinkActNo(pHitInfo);
    checkErosionCancel(pHitInfo, ActNo, nObjCollision::REACTION_SHRINK);
    getActionRequestPtr()->setDamageAction(ActNo);
    getActionRequestPtr()->reqDamageAction();
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (pHpDamageCtrl != nullptr) {
        pHpDamageCtrl->startReactionRestraint(cpHpDamageCtrl::RESTRAINT_SHRINK, 9.0f);
    }
    if (mpEnemyThink != nullptr) {
        mpEnemyThink->getcThink()->startMainThinkTbl();
        if (getStatusChangePtr() != nullptr) {
            if (pHitInfo->mCommonInfo.mpParentRegion[1] != nullptr) {
                getStatusChangePtr()->callbackChangeStatus(nStatusEnemy::TYPE_REGION_STATUS_BEND, pHitInfo->mCommonInfo.mpParentRegion[1]->getNo(), 0, 0.0f, 0.0f);
            }
        }
        if (mpEnemyReact != nullptr) {
            mpEnemyReact->checkReaction(2, this, pHitInfo, nullptr);
        }
    }
}

u32 uEnemy::subActSelectShrinkActNo(cHitInfoAfter* pHitInfo) {
    // workaround
    enum {
        ACT_SHRINK_SL = 8195,
        ACT_SHRINK_SR = 8194,
        ACT_SHRINK_LF = 8196,
        ACT_SHRINK_LB = 8197,
        ACT_SHRINK_SF = 8192,
        ACT_SHRINK_SB = 8193,
        ACT_DOWN_DAMAGE_A = 8239,
        ACT_DOWN_DAMAGE_L = 8241,
        ACT_DOWN_DAMAGE_R = 8240,
        ACT_DOWN_DAMAGE_U = 8238,
        ACT_SHRINK_AIR_LF = 8199,
        ACT_SHRINK_AIR_SF = 8198,
        ACT_SHRINK_AIR_BLOW_L = 8201,
        ACT_SHRINK_AIR_BLOW_S = 8200,
    };
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    u32 ActNo = 0xFFFFFFFF;
    if (pAttackParam != nullptr) {
        u32 ActNoF;
        u32 ActNoB;
        u32 ActNoL = ACT_SHRINK_SL;
        u32 ActNoR = ACT_SHRINK_SR;
        u32 reactionType = pAttackParam->mShrinkType2;
        if (reactionType == nObjCollision::REACTION_BLOW) {
            ActNoF = ACT_SHRINK_LF;
            ActNoB = ACT_SHRINK_LB;
        } else {
            ActNoF = ACT_SHRINK_SF;
            ActNoB = ACT_SHRINK_SB;
        }
        if (isObjStatus(512) && !pHitInfo->checkAttackParamFlag(512)) {
            if (isBigEnemy()) {
                if (mpShakeCtrl != nullptr && !isMoveFreeze()) {
                    mpShakeCtrl->shake(pHitInfo, false, 0);
                }
            } else {
                switch (mDownDir) {
                case nEnemy::DOWN_DIR_AOMUKE:
                    ActNo = ACT_DOWN_DAMAGE_A;
                    break;
                case nEnemy::DOWN_DIR_LEFT:
                    ActNo = ACT_DOWN_DAMAGE_L;
                    break;
                case nEnemy::DOWN_DIR_RIGHT:
                    ActNo = ACT_DOWN_DAMAGE_R;
                    break;
                default:
                    ActNo = ACT_DOWN_DAMAGE_U;
                    break;
                }
            }
        } else {
            if (isObjStatus(6144)) {
                if (pAttackParam->mShrinkType2 == nObjCollision::REACTION_BLOW) {
                    ActNoF = ACT_SHRINK_AIR_LF;
                    ActNoB = ACT_SHRINK_AIR_LF;
                    ActNoL = ACT_SHRINK_AIR_LF;
                    ActNoR = ACT_SHRINK_AIR_LF;
                } else {
                    ActNoF = ACT_SHRINK_AIR_SF;
                    ActNoB = ACT_SHRINK_AIR_SF;
                    ActNoL = ACT_SHRINK_AIR_SF;
                    ActNoR = ACT_SHRINK_AIR_SF;
                }
            } else if (isObjStatus(2)) {
                if (isBigEnemy() || isAnimal()) {
                    if (isFlyEnemy()) {
                        if (pAttackParam->mShrinkType2 == nObjCollision::REACTION_BLOW) {
                            ActNoF = ACT_SHRINK_AIR_LF;
                            ActNoB = ACT_SHRINK_AIR_LF;
                            ActNoL = ACT_SHRINK_AIR_LF;
                            ActNoR = ACT_SHRINK_AIR_LF;
                        } else {
                            ActNoF = ACT_SHRINK_AIR_SF;
                            ActNoB = ACT_SHRINK_AIR_SF;
                            ActNoL = ACT_SHRINK_AIR_SF;
                            ActNoR = ACT_SHRINK_AIR_SF;
                        }
                    } else {
                        ActNoF = 0xFFFFFFFF;
                        ActNoB = 0xFFFFFFFF;
                        ActNoL = 0xFFFFFFFF;
                        ActNoR = 0xFFFFFFFF;
                    }
                } else {
                    if (pAttackParam->mShrinkType2 == nObjCollision::REACTION_BLOW) {
                        ActNoF = ACT_SHRINK_AIR_BLOW_L;
                        ActNoB = ACT_SHRINK_AIR_BLOW_L;
                        ActNoL = ACT_SHRINK_AIR_BLOW_L;
                        ActNoR = ACT_SHRINK_AIR_BLOW_L;
                    } else {
                        ActNoF = ACT_SHRINK_AIR_BLOW_S;
                        ActNoB = ACT_SHRINK_AIR_BLOW_S;
                        ActNoL = ACT_SHRINK_AIR_BLOW_S;
                        ActNoR = ACT_SHRINK_AIR_BLOW_S;
                    }
                }
            }
            return decideDamageReaction(pHitInfo, ActNoF, ActNoB, ActNoL, ActNoR, nObjCollision::REACTION_SHRINK, reactionType);
        }
    }
    return ActNo;
}

u32 uEnemy::decideDamageReaction(cHitInfoAfter* pHitInfo, u32 ActNoF, u32 ActNoB, u32 ActNoL, u32 ActNoR, nObjCollision::REACTION_TYPE reactionType, u32 detailType) {
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return 0xffffffff;
    }
    bool isAir = isObjStatus(2);
    nEnemy::EM_CLASS_TYPE classType = nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType;
    const cEmDamageDirInfo* pDmDirInfo = nullptr;
    switch (reactionType) {
        case nObjCollision::REACTION_BLOW:
            pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirBlowInfo(classType, detailType, isAir);
            break;
        case nObjCollision::REACTION_SHRINK:
            pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirShrinkInfo(classType, detailType, isAir);
            break;
        case nObjCollision::REACTION_STORM:
            pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirStormInfo(classType, isAir);
            break;
        default:
            break;
    }
    if (pDmDirInfo == nullptr) {
        return 0xffffffff;
    }
    u32 judgeTyep = pDmDirInfo->mDirJudgeType;
    bool isAdjust = pDmDirInfo->mIsAdjustDir;
    u32 ActNo = 0xffffffff;
    bool isForceFrontOnly = pHitInfo->checkAttackParamAngleFlag(4);
    if (isForceFrontOnly) {
        if (judgeTyep == 1 || judgeTyep == 3) {
            judgeTyep = 0;
        }
    }
    switch (judgeTyep) {
        case 0:
            ActNo = decideDamageReactionOnlyFront(pHitInfo, ActNoF, isAdjust);
            break;
        case 1:
            ActNo = decideDamageReaction2DirFB(pHitInfo, ActNoF, ActNoB, isAdjust);
            break;
        case 2:
            ActNo = decideDamageReaction2DirLR(pHitInfo, ActNoR, ActNoL, isAdjust);
            break;
        case 3:
            ActNo = decideDamageReaction4Dir(pHitInfo, ActNoF, ActNoB, ActNoL, ActNoR, isAdjust);
            break;
    }
    return ActNo;
}

void uEnemy::callbackBlow(cHitInfoAfter* pHitInfo) {
    uCharacter::callbackBlow(pHitInfo);
    if (pHitInfo == nullptr || getActMgrPtr() == nullptr || getActionRequestPtr() == nullptr) {
        return;
    }
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_BLOW, pHitInfo, false)) {
        return;
    }
    u32 ActNo = actSelectBlowActNo(pHitInfo);
    checkErosionCancel(pHitInfo, ActNo, nObjCollision::REACTION_BLOW);
    getActionRequestPtr()->setDamageAction(ActNo);
    getActionRequestPtr()->reqDamageAction();
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (isObjStatus(2) && pHpDamageCtrl != nullptr) {
        pHpDamageCtrl->startReactionRestraint(cpHpDamageCtrl::RESTRAINT_BLOW, 9.0f);
    }
    getOcdCtrlPtr()->reqOcdCure(0x1003);
    if (ActNo != 0xffffffff && pHpDamageCtrl != nullptr) {
        const cBlowShrinkDmInfo& blowShrinkInfo = pHitInfo->mBlowShrinkDmInfo;
        if (blowShrinkInfo.getBlowReason(nObjCollision::REACTION_BLOW) == nObjCollision::BLOW_REASON_RAGE_SHRINK) {
            if (isActiveRageShrink()) {
                pHpDamageCtrl->setShrinkBounusInfo(pHitInfo);
                getOcdCtrlPtr()->reqOcdApply(0x4003, nObjCondition::OCD_REASON_HIT, -1.0f, 0, nObjCollision::INV_THROUGH_TYPE_NONE);
            }
        }
    }
    mpEnemyThink->getcThink()->startMainThinkTbl();
    if (getStatusChangePtr() != nullptr) {
        if (pHitInfo->mCommonInfo.mpParentRegion[1] != nullptr) {
            getStatusChangePtr()->callbackChangeStatus(nStatusEnemy::TYPE_REGION_STATUS_BLOW, pHitInfo->mCommonInfo.mpParentRegion[1]->getNo(), 0, 0.0f, 0.0f);
        }
    }
    if (mpEnemyReact != nullptr) {
        mpEnemyReact->checkReaction(2, this, pHitInfo, nullptr);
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

u32 uEnemy::subActSelectBlowActNo(cHitInfoAfter* pHitInfo) {
    // workaround
    enum {
        ACT_SHRINK_LF = 8196,
        ACT_SHRINK_LB = 8197,
        ACT_BLOW_F = 8210,
        ACT_BLOW_B = 8211,
        ACT_BLOW_R = 8212,
        ACT_BLOW_L = 8213,
        ACT_BLOW_SLAM = 8214,
        ACT_BLOW_LAUNCH = 8215,
        ACT_BLOW_AIR_F = 8216,
        ACT_BLOW_AIR_SLAM = 8218,
        ACT_BLOW_AIR_LAUNCH = 8219,
        ACT_CRASH_FALL = 8224,
        ACT_BLOW_SLAM_B = 8271,
        ACT_CRASH_SLAM = 8280,
    };
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return 0xffffffff;
    }
    u32 ActNoF = ACT_BLOW_F;
    u32 ActNoB = ACT_BLOW_B;
    u32 ActNoL = ACT_BLOW_R;
    u32 ActNoR = ACT_BLOW_L;
    u32 ActNo = 0xffffffff;
    u32 reactionType = pAttackParam->mBlowType2;
    const cBlowShrinkDmInfo& blowShrinkInfo = pHitInfo->mBlowShrinkDmInfo;
    if (blowShrinkInfo.getBlowReason(nObjCollision::REACTION_BLOW) == nObjCollision::BLOW_REASON_RAGE_SHRINK && reactionType == 0) {
        reactionType = 1;
    }
    if (isBigEnemy() || isAnimal()) {
        if (isObjStatus(0x1800)) {
            ActNoF = ACT_CRASH_FALL;
            ActNoB = ACT_CRASH_FALL;
            ActNoL = ACT_CRASH_FALL;
            ActNoR = ACT_CRASH_FALL;
        } else if (isObjStatus(0x2)) {
            if (isFlyEnemy()) {
                ActNoF = ACT_CRASH_FALL;
                ActNoB = ACT_CRASH_FALL;
                ActNoL = ACT_CRASH_FALL;
                ActNoR = ACT_CRASH_FALL;
            } else {
                ActNoF = 0xffffffff;
                ActNoB = 0xffffffff;
                ActNoL = 0xffffffff;
                ActNoR = 0xffffffff;
            }
        } else {
            ActNoF = ACT_SHRINK_LF;
            ActNoB = ACT_SHRINK_LB;
            ActNoL = ACT_SHRINK_LF;
            ActNoR = ACT_SHRINK_LF;
        }
    } else {
        switch (reactionType) {
        case 1:
            ActNoF = ACT_BLOW_F;
            ActNoB = ACT_BLOW_B;
            ActNoL = ACT_BLOW_L;
            ActNoR = ACT_BLOW_R;
            break;
        case 2:
            ActNoF = ACT_BLOW_LAUNCH;
            ActNoB = ACT_BLOW_LAUNCH;
            ActNoL = ACT_BLOW_LAUNCH;
            ActNoR = ACT_BLOW_LAUNCH;
            break;
        case 3:
            ActNoF = ACT_BLOW_SLAM;
            ActNoB = ACT_BLOW_SLAM_B;
            ActNoL = ACT_BLOW_SLAM;
            ActNoR = ACT_BLOW_SLAM;
            break;
        }
        if (isObjStatus(0x1800)) {
            if (reactionType == 3) {
                ActNoF = ACT_CRASH_SLAM;
                ActNoB = ACT_CRASH_SLAM;
                ActNoL = ACT_CRASH_SLAM;
                ActNoR = ACT_CRASH_SLAM;
            } else {
                ActNoF = ACT_CRASH_FALL;
                ActNoB = ACT_CRASH_FALL;
                ActNoL = ACT_CRASH_FALL;
                ActNoR = ACT_CRASH_FALL;
            }
        } else if (isObjStatus(0x2)) {
            switch (reactionType) {
            case 1:
                ActNoF = ACT_BLOW_AIR_F;
                ActNoB = ACT_BLOW_AIR_F;
                ActNoL = ACT_BLOW_AIR_F;
                ActNoR = ACT_BLOW_AIR_F;
                break;
            case 2:
                ActNoF = ACT_BLOW_AIR_LAUNCH;
                ActNoB = ACT_BLOW_AIR_LAUNCH;
                ActNoL = ACT_BLOW_AIR_LAUNCH;
                ActNoR = ACT_BLOW_AIR_LAUNCH;
                break;
            case 3:
                ActNoF = ACT_BLOW_AIR_SLAM;
                ActNoB = ACT_BLOW_AIR_SLAM;
                ActNoL = ACT_BLOW_AIR_SLAM;
                ActNoR = ACT_BLOW_AIR_SLAM;
                break;
            }
        }
    }
    if ((isBigEnemy() || isFloatEnemy()) && isObjStatus(0x200)) {
        return 0xffffffff;
    }
    ActNo = decideDamageReaction(pHitInfo, ActNoF, ActNoB, ActNoL, ActNoR, nObjCollision::REACTION_BLOW, reactionType);
    return ActNo;
}

void uEnemy::callbackReqOcdAction(cOcdInfo& OcdInfo, bool initFlag) {
    if (getActMgrPtr() == nullptr || getActionRequestPtr() == nullptr) {
        return;
    }
    if (isDead()) {
        return;
    }
    nAction::ACT_PRIO priority = nAction::PRIO_LOWEST;
    u32 actNo = 0xffffffff;
    if (!initFlag) {
        actNo = OcdInfo.getOcdActParam().getResetActionNo();
        priority = OcdInfo.getOcdActParam().getResetPrority();
        if (actNo == 0xffffffff) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
    } else if (isObjStatusOld(0x200)) {
        actNo = OcdInfo.getOcdActParam().getInitDownActNo();
        priority = OcdInfo.getOcdActParam().getInitDownActPrio();
        if (actNo == 0xffffffff) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
        if (!isBigEnemy()) {
            MtVector3 dir(mDmActParam.getDamageDir());
            decideDamageReactionOnlyFront(dir, actNo, true);
        }
    } else if (!isObjStatusOld(0x1)) {
        actNo = OcdInfo.getOcdActParam().getInitActionNo();
        priority = OcdInfo.getOcdActParam().getInitActPriority();
        if (actNo == 0xffffffff) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
        if (!isBigEnemy()) {
            MtVector3 dir(mDmActParam.getDamageDir());
            decideDamageReactionOnlyFront(dir, actNo, true);
        }
    } else {
        actNo = OcdInfo.getOcdActParam().getInitLandActNo();
        priority = OcdInfo.getOcdActParam().getInitLandActPrio();
        if (actNo == 0xffffffff) {
            return;
        }
        if (!getActMgrPtr()->checkPriority(priority, nullptr, false)) {
            return;
        }
        if (!isBigEnemy()) {
            MtVector3 dir(mDmActParam.getDamageDir());
            decideDamageReactionOnlyFront(dir, actNo, true);
        }
    }
    getActionRequestPtr()->setDamageAction(actNo);
}

void uEnemy::sync() {
    mIsShakeSign = false;
    mIsResetSign = false;
    this->uCharacter::sync();
}

void uEnemy::callbackCheck(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackCheck(pHitInfo);
    uDDOModel* t0 = pHitInfo->mpDfdModel;
    if (t0 != nullptr) {
        if (t0->isMaster()) {
            if (t0->mIsPlayer) {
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

bool uEnemy::isEnableQuake(cHitInfoAfter* pHitInfo) {
    if (this->uCharacter::isEnableQuake(pHitInfo)) {
        if (mGuardComponent.mpActMgr != nullptr) {
            if (mGuardComponent.mpActionRequest != nullptr) {
                if ((mObjStatus & 514ul) == 0) {
                    if ((mObjStatus & 0x200000000ul) != 0) {
                        if (mForceDmgActTimer > 0.0f) {
                        } else {
                            if (isHitLand()) {
                                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType) <= 11) {
                                    if (((21u >> (nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType & 31)) & 1u) != 0) {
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
                                if (((21u >> (nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType & 31)) & 1u) != 0) {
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

bool uEnemy::callbackDown(cHitInfoAfter* pHitInfo) {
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

u32 uEnemy::subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo) {
    // workaround
    enum {
        ACT_TO_DOWN_DAMAGE_U = 8230,
        ACT_TO_DOWN_DAMAGE_A = 8231,
        ACT_TO_DOWN_DAMAGE_R = 8232,
        ACT_TO_DOWN_DAMAGE_L = 8233,
        ACT_CRASH_FALL_TO_DOWN = 8297,
        ACT_FALL_TO_DOWN = 8299,
    };
    u32 ActNo = 0xffffffff;
    if (isBigEnemy() && isObjStatus(0x1800)) {
        ActNo = ACT_CRASH_FALL_TO_DOWN;
    } else if (isBigEnemy() && isObjStatus(0x2)) {
        if (isFlyEnemy()) {
            ActNo = ACT_CRASH_FALL_TO_DOWN;
        } else {
            ActNo = ACT_FALL_TO_DOWN;
        }
    } else if (is4LegEnemy()) {
        ActNo = ACT_TO_DOWN_DAMAGE_R;
        if (pHitInfo != nullptr) {
            ActNo = decideDamageReaction2DirLR(pHitInfo, ACT_TO_DOWN_DAMAGE_L, ACT_TO_DOWN_DAMAGE_R, true);
        }
    } else {
        ActNo = ACT_TO_DOWN_DAMAGE_A;
        if (pHitInfo != nullptr) {
            ActNo = decideDamageReaction2DirFB(pHitInfo, ACT_TO_DOWN_DAMAGE_A, ACT_TO_DOWN_DAMAGE_U, true);
        }
    }
    return ActNo;
}

void uEnemy::callbackChanceDown() {
    f64 hpMax = getHpMaxRoot();
    f64 rate = hpMax != 0.0 ? getHpRoot() / hpMax : 0.0;
    if (rate <= 0.4f) {
        setAdvantage(true);
    }
    if (isAbnormalConditionActive(nObjCondition::OCD_BAD_FAINT)) {
        recoverAbnormalCondition(nObjCondition::OCD_BAD_FAINT);
    }
    if (isAbnormalConditionActive(nObjCondition::OCD_BAD_SLEEP)) {
        recoverAbnormalCondition(nObjCondition::OCD_BAD_SLEEP);
    }
    rCharParamEnemy* prCharParamEnemy = getCharaParamEnemy();
    if (prCharParamEnemy == nullptr) {
        return;
    }
    cCharParamEnemy* pEnemyParam = prCharParamEnemy->getCharParamEnemy();
    if (pEnemyParam == nullptr) {
        return;
    }
    if (!pEnemyParam->mDownPerformanceOff) {
        rSoundRequest* pRes = static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn();
        if (pRes != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 503, this);
        }
    }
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

bool uEnemy::callbackShake(cHitInfoAfter* pHitInfo) {
    bool ret = uCharacter::callbackShake(pHitInfo);
    if (!ret) {
        return false;
    }
    if (getActMgrPtr() == nullptr || getActionRequestPtr() == nullptr) {
        return false;
    }
    if (!getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHAKE, pHitInfo, false)) {
        return false;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return false;
    }
    if (getHpDamageCtrlPtr() != nullptr && getHpDamageCtrlPtr()->isRequestDie()) {
        return false;
    }
    if (isObjStatus(static_cast<u64>(1) << 34)) {
        pHitInfo->mBlowShrinkDmInfo.setForceDownType(nObjCollision::FORCE_REACTION_COMPONENT);
    }
    u32 ActNo = actSelectDmgShake(pHitInfo);
    getActionRequestPtr()->setDamageAction(ActNo);
    getActionRequestPtr()->reqDamageAction();
    getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_BAD_SLEEP);
    cpHpDamageCtrl* pHpDamageCtrl = getHpDamageCtrlPtr();
    if (pHpDamageCtrl != nullptr) {
        if (isActiveDamageBounusFlag(nObjCollision::BONOUS_RAGE_SHRINK_BOUNUS_FLAG)) {
            pHpDamageCtrl->cancelShrinkBounusInfo(pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY_OTHER_DAMAGE);
            getOcdCtrlPtr()->reqOcdCure(nObjCondition::OCD_ENEMY_RAGE_SHRINK_AFTER_CHANCE);
        }
        pHpDamageCtrl->getRageShrinkInfo()->reset();
    }
    uHuman* pHm = sPlayerManager::getInstance()->getMyPlayer();
    if (pHm != nullptr) {
        switch (pHm->getJob()) {
        case nHuman::JOB_ID_01:
            nDDOUtility::requestOnTutorialFlg(54);
            break;
        case nHuman::JOB_ID_03:
            nDDOUtility::requestOnTutorialFlg(62);
            break;
        case nHuman::JOB_ID_04:
            nDDOUtility::requestOnTutorialFlg(72);
            break;
        case nHuman::JOB_ID_05:
            nDDOUtility::requestOnTutorialFlg(81);
            break;
        default:
            break;
        }
    }
    if (mpEnemyThink == nullptr) {
        return false;
    }
    mpEnemyThink->getcThink()->startMainThinkTbl();
    return true;
}

u32 uEnemy::subActSelectDmgShake(cHitInfoAfter* pHitInfo) {
    if (((mObjStatus >> 8) & 24ul) == 0) {
        if ((mObjStatus & 2ul) != 0) {
            if (static_cast<unsigned int>(mEnemyResID) <= 385) {
                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
                    if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) != 0) {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                            return (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) == 0) ? 8301u : 8207u;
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

__attribute__((weak)) void uEnemy::callbackRegionBreak(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::callbackRegionBreak")
    /* stub */
}

void uEnemy::callbackRegionBreakSlave(u32 regionNo) {
    callbackRegionBreakMasterSlave(regionNo);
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

void uEnemy::callbackChangeErosionCurrentLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel) {
    if (getStatusChangePtr() == nullptr) {
        return;
    }
    getStatusChangePtr()->callbackChangeStatus(nStatusEnemy::TYPE_EROSION_LINPUN_LEVEL, static_cast<u32>(level), 0u, 0.0f, 0.0f);
}

void uEnemy::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel) {
    cpStatusChange* pStatusChange = getStatusChangePtr();
    if (pStatusChange != nullptr) {
        pStatusChange->callbackChangeStatus(nStatusEnemy::TYPE_EROSION_REAL_LEVEL, static_cast<u32>(level), 0u, 0.0f, 0.0f);
    }
    cContextInstance* t0 = getContextInst();
    if (t0 == nullptr) {
        return;
    }
    if (!this->uDDOModel::mIsEnemy) {
        return;
    }
    cContextInstEm* pContextInstEm = static_cast<cContextInstEm*>(t0);
    if (pContextInstEm->mFirstErosionAction) {
        return;
    }
    if (static_cast<int>(oldLevel) < static_cast<int>(level)) {
        pContextInstEm->mFirstErosionAction = true;
    }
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

void uEnemy::callbackCreateNode(cHitNode* pHitNode) {
    this->uDDOModel::callbackCreateNode(pHitNode);
    if (pHitNode == nullptr) {
        return;
    }
    callbackCreateNodeEva(pHitNode);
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

void uEnemy::callbackDie(cUnitDieInfo& dieInfo) {
    // workaround
    enum {
        ACT_RETURN_TERRITORY_WARP = 62,
    };
    // workaround
    enum {
        ACT_GUARD_COUNTER = 4156,
    };
    // workaround
    enum {
        ACT_GUARD_HIT = 8261,
        ACT_GUARD_BREAK = 8262,
        ACT_DEAD_U = 8247,
        ACT_DEAD_A = 8248,
        ACT_DEAD_L = 8250,
        ACT_DEAD_R = 8249,
        ACT_CRASH_FALL = 8224,
        ACT_DEAD_COLLAPSE = 8246,
        ACT_BLOW_TO_SHRINK_AIR_BLOW_S_FOR_FLOAT = 8293,
        ACT_BLOW_TO_SHRINK_AIR_BLOW_S = 8269,
    };
    for (u32 i = 0; i < 75; i++) {
        u32 OcdUID = sObjCondition::getInstance()->getOcdUID(i);
        if (isAbnormalConditionActive(OcdUID)) {
            getOcdCtrlPtr()->reqOcdCure(OcdUID);
        }
    }
    if (getLayoutPtr() != nullptr) {
        getLayoutPtr()->callbackDie();
    }
    if (getActMgrPtr() != nullptr) {
        if (!getActMgrPtr()->checkPriority(nAction::PRIO_DIE_NORMAL, nullptr, false)) {
            return;
        }
    }
    if (getActionRequestPtr() == nullptr) {
        return;
    }
    bool isUseDamageAction = false;
    switch (getActionRequestPtr()->getDamageAction()) {
    case 0xffffffff:
    case ACT_RETURN_TERRITORY_WARP:
    case ACT_GUARD_COUNTER:
    case ACT_GUARD_HIT:
    case ACT_GUARD_BREAK:
        isUseDamageAction = true;
        break;
    default:
        break;
    }
    if (isUseDamageAction) {
        if (isObjStatus(512)) {
            u32 ActNo = 0xffffffff;
            switch (getDownDir()) {
            case nEnemy::DOWN_DIR_UTSUBUSE:
                ActNo = ACT_DEAD_U;
                break;
            case nEnemy::DOWN_DIR_AOMUKE:
                ActNo = ACT_DEAD_A;
                break;
            case nEnemy::DOWN_DIR_LEFT:
                ActNo = ACT_DEAD_L;
                break;
            case nEnemy::DOWN_DIR_RIGHT:
                ActNo = ACT_DEAD_R;
                break;
            default:
                if (is4LegEnemy()) {
                    if (isEnemyGroup(nEnemy::EM_GRP_WOLF)) {
                        ActNo = ACT_DEAD_U;
                    } else {
                        ActNo = ACT_DEAD_R;
                    }
                } else {
                    ActNo = ACT_DEAD_U;
                }
                break;
            }
            getActionRequestPtr()->setDamageAction(ActNo);
        } else if (isObjStatus(6144)) {
            getActionRequestPtr()->setDamageAction(ACT_CRASH_FALL);
        } else if (isObjStatus(2)) {
            u32 ActNo;
            if (isBigEnemy() || isAnimal()) {
                ActNo = ACT_DEAD_COLLAPSE;
                if (getEnemyID() == 0x10820 || getEnemyID() == 0x10821) {
                    ActNo = 0x4002;
                }
            } else {
                if (nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].classType == nEnemy::EM_CLASS_FLOAT) {
                    ActNo = ACT_BLOW_TO_SHRINK_AIR_BLOW_S_FOR_FLOAT;
                } else {
                    ActNo = ACT_BLOW_TO_SHRINK_AIR_BLOW_S;
                }
            }
            getActionRequestPtr()->setDamageAction(ActNo);
        } else {
            getActionRequestPtr()->setDamageAction(ACT_DEAD_COLLAPSE);
        }
    }
    getActionRequestPtr()->reqDamageAction();
}

bool uEnemy::isEnemyGroup(nEnemy::ENEMY_GROUP grp) {
    return nEnemy::isEnemyGroup(grp, mEnemyResID);
}

u32 uEnemy::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    attr = uCharacter::replaceCollisionAttr(attr, pCollNode);
    if (isReturnTerritoryFlag()) {
        attr &= ~1u;
    }
    if (getEnemyWaitting()) {
        attr &= 0xfffff7b2;
    }
    if (mObjStatus & 0x20000) {
        attr &= ~1u;
    }
    return attr;
}

void uEnemy::setLv(u32 Lv) {
    cContextInterface::setLv(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<s32>(Lv));
}

void uEnemy::makeDamageStatusAdj(cHitInfoAfter* pHitInfo) {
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

void uEnemy::makeBlowShrinkDefenceInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    
    const cChildRegionStatus* pRegion = pHitInfo->mCommonInfo.mpChildRegion;
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pRegion == nullptr || pAttackParam == nullptr) {
        return;
    }
    
    if (mpCorePointCtrl != nullptr) {
        if (pAttackParam->mAttackID != 8) {
            u32 regionNo = pRegion->mNo;
            if (mpCorePointCtrl->isCorePointActive(regionNo, nRegionStatus::CORE_POINT_TYPE_CORE_POINT)) {
                if (isSwitchShakeToDown()) {
                    f32 adj = sObjCollision::getInstance()->getSystemParam(sObjCollision::CORE_POINT_SWITCH_DOWN_ADJ);
                    pHitInfo->mBlowShrinkDmInfo.addDownDefenceAdj(nObjCollision::DOWN_DEFENCE_ADJ_STATUS, adj);
                    if (getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SLEEP_CHANCE_TIME)) {
                        pHitInfo->mBlowShrinkDmInfo.addDownDefenceAdj(
                            nObjCollision::DOWN_DEFENCE_ADJ_STATUS,
                            sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_CORE));
                    }
                } else {
                    f32 adj = sObjCollision::getInstance()->getSystemParam(sObjCollision::CORE_POINT_SHAKE_ADJ);
                    pHitInfo->mBlowShrinkDmInfo.addShakeDefenceAdj(nObjCollision::SHAKE_DEFENCE_ADJ_STATUS, adj);
                    if (getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SLEEP_CHANCE_TIME)) {
                        pHitInfo->mBlowShrinkDmInfo.addShakeDefenceAdj(
                            nObjCollision::SHAKE_DEFENCE_ADJ_STATUS,
                            sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_CORE));
                    }
                }
            }
        } else {
            if (getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SLEEP_CHANCE_TIME)) {
                if (isSwitchShakeToDown()) {
                    f32 adj = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_SHAKE);
                    pHitInfo->mBlowShrinkDmInfo.addDownDefenceAdj(nObjCollision::DOWN_DEFENCE_ADJ_STATUS, adj);
                } else {
                    f32 adj = sObjCollision::getInstance()->getSystemParam(sObjCollision::SLEEP_CHANCE_STAMINA_SHAKE);
                    pHitInfo->mBlowShrinkDmInfo.addShakeDefenceAdj(nObjCollision::SHAKE_DEFENCE_ADJ_STATUS, adj);
                }
            }
        }
    }
    
    if (getOcdCtrlPtr() != nullptr) {
        cHpDamageInfo& damageInfo = pHitInfo->mHpDamageInfo;
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_GOOD_PHYS_DEF)) {
            damageInfo.addDamageDefenceAdj(
                nObjCollision::HP_DAMAGE_DEFENCE_ADJ_PHYS,
                getOcdCtrlPtr()->getOcdFreeParam(nObjCondition::OCD_GOOD_PHYS_DEF, 0));
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_PHYS_DEF)) {
            damageInfo.addDamageDefenceAdj(
                nObjCollision::HP_DAMAGE_DEFENCE_ADJ_PHYS,
                getOcdCtrlPtr()->getOcdFreeParam(nObjCondition::OCD_BAD_PHYS_DEF, 0));
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_GOOD_MGC_DEF)) {
            damageInfo.addDamageDefenceAdj(
                nObjCollision::HP_DAMAGE_DEFENCE_ADJ_MAGIC,
                getOcdCtrlPtr()->getOcdFreeParam(nObjCondition::OCD_GOOD_MGC_DEF, 0));
        }
        if (getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_MGC_DEF)) {
            damageInfo.addDamageDefenceAdj(
                nObjCollision::HP_DAMAGE_DEFENCE_ADJ_MAGIC,
                getOcdCtrlPtr()->getOcdFreeParam(nObjCondition::OCD_BAD_MGC_DEF, 0));
        }
    }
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

void uEnemy::makeGuardAttackInfo(cHitInfo* pHitInfo) {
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

void uEnemy::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeOcdAttackInfo(pHitInfo);
    makeOcdAttackInfoCom(pHitInfo);
}

void uEnemy::makeOcdAttackInfoCom(cHitInfoAfter* pHitInfo) {
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    cOcdDamageInfo& ocdDamageInfo = pHitInfo->mOcdDamageInfo;
    bool isUseEnchant = true;
    if ((pAttackParam->mFlag3 & 0x20) != 0) {
        isUseEnchant = false;
    }
    if ((nEnemy::emBaseInfoTbl[static_cast<u32>(mEnemyResID)].enemyFlag & nEnemy::EM_FLAG_USE_ENCHANT_ADV) == 0) {
        isUseEnchant = false;
    }
    nDDOGame::ELEMENT_TYPE elementType = nDDOGame::ELEMENT_TYPE_NONE;
    cOcdDamageInfo::ELEMENT_FINAL_TYPE finalType = cOcdDamageInfo::FINAL_ELEMENT_NONE;
    if (isUseEnchant) {
        for (u32 i = 0; i < nDDOGame::ELEMENT_TYPE_ELEMENT_NUM; i++) {
            u32 OcdUID = ((nObjCondition::OCD_BANK_ENCHANT << nObjCondition::OCD_BANK_SHIFT) | i) + 1u;
            if (getOcdCtrlPtr()->isOcdActive(OcdUID)) {
                ocdDamageInfo.mEnchantOcdType = sObjCondition::getInstance()->convertOcdToElement(OcdUID);
                break;
            }
        }
        if (ocdDamageInfo.mEnchantOcdType != nDDOGame::ELEMENT_TYPE_NONE) {
            elementType = ocdDamageInfo.mEnchantOcdType;
            finalType = cOcdDamageInfo::FINAL_ELEMENT_ENCHANT;
        }
        ocdDamageInfo.mEnchantResultType = elementType;
    }
    if (pAttackParam->mElementType2 >= nDDOGame::ELEMENT_TYPE_START_ELEMENT) {
        elementType = static_cast<nDDOGame::ELEMENT_TYPE>(pAttackParam->mElementType2);
        finalType = cOcdDamageInfo::FINAL_ELEMENT_ATTACK_PATAM;
    }
    ocdDamageInfo.mElementResultType = elementType;
    ocdDamageInfo.setElementFinalType(finalType);
    if (elementType == nDDOGame::ELEMENT_TYPE_NONE && pAttackParam->mIsPhysAttackOnly) {
        ocdDamageInfo.mIsElementNone = true;
    }
    cOcdDamageInfo::stDamageData* pData = ocdDamageInfo.getOcdDataEnchantTarget(ocdDamageInfo.mEnchantOcdType);
    if (pData != nullptr) {
        const cContextInterface& context = mContextInterface;
        pData->mEnchantAttack = context.getAilmentDamage();
    }
    if (finalType == cOcdDamageInfo::FINAL_ELEMENT_ATTACK_PATAM) {
        if (ocdDamageInfo.mEnchantOcdType != nDDOGame::ELEMENT_TYPE_NONE) {
            pHitInfo->mHpDamageInfo.mEnchantRate = mContextInterface.getEnchantRate();
        }
    } else if (finalType == cOcdDamageInfo::FINAL_ELEMENT_ENCHANT) {
        pHitInfo->mHpDamageInfo.mEnchantRate = mContextInterface.getEnchantRate();
    }
    for (u32 i = nDDOGame::ELEMENT_TYPE_INIT; i < nDDOGame::ELEMENT_TYPE_NUM; i++) {
        if (static_cast<nDDOGame::ELEMENT_TYPE>(i) == ocdDamageInfo.mEnchantResultType) {
            continue;
        }
        cOcdDamageInfo::stDamageData* pData = ocdDamageInfo.getOcdDataEnchantTarget(static_cast<nDDOGame::ELEMENT_TYPE>(i));
        if (pData != nullptr) {
            pData->mWepAttack = 0.0f;
        }
    }
}

void uEnemy::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uCharacter::makeOcdAttackInfoShl(pHitInfo);
    makeOcdAttackInfoCom(pHitInfo);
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

void uEnemy::makeHitSeInfo_Attack(cDamageSeInfo* pSeInfo) {
    if (pSeInfo == nullptr) {
        return;
    }
    pSeInfo->mEnemyWeaponType = cContextInterface::getWeaponTypeSe(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter);
}

nEnemy::ENEMY_BODY_SIZE uEnemy::getBodySize() {
    return static_cast<nEnemy::ENEMY_BODY_SIZE>(cContextInterface::getBodySize(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter));
}

bool uEnemy::isHangedEnemy() const {
    if (static_cast<unsigned int>(mEnemyResID) > 385) {
        return false;
    } else {
        return nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].hangType == nEnemy::HANG_TYPE_CLIMBED;
    }
}

bool uEnemy::isCategoryActive(nEnemy::ENEMY_CATEGORY category) const {
    return sEnemyManager::getInstance()->isCategoryActive(category, mEnemyID);
}

u32 uEnemy::getThinkMode() {
    if (!mIsWaitting) {
        return mThinkMode;
    } else {
        return 0;
    }
}

bool uEnemy::callbackMotRateCheck(uModel::Motion* pMotion) {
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

bool uEnemy::checkCalc(const cAttackParam* pAtkParam) {
    if (pAtkParam->mAttackID == 5) {
        if (!sEnemyManager::getInstance()->isCategoryActive(nEnemy::EM_CATEGORY_ZOMBIE, mEnemyID)) {
            if (!sEnemyManager::getInstance()->isCategoryActive(nEnemy::EM_CATEGORY_GHOST, mEnemyID) && !sEnemyManager::getInstance()->isCategoryActive(nEnemy::EM_CATEGORY_SKELETON, mEnemyID)) {
                return true;
            }
        }
    }
    return false;
}

void uEnemy::callSwayedSuccessSe() {
    if ((mObjStatusOld & 0x20000ul) == 0) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 502u, static_cast<MtObject*>(this));
    }
}

void uEnemy::setTouch(uDDOModel* pReqOwner, bool isTouchSave) {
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

void uEnemy::setLODData() {
    sEnemyManager::getInstance()->setLODDist(static_cast<uBaseModel*>(this));
}

void uEnemy::callbackMoveFreeze_On() {
    uCharacter::callbackMoveFreeze_On();
    if (mpRotateCtrl != nullptr) {
        mpRotateCtrl->setFinalDir(MtVector3(getWorldMatrix(-1).m[2]), -1.0f);
        setQuat(getFinalQuat());
    }
    if (mpIKCtrl != nullptr) {
        mpIKCtrl->setActive(false);
    }
    if (mpHeadCtrl != nullptr) {
        mpHeadCtrl->setActive(false);
    }
    if (mpTinyChain != nullptr) {
        mpTinyChain->setActive(false);
    }
    if (mpSoftBody != nullptr) {
        mpSoftBody->setPause(true);
    }
    if (getStatusChangePtr() != nullptr) {
        getStatusChangePtr()->callbackChangeStatusEx(nStatusEnemy::TYPE_EX_MOVE_FREEZE_ON, nStatusEnemy::STATUS_CHANGE_REASON_MOVE, 0, 0, 0.0f, 0.0f);
    }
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

void uEnemy::setDefNPCMotAct(u32 noHokan) {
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

void uEnemy::setTalkMotAct(s16 talkMotNo) {
    if (getCtrl() == nullptr) {
        return;
    }
    if (getCtrl()->mCtrlType != 16) {
        return;
    }
    cpComponent* pRootCp = mComponentMgr.getRootComponent();
    if (pRootCp == nullptr) {
        return;
    }
    cpActionRequest* pActReqCp = static_cast<cpActionRequest*>(pRootCp->find(cpActionRequest::DTI, true, true));
    if (pActReqCp == nullptr) {
        return;
    }
    pActReqCp->mRequestActionReq = 92;
    pActReqCp->mIsArgument = true;
    pActReqCp->mUparam0 = 6;
    pActReqCp->mUparam1 = talkMotNo;
    pActReqCp->mUparam2 = 0;
    pActReqCp->mUparam3 = 0;
    pActReqCp->mFparam0 = 0.0f;
    pActReqCp->mFparam1 = 0.0f;
    pActReqCp->mFparam2 = 0.0f;
    pActReqCp->mFparam3 = 0.0f;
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

void uEnemy::requesutPartsAllOff() {
    mIsReqPartsAllOff = true;
}

f32 uEnemy::getEnemyGuiDispRate() const {
    const cCharParamEnemy* pParam = getCharaParamEnemyObj();
    if (pParam != nullptr) {
        return pParam->mScaleDispGui;
    }
    return 1.0f;
}

nEnemy::ENEMY_MODE uEnemy::getEnemyMode() const {
    if (getCtrl() != nullptr) {
        return static_cast<nEnemy::ENEMY_MODE>(getCtrl()->isNpc());
    } else {
        return nEnemy::ENEMY_MODE_NORMAL;
    }
}

bool uEnemy::isErosionEnemy() const {
    return mpErosionEnemy != nullptr;
}

bool uEnemy::isErosionSuperEnemy() const {
    if (mpErosionEnemy != nullptr) {
        return mpErosionEnemy->isErosionEnemySuper();
    } else {
        return false;
    }
}

bool uEnemy::isErosionInitZero() const {
    if (((nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].enemyFlag >> 8) & 2u) == 0) {
        return static_cast<bool>((nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].enemyFlag & 4u) >> 2);
    } else {
        return true;
    }
}

bool uEnemy::isRageShrinkInvisible() const {
    if ((getInvincibleCtrlPtr() != nullptr) && getInvincibleCtrlPtr()->isDamageAttrActive(96u)) {
        return true;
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

bool uEnemy::isActiveShakeChanceTime() const {
    if (!isActiveRageShrink()) {
        return false;
    }
    bool isExist = false;
    for (u32 i = 0; i < nObjCollision::SHAKE_CHANCE_TYPE_NUM; i++) {
        if (mShakeChanceInfo[i].mIsActive) {
            isExist = true;
            break;
        }
    }
    return isExist;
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

bool uEnemy::isEnemyFreeEnchant() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)]) + 12)) & 32) >> 5);
}

f32 uEnemy::getJob05ProvokeExtendDist() const {
    switch (getEnemyID()) {
    case 0x15720:
    case 0x15721:
    case 0x22000:
    case 0x70950:
    case 0x80400:
    case 0x80600:
        return sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_TARASUK_JOB05_PROVOKE_EX_DIST);
    }
    return 0.0f;
}

const MtDTI& uEnemy::getDTI() const {
    return uEnemy::DTI;
}

u32 uEnemy::getEnemyID() const {
    return mEnemyID;
}

void uEnemy::setThinkMode(u32 thinkmode) {
    mThinkMode = thinkmode;
}

cEvaluationName::cEvaluation* uEnemy::getEvaluation() {
    return &mcEvaluation;
}

bool uEnemy::checkRegionStatusOriginal1() const {
    return false;
}

bool uEnemy::checkRegionStatusOriginal2() const {
    return false;
}

