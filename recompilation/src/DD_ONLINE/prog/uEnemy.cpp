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

namespace nEnemy { extern cOcdInfo BigEnemyEnemyList[3]; }
namespace nEnemy { extern cOcdInfo EnemyBadStatusList[31]; }
namespace nEnemy { extern cOcdInfo EnemyGoodStatusList[27]; }
namespace nEnemy { extern cOcdInfo EnemyOcdEnchantList[5]; }
namespace nEnemy { extern cOcdInfo BigEnemyBadStatusList[31]; }
namespace nEnemy { extern cOcdInfo FlyEnemyBadStatusList[31]; }
namespace nEnemy { extern cOcdInfo BigEnemyGoodStatusList[27]; }
namespace nEnemy { extern cOcdInfo ErosionEnemyOrgOcdList[3]; }
namespace nEnemy { extern cOcdInfo FlyEnemyGoodStatusList[27]; }
namespace nEnemy { extern cOcdInfo FloatEnemyBadStatusList[31]; }
namespace nEnemy { extern cOcdInfo FloatEnemyGoodStatusList[27]; }
namespace nEnemy { extern cOcdInfo FlyBigEnemyBadStatusList[31]; }
namespace nEnemy { extern cOcdInfo FlyBigEnemyGoodStatusList[27]; }

const MtDTI& uEnemy::getDTI() const {
    return uEnemy::DTI;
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

void uEnemy::registDelegate() {
    this->uDDOModel::registDelegate();
    if (getCpTinyChain() == nullptr) {
        return;
    }
    this->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(getCpTinyChain()), &::cpTinyChain::updateActiveSequence, "");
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

__attribute__((weak)) void uEnemy::updateHeadCtrl() {
    DDON_STUB("uEnemy::updateHeadCtrl")
    /* stub */
}

void uEnemy::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ターゲットタイプ", &mTargetType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UIが大きいか", &mIsBigUI, 0u, 0u);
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

void uEnemy::callbackAttack(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackAttack(pHitInfo);
    callbackAttackEva(pHitInfo);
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

u32 uEnemy::subActSelectShrinkActNo(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam != nullptr) {
        const u8 t0 = pAttackParam->mShrinkType2;
        if (((mObjStatus >> 8) & 2ul) != 0) {
            if (pHitInfo->checkAttackParamFlag(512ul)) {
                if (((mObjStatus >> 8) & 24ul) != 0) {
                    if (pAttackParam->mShrinkType2 != 2) {
                        return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                    } else {
                        return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                    }
                } else {
                    if ((mObjStatus & 2ul) != 0) {
                        if (static_cast<unsigned int>(mEnemyResID) <= 385) {
                            if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
                                if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) == 0) {
                                    if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) <= 4) {
                                        if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) & 31)) & 1u) != 0) {
                                            if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                                                if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) != 0) {
                                                    if (pAttackParam->mShrinkType2 != 2) {
                                                        return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                                                    } else {
                                                        return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                                                    }
                                                } else {
                                                    return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                                }
                                            } else {
                                                return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                            }
                                        } else {
                                            if (pAttackParam->mShrinkType2 != 2) {
                                                return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                            } else {
                                                return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                            }
                                        }
                                    } else {
                                        if (pAttackParam->mShrinkType2 != 2) {
                                            return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                        } else {
                                            return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    }
                                } else {
                                    if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                                        if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) != 0) {
                                            if (pAttackParam->mShrinkType2 != 2) {
                                                return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                                            } else {
                                                return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                                            }
                                        } else {
                                            return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    } else {
                                        return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                    }
                                }
                            } else {
                                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) <= 4) {
                                    if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) & 31)) & 1u) != 0) {
                                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                                            if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) != 0) {
                                                if (pAttackParam->mShrinkType2 != 2) {
                                                    return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                                                } else {
                                                    return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                                                }
                                            } else {
                                                return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                            }
                                        } else {
                                            return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    } else {
                                        if (pAttackParam->mShrinkType2 != 2) {
                                            return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                        } else {
                                            return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    }
                                } else {
                                    if (pAttackParam->mShrinkType2 != 2) {
                                        return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                    } else {
                                        return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                    }
                                }
                            }
                        } else {
                            if (pAttackParam->mShrinkType2 != 2) {
                                return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                            } else {
                                return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                            }
                        }
                    } else {
                        return decideDamageReaction(pHitInfo, static_cast<u32>((t0 == 2) ? 8196 : 8192), static_cast<u32>((t0 == 2) ? 8197 : 8193), 8195u, 8194u, nObjCollision::REACTION_SHRINK, t0);
                    }
                }
            } else {
                if (static_cast<unsigned int>(mEnemyResID) <= 385) {
                    if ((static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) && (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) != 0)) {
                        if (mpShakeCtrl != nullptr) {
                            if (!isMoveFreeze()) {
                                mpShakeCtrl->shake(pHitInfo, false, 0);
                            }
                        }
                        return 0xFFFFFFFF;
                    }
                }
                if (static_cast<unsigned int>(mDownDir - 2) <= 2) {
                    return [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 8239; case 1u: return 8241; case 2u: return 8240; default: return 8239; } }(static_cast<unsigned int>(mDownDir - 2));
                } else {
                    return 8238;
                }
            }
        } else {
            if (((mObjStatus >> 8) & 24ul) != 0) {
                if (pAttackParam->mShrinkType2 != 2) {
                    return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                } else {
                    return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                }
            } else {
                if ((mObjStatus & 2ul) != 0) {
                    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
                            if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) == 0) {
                                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) <= 4) {
                                    if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) & 31)) & 1u) != 0) {
                                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                                            if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) != 0) {
                                                if (pAttackParam->mShrinkType2 != 2) {
                                                    return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                                                } else {
                                                    return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                                                }
                                            } else {
                                                return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                            }
                                        } else {
                                            return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    } else {
                                        if (pAttackParam->mShrinkType2 != 2) {
                                            return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                        } else {
                                            return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    }
                                } else {
                                    if (pAttackParam->mShrinkType2 != 2) {
                                        return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                    } else {
                                        return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                    }
                                }
                            } else {
                                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                                    if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) != 0) {
                                        if (pAttackParam->mShrinkType2 != 2) {
                                            return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                                        } else {
                                            return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    } else {
                                        return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                    }
                                } else {
                                    return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                }
                            }
                        } else {
                            if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) <= 4) {
                                if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 8) & 31)) & 1u) != 0) {
                                    if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                                        if (((19u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) & 31)) & 1u) != 0) {
                                            if (pAttackParam->mShrinkType2 != 2) {
                                                return decideDamageReaction(pHitInfo, 8198u, 8198u, 8198u, 8198u, nObjCollision::REACTION_SHRINK, t0);
                                            } else {
                                                return decideDamageReaction(pHitInfo, 8199u, 8199u, 8199u, 8199u, nObjCollision::REACTION_SHRINK, t0);
                                            }
                                        } else {
                                            return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                        }
                                    } else {
                                        return decideDamageReaction(pHitInfo, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, nObjCollision::REACTION_SHRINK, t0);
                                    }
                                } else {
                                    if (pAttackParam->mShrinkType2 != 2) {
                                        return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                    } else {
                                        return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                    }
                                }
                            } else {
                                if (pAttackParam->mShrinkType2 != 2) {
                                    return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                                } else {
                                    return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                                }
                            }
                        }
                    } else {
                        if (pAttackParam->mShrinkType2 != 2) {
                            return decideDamageReaction(pHitInfo, 8200u, 8200u, 8200u, 8200u, nObjCollision::REACTION_SHRINK, t0);
                        } else {
                            return decideDamageReaction(pHitInfo, 8201u, 8201u, 8201u, 8201u, nObjCollision::REACTION_SHRINK, t0);
                        }
                    }
                } else {
                    return decideDamageReaction(pHitInfo, static_cast<u32>((t0 == 2) ? 8196 : 8192), static_cast<u32>((t0 == 2) ? 8197 : 8193), 8195u, 8194u, nObjCollision::REACTION_SHRINK, t0);
                }
            }
        }
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) u32 uEnemy::subActSelectBlowActNo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uEnemy::subActSelectBlowActNo")
    return {};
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

u32 uEnemy::subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mEnemyResID) <= 385) {
        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
            if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) != 0) {
                if ((mObjStatus & 6144ul) == 0) {
                    if ((mObjStatus & 2ul) != 0) {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 2) <= 4) {
                            return (((19u >> (static_cast<unsigned char>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType + 254) & 31)) & 1u) * 2u) ^ 8299u;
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
    if (static_cast<unsigned int>(mEnemyResID) > 385) {
        return false;
    } else {
        return static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 4) <= 2;
    }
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

f32 uEnemy::getEnemyGuiDispRate() const {
    const cCharParamEnemy* pParam = getCharaParamEnemyObj();
    if (pParam != nullptr) {
        return pParam->mScaleDispGui;
    }
    return 1.0f;
}

cCharParamEnemy* uEnemy::getCharaParamEnemyObj() const {
    if (mpCharParamEnemy != nullptr) {
        return mpCharParamEnemy->getCharParamEnemy();
    } else {
        return nullptr;
    }
}

void uEnemy::registOcdList(bool initSet) {
    // Approximate from the ELF
    nEnemy::ENEMY_ID v0_0 = mEnemyResID;
    if (static_cast<unsigned int>(v0_0) <= 385) {
        cpOcdCtrl* v1_1 = getOcdCtrlPtr();
        if (v1_1 != nullptr) {
            cOcdInfo* v2_2;
            cpOcdCtrl* v2_4;
            switch (nEnemy::emBaseInfoTbl[v0_0].classType) {
                case nEnemy::EM_CLASS_2LEG:
                {
                    v1_1->setOcdList(0u, nEnemy::EnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::EnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_2LEGL:
                {
                    v1_1->setOcdList(0u, nEnemy::BigEnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::BigEnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_2LEG_FLYS:
                {
                    v1_1->setOcdList(0u, nEnemy::FlyEnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::FlyEnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_2LEG_FLYL:
                {
                    v1_1->setOcdList(0u, nEnemy::FlyBigEnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::FlyBigEnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_4LEG:
                {
                    v1_1->setOcdList(0u, nEnemy::EnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::EnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_4LEGL:
                {
                    v1_1->setOcdList(0u, nEnemy::BigEnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::BigEnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_4LEG_FLYL:
                {
                    v1_1->setOcdList(0u, nEnemy::FlyBigEnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::FlyBigEnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_FLOAT:
                {
                    v1_1->setOcdList(0u, nEnemy::FloatEnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::FloatEnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_PEACE:
                {
                    v1_1->setOcdList(0u, nEnemy::EnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::EnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_WEAK:
                {
                    v1_1->setOcdList(0u, nEnemy::EnemyGoodStatusList, 27u);
                    v2_2 = nEnemy::EnemyBadStatusList;
                    v2_4 = getOcdCtrlPtr();
                    break;
                }
                case nEnemy::EM_CLASS_OM:
                {
                    v1_1->setOcdList(0u, nEnemy::EnemyGoodStatusList, 27u);
                    if (static_cast<unsigned int>(mEnemyResID) > 385) {
                        goto region_8f281a;
                    } else {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) > 5) {
                            goto region_8f281a;
                        } else {
                            if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) == 0) {
                                goto region_8f281a;
                            } else {
                                getOcdCtrlPtr()->setOcdList(4u, nEnemy::BigEnemyEnemyList, 3u);
                                goto region_8f281a;
                            }
                        }
                    }
                    break;
                }
                default:
                {
                    if (static_cast<unsigned int>(mEnemyResID) > 385) {
                        goto region_8f281a;
                    } else {
                        if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) > 5) {
                            goto region_8f281a;
                        } else {
                            if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) == 0) {
                                goto region_8f281a;
                            } else {
                                getOcdCtrlPtr()->setOcdList(4u, nEnemy::BigEnemyEnemyList, 3u);
                                goto region_8f281a;
                            }
                        }
                    }
                    break;
                }
            }
            v2_4->setOcdList(1u, v2_2, 31u);
            if (static_cast<unsigned int>(mEnemyResID) <= 385) {
                if (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) <= 5) {
                    if (((53u >> (static_cast<unsigned int>(nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].classType - 1) & 31)) & 1u) != 0) {
                        getOcdCtrlPtr()->setOcdList(4u, nEnemy::BigEnemyEnemyList, 3u);
                    }
                }
            }
            region_8f281a:;
            if (mpErosionEnemy != nullptr) {
                if (mpErosionEnemy->isErosionEnemy()) {
                    getOcdCtrlPtr()->setOcdList(4u, nEnemy::ErosionEnemyOrgOcdList, 3u);
                }
            }
            if ((nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)].enemyFlag & 32u) != 0) {
                getOcdCtrlPtr()->setOcdList(2u, nEnemy::EnemyOcdEnchantList, 5u);
                return;
            }
        }
    }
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

void uEnemy::callSwayedSuccessSe() {
    if ((mObjStatusOld & 0x20000ul) == 0) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 502u, static_cast<MtObject*>(this));
    }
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

void uEnemy::setLODData() {
    sEnemyManager::getInstance()->setLODDist(static_cast<uBaseModel*>(this));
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

bool uEnemy::isEnemyFreeEnchant() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&nEnemy::emBaseInfoTbl[static_cast<unsigned int>(mEnemyResID)]) + 12)) & 32) >> 5);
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

