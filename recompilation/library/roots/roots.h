// The roots' headers and their records' field lists, generated from
// the load report the library was made from.
#pragma once

#include "XFramework/cResource.h"
#include "XFramework/rGUIMessage.h"
#include "XFramework/rAIFSM.h"
#include "DD_ONLINE/prog/rAIPawnActNoSwitch.h"
#include "DD_ONLINE/prog/rAIPawnAutoWordTbl.h"
#include "DD_ONLINE/prog/rAIPawnEmParam.h"
#include "DD_ONLINE/prog/rAIPawnOrder.h"
#include "DD_ONLINE/prog/rAIPawnSkillParam.h"
#include "DD_ONLINE/prog/rAISensor.h"
#include "DD_ONLINE/prog/rAcquirement.h"
#include "DD_ONLINE/prog/rAbilityList.h"
#include "DD_ONLINE/prog/rAchievement.h"
#include "DD_ONLINE/prog/sLightExt.h"
#include "DD_ONLINE/prog/rCalcDamage.h"
#include "DD_ONLINE/prog/rAdjustParam.h"
#include "DD_ONLINE/prog/rAnimalData.h"
#include "XFramework/rArchive.h"
#include "DD_ONLINE/prog/rArchiveListArray.h"
#include "DD_ONLINE/prog/rAreaInfo.h"
#include "DD_ONLINE/prog/rAreaInfoJointArea.h"
#include "DD_ONLINE/prog/rAreaInfoStage.h"
#include "DD_ONLINE/prog/rAreaMasterSpotData.h"
#include "DD_ONLINE/prog/rAttackParam.h"
#include "DD_ONLINE/prog/rBakeJoint.h"
#include "DD_ONLINE/prog/rBitTable.h"
#include "DD_ONLINE/prog/rBowActParamList.h"
#include "DD_ONLINE/prog/rBrowserFont.h"
#include "XFramework/rCameraList.h"
#include "DD_ONLINE/prog/rCameraParamList.h"
#include "DD_ONLINE/prog/rCameraQuakeList.h"
#include "DD_ONLINE/prog/rCatchInfoParam.h"
#include "DD_ONLINE/prog/rCaughtDamageRateRefTbl.h"
#include "DD_ONLINE/prog/rCaughtDamageRateTbl.h"
#include "DD_ONLINE/prog/rCaughtInfoParam.h"
#include "DD_ONLINE/prog/rCharParamEnemy.h"
#include "DD_ONLINE/prog/rCharacterEdit.h"
#include "DD_ONLINE/prog/rCharacterEditCameraParam.h"
#include "DD_ONLINE/prog/rCharacterEditColorDef.h"
#include "DD_ONLINE/prog/rCharacterEditModelPalette.h"
#include "DD_ONLINE/prog/rCharacterEditMuscle.h"
#include "DD_ONLINE/prog/rCharacterEditPresetPalette.h"
#include "DD_ONLINE/prog/rCharacterEditTexturePalette.h"
#include "DD_ONLINE/prog/rCharacterEditVoicePalette.h"
#include "DD_ONLINE/prog/rRegionStatusParam.h"
#include "XFramework/rCnsIK.h"
#include "XFramework/rCnsTinyChain.h"
#include "XFramework/rCollision.h"
#include "DD_ONLINE/prog/rCraftCapPass.h"
#include "DD_ONLINE/prog/rCraftElementExp.h"
#include "DD_ONLINE/prog/rCraftQuality.h"
#include "DD_ONLINE/prog/rCraftSkillCost.h"
#include "DD_ONLINE/prog/rCraftSkillSpd.h"
#include "DD_ONLINE/prog/rCraftUpGradeExp.h"
#include "DD_ONLINE/prog/rShlLimit.h"
#include "DD_ONLINE/prog/rCycleQuestInfo.h"
#include "DD_ONLINE/prog/rDDOModelMontage.h"
#include "DD_ONLINE/prog/rDDOModelMontageEm.h"
#include "XFramework/rDeformWeightMap.h"
#include "DD_ONLINE/prog/rDmVecWeightParam.h"
#include "DD_ONLINE/prog/rDungeonMarker.h"
#include "DD_ONLINE/prog/rEditStageParam.h"
#include "XFramework/rEffect2D.h"
#include "XFramework/rEffectAnim.h"
#include "XFramework/rEffectList.h"
#include "DD_ONLINE/prog/rEffectProvider.h"
#include "XFramework/rEffectStrip.h"
#include "DD_ONLINE/prog/rEmBaseInfoSv.h"
#include "DD_ONLINE/prog/rEmDamageDirInfo.h"
#include "DD_ONLINE/prog/rEmDmgTimerTbl.h"
#include "DD_ONLINE/prog/rEmEffectTable.h"
#include "DD_ONLINE/prog/rEmLvUpParam.h"
#include "DD_ONLINE/prog/rEmScaleTable.h"
#include "DD_ONLINE/prog/rEmScrAdjust.h"
#include "DD_ONLINE/prog/rEmSoundTable.h"
#include "DD_ONLINE/prog/rEmStatusAdj.h"
#include "DD_ONLINE/prog/rEmWarpParam.h"
#include "DD_ONLINE/prog/rEmWeakSafe.h"
#include "DD_ONLINE/prog/rEmWorkRateTable.h"
#include "DD_ONLINE/prog/rEmblemColorTable.h"
#include "DD_ONLINE/prog/rEmoteGroup.h"
#include "DD_ONLINE/prog/rEnemyBloodStain.h"
#include "DD_ONLINE/prog/rEnemyGroup.h"
#include "DD_ONLINE/prog/rEnemyLocalEst.h"
#include "DD_ONLINE/prog/rEnemyLocalShelTable.h"
#include "DD_ONLINE/prog/rEnemyMaterialTable.h"
#include "DD_ONLINE/prog/rEnemyReactResEx.h"
#include "DD_ONLINE/prog/rEnemyStatusChange.h"
#include "DD_ONLINE/prog/rEquipPartsInfo.h"
#include "DD_ONLINE/prog/rEquipPreset.h"
#include "DD_ONLINE/prog/rEquipPresetPalette.h"
#include "DD_ONLINE/prog/rErosionRegion.h"
#include "DD_ONLINE/prog/rErosionRegionScaleChange.h"
#include "DD_ONLINE/prog/rEvaluationTable.h"
#include "DD_ONLINE/prog/rEventParam.h"
#include "DD_ONLINE/prog/rFacialEditJointPreset.h"
#include "DD_ONLINE/prog/rFatAdjust.h"
#include "DD_ONLINE/prog/rFieldAreaAdjoinList.h"
#include "DD_ONLINE/prog/rFieldAreaList.h"
#include "DD_ONLINE/prog/rFieldAreaMarkerInfo.h"
#include "DD_ONLINE/prog/rFieldMapData.h"
#include "DD_ONLINE/prog/rFreeF32Tbl.h"
#include "XFramework/rFullbodyIKHuman2.h"
#include "DD_ONLINE/prog/rFurnitureData.h"
#include "DD_ONLINE/prog/rFurnitureItem.h"
#include "XFramework/rGUI.h"
#include "DD_ONLINE/prog/rGUIDogmaOrb.h"
#include "XFramework/rGUIFont.h"
#include "XFramework/rGUIIconInfo.h"
#include "DD_ONLINE/prog/rGUIMapSetting.h"
#include "DD_ONLINE/prog/rGatheringItem.h"
#include "XFramework/rGrass.h"
#include "XFramework/rGrassWind.h"
#include "DD_ONLINE/prog/rHeadCtrl.h"
#include "DD_ONLINE/prog/rHumanEnemyCustomSkill.h"
#include "DD_ONLINE/prog/rHumanEnemyEquip.h"
#include "DD_ONLINE/prog/rHumanEnemyParam.h"
#include "DD_ONLINE/prog/rHumanEnemyPreset.h"
#include "DD_ONLINE/prog/rIKCtrl.h"
#include "DD_ONLINE/prog/rItemList.h"
#include "DD_ONLINE/prog/cContextPlayerInfo.h"
#include "DD_ONLINE/prog/rJobLevelUpTbl.h"
#include "DD_ONLINE/prog/rJobMasterCtrl.h"
#include "DD_ONLINE/prog/rJobTutorialQuestList.h"
#include "DD_ONLINE/prog/rJointEx2.h"
#include "DD_ONLINE/prog/rJointInfo.h"
#include "DD_ONLINE/prog/rJointOrder.h"
#include "DD_ONLINE/prog/rJumpParamTbl.h"
#include "DD_ONLINE/prog/rKeyConfigTextTable.h"
#include "DD_ONLINE/prog/rKeyCustomParam.h"
#include "DD_ONLINE/prog/rLandInfo.h"
#include "DD_ONLINE/prog/rLanguageResIDConverter.h"
#include "DD_ONLINE/prog/rLargeCameraParam.h"
#include "DD_ONLINE/prog/rLayout.h"
#include "DD_ONLINE/prog/rLayoutGroupParam.h"
#include "DD_ONLINE/prog/rLayoutPreset.h"
#include "DD_ONLINE/prog/rLegCtrl.h"
#include "DD_ONLINE/prog/rLoadingParam.h"
#include "DD_ONLINE/prog/rLocationData.h"
#include "DD_ONLINE/prog/rMagicChantParam.h"
#include "DD_ONLINE/prog/rMagicCommand.h"
#include "DD_ONLINE/prog/rMagicCommandWord.h"
#include "DD_ONLINE/prog/rMapSpotData.h"
#include "DD_ONLINE/prog/rMapSpotStageList.h"
#include "XFramework/rMaterial.h"
#include "XFramework/rModel.h"
#include "DD_ONLINE/prog/rMotionFilter.h"
#include "XFramework/rMotionList.h"
#include "DD_ONLINE/prog/rMotionParam.h"
#include "DD_ONLINE/prog/rMsgSet.h"
#include "DD_ONLINE/prog/rMyRoomActParam.h"
#include "DD_ONLINE/prog/rNPCEmoMyRoom.h"
#include "DD_ONLINE/prog/rNPCMotMyRoom.h"
#include "DD_ONLINE/prog/rNPCMotionSet.h"
#include "DD_ONLINE/prog/rNamedParam.h"
#include "XFramework/rNavigationMesh.h"
#include "DD_ONLINE/prog/rNpcConstItem.h"
#include "DD_ONLINE/prog/rNpcCustomSkill.h"
#include "DD_ONLINE/prog/rNpcEditData.h"
#include "DD_ONLINE/prog/rNpcIsNoSetPS3.h"
#include "DD_ONLINE/prog/rNpcIsUseJobParamEx.h"
#include "DD_ONLINE/prog/rNpcLedgerList.h"
#include "DD_ONLINE/prog/rNpcMeetingPlace.h"
#include "DD_ONLINE/prog/rObjCollision.h"
#include "XFramework/rOccluder.h"
#include "DD_ONLINE/prog/rOccluderExt.h"
#include "DD_ONLINE/prog/rOcdElectricParam.h"
#include "DD_ONLINE/prog/rOcdParam.h"
#include "DD_ONLINE/prog/rOcdIrAdj.h"
#include "DD_ONLINE/prog/rOcdPriority.h"
#include "DD_ONLINE/prog/rOmKey.h"
#include "DD_ONLINE/prog/rOmParam.h"
#include "DD_ONLINE/prog/rOutlineParamList.h"
#include "DD_ONLINE/prog/rPartnerPawnTalk.h"
#include "DD_ONLINE/prog/rPartnerReactParam.h"
#include "DD_ONLINE/prog/rPartsCtrlTable.h"
#include "DD_ONLINE/prog/rPawnQuestTalk.h"
#include "DD_ONLINE/prog/rPlPartsInfo.h"
#include "DD_ONLINE/prog/rPlantTree.h"
#include "DD_ONLINE/prog/rPlayerExpTable.h"
#include "DD_ONLINE/prog/rPriorityThink.h"
#include "DD_ONLINE/prog/rPrologueHmStatus.h"
#include "DD_ONLINE/prog/rPushRate.h"
#include "DD_ONLINE/prog/rQuestHistoryData.h"
#include "DD_ONLINE/prog/rQuestList.h"
#include "DD_ONLINE/prog/rQuestMarkerInfo.h"
#include "DD_ONLINE/prog/rQuestSequenceList.h"
#include "DD_ONLINE/prog/rQuestTextData.h"
#include "DD_ONLINE/prog/cpEnemyThink.h"
#include "DD_ONLINE/prog/rReaction.h"
#include "XFramework/rRenderTargetTexture.h"
#include "DD_ONLINE/prog/rReplaceWardGmdList.h"
#include "XFramework/rRigidBody.h"
#include "DD_ONLINE/prog/rRoomWearParam.h"
#include "DD_ONLINE/prog/rScenario.h"
#include "XFramework/rScheduler.h"
#include "DD_ONLINE/prog/rShakeCtrl.h"
#include "DD_ONLINE/prog/rShlParamList.h"
#include "DD_ONLINE/prog/rShopGoods.h"
#include "DD_ONLINE/prog/rShotReqInfo.h"
#include "DD_ONLINE/prog/rShotReqInfo2.h"
#include "DD_ONLINE/prog/rSituationMsgCtrl.h"
#include "XFramework/rSky.h"
#include "DD_ONLINE/prog/rSndPitchLimit.h"
#include "DD_ONLINE/prog/rSoundAreaInfo.h"
#include "DD_ONLINE/prog/rSoundAttributeSe.h"
#include "XFramework/rSoundBank.h"
#include "DD_ONLINE/prog/rSoundBossBgm.h"
#include "XFramework/rSoundCurveSet.h"
#include "XFramework/rSoundDirectionalSet.h"
#include "XFramework/rSoundEQ.h"
#include "DD_ONLINE/prog/rSoundHitInfo.h"
#include "DD_ONLINE/prog/rSoundMotionSe.h"
#include "DD_ONLINE/prog/rSoundOptData.h"
#include "DD_ONLINE/prog/rSoundParamOfs.h"
#include "XFramework/rSoundRequest.h"
#include "XFramework/rSoundReverb.h"
#include "DD_ONLINE/prog/rSoundSequenceSe.h"
#include "XFramework/rSoundStreamRequest.h"
#include "DD_ONLINE/prog/rSoundSubMixer.h"
#include "DD_ONLINE/prog/rSoundSubMixerSet.h"
#include "DD_ONLINE/prog/rStageAdjoinList.h"
#include "DD_ONLINE/prog/rStageConnect.h"
#include "DD_ONLINE/prog/rStageCustom.h"
#include "DD_ONLINE/prog/rStageCustomParts.h"
#include "DD_ONLINE/prog/rStageCustomPartsEx.h"
#include "DD_ONLINE/prog/rStageInfo.h"
#include "DD_ONLINE/prog/rStageJoint.h"
#include "DD_ONLINE/prog/rStageList.h"
#include "DD_ONLINE/prog/rStageMap.h"
#include "DD_ONLINE/prog/rStageToSpot.h"
#include "DD_ONLINE/prog/rStaminaDecTbl.h"
#include "DD_ONLINE/prog/rStartPos.h"
#include "DD_ONLINE/prog/rStartPosArea.h"
#include "DD_ONLINE/prog/rStatusCheck.h"
#include "DD_ONLINE/prog/rStatusGainTable.h"
#include "XFramework/rSwingModel.h"
#include "DD_ONLINE/prog/rTargetCursorOffset.h"
#include "DD_ONLINE/prog/rTbl2ChatMacro.h"
#include "DD_ONLINE/prog/rTblMenuComm.h"
#include "DD_ONLINE/prog/rTblMenuOption.h"
#include "DD_ONLINE/prog/rTexDetailEdit.h"
#include "XFramework/rTexture.h"
#include "DD_ONLINE/prog/rTutorialDialogMessage.h"
#include "DD_ONLINE/prog/rTutorialList.h"
#include "DD_ONLINE/prog/rTutorialQuestGroup.h"
#include "DD_ONLINE/prog/sEffectExt.h"
#include "XFramework/rVibration.h"
#include "DD_ONLINE/prog/rWarpLocation.h"
#include "DD_ONLINE/prog/rWaypoint.h"
#include "DD_ONLINE/prog/rWaypoint2.h"
#include "DD_ONLINE/prog/rWeaponOffset.h"
#include "DD_ONLINE/prog/rWeaponResTable.h"
#include "DD_ONLINE/prog/rWeatherEffectParam.h"
#include "DD_ONLINE/prog/rWeatherInfo.h"
#include "DD_ONLINE/prog/rWepCateResTbl.h"
#include "XFramework/rZone.h"
#include "DD_ONLINE/prog/rkThinkData.h"

template <>
struct ddon_fields<::cAIPawnActNoSwitch> {
    static constexpr const char* name = "cAIPawnActNoSwitch";
    template <class Field>
    static void each(const ::cAIPawnActNoSwitch* p, Field field) {
        field("mEmActNo", p->mEmActNo);
        field("mPwActNo", p->mPwActNo);
        field("mTypeFlag", p->mTypeFlag);
    }
};

template <>
struct ddon_fields<::cAIPawnAutoWordNode> {
    static constexpr const char* name = "cAIPawnAutoWordNode";
    template <class Field>
    static void each(const ::cAIPawnAutoWordNode* p, Field field) {
        field("mAutoWordSituationID", p->mAutoWordSituationID);
        field("mAutoCommonSituationID", p->mAutoCommonSituationID);
        field("mLinkAutoMotionType", p->mLinkAutoMotionType);
        field("mPersonalityMsgNos", p->mPersonalityMsgNos);
        field("mPersonalitySndNos", p->mPersonalitySndNos);
    }
};

template <>
struct ddon_fields<::cAIPawnEmNode> {
    static constexpr const char* name = "cAIPawnEmNode";
    template <class Field>
    static void each(const ::cAIPawnEmNode* p, Field field) {
        field("mEmStatusNo", p->mEmStatusNo);
        field("mWeakAttrFlag", p->mWeakAttrFlag);
        field("mDisableAttrFlag", p->mDisableAttrFlag);
        field("mTargetPosFlag", p->mTargetPosFlag);
        field("mActiveCoreRegionNo", p->mActiveCoreRegionNo);
        field("mAddPrio", p->mAddPrio);
        field("mAIPawnEmParamFlag", p->mAIPawnEmParamFlag);
        field("mFlgDefaultAttr", p->mFlgDefaultAttr);
        field("mAttackNoInterval", p->mAttackNoInterval);
        field("mLayer", p->mLayer);
        field("mActiveMaskEffectResionNo", p->mActiveMaskEffectResionNo);
        field("mEmSpStatus", p->mEmSpStatus);
    }
};

template <>
struct ddon_fields<::cAIPawnOrderParam> {
    static constexpr const char* name = "cAIPawnOrderParam";
    template <class Field>
    static void each(const ::cAIPawnOrderParam* p, Field field) {
        field("mID", p->mID);
        field("mOrderType", p->mOrderType);
        field("mOrderGroup", p->mOrderGroup);
        field("mOrderCategory", p->mOrderCategory);
        field("mEnableFrame", p->mEnableFrame);
        field("mOrderSpID", p->mOrderSpID);
        field("mOrderAttrFlag", p->mOrderAttrFlag);
        field("mOrderAttrActID", p->mOrderAttrActID);
        field("mOrderAttrActGroup", p->mOrderAttrActGroup);
        field("mActionCancelFlag", p->mActionCancelFlag);
    }
};

template <>
struct ddon_fields<::cAIPawnSkillParamNode> {
    static constexpr const char* name = "cAIPawnSkillParamNode";
    template <class Field>
    static void each(const ::cAIPawnSkillParamNode* p, Field field) {
        field("mJob", p->mJob);
        field("mActNo", p->mActNo);
        field("mNormalSkillId", p->mNormalSkillId);
        field("mSkillRange", p->mSkillRange);
        field("mInputInfo", p->mInputInfo);
        field("mInputInfoReady", p->mInputInfoReady);
        field("mAIPawnSkillParamFlag", p->mAIPawnSkillParamFlag);
        field("mSkillOcd", p->mSkillOcd);
    }
};

template <>
struct ddon_fields<::rAcquirement::cAbilityAddData> {
    static constexpr const char* name = "rAcquirement::cAbilityAddData";
    template <class Field>
    static void each(const ::rAcquirement::cAbilityAddData* p, Field field) {
        field("mId", p->mId);
        field("mSortCategory", p->mSortCategory);
        field("mLvArray", p->mLvArray);
    }
};

template <>
struct ddon_fields<::rAcquirement::cAbilityData> {
    static constexpr const char* name = "rAcquirement::cAbilityData";
    template <class Field>
    static void each(const ::rAcquirement::cAbilityData* p, Field field) {
        field("mId", p->mId);
        field("mMsgNameIndex", p->mMsgNameIndex);
        field("mMsgExpIndex", p->mMsgExpIndex);
        field("mIconId", p->mIconId);
        field("mCost", p->mCost);
        field("mSortNo", p->mSortNo);
        field("mIsPawnDisable", p->mIsPawnDisable);
    }
};

template <>
struct ddon_fields<::cAchievementData> {
    static constexpr const char* name = "cAchievementData";
    template <class Field>
    static void each(const ::cAchievementData* p, Field field) {
        field("mID", p->mID);
        field("mTargetNum", p->mTargetNum);
        field("mMessageIndex", p->mMessageIndex);
        field("mCategory", p->mCategory);
        field("mTrophy", p->mTrophy);
    }
};

template <>
struct ddon_fields<::cAchievementHeaderData> {
    static constexpr const char* name = "cAchievementHeaderData";
    template <class Field>
    static void each(const ::cAchievementHeaderData* p, Field field) {
        field("mNum", p->mNum);
    }
};

template <>
struct ddon_fields<::cAdjLimitParam> {
    static constexpr const char* name = "cAdjLimitParam";
    template <class Field>
    static void each(const ::cAdjLimitParam* p, Field field) {
        field("mGuardAtkAdjMax", p->mGuardAtkAdjMax);
        field("mGuardAtkAdjMin", p->mGuardAtkAdjMin);
        field("mGuardDefAdjMax", p->mGuardDefAdjMax);
        field("mGuardDefAdjMin", p->mGuardDefAdjMin);
        field("mStaminaDamageAdjMax", p->mStaminaDamageAdjMax);
        field("mStaminaDamageAdjMin", p->mStaminaDamageAdjMin);
        field("mHpDamageAtkAdjMax", p->mHpDamageAtkAdjMax);
        field("mHpDamageAtkAdjMin", p->mHpDamageAtkAdjMin);
        field("mHpDamageDefAdjMax", p->mHpDamageDefAdjMax);
        field("mHpDamageDefAdjMin", p->mHpDamageDefAdjMin);
        field("mShrinkAtkAdjMax", p->mShrinkAtkAdjMax);
        field("mShrinkAtkAdjMin", p->mShrinkAtkAdjMin);
        field("mShrinkDefAdjMax", p->mShrinkDefAdjMax);
        field("mShrinkDefAdjMin", p->mShrinkDefAdjMin);
        field("mBlowAtkAdjMax", p->mBlowAtkAdjMax);
        field("mBlowAtkAdjMin", p->mBlowAtkAdjMin);
        field("mBlowDefAdjMax", p->mBlowDefAdjMax);
        field("mBlowDefAdjMin", p->mBlowDefAdjMin);
        field("mShakeAtkAdjMax", p->mShakeAtkAdjMax);
        field("mShakeAtkAdjMin", p->mShakeAtkAdjMin);
        field("mShakeDefAdjMax", p->mShakeDefAdjMax);
        field("mShakeDefAdjMin", p->mShakeDefAdjMin);
        field("mDownAtkAdjMax", p->mDownAtkAdjMax);
        field("mDownAtkAdjMin", p->mDownAtkAdjMin);
        field("mDownDefAdjMax", p->mDownDefAdjMax);
        field("mDownDefAdjMin", p->mDownDefAdjMin);
        field("mOcdAtkAdjMax", p->mOcdAtkAdjMax);
        field("mOcdAtkAdjMin", p->mOcdAtkAdjMin);
        field("mOcdDefAdjMax", p->mOcdDefAdjMax);
        field("mOcdDefAdjMin", p->mOcdDefAdjMin);
        field("mHpHealAtkAdjMax", p->mHpHealAtkAdjMax);
        field("mHpHealAtkAdjMin", p->mHpHealAtkAdjMin);
        field("mHpHealDefAdjMax", p->mHpHealDefAdjMax);
        field("mHpHealDefAdjMin", p->mHpHealDefAdjMin);
        field("mStaminaHealAtkAdjMax", p->mStaminaHealAtkAdjMax);
        field("mStaminaHealAtkAdjMin", p->mStaminaHealAtkAdjMin);
        field("mStaminaHealDefAdjMax", p->mStaminaHealDefAdjMax);
        field("mStaminaHealDefAdjMin", p->mStaminaHealDefAdjMin);
        field("mHolyAbsorpMax", p->mHolyAbsorpMax);
        field("mHolyAbsorpMin", p->mHolyAbsorpMin);
        field("mDamageMax", p->mDamageMax);
        field("mDamageMin", p->mDamageMin);
    }
};

template <>
struct ddon_fields<::cAdjustParam> {
    static constexpr const char* name = "cAdjustParam";
    template <class Field>
    static void each(const ::cAdjustParam* p, Field field) {
        field("mParam", p->mParam);
    }
};

template <>
struct ddon_fields<::cAnimalData> {
    static constexpr const char* name = "cAnimalData";
    template <class Field>
    static void each(const ::cAnimalData* p, Field field) {
        field("mPos", p->mPos);
        field("mAngle", p->mAngle);
    }
};

template <>
struct ddon_fields<::cAreaMasterRankData> {
    static constexpr const char* name = "cAreaMasterRankData";
    template <class Field>
    static void each(const ::cAreaMasterRankData* p, Field field) {
        field("mMsgGroupSerial", p->mMsgGroupSerial);
        field("mPoint", p->mPoint);
        field("mBonusType", p->mBonusType);
    }
};

template <>
struct ddon_fields<::cAreaMasterSpotData> {
    static constexpr const char* name = "cAreaMasterSpotData";
    template <class Field>
    static void each(const ::cAreaMasterSpotData* p, Field field) {
        field("mSpotId", p->mSpotId);
        field("mCategoryNo", p->mCategoryNo);
        field("mMessageId", p->mMessageId);
        field("mStageNoMap", p->mStageNoMap);
        field("mPosX", p->mPosX);
        field("mPosY", p->mPosY);
        field("mPosZ", p->mPosZ);
        field("mImageId", p->mImageId);
        field("mRecommendLevel", p->mRecommendLevel);
        field("mKeyType", p->mKeyType);
        field("mMaskType", p->mMaskType);
        field("mPosHide", p->mPosHide);
    }
};

template <>
struct ddon_fields<::cAreaMasterSpotDetailData> {
    static constexpr const char* name = "cAreaMasterSpotDetailData";
    template <class Field>
    static void each(const ::cAreaMasterSpotDetailData* p, Field field) {
        field("mSpotId", p->mSpotId);
        field("mItemArray", p->mItemArray);
        field("mEnemyArray", p->mEnemyArray);
    }
};

template <>
struct ddon_fields<::cAttackParam> {
    static constexpr const char* name = "cAttackParam";
    template <class Field>
    static void each(const ::cAttackParam* p, Field field) {
        field("mIndex", p->mIndex);
        field("mPhysAttack2", p->mPhysAttack2);
        field("mPhysAttackRate", p->mPhysAttackRate);
        field("mAttackType2", p->mAttackType2);
        field("mElementType2", p->mElementType2);
        field("mMgcAttack2", p->mMgcAttack2);
        field("mWeaponBadStatusRate", p->mWeaponBadStatusRate);
        field("mMgcAttackRate", p->mMgcAttackRate);
        field("mElement", p->mElement);
        field("mShrinkRate", p->mShrinkRate);
        field("mShrinkType2", p->mShrinkType2);
        field("mBlowType2", p->mBlowType2);
        field("mClimbAttackFlag2", p->mClimbAttackFlag2);
        field("mSPReactionType2", p->mSPReactionType2);
        field("mBlowRate", p->mBlowRate);
        field("mDownRate", p->mDownRate);
        field("mShakesRate", p->mShakesRate);
        field("mClimbBonusRate", p->mClimbBonusRate);
        field("mClimbBonusRateShrink", p->mClimbBonusRateShrink);
        field("mClimbBonusRateBlow", p->mClimbBonusRateBlow);
        field("mClimbBonusRateShake", p->mClimbBonusRateShake);
        field("mClimbBonusRateDown", p->mClimbBonusRateDown);
        field("mHpUp", p->mHpUp);
        field("mHpUpRate", p->mHpUpRate);
        field("mStaminaUp", p->mStaminaUp);
        field("mStaminaUpRate", p->mStaminaUpRate);
        field("mWindReactionLv2", p->mWindReactionLv2);
        field("mRangeType2", p->mRangeType2);
        field("mGroundShrinkLv2", p->mGroundShrinkLv2);
        field("mHitStopFlag2", p->mHitStopFlag2);
        field("mWindReactionSpeedZ", p->mWindReactionSpeedZ);
        field("mWindReactionAccelerateZ", p->mWindReactionAccelerateZ);
        field("mWindReactionSpeedY", p->mWindReactionSpeedY);
        field("mWindReactionGravityY", p->mWindReactionGravityY);
        field("mWork2", p->mWork2);
        field("mAttackID", p->mAttackID);
        field("mHitStopTime", p->mHitStopTime);
        field("mHitSlowRate", p->mHitSlowRate);
        field("mDamageAngle", p->mDamageAngle);
        field("mDamageFlag", p->mDamageFlag);
        field("mGroundShrinkSpeedZ", p->mGroundShrinkSpeedZ);
        field("mGroundShrinkAccelerateZ", p->mGroundShrinkAccelerateZ);
        field("mGroundShrinkSpeedY", p->mGroundShrinkSpeedY);
        field("mGroundShrinkGravityY", p->mGroundShrinkGravityY);
        field("mAirShrinkLv2", p->mAirShrinkLv2);
        field("mGroundBlowLv2", p->mGroundBlowLv2);
        field("mAirBlowLv2", p->mAirBlowLv2);
        field("mCatchFlag2", p->mCatchFlag2);
        field("mAirShrinkSpeedZ", p->mAirShrinkSpeedZ);
        field("mAirShrinkAccelerateZ", p->mAirShrinkAccelerateZ);
        field("mAirShrinkSpeedY", p->mAirShrinkSpeedY);
        field("mAirShrinkGravityY", p->mAirShrinkGravityY);
        field("mGroundBlowSpeedZ", p->mGroundBlowSpeedZ);
        field("mGroundBlowAccelerateZ", p->mGroundBlowAccelerateZ);
        field("mGroundBlowSpeedY", p->mGroundBlowSpeedY);
        field("mGroundBlowGravityY", p->mGroundBlowGravityY);
        field("mAirBlowSpeedZ", p->mAirBlowSpeedZ);
        field("mAirBlowAccelerateZ", p->mAirBlowAccelerateZ);
        field("mAirBlowSpeedY", p->mAirBlowSpeedY);
        field("mAirBlowGravityY", p->mAirBlowGravityY);
        field("mBadOcdUID_1", p->mBadOcdUID_1);
        field("mBadOcdUID_2", p->mBadOcdUID_2);
        field("mBadOcdUID_3", p->mBadOcdUID_3);
        field("mBadOcdUID_4", p->mBadOcdUID_4);
        field("mBadOcdUID_5", p->mBadOcdUID_5);
        field("mGoodStatusFlag", p->mGoodStatusFlag);
        field("mOcdEndurance_2", p->mOcdEndurance_2);
        field("mOcdEndurance_1", p->mOcdEndurance_1);
        field("mOcdEndurance_3", p->mOcdEndurance_3);
        field("mOcdEndurance_4", p->mOcdEndurance_4);
        field("mOcdEndurance_5", p->mOcdEndurance_5);
        field("mGuardDefence2", p->mGuardDefence2);
        field("mGuardFlag2", p->mGuardFlag2);
        field("mGuardAttackerReaction2", p->mGuardAttackerReaction2);
        field("mMultiHitResetTime2", p->mMultiHitResetTime2);
        field("mGuardAngle", p->mGuardAngle);
        field("mGuardActionRate", p->mGuardActionRate);
        field("mHitCollisionFlag2", p->mHitCollisionFlag2);
        field("mEffectFlag2", p->mEffectFlag2);
        field("mEffectType2", p->mEffectType2);
        field("mEffectAngle2", p->mEffectAngle2);
        field("mSeType2", p->mSeType2);
        field("mSeSize2", p->mSeSize2);
        field("mWepCategory2", p->mWepCategory2);
        field("mCatchType", p->mCatchType);
        field("mSeFlag2", p->mSeFlag2);
        field("mFlag3", p->mFlag3);
        field("mCorePointDispTime2", p->mCorePointDispTime2);
        field("mDamageMin2", p->mDamageMin2);
        field("mAbilityAttackFlag", p->mAbilityAttackFlag);
        field("mBadStatusFlag2", p->mBadStatusFlag2);
        field("mFreeBit", p->mFreeBit);
        field("mIsPhysAttackOnly", p->mIsPhysAttackOnly);
        field("mMultiHit", p->mMultiHit);
        field("mFlag2", p->mFlag2);
    }
};

template <>
struct ddon_fields<::cBakeJoint> {
    static constexpr const char* name = "cBakeJoint";
    template <class Field>
    static void each(const ::cBakeJoint* p, Field field) {
        field("mBake", p->mBake);
        field("mRefJnt", p->mRefJnt);
    }
};

template <>
struct ddon_fields<::cBitTable> {
    static constexpr const char* name = "cBitTable";
    template <class Field>
    static void each(const ::cBitTable* p, Field field) {
        field("mBitData", p->mBitData);
        field("mCommandType", p->mCommandType);
    }
};

template <>
struct ddon_fields<::cBlowSaveEmLvParam> {
    static constexpr const char* name = "cBlowSaveEmLvParam";
    template <class Field>
    static void each(const ::cBlowSaveEmLvParam* p, Field field) {
        field("mKeyLv", p->mKeyLv);
        field("mSaveRate", p->mSaveRate);
    }
};

template <>
struct ddon_fields<::cCalcDamageAtdmAdj> {
    static constexpr const char* name = "cCalcDamageAtdmAdj";
    template <class Field>
    static void each(const ::cCalcDamageAtdmAdj* p, Field field) {
        field("mAtdmRate", p->mAtdmRate);
        field("mDamageAdj", p->mDamageAdj);
    }
};

template <>
struct ddon_fields<::cCalcDamageAtdmAdjRate> {
    static constexpr const char* name = "cCalcDamageAtdmAdjRate";
    template <class Field>
    static void each(const ::cCalcDamageAtdmAdjRate* p, Field field) {
        field("mKeyValue", p->mKeyValue);
        field("mAtdmAdjRate", p->mAtdmAdjRate);
    }
};

template <>
struct ddon_fields<::cCalcDamageLvAdj> {
    static constexpr const char* name = "cCalcDamageLvAdj";
    template <class Field>
    static void each(const ::cCalcDamageLvAdj* p, Field field) {
        field("mLvDiff", p->mLvDiff);
        field("mLvAdj", p->mLvAdj);
    }
};

template <>
struct ddon_fields<::cCatchInfoParam> {
    static constexpr const char* name = "cCatchInfoParam";
    template <class Field>
    static void each(const ::cCatchInfoParam* p, Field field) {
        field("mCatchType", p->mCatchType);
        field("mCatchActionTblNo", p->mCatchActionTblNo);
        field("mIsConst", p->mIsConst);
        field("mRevAdjust", p->mRevAdjust);
        field("mConstScaleOff", p->mConstScaleOff);
        field("mIsCheckSlaveDist", p->mIsCheckSlaveDist);
        field("mCheckSlaveDist", p->mCheckSlaveDist);
        field("mConstJointNo", p->mConstJointNo);
        field("mLoopTimer", p->mLoopTimer);
        field("mLeverGachaPoint", p->mLeverGachaPoint);
    }
};

template <>
struct ddon_fields<::cCaughtDamageRateReference> {
    static constexpr const char* name = "cCaughtDamageRateReference";
    template <class Field>
    static void each(const ::cCaughtDamageRateReference* p, Field field) {
        field("mReferenceIndex", p->mReferenceIndex);
    }
};

template <>
struct ddon_fields<::cCaughtDamageRate> {
    static constexpr const char* name = "cCaughtDamageRate";
    template <class Field>
    static void each(const ::cCaughtDamageRate* p, Field field) {
        field("mDamageRate", p->mDamageRate);
    }
};

template <>
struct ddon_fields<::cCaughtInfoParam> {
    static constexpr const char* name = "cCaughtInfoParam";
    template <class Field>
    static void each(const ::cCaughtInfoParam* p, Field field) {
        field("mCatchType", p->mCatchType);
        field("mCaughtActionTblNo", p->mCaughtActionTblNo);
        field("mConstOffsetPos", p->mConstOffsetPos);
        field("mConstOffsetAngle", p->mConstOffsetAngle);
    }
};

template <>
struct ddon_fields<::cCharacterEditCameraParam> {
    static constexpr const char* name = "cCharacterEditCameraParam";
    template <class Field>
    static void each(const ::cCharacterEditCameraParam* p, Field field) {
        field("mName", p->mName);
        field("mUseFarParam", p->mUseFarParam);
        field("mNearFarParcent", p->mNearFarParcent);
        field("mDefaultLength", p->mDefaultLength);
        field("mLimitRotateX", p->mLimitRotateX);
        field("mLimitRotateY", p->mLimitRotateY);
        field("mLimitLength", p->mLimitLength);
        field("mNear", p->mNear);
        field("mFar", p->mFar);
    }
};

template <>
struct ddon_fields<::cCharacterEditColorDef> {
    static constexpr const char* name = "cCharacterEditColorDef";
    template <class Field>
    static void each(const ::cCharacterEditColorDef* p, Field field) {
        field("mUse", p->mUse);
        field("mColor", p->mColor);
        field("mUIColor", p->mUIColor);
    }
};

template <>
struct ddon_fields<::cCharacterEditModelPalette> {
    static constexpr const char* name = "cCharacterEditModelPalette";
    template <class Field>
    static void each(const ::cCharacterEditModelPalette* p, Field field) {
        field("mUID", p->mUID);
        field("mPath", p->mPath);
        field("mRandom", p->mRandom);
    }
};

template <>
struct ddon_fields<::cCharacterEditMuscle> {
    static constexpr const char* name = "cCharacterEditMuscle";
    template <class Field>
    static void each(const ::cCharacterEditMuscle* p, Field field) {
        field("mFatP", p->mFatP);
        field("mFatM", p->mFatM);
        field("mMuscle", p->mMuscle);
    }
};

template <>
struct ddon_fields<::cCharacterEditPresetPalette> {
    static constexpr const char* name = "cCharacterEditPresetPalette";
    template <class Field>
    static void each(const ::cCharacterEditPresetPalette* p, Field field) {
        field("mUID", p->mUID);
        field("mPath", p->mPath);
    }
};

template <>
struct ddon_fields<::cCharacterEditTexturePalette> {
    static constexpr const char* name = "cCharacterEditTexturePalette";
    template <class Field>
    static void each(const ::cCharacterEditTexturePalette* p, Field field) {
        field("mUID", p->mUID);
        field("mPath", p->mPath);
        field("mRandom", p->mRandom);
    }
};

template <>
struct ddon_fields<::cCharacterEditVoicePalette> {
    static constexpr const char* name = "cCharacterEditVoicePalette";
    template <class Field>
    static void each(const ::cCharacterEditVoicePalette* p, Field field) {
        field("mUID", p->mUID);
        field("mVoiceFlag", p->mVoiceFlag);
        field("mNameIndex", p->mNameIndex);
    }
};

template <>
struct ddon_fields<::cChildRegionStatusParam> {
    static constexpr const char* name = "cChildRegionStatusParam";
    template <class Field>
    static void each(const ::cChildRegionStatusParam* p, Field field) {
        field("mNo", p->mNo);
        field("mParentNo", p->mParentNo);
        field("mAttackTolerance", p->mAttackTolerance);
        field("mMagicTolerance", p->mMagicTolerance);
        field("mShrinkAdj", p->mShrinkAdj);
        field("mBlowAdj", p->mBlowAdj);
        field("mDownAdj", p->mDownAdj);
        field("mShrinkDamageRatePhys", p->mShrinkDamageRatePhys);
        field("mShrinkDamageRateMagic", p->mShrinkDamageRateMagic);
        field("mBlowDamageRatePhys", p->mBlowDamageRatePhys);
        field("mBlowDamageRateMagic", p->mBlowDamageRateMagic);
        field("mDownDamageRatePhys", p->mDownDamageRatePhys);
        field("mDownDamageRateMagic", p->mDownDamageRateMagic);
        field("mRageShrinkAdj", p->mRageShrinkAdj);
        field("mOcdAdj", p->mOcdAdj);
        field("mShakeAdjPhys", p->mShakeAdjPhys);
        field("mShakeAdjMagic", p->mShakeAdjMagic);
        field("mShakeAdjShake", p->mShakeAdjShake);
        field("mHitStopAdj", p->mHitStopAdj);
        field("mHitSlowAdj", p->mHitSlowAdj);
        field("mHitStopDefenceAttr", p->mHitStopDefenceAttr);
        field("mCorePointType", p->mCorePointType);
        field("mCorePointID", p->mCorePointID);
        field("mCoreJointNo", p->mCoreJointNo);
        field("mCoreJointOffset", p->mCoreJointOffset);
        field("mCoreEpvIndex", p->mCoreEpvIndex);
        field("mCoreEpvElementNo", p->mCoreEpvElementNo);
        field("mSurface", p->mSurface);
        field("mIsClimbBonus", p->mIsClimbBonus);
        field("mIsDownWeakRegion", p->mIsDownWeakRegion);
        field("mAttackReactionType", p->mAttackReactionType);
        field("mIsElementWeakRegion", p->mIsElementWeakRegion);
    }
};

template <>
struct ddon_fields<::cChildRegionStatusParamList> {
    static constexpr const char* name = "cChildRegionStatusParamList";
    template <class Field>
    static void each(const ::cChildRegionStatusParamList* p, Field field) {
        field("mStatusNo", p->mStatusNo);
        field("mStatusType", p->mStatusType);
        field("mStatusPrio", p->mStatusPrio);
        field("mpChildRegion", p->mpChildRegion);
    }
};

template <>
struct ddon_fields<::cCraftCapPassData> {
    static constexpr const char* name = "cCraftCapPassData";
    template <class Field>
    static void each(const ::cCraftCapPassData* p, Field field) {
        field("mRecipeId", p->mRecipeId);
        field("mStartLv", p->mStartLv);
        field("mLvCap", p->mLvCap);
        field("mVer", p->mVer);
        field("mRound", p->mRound);
        field("mType", p->mType);
    }
};

template <>
struct ddon_fields<::cCraftElementExpData> {
    static constexpr const char* name = "cCraftElementExpData";
    template <class Field>
    static void each(const ::cCraftElementExpData* p, Field field) {
        field("mExp", p->mExp);
        field("mPrice", p->mPrice);
    }
};

template <>
struct ddon_fields<::cCraftQualityData> {
    static constexpr const char* name = "cCraftQualityData";
    template <class Field>
    static void each(const ::cCraftQualityData* p, Field field) {
        field("mItemNo", p->mItemNo);
        field("mBonus", p->mBonus);
        field("mRankLimit", p->mRankLimit);
        field("mLv", p->mLv);
    }
};

template <>
struct ddon_fields<::cCraftSkillCostData> {
    static constexpr const char* name = "cCraftSkillCostData";
    template <class Field>
    static void each(const ::cCraftSkillCostData* p, Field field) {
        field("mTotal", p->mTotal);
        field("mCostRate1", p->mCostRate1);
        field("mCostRate2", p->mCostRate2);
        field("mCostRate3", p->mCostRate3);
        field("mCostRate4", p->mCostRate4);
    }
};

template <>
struct ddon_fields<::cCraftSkillSpdData> {
    static constexpr const char* name = "cCraftSkillSpdData";
    template <class Field>
    static void each(const ::cCraftSkillSpdData* p, Field field) {
        field("mSpdRate1", p->mSpdRate1);
        field("mSpdRate2", p->mSpdRate2);
    }
};

template <>
struct ddon_fields<::cCraftUpGradeExpData> {
    static constexpr const char* name = "cCraftUpGradeExpData";
    template <class Field>
    static void each(const ::cCraftUpGradeExpData* p, Field field) {
        field("mExpMax", p->mExpMax);
    }
};

template <>
struct ddon_fields<::cCustomShlLimit> {
    static constexpr const char* name = "cCustomShlLimit";
    template <class Field>
    static void each(const ::cCustomShlLimit* p, Field field) {
        field("mLimitId", p->mLimitId);
        field("mShlMaxNum", p->mShlMaxNum);
        field("mLimitType", p->mLimitType);
        field("mKillType", p->mKillType);
    }
};

template <>
struct ddon_fields<::rAcquirement::cCustomSkillData> {
    static constexpr const char* name = "rAcquirement::cCustomSkillData";
    template <class Field>
    static void each(const ::rAcquirement::cCustomSkillData* p, Field field) {
        field("mId", p->mId);
        field("mMsgNameIndex", p->mMsgNameIndex);
        field("mIconId", p->mIconId);
        field("mLvArray", p->mLvArray);
    }
};

template <>
struct ddon_fields<::cDamageSaveEmLvParam> {
    static constexpr const char* name = "cDamageSaveEmLvParam";
    template <class Field>
    static void each(const ::cDamageSaveEmLvParam* p, Field field) {
        field("mKeyLv", p->mKeyLv);
        field("mSaveParamA", p->mSaveParamA);
        field("mSaveParamB", p->mSaveParamB);
        field("mSaveParamC", p->mSaveParamC);
    }
};

template <>
struct ddon_fields<::cDamageSpecialAdj> {
    static constexpr const char* name = "cDamageSpecialAdj";
    template <class Field>
    static void each(const ::cDamageSpecialAdj* p, Field field) {
        field("mDamageRate", p->mDamageRate);
    }
};

template <>
struct ddon_fields<::cDmJobAdjParam> {
    static constexpr const char* name = "cDmJobAdjParam";
    template <class Field>
    static void each(const ::cDmJobAdjParam* p, Field field) {
        field("mJobType", p->mJobType);
        field("mActionRateAdj", p->mActionRateAdj);
        field("mDamageAdj", p->mDamageAdj);
        field("mStaminaDamageAdj", p->mStaminaDamageAdj);
        field("mEnchantDamageAdj", p->mEnchantDamageAdj);
        field("mAbilityBlowAdj", p->mAbilityBlowAdj);
        field("mHumanEmOcdAdj", p->mHumanEmOcdAdj);
        field("mTiredDamageAdj", p->mTiredDamageAdj);
        field("mChanceDamageAdj", p->mChanceDamageAdj);
        field("mAtDmRateMaxPhys", p->mAtDmRateMaxPhys);
        field("mAtDmRateMaxMagic", p->mAtDmRateMaxMagic);
        field("mHealBaseMagicAdjAdd", p->mHealBaseMagicAdjAdd);
        field("mHealBaseMagicAdjMulti", p->mHealBaseMagicAdjMulti);
        field("mHealWepMagicAdjAdd", p->mHealWepMagicAdjAdd);
        field("mHealWepMagicAdjMulti", p->mHealWepMagicAdjMulti);
        field("mShrinkBlowSaveAdj", p->mShrinkBlowSaveAdj);
    }
};

template <>
struct ddon_fields<::cDmJobPawnAdjParam> {
    static constexpr const char* name = "cDmJobPawnAdjParam";
    template <class Field>
    static void each(const ::cDmJobPawnAdjParam* p, Field field) {
        field("mJobType", p->mJobType);
        field("mBaseAttackAdj", p->mBaseAttackAdj);
        field("mBaseMagicAttackAdj", p->mBaseMagicAttackAdj);
        field("mBaseBlowShrinkAdj", p->mBaseBlowShrinkAdj);
    }
};

template <>
struct ddon_fields<::cDmLvPawnAdjParam> {
    static constexpr const char* name = "cDmLvPawnAdjParam";
    template <class Field>
    static void each(const ::cDmLvPawnAdjParam* p, Field field) {
        field("mKeyLv", p->mKeyLv);
        field("mLvAdjRateBase", p->mLvAdjRateBase);
        field("mLvAdjRateWep", p->mLvAdjRateWep);
    }
};

template <>
struct ddon_fields<::cDmVecWeightParam> {
    static constexpr const char* name = "cDmVecWeightParam";
    template <class Field>
    static void each(const ::cDmVecWeightParam* p, Field field) {
        field("mWeight", p->mWeight);
        field("mWeightAdjSpeedXZ", p->mWeightAdjSpeedXZ);
        field("mWeightAdjSpeedY", p->mWeightAdjSpeedY);
        field("mWeightAdjAccXZ", p->mWeightAdjAccXZ);
        field("mWeightAdjAccY", p->mWeightAdjAccY);
    }
};

template <>
struct ddon_fields<::cEmBaseInfoSv> {
    static constexpr const char* name = "cEmBaseInfoSv";
    template <class Field>
    static void each(const ::cEmBaseInfoSv* p, Field field) {
        field("mEnemyID", p->mEnemyID);
        field("mEmCategory", p->mEmCategory);
    }
};

template <>
struct ddon_fields<::cEmDamageDirInfo> {
    static constexpr const char* name = "cEmDamageDirInfo";
    template <class Field>
    static void each(const ::cEmDamageDirInfo* p, Field field) {
        field("mEmCategory", p->mEmCategory);
        field("mDmReactionType", p->mDmReactionType);
        field("mDirJudgeType", p->mDirJudgeType);
        field("mIsAdjustDir", p->mIsAdjustDir);
        field("mIsWeightSpeedXZ", p->mIsWeightSpeedXZ);
        field("mIsWeightSpeedY", p->mIsWeightSpeedY);
        field("mIsWeightAccXZ", p->mIsWeightAccXZ);
        field("mIsWeightAccY", p->mIsWeightAccY);
    }
};

template <>
struct ddon_fields<::cEmDmgTimerTbl> {
    static constexpr const char* name = "cEmDmgTimerTbl";
    template <class Field>
    static void each(const ::cEmDmgTimerTbl* p, Field field) {
        field("mType", p->mType);
        field("mTimer", p->mTimer);
    }
};

template <>
struct ddon_fields<::cEmLvUpParam> {
    static constexpr const char* name = "cEmLvUpParam";
    template <class Field>
    static void each(const ::cEmLvUpParam* p, Field field) {
        field("mLv", p->mLv);
        field("mHp_Cor", p->mHp_Cor);
        field("mShP_Cor", p->mShP_Cor);
        field("mBlP_Cor", p->mBlP_Cor);
        field("mOcd_Cor", p->mOcd_Cor);
        field("mAttackWepPhys_Cor", p->mAttackWepPhys_Cor);
        field("mAttackWepMagic_Cor", p->mAttackWepMagic_Cor);
        field("mDefenceWepPhys_Cor", p->mDefenceWepPhys_Cor);
        field("mDefenceWepMagic_Cor", p->mDefenceWepMagic_Cor);
        field("mAttackBasePhys_Cor", p->mAttackBasePhys_Cor);
        field("mAttackBaseMagic_Cor", p->mAttackBaseMagic_Cor);
        field("mDefenceBasePhys_Cor", p->mDefenceBasePhys_Cor);
        field("mDefenceBaseMagic_Cor", p->mDefenceBaseMagic_Cor);
        field("mPower_Cor", p->mPower_Cor);
        field("mGuardDefBase_Cor", p->mGuardDefBase_Cor);
        field("mGuardDefWep_Cor", p->mGuardDefWep_Cor);
        field("mDownP_Cor", p->mDownP_Cor);
        field("mShakeP_Cor", p->mShakeP_Cor);
    }
};

template <>
struct ddon_fields<::cEmScaleTable> {
    static constexpr const char* name = "cEmScaleTable";
    template <class Field>
    static void each(const ::cEmScaleTable* p, Field field) {
        field("mBoneNo", p->mBoneNo);
        field("mFrame", p->mFrame);
        field("mScale", p->mScale);
    }
};

template <>
struct ddon_fields<::cEmScrAdjust> {
    static constexpr const char* name = "cEmScrAdjust";
    template <class Field>
    static void each(const ::cEmScrAdjust* p, Field field) {
        field("mRadius", p->mRadius);
        field("mHeight", p->mHeight);
        field("mFallLimit", p->mFallLimit);
        field("mNormalCheckRange", p->mNormalCheckRange);
    }
};

template <>
struct ddon_fields<::cEmSoundTable> {
    static constexpr const char* name = "cEmSoundTable";
    template <class Field>
    static void each(const ::cEmSoundTable* p, Field field) {
        field("mIdx", p->mIdx);
        field("mDieIsNoCall", p->mDieIsNoCall);
        field("mSoundResNo", p->mSoundResNo);
        field("mSoundNo", p->mSoundNo);
        field("mAttachFlag", p->mAttachFlag);
        field("mRequestType", p->mRequestType);
        field("mBoneNo", p->mBoneNo);
        field("mOffsetPos", p->mOffsetPos);
    }
};

template <>
struct ddon_fields<::cEmStatusAdj> {
    static constexpr const char* name = "cEmStatusAdj";
    template <class Field>
    static void each(const ::cEmStatusAdj* p, Field field) {
        field("mDamageAtkAdj", p->mDamageAtkAdj);
        field("mShrinkAtkAdj", p->mShrinkAtkAdj);
        field("mBlowAtkAdj", p->mBlowAtkAdj);
        field("mStaminaDamageAtkAdj", p->mStaminaDamageAtkAdj);
        field("mOcdAtkAdj", p->mOcdAtkAdj);
    }
};

template <>
struct ddon_fields<::cEmWarpParam> {
    static constexpr const char* name = "cEmWarpParam";
    template <class Field>
    static void each(const ::cEmWarpParam* p, Field field) {
        field("mWarpDist", p->mWarpDist);
        field("mGroundCheckDist", p->mGroundCheckDist);
        field("mIsGroundCheckExtend", p->mIsGroundCheckExtend);
    }
};

template <>
struct ddon_fields<::cEmWeakSafe> {
    static constexpr const char* name = "cEmWeakSafe";
    template <class Field>
    static void each(const ::cEmWeakSafe* p, Field field) {
        field("mParentJntNo", p->mParentJntNo);
        field("mKeepSphereRad", p->mKeepSphereRad);
        field("mSafeJntNo", p->mSafeJntNo);
        field("mOffset", p->mOffset);
    }
};

template <>
struct ddon_fields<::cEmWorkRateTable> {
    static constexpr const char* name = "cEmWorkRateTable";
    template <class Field>
    static void each(const ::cEmWorkRateTable* p, Field field) {
        field("mWorkRate", p->mWorkRate);
        field("mWorkRateStatus", p->mWorkRateStatus);
    }
};

template <>
struct ddon_fields<::cEmblemColorTable> {
    static constexpr const char* name = "cEmblemColorTable";
    template <class Field>
    static void each(const ::cEmblemColorTable* p, Field field) {
        field("mColorNo", p->mColorNo);
        field("mColor", p->mColor);
    }
};

template <>
struct ddon_fields<::cEnemyBloodStain> {
    static constexpr const char* name = "cEnemyBloodStain";
    template <class Field>
    static void each(const ::cEnemyBloodStain* p, Field field) {
        field("mBloodStainType", p->mBloodStainType);
        field("mHpRateLv1", p->mHpRateLv1);
        field("mHpRateLv2", p->mHpRateLv2);
        field("mHpRateLv3", p->mHpRateLv3);
        field("mRegionNoLv1", p->mRegionNoLv1);
        field("mRegionNoLv2", p->mRegionNoLv2);
        field("mRegionNoLv3", p->mRegionNoLv3);
    }
};

template <>
struct ddon_fields<::cEnemyGroup> {
    static constexpr const char* name = "cEnemyGroup";
    template <class Field>
    static void each(const ::cEnemyGroup* p, Field field) {
        field("mEnemyGroupId", p->mEnemyGroupId);
        field("mMsgIndex", p->mMsgIndex);
        field("mEmList", p->mEmList);
    }
};

template <>
struct ddon_fields<::cEnemyLocalEstTable> {
    static constexpr const char* name = "cEnemyLocalEstTable";
    template <class Field>
    static void each(const ::cEnemyLocalEstTable* p, Field field) {
        field("mIdx", p->mIdx);
        field("mSetUpOff", p->mSetUpOff);
        field("mStatus", p->mStatus);
        field("mBitNo", p->mBitNo);
        field("mCheckBit", p->mCheckBit);
        field("mPlayAlways", p->mPlayAlways);
        field("mControlType", p->mControlType);
        field("mControlIndex", p->mControlIndex);
        field("mBitContrlCommand", p->mBitContrlCommand);
    }
};

template <>
struct ddon_fields<::cEnemyLocalShelTable> {
    static constexpr const char* name = "cEnemyLocalShelTable";
    template <class Field>
    static void each(const ::cEnemyLocalShelTable* p, Field field) {
        field("mIdx", p->mIdx);
        field("mShellNo", p->mShellNo);
        field("mSyncFlagMax32", p->mSyncFlagMax32);
        field("mDieIsNoCall", p->mDieIsNoCall);
    }
};

template <>
struct ddon_fields<::cEnemyMaterialTable> {
    static constexpr const char* name = "cEnemyMaterialTable";
    template <class Field>
    static void each(const ::cEnemyMaterialTable* p, Field field) {
        field("mIdx", p->mIdx);
        field("mMaterialType", p->mMaterialType);
        field("mMaterialNo", p->mMaterialNo);
        field("mMaterialWeakPointNo", p->mMaterialWeakPointNo);
        field("mMaterialAnimationType", p->mMaterialAnimationType);
        field("mDieIsNoCall", p->mDieIsNoCall);
    }
};

template <>
struct ddon_fields<::cEnemyReactRes> {
    static constexpr const char* name = "cEnemyReactRes";
    template <class Field>
    static void each(const ::cEnemyReactRes* p, Field field) {
        field("mCountStart", p->mCountStart);
        field("mCountEnd", p->mCountEnd);
        field("mPercent", p->mPercent);
        field("mParam0", p->mParam0);
        field("mParam1", p->mParam1);
    }
};

template <>
struct ddon_fields<::cEnemyStatusChange> {
    static constexpr const char* name = "cEnemyStatusChange";
    template <class Field>
    static void each(const ::cEnemyStatusChange* p, Field field) {
        field("mGroupNo", p->mGroupNo);
        field("mGroupSubNo", p->mGroupSubNo);
        field("mNextGroupSubNo", p->mNextGroupSubNo);
        field("mNextGroupSubOneGo", p->mNextGroupSubOneGo);
        field("mType", p->mType);
        field("mTypeReverse", p->mTypeReverse);
        field("mRepeatSetting", p->mRepeatSetting);
        field("mChangeStatus", p->mChangeStatus);
        field("mSelectNo", p->mSelectNo);
        field("mParam", p->mParam);
        field("mSystemParam", p->mSystemParam);
        field("mSystemParamWait", p->mSystemParamWait);
        field("mBitContrlCommand", p->mBitContrlCommand);
    }
};

template <>
struct ddon_fields<::cEquipPreset> {
    static constexpr const char* name = "cEquipPreset";
    template <class Field>
    static void each(const ::cEquipPreset* p, Field field) {
        field("mItemId", p->mItemId);
    }
};

template <>
struct ddon_fields<::cEquipPresetPalette> {
    static constexpr const char* name = "cEquipPresetPalette";
    template <class Field>
    static void each(const ::cEquipPresetPalette* p, Field field) {
        field("mPresetTagID", p->mPresetTagID);
        field("mPresetOption", p->mPresetOption);
        field("mIconID", p->mIconID);
    }
};

template <>
struct ddon_fields<::cErosionInfoRes> {
    static constexpr const char* name = "cErosionInfoRes";
    template <class Field>
    static void each(const ::cErosionInfoRes* p, Field field) {
        field("mRegenerateTimer", p->mRegenerateTimer);
        field("mCancelTimer", p->mCancelTimer);
    }
};

template <>
struct ddon_fields<::cErosionRegionRes> {
    static constexpr const char* name = "cErosionRegionRes";
    template <class Field>
    static void each(const ::cErosionRegionRes* p, Field field) {
        field("mRegionCategory", p->mRegionCategory);
        field("mRegeneratePriority", p->mRegeneratePriority);
        field("mJointNo", p->mJointNo);
        field("mBreakShlIndex", p->mBreakShlIndex);
        field("mGenerateShlIndex", p->mGenerateShlIndex);
        field("mJointNo2", p->mJointNo2);
        field("mBreakShlIndex2", p->mBreakShlIndex2);
        field("mGenerateShlIndex2", p->mGenerateShlIndex2);
        field("mJointNo3", p->mJointNo3);
        field("mBreakShlIndex3", p->mBreakShlIndex3);
        field("mGenerateShlIndex3", p->mGenerateShlIndex3);
        field("mScaleJointNo", p->mScaleJointNo);
        field("mScaleJointNo2", p->mScaleJointNo2);
        field("mScaleChangeType", p->mScaleChangeType);
    }
};

template <>
struct ddon_fields<::cErosionRegionScaleChange> {
    static constexpr const char* name = "cErosionRegionScaleChange";
    template <class Field>
    static void each(const ::cErosionRegionScaleChange* p, Field field) {
        field("mInitScale", p->mInitScale);
        field("mChangeFrame", p->mChangeFrame);
    }
};

template <>
struct ddon_fields<::cErosionShakeConvert> {
    static constexpr const char* name = "cErosionShakeConvert";
    template <class Field>
    static void each(const ::cErosionShakeConvert* p, Field field) {
        field("mKeyShakesRate", p->mKeyShakesRate);
        field("mAddCoreTime", p->mAddCoreTime);
    }
};

template <>
struct ddon_fields<::cErosionSmallInfoRes> {
    static constexpr const char* name = "cErosionSmallInfoRes";
    template <class Field>
    static void each(const ::cErosionSmallInfoRes* p, Field field) {
        field("mCancelTimer", p->mCancelTimer);
        field("mCancelWaitTimer", p->mCancelWaitTimer);
        field("mScaleActiveRate", p->mScaleActiveRate);
        field("mScaleInActiveMax", p->mScaleInActiveMax);
        field("mScaleInActiveMin", p->mScaleInActiveMin);
    }
};

template <>
struct ddon_fields<::cErosionSuperInfoRes> {
    static constexpr const char* name = "cErosionSuperInfoRes";
    template <class Field>
    static void each(const ::cErosionSuperInfoRes* p, Field field) {
        field("mCorepointType", p->mCorepointType);
        field("mAdjustDamageRate", p->mAdjustDamageRate);
        field("mApearTime", p->mApearTime);
        field("mRegionCategory", p->mRegionCategory);
    }
};

template <>
struct ddon_fields<::cEvaluationTable> {
    static constexpr const char* name = "cEvaluationTable";
    template <class Field>
    static void each(const ::cEvaluationTable* p, Field field) {
        field("mEvalutionCategory", p->mEvalutionCategory);
        field("mEvalutionCategoryMax", p->mEvalutionCategoryMax);
        field("mEvalutionCategoryDecPer", p->mEvalutionCategoryDecPer);
        field("mEvalutionCategoryHosei", p->mEvalutionCategoryHosei);
        field("mEvalutionCategoryEizokuHosei", p->mEvalutionCategoryEizokuHosei);
    }
};

template <>
struct ddon_fields<::cEventParam> {
    static constexpr const char* name = "cEventParam";
    template <class Field>
    static void each(const ::cEventParam* p, Field field) {
        field("mType", p->mType);
        field("mStage", p->mStage);
        field("mEvNo", p->mEvNo);
        field("mFlag", p->mFlag);
        field("mFname", p->mFname);
        field("mQuestId", p->mQuestId);
        field("mLightCtrl", p->mLightCtrl);
        field("mStartFadeType", p->mStartFadeType);
        field("mEndFadeType", p->mEndFadeType);
        field("mSubMixerBefore", p->mSubMixerBefore);
        field("mSubMixerAfter", p->mSubMixerAfter);
        field("mOmList", p->mOmList);
        field("mOmAQCScale", p->mOmAQCScale);
        field("mVersion", p->mVersion);
    }
};

template <>
struct ddon_fields<::cFacialEditJointPreset> {
    static constexpr const char* name = "cFacialEditJointPreset";
    template <class Field>
    static void each(const ::cFacialEditJointPreset* p, Field field) {
        field("mJntNo", p->mJntNo);
        field("mTrans", p->mTrans);
        field("mRot", p->mRot);
        field("mScale", p->mScale);
    }
};

template <>
struct ddon_fields<::cFatAdjust> {
    static constexpr const char* name = "cFatAdjust";
    template <class Field>
    static void each(const ::cFatAdjust* p, Field field) {
        field("mThreshold", p->mThreshold);
        field("mRot", p->mRot);
        field("mTrans", p->mTrans);
    }
};

template <>
struct ddon_fields<::rFieldMapData::Data> {
    static constexpr const char* name = "rFieldMapData::Data";
    template <class Field>
    static void each(const ::rFieldMapData::Data* p, Field field) {
        field("mType", p->mType);
        field("mMessId", p->mMessId);
        field("mSpotMessId", p->mSpotMessId);
        field("mID", p->mID);
        field("mStageNo", p->mStageNo);
        field("mPoint", p->mPoint);
        field("mWorldPos", p->mWorldPos);
        field("mDispWideMap", p->mDispWideMap);
        field("mVersion", p->mVersion);
        field("mQuestId", p->mQuestId);
    }
};

template <>
struct ddon_fields<::cFurnitureData> {
    static constexpr const char* name = "cFurnitureData";
    template <class Field>
    static void each(const ::cFurnitureData* p, Field field) {
        field("mOmId", p->mOmId);
        field("mPos", p->mPos);
        field("mAngle", p->mAngle);
    }
};

template <>
struct ddon_fields<::cFurnitureGroup> {
    static constexpr const char* name = "cFurnitureGroup";
    template <class Field>
    static void each(const ::cFurnitureGroup* p, Field field) {
        field("mID", p->mID);
        field("mCameraNo", p->mCameraNo);
        field("mGmdIdx", p->mGmdIdx);
        field("mSortNo", p->mSortNo);
    }
};

template <>
struct ddon_fields<::cFurnitureItem> {
    static constexpr const char* name = "cFurnitureItem";
    template <class Field>
    static void each(const ::cFurnitureItem* p, Field field) {
        field("mItemId", p->mItemId);
        field("mLayoutId", p->mLayoutId);
        field("mOmId", p->mOmId);
    }
};

template <>
struct ddon_fields<::cFurnitureLayout> {
    static constexpr const char* name = "cFurnitureLayout";
    template <class Field>
    static void each(const ::cFurnitureLayout* p, Field field) {
        field("mID", p->mID);
        field("mGroupId", p->mGroupId);
        field("mIsRemovable", p->mIsRemovable);
        field("mSortNo", p->mSortNo);
        field("mGmdIdx", p->mGmdIdx);
    }
};

template <>
struct ddon_fields<::cGUIDogmaOrbRes> {
    static constexpr const char* name = "cGUIDogmaOrbRes";
    template <class Field>
    static void each(const ::cGUIDogmaOrbRes* p, Field field) {
        field("mElementId", p->mElementId);
        field("mParamType", p->mParamType);
        field("mParamId", p->mParamId);
        field("mParamValue", p->mParamValue);
        field("mRequireOrb", p->mRequireOrb);
        field("mIconNo", p->mIconNo);
    }
};

template <>
struct ddon_fields<::cGatheringItem> {
    static constexpr const char* name = "cGatheringItem";
    template <class Field>
    static void each(const ::cGatheringItem* p, Field field) {
        field("mItemNo", p->mItemNo);
        field("mType", p->mType);
    }
};

template <>
struct ddon_fields<::cHeadCtrl> {
    static constexpr const char* name = "cHeadCtrl";
    template <class Field>
    static void each(const ::cHeadCtrl* p, Field field) {
        field("mJntNo", p->mJntNo);
        field("mAngleBlend", p->mAngleBlend);
        field("mAngleLimit", p->mAngleLimit);
        field("mLocal", p->mLocal);
        field("mLocalAxis", p->mLocalAxis);
        field("mPitchBlend", p->mPitchBlend);
        field("mPitchLimit", p->mPitchLimit);
    }
};

template <>
struct ddon_fields<::cHumanEnemyCustomSkill> {
    static constexpr const char* name = "cHumanEnemyCustomSkill";
    template <class Field>
    static void each(const ::cHumanEnemyCustomSkill* p, Field field) {
        field("mId", p->mId);
        field("mCustomSkill0", p->mCustomSkill0);
        field("mCustomSkill1", p->mCustomSkill1);
        field("mCustomSkill2", p->mCustomSkill2);
        field("mCustomSkill3", p->mCustomSkill3);
        field("mCustomLevel0", p->mCustomLevel0);
        field("mCustomLevel1", p->mCustomLevel1);
        field("mCustomLevel2", p->mCustomLevel2);
        field("mCustomLevel3", p->mCustomLevel3);
    }
};

template <>
struct ddon_fields<::cHumanEnemyEquip> {
    static constexpr const char* name = "cHumanEnemyEquip";
    template <class Field>
    static void each(const ::cHumanEnemyEquip* p, Field field) {
        field("mId", p->mId);
        field("mMainWeaponId", p->mMainWeaponId);
        field("mSubWeaponId", p->mSubWeaponId);
        field("mWearTopId", p->mWearTopId);
        field("mWearBottomId", p->mWearBottomId);
        field("mHeadId", p->mHeadId);
        field("mArmorId", p->mArmorId);
        field("mHandId", p->mHandId);
        field("mLegId", p->mLegId);
        field("mAccessoryId", p->mAccessoryId);
        field("mJewelry", p->mJewelry);
    }
};

template <>
struct ddon_fields<::cHumanEnemyParam> {
    static constexpr const char* name = "cHumanEnemyParam";
    template <class Field>
    static void each(const ::cHumanEnemyParam* p, Field field) {
        field("mMaxHp", p->mMaxHp);
        field("mGuardDef", p->mGuardDef);
        field("mWepAtk", p->mWepAtk);
        field("mWepMAtk", p->mWepMAtk);
        field("mGuardCounterCnt", p->mGuardCounterCnt);
        field("mReturnTerritoryContTime", p->mReturnTerritoryContTime);
        field("mBeardownEffective", p->mBeardownEffective);
    }
};

template <>
struct ddon_fields<::cHumanEnemyPreset> {
    static constexpr const char* name = "cHumanEnemyPreset";
    template <class Field>
    static void each(const ::cHumanEnemyPreset* p, Field field) {
        field("mId", p->mId);
        field("mCustomSkillListId", p->mCustomSkillListId);
        field("mEquipListId", p->mEquipListId);
        field("mEditType", p->mEditType);
        field("mIsDisableMontageRandam", p->mIsDisableMontageRandam);
        field("mIsDisableBeginBattleVoice", p->mIsDisableBeginBattleVoice);
        field("mIsOriginalCustomSkillArc", p->mIsOriginalCustomSkillArc);
    }
};

template <>
struct ddon_fields<::cIKCtrl> {
    static constexpr const char* name = "cIKCtrl";
    template <class Field>
    static void each(const ::cIKCtrl* p, Field field) {
        field("mDummy", p->mDummy);
    }
};

template <>
struct ddon_fields<::nJobParam::cJobInfo> {
    static constexpr const char* name = "nJobParam::cJobInfo";
    template <class Field>
    static void each(const ::nJobParam::cJobInfo* p, Field field) {
        field("mLv_pri", p->mLv_pri);
        field("mExp_pri", p->mExp_pri);
        field("mAtk_pri", p->mAtk_pri);
        field("mDef_pri", p->mDef_pri);
        field("mMAtk_pri", p->mMAtk_pri);
        field("mMDef_pri", p->mMDef_pri);
        field("mStrength_pri", p->mStrength_pri);
        field("mDownPower_pri", p->mDownPower_pri);
        field("mShakePower_pri", p->mShakePower_pri);
        field("mStanPower_pri", p->mStanPower_pri);
        field("mConstitution_pri", p->mConstitution_pri);
        field("mGuts_pri", p->mGuts_pri);
        field("mJobPoint_pri", p->mJobPoint_pri);
        field("mFireResist_pri", p->mFireResist_pri);
        field("mIceResist_pri", p->mIceResist_pri);
        field("mThunderResist_pri", p->mThunderResist_pri);
        field("mHolyResist_pri", p->mHolyResist_pri);
        field("mDarkResist_pri", p->mDarkResist_pri);
        field("mSpreadResist_pri", p->mSpreadResist_pri);
        field("mFreezeResist_pri", p->mFreezeResist_pri);
        field("mShockResist_pri", p->mShockResist_pri);
        field("mAbsorbResist_pri", p->mAbsorbResist_pri);
        field("mDarkElmResist_pri", p->mDarkElmResist_pri);
        field("mPoisonResist_pri", p->mPoisonResist_pri);
        field("mSlowResist_pri", p->mSlowResist_pri);
        field("mSleepResist_pri", p->mSleepResist_pri);
        field("mStunResist_pri", p->mStunResist_pri);
        field("mWetResist_pri", p->mWetResist_pri);
        field("mOilResist_pri", p->mOilResist_pri);
        field("mSealResist_pri", p->mSealResist_pri);
        field("mCurseResist_pri", p->mCurseResist_pri);
        field("mSoftResist_pri", p->mSoftResist_pri);
        field("mStoneResist_pri", p->mStoneResist_pri);
        field("mGoldResist_pri", p->mGoldResist_pri);
        field("mFireReduceResist_pri", p->mFireReduceResist_pri);
        field("mIceReduceResist_pri", p->mIceReduceResist_pri);
        field("mThunderReduceResist_pri", p->mThunderReduceResist_pri);
        field("mHolyReduceResist_pri", p->mHolyReduceResist_pri);
        field("mDarkReduceResist_pri", p->mDarkReduceResist_pri);
        field("mAtkDownResist_pri", p->mAtkDownResist_pri);
        field("mDefDownResist_pri", p->mDefDownResist_pri);
        field("mMAtkDownResist_pri", p->mMAtkDownResist_pri);
        field("mMDefDownResist_pri", p->mMDefDownResist_pri);
        field("mErosionResist_pri", p->mErosionResist_pri);
        field("mItemSealResist_pri", p->mItemSealResist_pri);
    }
};

template <>
struct ddon_fields<::cIncreaseParam2> {
    static constexpr const char* name = "cIncreaseParam2";
    template <class Field>
    static void each(const ::cIncreaseParam2* p, Field field) {
        field("mLv", p->mLv);
        field("mAtk", p->mAtk);
        field("mDef", p->mDef);
        field("mMAtk", p->mMAtk);
        field("mMDef", p->mMDef);
    }
};

template <>
struct ddon_fields<::cJobMasterCtrl> {
    static constexpr const char* name = "cJobMasterCtrl";
    template <class Field>
    static void each(const ::cJobMasterCtrl* p, Field field) {
        field("mJobId", p->mJobId);
        field("mStartJobLevel", p->mStartJobLevel);
        field("mFirstTalkGrpSerial", p->mFirstTalkGrpSerial);
        field("mTraningTalkGrpSerial", p->mTraningTalkGrpSerial);
        field("mFirstOrderTalkGrpSerial", p->mFirstOrderTalkGrpSerial);
        field("mJobTutorialQuestId", p->mJobTutorialQuestId);
        field("mJobMasterTutorialQuestId", p->mJobMasterTutorialQuestId);
        field("mAreaId", p->mAreaId);
        field("mAreaRank", p->mAreaRank);
    }
};

template <>
struct ddon_fields<::cJointEx2> {
    static constexpr const char* name = "cJointEx2";
    template <class Field>
    static void each(const ::cJointEx2* p, Field field) {
        field("mJntNo", p->mJntNo);
        field("mRefJntNo", p->mRefJntNo);
        field("mAxis", p->mAxis);
        field("mLimitAxis", p->mLimitAxis);
        field("mRate", p->mRate);
        field("mTwistRate", p->mTwistRate);
        field("mRotAdd", p->mRotAdd);
        field("mLimitMin", p->mLimitMin);
        field("mLimitMax", p->mLimitMax);
    }
};

template <>
struct ddon_fields<::cJointInfo> {
    static constexpr const char* name = "cJointInfo";
    template <class Field>
    static void each(const ::cJointInfo* p, Field field) {
        field("mJntNo", p->mJntNo);
        field("mAttr", p->mAttr);
        field("mRadius", p->mRadius);
        field("mOfsPos", p->mOfsPos);
        field("mJointInfoID", p->mJointInfoID);
    }
};

template <>
struct ddon_fields<::cJointOrder> {
    static constexpr const char* name = "cJointOrder";
    template <class Field>
    static void each(const ::cJointOrder* p, Field field) {
        field("mNum", p->mNum);
        field("mpJointTable", p->mpJointTable);
    }
};

template <>
struct ddon_fields<::cJumpParam> {
    static constexpr const char* name = "cJumpParam";
    template <class Field>
    static void each(const ::cJumpParam* p, Field field) {
        field("mSpeedY", p->mSpeedY);
        field("mSpeedZ", p->mSpeedZ);
        field("mGravity", p->mGravity);
        field("mDampingZ", p->mDampingZ);
        field("mAddMoveSpeedXZ", p->mAddMoveSpeedXZ);
        field("mIsAwakening", p->mIsAwakening);
        field("mAwakeJumpAdd", p->mAwakeJumpAdd);
        field("mComment", p->mComment);
    }
};

template <>
struct ddon_fields<::nKeyConfigTextTable::cKeyText> {
    static constexpr const char* name = "nKeyConfigTextTable::cKeyText";
    template <class Field>
    static void each(const ::nKeyConfigTextTable::cKeyText* p, Field field) {
        field("mKeyCustom", p->mKeyCustom);
        field("mDetailMsgId", p->mDetailMsgId);
        field("mSortNo", p->mSortNo);
        field("mGroupMsgId", p->mGroupMsgId);
        field("mSerialNumber", p->mSerialNumber);
        field("mCustomSortNo", p->mCustomSortNo);
    }
};

template <>
struct ddon_fields<::cKeyCustomParam> {
    static constexpr const char* name = "cKeyCustomParam";
    template <class Field>
    static void each(const ::cKeyCustomParam* p, Field field) {
        field("mKbc", p->mKbc);
        field("mOverlapGroup", p->mOverlapGroup);
        field("mGmdId", p->mGmdId);
        field("mKbmFlags", p->mKbmFlags);
        field("mKey", p->mKey);
        field("mBtn", p->mBtn);
        field("mPadFlags", p->mPadFlags);
        field("mPadFlags2", p->mPadFlags2);
        field("mPad", p->mPad);
        field("mPad2", p->mPad2);
    }
};

template <>
struct ddon_fields<::cLargeCameraParam> {
    static constexpr const char* name = "cLargeCameraParam";
    template <class Field>
    static void each(const ::cLargeCameraParam* p, Field field) {
        field("mEmId", p->mEmId);
        field("mRange1", p->mRange1);
        field("mRange2", p->mRange2);
        field("mCamera", p->mCamera);
        field("mGroup", p->mGroup);
    }
};

template <>
struct ddon_fields<::cLayoutPreset> {
    static constexpr const char* name = "cLayoutPreset";
    template <class Field>
    static void each(const ::cLayoutPreset* p, Field field) {
        field("mKeyword", p->mKeyword);
        field("mCtrlType", p->mCtrlType);
        field("mID", p->mID);
    }
};

template <>
struct ddon_fields<::cLegCtrl> {
    static constexpr const char* name = "cLegCtrl";
    template <class Field>
    static void each(const ::cLegCtrl* p, Field field) {
        field("mValue", p->mValue);
    }
};

template <>
struct ddon_fields<::rLocationData::Data> {
    static constexpr const char* name = "rLocationData::Data";
    template <class Field>
    static void each(const ::rLocationData::Data* p, Field field) {
        field("mPos", p->mPos);
        field("mRadius", p->mRadius);
        field("mAngle", p->mAngle);
        field("mRange", p->mRange);
        field("mMessageNo", p->mMessageNo);
        field("mType", p->mType);
        field("mWarpPointId", p->mWarpPointId);
        field("mSafeZone", p->mSafeZone);
        field("mVersion", p->mVersion);
    }
};

template <>
struct ddon_fields<::cMagicChantParam> {
    static constexpr const char* name = "cMagicChantParam";
    template <class Field>
    static void each(const ::cMagicChantParam* p, Field field) {
        field("mChantMot", p->mChantMot);
        field("mChantTime_Gi", p->mChantTime_Gi);
        field("mEndType", p->mEndType);
        field("mIsChant2", p->mIsChant2);
        field("mChant2Mot", p->mChant2Mot);
        field("mChant2Time_Gi", p->mChant2Time_Gi);
        field("mIsSetCustomChantTime", p->mIsSetCustomChantTime);
        field("mCustomChantTime_Gi", p->mCustomChantTime_Gi);
        field("mSetType", p->mSetType);
        field("mIsConst", p->mIsConst);
        field("mJointNo", p->mJointNo);
        field("mShotPosOffset", p->mShotPosOffset);
        field("mNoneLockOnPos", p->mNoneLockOnPos);
        field("mNoneLockOnPosNext", p->mNoneLockOnPosNext);
        field("mShotOption", p->mShotOption);
        field("mShotMot", p->mShotMot);
        field("mIsMotLoop", p->mIsMotLoop);
        field("mShotLoopingTime", p->mShotLoopingTime);
        field("mIsUseShotLimitXAngle", p->mIsUseShotLimitXAngle);
        field("mShotLimitXAngle", p->mShotLimitXAngle);
        field("mEndMotion", p->mEndMotion);
        field("mChantCameraNumber", p->mChantCameraNumber);
        field("mShotCameraNumber", p->mShotCameraNumber);
        field("mEndCameraNumber", p->mEndCameraNumber);
        field("mShlBornFrame", p->mShlBornFrame);
        field("mShlGroupNumber", p->mShlGroupNumber);
        field("mShlIndexNumber", p->mShlIndexNumber);
        field("mShlGroupNumberNext", p->mShlGroupNumberNext);
        field("mShlIndexNumberNext", p->mShlIndexNumberNext);
        field("mIsCanMove", p->mIsCanMove);
        field("mChantAttribute", p->mChantAttribute);
        field("mIsUseChantCommand", p->mIsUseChantCommand);
        field("mChantCommandLevel", p->mChantCommandLevel);
        field("mMagocCommandNo", p->mMagocCommandNo);
        field("mIsUseAutoRock", p->mIsUseAutoRock);
        field("mAutoRockRange", p->mAutoRockRange);
        field("mAutoRockAngle", p->mAutoRockAngle);
        field("mChant2EffectIndex", p->mChant2EffectIndex);
        field("mChant2EffectNumber", p->mChant2EffectNumber);
        field("mChant2EffectFrame", p->mChant2EffectFrame);
        field("mChant2SeFrame", p->mChant2SeFrame);
        field("mIsAimTargetSpot", p->mIsAimTargetSpot);
        field("mAimTargetSpotMaxRange", p->mAimTargetSpotMaxRange);
        field("mAimTargetSpotMinRange", p->mAimTargetSpotMinRange);
        field("mIsNoChantSe", p->mIsNoChantSe);
        field("mAddHealHate", p->mAddHealHate);
    }
};

template <>
struct ddon_fields<::cMagicCommandWord> {
    static constexpr const char* name = "cMagicCommandWord";
    template <class Field>
    static void each(const ::cMagicCommandWord* p, Field field) {
        field("mWord", p->mWord);
    }
};

template <>
struct ddon_fields<::rMapSpotData::Data> {
    static constexpr const char* name = "rMapSpotData::Data";
    template <class Field>
    static void each(const ::rMapSpotData::Data* p, Field field) {
        field("mPos", p->mPos);
        field("mMessId", p->mMessId);
        field("mFloorNo", p->mFloorNo);
        field("mGroupNo", p->mGroupNo);
        field("mFloorCheck", p->mFloorCheck);
    }
};

template <>
struct ddon_fields<::rMapSpotStageList::Data> {
    static constexpr const char* name = "rMapSpotStageList::Data";
    template <class Field>
    static void each(const ::rMapSpotStageList::Data* p, Field field) {
        field("mStageNo", p->mStageNo);
    }
};

template <>
struct ddon_fields<::cMotionFilter> {
    static constexpr const char* name = "cMotionFilter";
    template <class Field>
    static void each(const ::cMotionFilter* p, Field field) {
        field("mMin", p->mMin);
        field("mMiddle", p->mMiddle);
        field("mMax", p->mMax);
    }
};

template <>
struct ddon_fields<::cMotionParam> {
    static constexpr const char* name = "cMotionParam";
    template <class Field>
    static void each(const ::cMotionParam* p, Field field) {
        field("mInterFrame", p->mInterFrame);
        field("mIsContinue", p->mIsContinue);
        field("mIKFlag", p->mIKFlag);
        field("mIKFlagFSM", p->mIKFlagFSM);
    }
};

template <>
struct ddon_fields<::cMyRoomActParam> {
    static constexpr const char* name = "cMyRoomActParam";
    template <class Field>
    static void each(const ::cMyRoomActParam* p, Field field) {
        field("mPos", p->mPos);
        field("mAngleY", p->mAngleY);
        field("mWaypoint", p->mWaypoint);
        field("mNpcMotNo", p->mNpcMotNo);
        field("mStartIdx", p->mStartIdx);
        field("mNeedOM", p->mNeedOM);
        field("mMessage", p->mMessage);
        field("mCondition", p->mCondition);
        field("mLinkActNo", p->mLinkActNo);
        field("mLinkActLv", p->mLinkActLv);
        field("mChangeEquip", p->mChangeEquip);
        field("mIsGriffin", p->mIsGriffin);
        field("mIsNotAvoid", p->mIsNotAvoid);
        field("mIsSingle", p->mIsSingle);
        field("mNeedOM2", p->mNeedOM2);
        field("mNeedOM3", p->mNeedOM3);
        field("mNeedOM4", p->mNeedOM4);
        field("mNeedOM5", p->mNeedOM5);
    }
};

template <>
struct ddon_fields<::cNamedParam> {
    static constexpr const char* name = "cNamedParam";
    template <class Field>
    static void each(const ::cNamedParam* p, Field field) {
        field("mID", p->mID);
        field("mType", p->mType);
        field("mHpRate", p->mHpRate);
        field("mExperience", p->mExperience);
        field("mAttackBasePhys", p->mAttackBasePhys);
        field("mAttackWepPhys", p->mAttackWepPhys);
        field("mDefenceBasePhys", p->mDefenceBasePhys);
        field("mDefenceWepPhys", p->mDefenceWepPhys);
        field("mAttackBaseMagic", p->mAttackBaseMagic);
        field("mAttackWepMagic", p->mAttackWepMagic);
        field("mDefenceBaseMagic", p->mDefenceBaseMagic);
        field("mDefenceWepMagic", p->mDefenceWepMagic);
        field("mPower", p->mPower);
        field("mGuardDefenceBase", p->mGuardDefenceBase);
        field("mGuardDefenceWep", p->mGuardDefenceWep);
        field("mShrinkEnduranceMain", p->mShrinkEnduranceMain);
        field("mBlowEnduranceMain", p->mBlowEnduranceMain);
        field("mDownEnduranceMain", p->mDownEnduranceMain);
        field("mShakeEnduranceMain", p->mShakeEnduranceMain);
        field("mHpSub", p->mHpSub);
        field("mShrinkEnduranceSub", p->mShrinkEnduranceSub);
        field("mBlowEnduranceSub", p->mBlowEnduranceSub);
        field("mOcdEndurance", p->mOcdEndurance);
        field("mAilmentDamage", p->mAilmentDamage);
    }
};

template <>
struct ddon_fields<::rAcquirement::cNormalSkillData> {
    static constexpr const char* name = "rAcquirement::cNormalSkillData";
    template <class Field>
    static void each(const ::rAcquirement::cNormalSkillData* p, Field field) {
        field("mNeedJp", p->mNeedJp);
        field("mNeedLv", p->mNeedLv);
        field("mSkillNo", p->mSkillNo);
        field("mIconId", p->mIconId);
        field("mIndex", p->mIndex);
        field("mMsgIndex", p->mMsgIndex);
        field("mCategory", p->mCategory);
        field("mPreSkillIndex", p->mPreSkillIndex);
        field("mSlotNo", p->mSlotNo);
    }
};

template <>
struct ddon_fields<::cNpcConstItem> {
    static constexpr const char* name = "cNpcConstItem";
    template <class Field>
    static void each(const ::cNpcConstItem* p, Field field) {
        field("mMTag", p->mMTag);
        field("mOffset", p->mOffset);
    }
};

template <>
struct ddon_fields<::cNpcCustomSkill> {
    static constexpr const char* name = "cNpcCustomSkill";
    template <class Field>
    static void each(const ::cNpcCustomSkill* p, Field field) {
        field("mThinkId", p->mThinkId);
        field("mCustomSkill1", p->mCustomSkill1);
        field("mCustomSkill2", p->mCustomSkill2);
        field("mCustomSkill3", p->mCustomSkill3);
        field("mCustomSkill4", p->mCustomSkill4);
        field("mCustomSkillLv1", p->mCustomSkillLv1);
        field("mCustomSkillLv2", p->mCustomSkillLv2);
        field("mCustomSkillLv3", p->mCustomSkillLv3);
        field("mCustomSkillLv4", p->mCustomSkillLv4);
        field("mNormalSkillBit", p->mNormalSkillBit);
    }
};

template <>
struct ddon_fields<::cNpcIsNoSetPS3> {
    static constexpr const char* name = "cNpcIsNoSetPS3";
    template <class Field>
    static void each(const ::cNpcIsNoSetPS3* p, Field field) {
        field("mStageNo", p->mStageNo);
        field("mGroupNo", p->mGroupNo);
        field("mUnitNo", p->mUnitNo);
        field("mQuestId", p->mQuestId);
    }
};

template <>
struct ddon_fields<::cNpcIsUseJobParamEx> {
    static constexpr const char* name = "cNpcIsUseJobParamEx";
    template <class Field>
    static void each(const ::cNpcIsUseJobParamEx* p, Field field) {
        field("mStageNo", p->mStageNo);
        field("mGroupNo", p->mGroupNo);
        field("mUnitNo", p->mUnitNo);
        field("mQuestId", p->mQuestId);
    }
};

template <>
struct ddon_fields<::cNpcMeetingPlace> {
    static constexpr const char* name = "cNpcMeetingPlace";
    template <class Field>
    static void each(const ::cNpcMeetingPlace* p, Field field) {
        field("mNpcId", p->mNpcId);
        field("mStageNo", p->mStageNo);
        field("mStartPosNo", p->mStartPosNo);
    }
};

template <>
struct ddon_fields<::cOcdElectricParam> {
    static constexpr const char* name = "cOcdElectricParam";
    template <class Field>
    static void each(const ::cOcdElectricParam* p, Field field) {
        field("mJointNo", p->mJointNo);
    }
};

template <>
struct ddon_fields<::cOcdImmuneParamRes> {
    static constexpr const char* name = "cOcdImmuneParamRes";
    template <class Field>
    static void each(const ::cOcdImmuneParamRes* p, Field field) {
        field("mOcdUID", p->mOcdUID);
        field("mImmuneRate", p->mImmuneRate);
        field("mImmuneNum", p->mImmuneNum);
    }
};

template <>
struct ddon_fields<::cOcdIrAdj> {
    static constexpr const char* name = "cOcdIrAdj";
    template <class Field>
    static void each(const ::cOcdIrAdj* p, Field field) {
        field("mLv", p->mLv);
        field("mOcdRank", p->mOcdRank);
    }
};

template <>
struct ddon_fields<::cOcdIrAdjPL> {
    static constexpr const char* name = "cOcdIrAdjPL";
    template <class Field>
    static void each(const ::cOcdIrAdjPL* p, Field field) {
        field("mItemLank", p->mItemLank);
        field("mOcdRank", p->mOcdRank);
    }
};

template <>
struct ddon_fields<::cOcdPriorityParam> {
    static constexpr const char* name = "cOcdPriorityParam";
    template <class Field>
    static void each(const ::cOcdPriorityParam* p, Field field) {
        field("mOcdUID", p->mOcdUID);
        field("mOcdClass", p->mOcdClass);
        field("mOcdLank", p->mOcdLank);
        field("mIsMultiApply", p->mIsMultiApply);
        field("mIsMultiNumLimit", p->mIsMultiNumLimit);
        field("mMultiApplyNum", p->mMultiApplyNum);
        field("mIsAnnihilateGoodOcd", p->mIsAnnihilateGoodOcd);
        field("mIsAnnihilateBadOcd", p->mIsAnnihilateBadOcd);
        field("mIsAnnihilateEnchantOcd", p->mIsAnnihilateEnchantOcd);
        field("mIsAnnihilateHumanOcd", p->mIsAnnihilateHumanOcd);
        field("mIsAnnihilateEnemyOcd", p->mIsAnnihilateEnemyOcd);
    }
};

template <>
struct ddon_fields<::cOcdStatusParamRes> {
    static constexpr const char* name = "cOcdStatusParamRes";
    template <class Field>
    static void each(const ::cOcdStatusParamRes* p, Field field) {
        field("mOcdUID", p->mOcdUID);
        field("mIsEffective", p->mIsEffective);
        field("mEndurance", p->mEndurance);
        field("mIsTimeRecover", p->mIsTimeRecover);
        field("mActiveTime", p->mActiveTime);
        field("mCureWaitTime", p->mCureWaitTime);
        field("mCureValue", p->mCureValue);
        field("mFreeParam0", p->mFreeParam0);
        field("mFreeParam1", p->mFreeParam1);
        field("mEnduranceCheatCheck", p->mEnduranceCheatCheck);
        field("mActiveTimeCheatCheck", p->mActiveTimeCheatCheck);
        field("mCureValueCheatCheck", p->mCureValueCheatCheck);
        field("mFreeParam0CheatCheck", p->mFreeParam0CheatCheck);
        field("mFreeParam1CheatCheck", p->mFreeParam1CheatCheck);
    }
};

template <>
struct ddon_fields<::cParentRegionStatusParam> {
    static constexpr const char* name = "cParentRegionStatusParam";
    template <class Field>
    static void each(const ::cParentRegionStatusParam* p, Field field) {
        field("mNo", p->mNo);
        field("mRegionCategory", p->mRegionCategory);
        field("mIsReGenerate", p->mIsReGenerate);
        field("mRegenerateProprirty", p->mRegenerateProprirty);
        field("mHpMax", p->mHpMax);
        field("mShPMax", p->mShPMax);
        field("mShPSpeed", p->mShPSpeed);
        field("mShPResetTimerMax", p->mShPResetTimerMax);
        field("mBlPMax", p->mBlPMax);
        field("mBlPSpeed", p->mBlPSpeed);
        field("mBlResetTimerMax", p->mBlResetTimerMax);
        field("mDownPMax", p->mDownPMax);
        field("mDownPSpeed", p->mDownPSpeed);
        field("mDownPResetTimerMax", p->mDownPResetTimerMax);
        field("mShakePMax", p->mShakePMax);
        field("mShakePSpeed", p->mShakePSpeed);
        field("mShakeResetTimerMax", p->mShakeResetTimerMax);
        field("mRageShrinkMax", p->mRageShrinkMax);
        field("mIsDamageToMain", p->mIsDamageToMain);
        field("mBreakReactionNo", p->mBreakReactionNo);
        field("mpBreakInfo", p->mpBreakInfo);
        field("mHPForEdit", p->mHPForEdit);
    }
};

template <>
struct ddon_fields<::cPartnerReactParam> {
    static constexpr const char* name = "cPartnerReactParam";
    template <class Field>
    static void each(const ::cPartnerReactParam* p, Field field) {
        field("mIsNmlAct", p->mIsNmlAct);
        field("mActNo", p->mActNo);
        field("mNpcMotNo", p->mNpcMotNo);
        field("mNpcMotNo2", p->mNpcMotNo2);
        field("mNpcMotNo3", p->mNpcMotNo3);
        field("mNpcMotNo4", p->mNpcMotNo4);
    }
};

template <>
struct ddon_fields<::cPartsCtrlTable> {
    static constexpr const char* name = "cPartsCtrlTable";
    template <class Field>
    static void each(const ::cPartsCtrlTable* p, Field field) {
        field("mPartsKeyNo", p->mPartsKeyNo);
        field("mPartsDisp", p->mPartsDisp);
    }
};

template <>
struct ddon_fields<::cPlayerExpTable> {
    static constexpr const char* name = "cPlayerExpTable";
    template <class Field>
    static void each(const ::cPlayerExpTable* p, Field field) {
        field("mNeedExp", p->mNeedExp);
        field("mGainJobPoint", p->mGainJobPoint);
    }
};

template <>
struct ddon_fields<::cPrioThkCode> {
    static constexpr const char* name = "cPrioThkCode";
    template <class Field>
    static void each(const ::cPrioThkCode* p, Field field) {
        field("mCommands", p->mCommands);
        field("mPrio", p->mPrio);
        field("mID", p->mID);
        field("mDisableOrder", p->mDisableOrder);
        field("mDisableTypeFlag", p->mDisableTypeFlag);
        field("mCodeFlag", p->mCodeFlag);
    }
};

template <>
struct ddon_fields<::cPrologueHmStatus> {
    static constexpr const char* name = "cPrologueHmStatus";
    template <class Field>
    static void each(const ::cPrologueHmStatus* p, Field field) {
        field("mJob", p->mJob);
        field("mLv", p->mLv);
        field("mAtk", p->mAtk);
        field("mDef", p->mDef);
        field("mMAtk", p->mMAtk);
        field("mMDef", p->mMDef);
        field("mCustomId1", p->mCustomId1);
        field("mCustomId2", p->mCustomId2);
        field("mCustomId3", p->mCustomId3);
        field("mCustomId4", p->mCustomId4);
        field("mCustomId1Lv", p->mCustomId1Lv);
        field("mCustomId2Lv", p->mCustomId2Lv);
        field("mCustomId3Lv", p->mCustomId3Lv);
        field("mCustomId4Lv", p->mCustomId4Lv);
        field("mNormalId1", p->mNormalId1);
        field("mNormalId2", p->mNormalId2);
        field("mNormalId3", p->mNormalId3);
    }
};

template <>
struct ddon_fields<::cPushRate> {
    static constexpr const char* name = "cPushRate";
    template <class Field>
    static void each(const ::cPushRate* p, Field field) {
        field("mRate", p->mRate);
    }
};

template <>
struct ddon_fields<::cQuestHistoryData> {
    static constexpr const char* name = "cQuestHistoryData";
    template <class Field>
    static void each(const ::cQuestHistoryData* p, Field field) {
        field("mQuestId", p->mQuestId);
        field("mImageId", p->mImageId);
        field("mSortId", p->mSortId);
    }
};

template <>
struct ddon_fields<::cQuestSequence> {
    static constexpr const char* name = "cQuestSequence";
    template <class Field>
    static void each(const ::cQuestSequence* p, Field field) {
        field("mSeqNo", p->mSeqNo);
        field("mQstId", p->mQstId);
    }
};

template <>
struct ddon_fields<::cRage> {
    static constexpr const char* name = "cRage";
    template <class Field>
    static void each(const ::cRage* p, Field field) {
        field("mEnable", p->mEnable);
        field("mStatusStartHpPer", p->mStatusStartHpPer);
        field("mStatusEndHpPer", p->mStatusEndHpPer);
        field("mMindStatus", p->mMindStatus);
        field("mMindStatusFrameMax", p->mMindStatusFrameMax);
        field("mMindStatusForced", p->mMindStatusForced);
        field("mMindStatusFrame", p->mMindStatusFrame);
        field("mNowMindStatus", p->mNowMindStatus);
    }
};

template <>
struct ddon_fields<::cReaction> {
    static constexpr const char* name = "cReaction";
    template <class Field>
    static void each(const ::cReaction* p, Field field) {
        field("mReactCondition", p->mReactCondition);
        field("mAllCondition", p->mAllCondition);
        field("mReactTrigger", p->mReactTrigger);
        field("mReactAction", p->mReactAction);
        field("mForceReaction", p->mForceReaction);
        field("mActPrio", p->mActPrio);
        field("mOptionFlg", p->mOptionFlg);
    }
};

template <>
struct ddon_fields<::cReplaceWardGmdList> {
    static constexpr const char* name = "cReplaceWardGmdList";
    template <class Field>
    static void each(const ::cReplaceWardGmdList* p, Field field) {
        field("mGmdResPath", p->mGmdResPath);
    }
};

template <>
struct ddon_fields<::cRoomWearParam> {
    static constexpr const char* name = "cRoomWearParam";
    template <class Field>
    static void each(const ::cRoomWearParam* p, Field field) {
        field("mItem", p->mItem);
        field("mType", p->mType);
        field("mAH_M", p->mAH_M);
        field("mAB_M", p->mAB_M);
        field("mWB_M", p->mWB_M);
        field("mAA_M", p->mAA_M);
        field("mAL_M", p->mAL_M);
        field("mWL_M", p->mWL_M);
        field("mAC_M", p->mAC_M);
        field("mAH_W", p->mAH_W);
        field("mAB_W", p->mAB_W);
        field("mWB_W", p->mWB_W);
        field("mAA_W", p->mAA_W);
        field("mAL_W", p->mAL_W);
        field("mWL_W", p->mWL_W);
        field("mAC_W", p->mAC_W);
    }
};

template <>
struct ddon_fields<::cShakeCtrl> {
    static constexpr const char* name = "cShakeCtrl";
    template <class Field>
    static void each(const ::cShakeCtrl* p, Field field) {
        field("mJntNo", p->mJntNo);
        field("mShakeRot", p->mShakeRot);
        field("mShakeAxis", p->mShakeAxis);
        field("mShakeTrans", p->mShakeTrans);
        field("mJntNoChild", p->mJntNoChild);
        field("mChildRate", p->mChildRate);
        field("mAxis", p->mAxis);
        field("mFlag", p->mFlag);
        field("mIK", p->mIK);
    }
};

template <>
struct ddon_fields<::cShlLimit> {
    static constexpr const char* name = "cShlLimit";
    template <class Field>
    static void each(const ::cShlLimit* p, Field field) {
        field("mShlMaxNum", p->mShlMaxNum);
        field("mLimitType", p->mLimitType);
        field("mCustomShlLimitId", p->mCustomShlLimitId);
    }
};

template <>
struct ddon_fields<::cShotReqInfo> {
    static constexpr const char* name = "cShotReqInfo";
    template <class Field>
    static void each(const ::cShotReqInfo* p, Field field) {
        field("mShotGroup", p->mShotGroup);
        field("mShotIndex", p->mShotIndex);
        field("mSetTarget", p->mSetTarget);
        field("mJointNo", p->mJointNo);
        field("mIsConst", p->mIsConst);
        field("mOffsetPos", p->mOffsetPos);
        field("mOffsetDir", p->mOffsetDir);
        field("mIsLockOnTarget", p->mIsLockOnTarget);
    }
};

template <>
struct ddon_fields<::cShotReqInfo2> {
    static constexpr const char* name = "cShotReqInfo2";
    template <class Field>
    static void each(const ::cShotReqInfo2* p, Field field) {
        field("mData", p->mData);
    }
};

template <>
struct ddon_fields<::cShrinkBlowValue> {
    static constexpr const char* name = "cShrinkBlowValue";
    template <class Field>
    static void each(const ::cShrinkBlowValue* p, Field field) {
        field("mDamageType", p->mDamageType);
        field("mLv", p->mLv);
        field("mSpeedXZ", p->mSpeedXZ);
        field("mAccelerateXZ", p->mAccelerateXZ);
        field("mSpeedY", p->mSpeedY);
        field("mGravityY", p->mGravityY);
    }
};

template <>
struct ddon_fields<::cSndPitchLimitData> {
    static constexpr const char* name = "cSndPitchLimitData";
    template <class Field>
    static void each(const ::cSndPitchLimitData* p, Field field) {
        field("mVoiceType", p->mVoiceType);
        field("mSex", p->mSex);
        field("mLimitUpper", p->mLimitUpper);
        field("mLimitDowner", p->mLimitDowner);
    }
};

template <>
struct ddon_fields<::cSoundOptData> {
    static constexpr const char* name = "cSoundOptData";
    template <class Field>
    static void each(const ::cSoundOptData* p, Field field) {
        field("mCategory", p->mCategory);
        field("mItem", p->mItem);
        field("mChannel", p->mChannel);
    }
};

template <>
struct ddon_fields<::cSoundParamOfs> {
    static constexpr const char* name = "cSoundParamOfs";
    template <class Field>
    static void each(const ::cSoundParamOfs* p, Field field) {
        field("mVolume", p->mVolume);
        field("mPitchShift", p->mPitchShift);
        field("mProgramNo", p->mProgramNo);
        field("mPriority", p->mPriority);
        field("mGlobal", p->mGlobal);
        field("mID1", p->mID1);
        field("mID2", p->mID2);
        field("mID3", p->mID3);
        field("mLimit", p->mLimit);
        field("mCenterVol", p->mCenterVol);
        field("mVolCurveId", p->mVolCurveId);
        field("mEffectCurveId", p->mEffectCurveId);
        field("mLfeCurveId", p->mLfeCurveId);
        field("mDirectionalCurveId", p->mDirectionalCurveId);
        field("mSubmixer", p->mSubmixer);
    }
};

template <>
struct ddon_fields<::cStageMap> {
    static constexpr const char* name = "cStageMap";
    template <class Field>
    static void each(const ::cStageMap* p, Field field) {
        field("mStageNo", p->mStageNo);
        field("mPartsNum", p->mPartsNum);
        field("mOffsetY", p->mOffsetY);
        field("mStageFlag", p->mStageFlag);
        field("mParamList", p->mParamList);
    }
};

template <>
struct ddon_fields<::cStageToSpot> {
    static constexpr const char* name = "cStageToSpot";
    template <class Field>
    static void each(const ::cStageToSpot* p, Field field) {
        field("mStageNo", p->mStageNo);
        field("mSpotId", p->mSpotId);
        field("mRecommendLevel", p->mRecommendLevel);
    }
};

template <>
struct ddon_fields<::cStartPosArea> {
    static constexpr const char* name = "cStartPosArea";
    template <class Field>
    static void each(const ::cStartPosArea* p, Field field) {
        field("mStartPosNo", p->mStartPosNo);
        field("mAreaId", p->mAreaId);
    }
};

template <>
struct ddon_fields<::cStatusCheck> {
    static constexpr const char* name = "cStatusCheck";
    template <class Field>
    static void each(const ::cStatusCheck* p, Field field) {
        field("mGroup", p->mGroup);
        field("mType", p->mType);
        field("mSystemParam", p->mSystemParam);
        field("mResultOver", p->mResultOver);
        field("mResultAdd", p->mResultAdd);
        field("mResult", p->mResult);
        field("mTypeReverse", p->mTypeReverse);
    }
};

template <>
struct ddon_fields<::cStatusGain> {
    static constexpr const char* name = "cStatusGain";
    template <class Field>
    static void each(const ::cStatusGain* p, Field field) {
        field("mRequiedDogma", p->mRequiedDogma);
        field("mUpStatusValue", p->mUpStatusValue);
    }
};

template <>
struct ddon_fields<::cTargetCursorOffset> {
    static constexpr const char* name = "cTargetCursorOffset";
    template <class Field>
    static void each(const ::cTargetCursorOffset* p, Field field) {
        field("mId", p->mId);
        field("mJointNo", p->mJointNo);
        field("mOffsetFromJoint", p->mOffsetFromJoint);
    }
};

template <>
struct ddon_fields<::cTbl2ChatMacro> {
    static constexpr const char* name = "cTbl2ChatMacro";
    template <class Field>
    static void each(const ::cTbl2ChatMacro* p, Field field) {
        field("mMacro", p->mMacro);
        field("mCmdId", p->mCmdId);
        field("mHelpMsgId", p->mHelpMsgId);
    }
};

template <>
struct ddon_fields<::cVfxLightInfluence> {
    static constexpr const char* name = "cVfxLightInfluence";
    template <class Field>
    static void each(const ::cVfxLightInfluence* p, Field field) {
        field("mLightIntensity", p->mLightIntensity);
        field("mCustom1", p->mCustom1);
        field("mCustom2", p->mCustom2);
        field("mCustom3", p->mCustom3);
        field("mCustom4", p->mCustom4);
        field("mCustom6", p->mCustom6);
        field("mEnv1", p->mEnv1);
        field("mEnv2", p->mEnv2);
    }
};

template <>
struct ddon_fields<::cWarpLocation> {
    static constexpr const char* name = "cWarpLocation";
    template <class Field>
    static void each(const ::cWarpLocation* p, Field field) {
        field("mId", p->mId);
        field("mSortNo", p->mSortNo);
        field("mAreaId", p->mAreaId);
        field("mSpotId", p->mSpotId);
        field("mStageNo", p->mStageNo);
        field("mPosNo", p->mPosNo);
        field("mMapPosX", p->mMapPosX);
        field("mMapPosY", p->mMapPosY);
        field("mIconType", p->mIconType);
    }
};

template <>
struct ddon_fields<::cWeaponOffset> {
    static constexpr const char* name = "cWeaponOffset";
    template <class Field>
    static void each(const ::cWeaponOffset* p, Field field) {
        field("mConstType", p->mConstType);
        field("mJntNo", p->mJntNo);
        field("mRot", p->mRot);
        field("mOfs", p->mOfs);
        field("mFat", p->mFat);
        field("mJntNoHold", p->mJntNoHold);
        field("mRotHold", p->mRotHold);
        field("mOfsHold", p->mOfsHold);
        field("mFatHold", p->mFatHold);
        field("mJntNoDamage", p->mJntNoDamage);
        field("mRotDamage", p->mRotDamage);
        field("mOfsDamage", p->mOfsDamage);
        field("mFatDamage", p->mFatDamage);
        field("mJntNoSpecial", p->mJntNoSpecial);
        field("mRotSpecial", p->mRotSpecial);
        field("mOfsSpecial", p->mOfsSpecial);
        field("mFatSpecial", p->mFatSpecial);
    }
};

template <>
struct ddon_fields<::cWeaponResTable> {
    static constexpr const char* name = "cWeaponResTable";
    template <class Field>
    static void each(const ::cWeaponResTable* p, Field field) {
        field("mResVer", p->mResVer);
        field("mIsCheck", p->mIsCheck);
        field("mMTag", p->mMTag);
        field("mComment", p->mComment);
        field("mArcTag", p->mArcTag);
        field("mSex", p->mSex);
        field("mpModelRes", p->mpModelRes);
        field("mpModelRes2", p->mpModelRes2);
        field("mpDeformWeightMapRes", p->mpDeformWeightMapRes);
        field("mpEffRes", p->mpEffRes);
        field("mpSndRes", p->mpSndRes);
        field("mpMontageRes", p->mpMontageRes);
        field("mpMontageRes2", p->mpMontageRes2);
    }
};

template <>
struct ddon_fields<::cWeatherFogInfo> {
    static constexpr const char* name = "cWeatherFogInfo";
    template <class Field>
    static void each(const ::cWeatherFogInfo* p, Field field) {
        field("mTime", p->mTime);
        field("mStart", p->mStart);
        field("mEnd", p->mEnd);
        field("mExponentDensity", p->mExponentDensity);
        field("mChgMode", p->mChgMode);
        field("mColor", p->mColor);
    }
};

template <>
struct ddon_fields<::cWeatherInfo> {
    static constexpr const char* name = "cWeatherInfo";
    template <class Field>
    static void each(const ::cWeatherInfo* p, Field field) {
        field("mID", p->mID);
        field("mToFrame", p->mToFrame);
        field("mWaterLRate", p->mWaterLRate);
        field("mScriptsEfc", p->mScriptsEfc);
        field("mScriptsSound", p->mScriptsSound);
        field("mWeatherAttrFlag", p->mWeatherAttrFlag);
    }
};

template <>
struct ddon_fields<::cWeatherParamEfcInfo> {
    static constexpr const char* name = "cWeatherParamEfcInfo";
    template <class Field>
    static void each(const ::cWeatherParamEfcInfo* p, Field field) {
        field("mWeatherID", p->mWeatherID);
        field("mpEfcParam", p->mpEfcParam);
    }
};

template <>
struct ddon_fields<::cWeatherParamInfo> {
    static constexpr const char* name = "cWeatherParamInfo";
    template <class Field>
    static void each(const ::cWeatherParamInfo* p, Field field) {
        field("mWeatherParam", p->mWeatherParam);
        field("mWeatherID", p->mWeatherID);
        field("mWeatherSoundVolume", p->mWeatherSoundVolume);
        field("mWeatherStarIntensity", p->mWeatherStarIntensity);
        field("mLightMainIntensityScale", p->mLightMainIntensityScale);
        field("mLightMainSatuationScale", p->mLightMainSatuationScale);
        field("mLightSubDayColor", p->mLightSubDayColor);
        field("mLightHemiDayColor", p->mLightHemiDayColor);
        field("mLightHemiDayRevColor", p->mLightHemiDayRevColor);
        field("mpFogParam", p->mpFogParam);
        field("mpSoundReq", p->mpSoundReq);
        field("mClouds", p->mClouds);
    }
};

template <>
struct ddon_fields<::cWepCateResTbl> {
    static constexpr const char* name = "cWepCateResTbl";
    template <class Field>
    static void each(const ::cWepCateResTbl* p, Field field) {
        field("mCategory", p->mCategory);
        field("mComment", p->mComment);
        field("mArcTag", p->mArcTag);
        field("mpEffRes", p->mpEffRes);
        field("mpSndRes", p->mpSndRes);
    }
};
