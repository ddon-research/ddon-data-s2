// The size of each class that the library loads, and of each that a wchar_t's width moves, as the game's debug information gives it.
#include "../src/DD_ONLINE/prog/cContextPlayerInfo.h"
#include "../src/DD_ONLINE/prog/cPacket.h"
#include "../src/DD_ONLINE/prog/cpEnemyThink.h"
#include "../src/DD_ONLINE/prog/nInputText.h"
#include "../src/DD_ONLINE/prog/rAIPawnActNoSwitch.h"
#include "../src/DD_ONLINE/prog/rAIPawnAutoWordTbl.h"
#include "../src/DD_ONLINE/prog/rAIPawnEmParam.h"
#include "../src/DD_ONLINE/prog/rAIPawnOrder.h"
#include "../src/DD_ONLINE/prog/rAIPawnSkillParam.h"
#include "../src/DD_ONLINE/prog/rAISensor.h"
#include "../src/DD_ONLINE/prog/rAbilityList.h"
#include "../src/DD_ONLINE/prog/rAchievement.h"
#include "../src/DD_ONLINE/prog/rAdjustParam.h"
#include "../src/DD_ONLINE/prog/rAnimalData.h"
#include "../src/DD_ONLINE/prog/rArchiveListArray.h"
#include "../src/DD_ONLINE/prog/rAreaInfo.h"
#include "../src/DD_ONLINE/prog/rAreaInfoJointArea.h"
#include "../src/DD_ONLINE/prog/rAreaInfoStage.h"
#include "../src/DD_ONLINE/prog/rAreaMasterSpotData.h"
#include "../src/DD_ONLINE/prog/rAttackParam.h"
#include "../src/DD_ONLINE/prog/rBakeJoint.h"
#include "../src/DD_ONLINE/prog/rBitTable.h"
#include "../src/DD_ONLINE/prog/rBowActParamList.h"
#include "../src/DD_ONLINE/prog/rBrowserFont.h"
#include "../src/DD_ONLINE/prog/rCalcDamage.h"
#include "../src/DD_ONLINE/prog/rCameraParamList.h"
#include "../src/DD_ONLINE/prog/rCameraQuakeList.h"
#include "../src/DD_ONLINE/prog/rCatchInfoParam.h"
#include "../src/DD_ONLINE/prog/rCaughtDamageRateRefTbl.h"
#include "../src/DD_ONLINE/prog/rCaughtDamageRateTbl.h"
#include "../src/DD_ONLINE/prog/rCaughtInfoParam.h"
#include "../src/DD_ONLINE/prog/rCharParamEnemy.h"
#include "../src/DD_ONLINE/prog/rCharacterEdit.h"
#include "../src/DD_ONLINE/prog/rCharacterEditCameraParam.h"
#include "../src/DD_ONLINE/prog/rCharacterEditColorDef.h"
#include "../src/DD_ONLINE/prog/rCharacterEditModelPalette.h"
#include "../src/DD_ONLINE/prog/rCharacterEditMuscle.h"
#include "../src/DD_ONLINE/prog/rCharacterEditPresetPalette.h"
#include "../src/DD_ONLINE/prog/rCharacterEditTexturePalette.h"
#include "../src/DD_ONLINE/prog/rCharacterEditVoicePalette.h"
#include "../src/DD_ONLINE/prog/rCraftCapPass.h"
#include "../src/DD_ONLINE/prog/rCraftElementExp.h"
#include "../src/DD_ONLINE/prog/rCraftQuality.h"
#include "../src/DD_ONLINE/prog/rCraftSkillCost.h"
#include "../src/DD_ONLINE/prog/rCraftSkillSpd.h"
#include "../src/DD_ONLINE/prog/rCraftUpGradeExp.h"
#include "../src/DD_ONLINE/prog/rCycleQuestInfo.h"
#include "../src/DD_ONLINE/prog/rDDOModelMontage.h"
#include "../src/DD_ONLINE/prog/rDDOModelMontageEm.h"
#include "../src/DD_ONLINE/prog/rDmVecWeightParam.h"
#include "../src/DD_ONLINE/prog/rDungeonMarker.h"
#include "../src/DD_ONLINE/prog/rEditStageParam.h"
#include "../src/DD_ONLINE/prog/rEffectProvider.h"
#include "../src/DD_ONLINE/prog/rEmBaseInfoSv.h"
#include "../src/DD_ONLINE/prog/rEmDamageDirInfo.h"
#include "../src/DD_ONLINE/prog/rEmDmgTimerTbl.h"
#include "../src/DD_ONLINE/prog/rEmEffectTable.h"
#include "../src/DD_ONLINE/prog/rEmLvUpParam.h"
#include "../src/DD_ONLINE/prog/rEmScaleTable.h"
#include "../src/DD_ONLINE/prog/rEmScrAdjust.h"
#include "../src/DD_ONLINE/prog/rEmSoundTable.h"
#include "../src/DD_ONLINE/prog/rEmStatusAdj.h"
#include "../src/DD_ONLINE/prog/rEmWarpParam.h"
#include "../src/DD_ONLINE/prog/rEmWeakSafe.h"
#include "../src/DD_ONLINE/prog/rEmWorkRateTable.h"
#include "../src/DD_ONLINE/prog/rEmblemColorTable.h"
#include "../src/DD_ONLINE/prog/rEmoteGroup.h"
#include "../src/DD_ONLINE/prog/rEnemyBloodStain.h"
#include "../src/DD_ONLINE/prog/rEnemyGroup.h"
#include "../src/DD_ONLINE/prog/rEnemyLocalEst.h"
#include "../src/DD_ONLINE/prog/rEnemyLocalShelTable.h"
#include "../src/DD_ONLINE/prog/rEnemyMaterialTable.h"
#include "../src/DD_ONLINE/prog/rEnemyReactResEx.h"
#include "../src/DD_ONLINE/prog/rEnemyStatusChange.h"
#include "../src/DD_ONLINE/prog/rEquipPartsInfo.h"
#include "../src/DD_ONLINE/prog/rEquipPreset.h"
#include "../src/DD_ONLINE/prog/rEquipPresetPalette.h"
#include "../src/DD_ONLINE/prog/rErosionRegion.h"
#include "../src/DD_ONLINE/prog/rErosionRegionScaleChange.h"
#include "../src/DD_ONLINE/prog/rEvaluationTable.h"
#include "../src/DD_ONLINE/prog/rEventParam.h"
#include "../src/DD_ONLINE/prog/rFacialEditJointPreset.h"
#include "../src/DD_ONLINE/prog/rFatAdjust.h"
#include "../src/DD_ONLINE/prog/rFieldAreaAdjoinList.h"
#include "../src/DD_ONLINE/prog/rFieldAreaList.h"
#include "../src/DD_ONLINE/prog/rFieldAreaMarkerInfo.h"
#include "../src/DD_ONLINE/prog/rFieldMapData.h"
#include "../src/DD_ONLINE/prog/rFreeF32Tbl.h"
#include "../src/DD_ONLINE/prog/rFurnitureData.h"
#include "../src/DD_ONLINE/prog/rFurnitureItem.h"
#include "../src/DD_ONLINE/prog/rGUIDogmaOrb.h"
#include "../src/DD_ONLINE/prog/rGUIMapSetting.h"
#include "../src/DD_ONLINE/prog/rGatheringItem.h"
#include "../src/DD_ONLINE/prog/rHeadCtrl.h"
#include "../src/DD_ONLINE/prog/rHumanEnemyCustomSkill.h"
#include "../src/DD_ONLINE/prog/rHumanEnemyEquip.h"
#include "../src/DD_ONLINE/prog/rHumanEnemyParam.h"
#include "../src/DD_ONLINE/prog/rHumanEnemyPreset.h"
#include "../src/DD_ONLINE/prog/rIKCtrl.h"
#include "../src/DD_ONLINE/prog/rItemList.h"
#include "../src/DD_ONLINE/prog/rJobLevelUpTbl.h"
#include "../src/DD_ONLINE/prog/rJobMasterCtrl.h"
#include "../src/DD_ONLINE/prog/rJobTutorialQuestList.h"
#include "../src/DD_ONLINE/prog/rJointEx2.h"
#include "../src/DD_ONLINE/prog/rJointInfo.h"
#include "../src/DD_ONLINE/prog/rJointOrder.h"
#include "../src/DD_ONLINE/prog/rJumpParamTbl.h"
#include "../src/DD_ONLINE/prog/rKeyConfigTextTable.h"
#include "../src/DD_ONLINE/prog/rKeyCustomParam.h"
#include "../src/DD_ONLINE/prog/rLandInfo.h"
#include "../src/DD_ONLINE/prog/rLanguageResIDConverter.h"
#include "../src/DD_ONLINE/prog/rLargeCameraParam.h"
#include "../src/DD_ONLINE/prog/rLayout.h"
#include "../src/DD_ONLINE/prog/rLayoutGroupParam.h"
#include "../src/DD_ONLINE/prog/rLayoutPreset.h"
#include "../src/DD_ONLINE/prog/rLegCtrl.h"
#include "../src/DD_ONLINE/prog/rLoadingParam.h"
#include "../src/DD_ONLINE/prog/rLocationData.h"
#include "../src/DD_ONLINE/prog/rMagicChantParam.h"
#include "../src/DD_ONLINE/prog/rMagicCommand.h"
#include "../src/DD_ONLINE/prog/rMagicCommandWord.h"
#include "../src/DD_ONLINE/prog/rMapSpotData.h"
#include "../src/DD_ONLINE/prog/rMapSpotStageList.h"
#include "../src/DD_ONLINE/prog/rMotionFilter.h"
#include "../src/DD_ONLINE/prog/rMotionParam.h"
#include "../src/DD_ONLINE/prog/rMsgSet.h"
#include "../src/DD_ONLINE/prog/rMyRoomActParam.h"
#include "../src/DD_ONLINE/prog/rNPCEmoMyRoom.h"
#include "../src/DD_ONLINE/prog/rNPCMotMyRoom.h"
#include "../src/DD_ONLINE/prog/rNPCMotionSet.h"
#include "../src/DD_ONLINE/prog/rNamedParam.h"
#include "../src/DD_ONLINE/prog/rNpcConstItem.h"
#include "../src/DD_ONLINE/prog/rNpcCustomSkill.h"
#include "../src/DD_ONLINE/prog/rNpcEditData.h"
#include "../src/DD_ONLINE/prog/rNpcIsNoSetPS3.h"
#include "../src/DD_ONLINE/prog/rNpcIsUseJobParamEx.h"
#include "../src/DD_ONLINE/prog/rNpcLedgerList.h"
#include "../src/DD_ONLINE/prog/rNpcMeetingPlace.h"
#include "../src/DD_ONLINE/prog/rObjCollision.h"
#include "../src/DD_ONLINE/prog/rOccluderExt.h"
#include "../src/DD_ONLINE/prog/rOcdElectricParam.h"
#include "../src/DD_ONLINE/prog/rOcdIrAdj.h"
#include "../src/DD_ONLINE/prog/rOcdParam.h"
#include "../src/DD_ONLINE/prog/rOcdPriority.h"
#include "../src/DD_ONLINE/prog/rOmKey.h"
#include "../src/DD_ONLINE/prog/rOmParam.h"
#include "../src/DD_ONLINE/prog/rOutlineParamList.h"
#include "../src/DD_ONLINE/prog/rPartnerPawnTalk.h"
#include "../src/DD_ONLINE/prog/rPartnerReactParam.h"
#include "../src/DD_ONLINE/prog/rPartsCtrlTable.h"
#include "../src/DD_ONLINE/prog/rPawnAI.h"
#include "../src/DD_ONLINE/prog/rPawnQuestTalk.h"
#include "../src/DD_ONLINE/prog/rPlPartsInfo.h"
#include "../src/DD_ONLINE/prog/rPlantTree.h"
#include "../src/DD_ONLINE/prog/rPlayerExpTable.h"
#include "../src/DD_ONLINE/prog/rPriorityThink.h"
#include "../src/DD_ONLINE/prog/rPrologueHmStatus.h"
#include "../src/DD_ONLINE/prog/rPushRate.h"
#include "../src/DD_ONLINE/prog/rQuestHistoryData.h"
#include "../src/DD_ONLINE/prog/rQuestList.h"
#include "../src/DD_ONLINE/prog/rQuestMarkerInfo.h"
#include "../src/DD_ONLINE/prog/rQuestSequenceList.h"
#include "../src/DD_ONLINE/prog/rQuestTextData.h"
#include "../src/DD_ONLINE/prog/rReaction.h"
#include "../src/DD_ONLINE/prog/rRegionStatusParam.h"
#include "../src/DD_ONLINE/prog/rReplaceWardGmdList.h"
#include "../src/DD_ONLINE/prog/rRoomWearParam.h"
#include "../src/DD_ONLINE/prog/rScenario.h"
#include "../src/DD_ONLINE/prog/rShakeCtrl.h"
#include "../src/DD_ONLINE/prog/rShlLimit.h"
#include "../src/DD_ONLINE/prog/rShlParamList.h"
#include "../src/DD_ONLINE/prog/rShopGoods.h"
#include "../src/DD_ONLINE/prog/rShotReqInfo.h"
#include "../src/DD_ONLINE/prog/rShotReqInfo2.h"
#include "../src/DD_ONLINE/prog/rSituationMsgCtrl.h"
#include "../src/DD_ONLINE/prog/rSndPitchLimit.h"
#include "../src/DD_ONLINE/prog/rSoundAreaInfo.h"
#include "../src/DD_ONLINE/prog/rSoundAttributeSe.h"
#include "../src/DD_ONLINE/prog/rSoundBossBgm.h"
#include "../src/DD_ONLINE/prog/rSoundHitInfo.h"
#include "../src/DD_ONLINE/prog/rSoundMotionSe.h"
#include "../src/DD_ONLINE/prog/rSoundOptData.h"
#include "../src/DD_ONLINE/prog/rSoundParamOfs.h"
#include "../src/DD_ONLINE/prog/rSoundSequenceSe.h"
#include "../src/DD_ONLINE/prog/rSoundSubMixer.h"
#include "../src/DD_ONLINE/prog/rSoundSubMixerSet.h"
#include "../src/DD_ONLINE/prog/rStageAdjoinList.h"
#include "../src/DD_ONLINE/prog/rStageConnect.h"
#include "../src/DD_ONLINE/prog/rStageCustom.h"
#include "../src/DD_ONLINE/prog/rStageCustomParts.h"
#include "../src/DD_ONLINE/prog/rStageCustomPartsEx.h"
#include "../src/DD_ONLINE/prog/rStageInfo.h"
#include "../src/DD_ONLINE/prog/rStageJoint.h"
#include "../src/DD_ONLINE/prog/rStageList.h"
#include "../src/DD_ONLINE/prog/rStageMap.h"
#include "../src/DD_ONLINE/prog/rStageToSpot.h"
#include "../src/DD_ONLINE/prog/rStaminaDecTbl.h"
#include "../src/DD_ONLINE/prog/rStartPos.h"
#include "../src/DD_ONLINE/prog/rStartPosArea.h"
#include "../src/DD_ONLINE/prog/rStatusCheck.h"
#include "../src/DD_ONLINE/prog/rStatusGainTable.h"
#include "../src/DD_ONLINE/prog/rTargetCursorOffset.h"
#include "../src/DD_ONLINE/prog/rTbl2ChatMacro.h"
#include "../src/DD_ONLINE/prog/rTblMenuComm.h"
#include "../src/DD_ONLINE/prog/rTblMenuOption.h"
#include "../src/DD_ONLINE/prog/rTexDetailEdit.h"
#include "../src/DD_ONLINE/prog/rTutorialDialogMessage.h"
#include "../src/DD_ONLINE/prog/rTutorialList.h"
#include "../src/DD_ONLINE/prog/rTutorialQuestGroup.h"
#include "../src/DD_ONLINE/prog/rWarpLocation.h"
#include "../src/DD_ONLINE/prog/rWaypoint.h"
#include "../src/DD_ONLINE/prog/rWaypoint2.h"
#include "../src/DD_ONLINE/prog/rWeaponOffset.h"
#include "../src/DD_ONLINE/prog/rWeaponResTable.h"
#include "../src/DD_ONLINE/prog/rWeatherEffectParam.h"
#include "../src/DD_ONLINE/prog/rWeatherInfo.h"
#include "../src/DD_ONLINE/prog/rWepCateResTbl.h"
#include "../src/DD_ONLINE/prog/rkThinkData.h"
#include "../src/DD_ONLINE/prog/sEffectExt.h"
#include "../src/DD_ONLINE/prog/sIMEPS4.h"
#include "../src/DD_ONLINE/prog/sInputText.h"
#include "../src/DD_ONLINE/prog/sInputTextPS4.h"
#include "../src/DD_ONLINE/prog/sKeyboardInterface.h"
#include "../src/DD_ONLINE/prog/sLightExt.h"
#include "../src/DD_ONLINE/prog/uGUIInputText.h"
#include "../src/DD_ONLINE/prog/uGUIPopCnvWnd.h"
#include "../src/Middleware/Camellia/cCamellia.h"
#include "../src/XFramework/rAIFSM.h"
#include "../src/XFramework/rArchive.h"
#include "../src/XFramework/rCameraList.h"
#include "../src/XFramework/rCnsIK.h"
#include "../src/XFramework/rCnsTinyChain.h"
#include "../src/XFramework/rCollision.h"
#include "../src/XFramework/rDeformWeightMap.h"
#include "../src/XFramework/rEffect2D.h"
#include "../src/XFramework/rEffectAnim.h"
#include "../src/XFramework/rEffectList.h"
#include "../src/XFramework/rEffectStrip.h"
#include "../src/XFramework/rFullbodyIKHuman2.h"
#include "../src/XFramework/rGUI.h"
#include "../src/XFramework/rGUIFont.h"
#include "../src/XFramework/rGUIIconInfo.h"
#include "../src/XFramework/rGUIMessage.h"
#include "../src/XFramework/rGrass.h"
#include "../src/XFramework/rGrassWind.h"
#include "../src/XFramework/rMaterial.h"
#include "../src/XFramework/rModel.h"
#include "../src/XFramework/rMotionList.h"
#include "../src/XFramework/rNavigationMesh.h"
#include "../src/XFramework/rOccluder.h"
#include "../src/XFramework/rRenderTargetTexture.h"
#include "../src/XFramework/rRigidBody.h"
#include "../src/XFramework/rScheduler.h"
#include "../src/XFramework/rSky.h"
#include "../src/XFramework/rSoundBank.h"
#include "../src/XFramework/rSoundCurveSet.h"
#include "../src/XFramework/rSoundDirectionalSet.h"
#include "../src/XFramework/rSoundEQ.h"
#include "../src/XFramework/rSoundRequest.h"
#include "../src/XFramework/rSoundReverb.h"
#include "../src/XFramework/rSoundStreamRequest.h"
#include "../src/XFramework/rSwingModel.h"
#include "../src/XFramework/rTexture.h"
#include "../src/XFramework/rVibration.h"
#include "../src/XFramework/rZone.h"
#include "../src/generated/shared/ime_types.h"

static_assert(sizeof(::rAIFSM) == 144, "rAIFSM: in the game it has 144 bytes");
static_assert(sizeof(::rAIPawnActNoSwitch) == 128, "rAIPawnActNoSwitch: in the game it has 128 bytes");
static_assert(sizeof(::rAIPawnAutoMotionTbl) == 144, "rAIPawnAutoMotionTbl: in the game it has 144 bytes");
static_assert(sizeof(::rAIPawnAutoWordTbl) == 128, "rAIPawnAutoWordTbl: in the game it has 128 bytes");
static_assert(sizeof(::rAIPawnEmParam) == 136, "rAIPawnEmParam: in the game it has 136 bytes");
static_assert(sizeof(::rAIPawnOrder) == 128, "rAIPawnOrder: in the game it has 128 bytes");
static_assert(sizeof(::rAIPawnSkillParamTbl) == 128, "rAIPawnSkillParamTbl: in the game it has 128 bytes");
static_assert(sizeof(::rAISensor) == 152, "rAISensor: in the game it has 152 bytes");
static_assert(sizeof(::rAbilityList) == 144, "rAbilityList: in the game it has 144 bytes");
static_assert(sizeof(::rAchievement) == 128, "rAchievement: in the game it has 128 bytes");
static_assert(sizeof(::rAchievementHeader) == 128, "rAchievementHeader: in the game it has 128 bytes");
static_assert(sizeof(::rActorLight) == 176, "rActorLight: in the game it has 176 bytes");
static_assert(sizeof(::rAdjLimitParam) == 128, "rAdjLimitParam: in the game it has 128 bytes");
static_assert(sizeof(::rAdjustParam) == 128, "rAdjustParam: in the game it has 128 bytes");
static_assert(sizeof(::rAnimalData) == 128, "rAnimalData: in the game it has 128 bytes");
static_assert(sizeof(::rArchive) == 152, "rArchive: in the game it has 152 bytes");
static_assert(sizeof(::rArchiveListArray) == 128, "rArchiveListArray: in the game it has 128 bytes");
static_assert(sizeof(::rAreaInfo) == 144, "rAreaInfo: in the game it has 144 bytes");
static_assert(sizeof(::rAreaInfoJointArea) == 144, "rAreaInfoJointArea: in the game it has 144 bytes");
static_assert(sizeof(::rAreaInfoStage) == 144, "rAreaInfoStage: in the game it has 144 bytes");
static_assert(sizeof(::rAreaMasterRankData) == 128, "rAreaMasterRankData: in the game it has 128 bytes");
static_assert(sizeof(::rAreaMasterSpotData) == 128, "rAreaMasterSpotData: in the game it has 128 bytes");
static_assert(sizeof(::rAreaMasterSpotDetailData) == 128, "rAreaMasterSpotDetailData: in the game it has 128 bytes");
static_assert(sizeof(::rAttackParam) == 160, "rAttackParam: in the game it has 160 bytes");
static_assert(sizeof(::rBakeJoint) == 128, "rBakeJoint: in the game it has 128 bytes");
static_assert(sizeof(::rBitTable) == 128, "rBitTable: in the game it has 128 bytes");
static_assert(sizeof(::rBlowSaveEmLvParam) == 128, "rBlowSaveEmLvParam: in the game it has 128 bytes");
static_assert(sizeof(::rBowActParamList) == 144, "rBowActParamList: in the game it has 144 bytes");
static_assert(sizeof(::rBrowserFont) == 128, "rBrowserFont: in the game it has 128 bytes");
static_assert(sizeof(::rCalcDamageAtdmAdj) == 128, "rCalcDamageAtdmAdj: in the game it has 128 bytes");
static_assert(sizeof(::rCalcDamageAtdmAdjRate) == 128, "rCalcDamageAtdmAdjRate: in the game it has 128 bytes");
static_assert(sizeof(::rCalcDamageLvAdj) == 128, "rCalcDamageLvAdj: in the game it has 128 bytes");
static_assert(sizeof(::rCameraList) == 120, "rCameraList: in the game it has 120 bytes");
static_assert(sizeof(::rCameraParamList) == 160, "rCameraParamList: in the game it has 160 bytes");
static_assert(sizeof(::rCameraQuakeList) == 144, "rCameraQuakeList: in the game it has 144 bytes");
static_assert(sizeof(::rCatchInfoParam) == 128, "rCatchInfoParam: in the game it has 128 bytes");
static_assert(sizeof(::rCaughtDamageRateRefTbl) == 128, "rCaughtDamageRateRefTbl: in the game it has 128 bytes");
static_assert(sizeof(::rCaughtDamageRateTbl) == 128, "rCaughtDamageRateTbl: in the game it has 128 bytes");
static_assert(sizeof(::rCaughtInfoParam) == 128, "rCaughtInfoParam: in the game it has 128 bytes");
static_assert(sizeof(::rCharParamEnemy) == 128, "rCharParamEnemy: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEdit) == 120, "rCharacterEdit: in the game it has 120 bytes");
static_assert(sizeof(::rCharacterEditCameraParam) == 128, "rCharacterEditCameraParam: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEditColorDef) == 128, "rCharacterEditColorDef: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEditModelPalette) == 128, "rCharacterEditModelPalette: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEditMuscle) == 128, "rCharacterEditMuscle: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEditPresetPalette) == 128, "rCharacterEditPresetPalette: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEditTexturePalette) == 128, "rCharacterEditTexturePalette: in the game it has 128 bytes");
static_assert(sizeof(::rCharacterEditVoicePalette) == 128, "rCharacterEditVoicePalette: in the game it has 128 bytes");
static_assert(sizeof(::rChildRegionStatusParam) == 128, "rChildRegionStatusParam: in the game it has 128 bytes");
static_assert(sizeof(::rChildRegionStatusParamList) == 128, "rChildRegionStatusParamList: in the game it has 128 bytes");
static_assert(sizeof(::rCnsIK) == 896, "rCnsIK: in the game it has 896 bytes");
static_assert(sizeof(::rCnsTinyChain) == 192, "rCnsTinyChain: in the game it has 192 bytes");
static_assert(sizeof(::rCollision) == 272, "rCollision: in the game it has 272 bytes");
static_assert(sizeof(::rCraftCapPass) == 128, "rCraftCapPass: in the game it has 128 bytes");
static_assert(sizeof(::rCraftElementExp) == 128, "rCraftElementExp: in the game it has 128 bytes");
static_assert(sizeof(::rCraftQuality) == 128, "rCraftQuality: in the game it has 128 bytes");
static_assert(sizeof(::rCraftSkillCost) == 128, "rCraftSkillCost: in the game it has 128 bytes");
static_assert(sizeof(::rCraftSkillSpd) == 128, "rCraftSkillSpd: in the game it has 128 bytes");
static_assert(sizeof(::rCraftUpGradeExp) == 128, "rCraftUpGradeExp: in the game it has 128 bytes");
static_assert(sizeof(::rCustimShlLimit) == 128, "rCustimShlLimit: in the game it has 128 bytes");
static_assert(sizeof(::rCycleQuestInfo) == 144, "rCycleQuestInfo: in the game it has 144 bytes");
static_assert(sizeof(::rDDOModelMontage) == 120, "rDDOModelMontage: in the game it has 120 bytes");
static_assert(sizeof(::rDDOModelMontageEm) == 120, "rDDOModelMontageEm: in the game it has 120 bytes");
static_assert(sizeof(::rDamageSaveEmLvParam) == 128, "rDamageSaveEmLvParam: in the game it has 128 bytes");
static_assert(sizeof(::rDamageSpecialAdj) == 128, "rDamageSpecialAdj: in the game it has 128 bytes");
static_assert(sizeof(::rDeformWeightMap) == 304, "rDeformWeightMap: in the game it has 304 bytes");
static_assert(sizeof(::rDmJobAdjParam) == 128, "rDmJobAdjParam: in the game it has 128 bytes");
static_assert(sizeof(::rDmJobPawnAdjParam) == 128, "rDmJobPawnAdjParam: in the game it has 128 bytes");
static_assert(sizeof(::rDmLvPawnAdjParam) == 128, "rDmLvPawnAdjParam: in the game it has 128 bytes");
static_assert(sizeof(::rDmVecWeightParam) == 128, "rDmVecWeightParam: in the game it has 128 bytes");
static_assert(sizeof(::rDungeonMarker) == 184, "rDungeonMarker: in the game it has 184 bytes");
static_assert(sizeof(::rEditStageParam) == 144, "rEditStageParam: in the game it has 144 bytes");
static_assert(sizeof(::rEffect2D) == 208, "rEffect2D: in the game it has 208 bytes");
static_assert(sizeof(::rEffectAnim) == 128, "rEffectAnim: in the game it has 128 bytes");
static_assert(sizeof(::rEffectList) == 184, "rEffectList: in the game it has 184 bytes");
static_assert(sizeof(::rEffectProvider) == 176, "rEffectProvider: in the game it has 176 bytes");
static_assert(sizeof(::rEffectStrip) == 144, "rEffectStrip: in the game it has 144 bytes");
static_assert(sizeof(::rEmBaseInfoSv) == 128, "rEmBaseInfoSv: in the game it has 128 bytes");
static_assert(sizeof(::rEmDamageDirInfo) == 128, "rEmDamageDirInfo: in the game it has 128 bytes");
static_assert(sizeof(::rEmDmgTimerTbl) == 128, "rEmDmgTimerTbl: in the game it has 128 bytes");
static_assert(sizeof(::rEmEffectTable) == 176, "rEmEffectTable: in the game it has 176 bytes");
static_assert(sizeof(::rEmLvUpParam) == 128, "rEmLvUpParam: in the game it has 128 bytes");
static_assert(sizeof(::rEmScaleTable) == 128, "rEmScaleTable: in the game it has 128 bytes");
static_assert(sizeof(::rEmScrAdjust) == 128, "rEmScrAdjust: in the game it has 128 bytes");
static_assert(sizeof(::rEmSoundTable) == 128, "rEmSoundTable: in the game it has 128 bytes");
static_assert(sizeof(::rEmStatusAdj) == 128, "rEmStatusAdj: in the game it has 128 bytes");
static_assert(sizeof(::rEmWarpParam) == 128, "rEmWarpParam: in the game it has 128 bytes");
static_assert(sizeof(::rEmWeakSafe) == 128, "rEmWeakSafe: in the game it has 128 bytes");
static_assert(sizeof(::rEmWorkRateTable) == 128, "rEmWorkRateTable: in the game it has 128 bytes");
static_assert(sizeof(::rEmblemColorTable) == 128, "rEmblemColorTable: in the game it has 128 bytes");
static_assert(sizeof(::rEmoteGroup) == 128, "rEmoteGroup: in the game it has 128 bytes");
static_assert(sizeof(::rEnemyBloodStain) == 128, "rEnemyBloodStain: in the game it has 128 bytes");
static_assert(sizeof(::rEnemyGroup) == 128, "rEnemyGroup: in the game it has 128 bytes");
static_assert(sizeof(::rEnemyLocalEst) == 128, "rEnemyLocalEst: in the game it has 128 bytes");
static_assert(sizeof(::rEnemyLocalShelTable) == 128, "rEnemyLocalShelTable: in the game it has 128 bytes");
static_assert(sizeof(::rEnemyMaterialTable) == 128, "rEnemyMaterialTable: in the game it has 128 bytes");
static_assert(sizeof(::rEnemyReactResEx) == 328, "rEnemyReactResEx: in the game it has 328 bytes");
static_assert(sizeof(::rEnemyStatusChange) == 128, "rEnemyStatusChange: in the game it has 128 bytes");
static_assert(sizeof(::rEquipPartsInfo) == 120, "rEquipPartsInfo: in the game it has 120 bytes");
static_assert(sizeof(::rEquipPreset) == 128, "rEquipPreset: in the game it has 128 bytes");
static_assert(sizeof(::rEquipPresetPalette) == 128, "rEquipPresetPalette: in the game it has 128 bytes");
static_assert(sizeof(::rErosionInfoRes) == 128, "rErosionInfoRes: in the game it has 128 bytes");
static_assert(sizeof(::rErosionRegion) == 128, "rErosionRegion: in the game it has 128 bytes");
static_assert(sizeof(::rErosionRegionScaleChange) == 128, "rErosionRegionScaleChange: in the game it has 128 bytes");
static_assert(sizeof(::rErosionShakeConvert) == 128, "rErosionShakeConvert: in the game it has 128 bytes");
static_assert(sizeof(::rErosionSmallInfoRes) == 128, "rErosionSmallInfoRes: in the game it has 128 bytes");
static_assert(sizeof(::rErosionSuperInfoRes) == 128, "rErosionSuperInfoRes: in the game it has 128 bytes");
static_assert(sizeof(::rEvaluationTable) == 128, "rEvaluationTable: in the game it has 128 bytes");
static_assert(sizeof(::rEventParam) == 128, "rEventParam: in the game it has 128 bytes");
static_assert(sizeof(::rFacialEditJointPreset) == 128, "rFacialEditJointPreset: in the game it has 128 bytes");
static_assert(sizeof(::rFatAdjust) == 128, "rFatAdjust: in the game it has 128 bytes");
static_assert(sizeof(::rFieldAreaAdjoinList) == 128, "rFieldAreaAdjoinList: in the game it has 128 bytes");
static_assert(sizeof(::rFieldAreaList) == 128, "rFieldAreaList: in the game it has 128 bytes");
static_assert(sizeof(::rFieldAreaMarkerInfo) == 152, "rFieldAreaMarkerInfo: in the game it has 152 bytes");
static_assert(sizeof(::rFieldMapData) == 128, "rFieldMapData: in the game it has 128 bytes");
static_assert(sizeof(::rFreeF32Tbl) == 120, "rFreeF32Tbl: in the game it has 120 bytes");
static_assert(sizeof(::rFullbodyIKHuman2) == 1520, "rFullbodyIKHuman2: in the game it has 1520 bytes");
static_assert(sizeof(::rFurnitureData) == 128, "rFurnitureData: in the game it has 128 bytes");
static_assert(sizeof(::rFurnitureGroup) == 128, "rFurnitureGroup: in the game it has 128 bytes");
static_assert(sizeof(::rFurnitureItem) == 128, "rFurnitureItem: in the game it has 128 bytes");
static_assert(sizeof(::rFurnitureLayout) == 128, "rFurnitureLayout: in the game it has 128 bytes");
static_assert(sizeof(::rGUI) == 248, "rGUI: in the game it has 248 bytes");
static_assert(sizeof(::rGUIDogmaOrb) == 128, "rGUIDogmaOrb: in the game it has 128 bytes");
static_assert(sizeof(::rGUIFont) == 256, "rGUIFont: in the game it has 256 bytes");
static_assert(sizeof(::rGUIIconInfo) == 136, "rGUIIconInfo: in the game it has 136 bytes");
static_assert(sizeof(::rGUIMapSetting) == 200, "rGUIMapSetting: in the game it has 200 bytes");
static_assert(sizeof(::rGUIMessage) == 2248, "rGUIMessage: in the game it has 2248 bytes");
static_assert(sizeof(::rGatheringItem) == 128, "rGatheringItem: in the game it has 128 bytes");
static_assert(sizeof(::rGrass) == 10784, "rGrass: in the game it has 10784 bytes");
static_assert(sizeof(::rGrassWind) == 160, "rGrassWind: in the game it has 160 bytes");
static_assert(sizeof(::rHeadCtrl) == 184, "rHeadCtrl: in the game it has 184 bytes");
static_assert(sizeof(::rHumanEnemyCustomSkill) == 128, "rHumanEnemyCustomSkill: in the game it has 128 bytes");
static_assert(sizeof(::rHumanEnemyEquip) == 128, "rHumanEnemyEquip: in the game it has 128 bytes");
static_assert(sizeof(::rHumanEnemyParam) == 128, "rHumanEnemyParam: in the game it has 128 bytes");
static_assert(sizeof(::rHumanEnemyPreset) == 128, "rHumanEnemyPreset: in the game it has 128 bytes");
static_assert(sizeof(::rIKCtrl) == 184, "rIKCtrl: in the game it has 184 bytes");
static_assert(sizeof(::rItemList) == 224, "rItemList: in the game it has 224 bytes");
static_assert(sizeof(::rJobBaseParam) == 128, "rJobBaseParam: in the game it has 128 bytes");
static_assert(sizeof(::rJobLevelUpTbl2) == 128, "rJobLevelUpTbl2: in the game it has 128 bytes");
static_assert(sizeof(::rJobMasterCtrl) == 128, "rJobMasterCtrl: in the game it has 128 bytes");
static_assert(sizeof(::rJobTutorialQuestList) == 144, "rJobTutorialQuestList: in the game it has 144 bytes");
static_assert(sizeof(::rJointEx2) == 128, "rJointEx2: in the game it has 128 bytes");
static_assert(sizeof(::rJointInfo) == 128, "rJointInfo: in the game it has 128 bytes");
static_assert(sizeof(::rJointOrder) == 128, "rJointOrder: in the game it has 128 bytes");
static_assert(sizeof(::rJumpParamTbl) == 128, "rJumpParamTbl: in the game it has 128 bytes");
static_assert(sizeof(::rKeyConfigTextTable) == 160, "rKeyConfigTextTable: in the game it has 160 bytes");
static_assert(sizeof(::rKeyCustomParam) == 128, "rKeyCustomParam: in the game it has 128 bytes");
static_assert(sizeof(::rLandInfo) == 144, "rLandInfo: in the game it has 144 bytes");
static_assert(sizeof(::rLanguageResIDConverter) == 120, "rLanguageResIDConverter: in the game it has 120 bytes");
static_assert(sizeof(::rLargeCameraParam) == 128, "rLargeCameraParam: in the game it has 128 bytes");
static_assert(sizeof(::rLayout) == 528, "rLayout: in the game it has 528 bytes");
static_assert(sizeof(::rLayoutGroupParamList) == 2320, "rLayoutGroupParamList: in the game it has 2320 bytes");
static_assert(sizeof(::rLayoutPreset) == 128, "rLayoutPreset: in the game it has 128 bytes");
static_assert(sizeof(::rLegCtrl) == 208, "rLegCtrl: in the game it has 208 bytes");
static_assert(sizeof(::rLoadingParam) == 144, "rLoadingParam: in the game it has 144 bytes");
static_assert(sizeof(::rLocationData) == 128, "rLocationData: in the game it has 128 bytes");
static_assert(sizeof(::rMagicChantParam) == 128, "rMagicChantParam: in the game it has 128 bytes");
static_assert(sizeof(::rMagicCommandList) == 144, "rMagicCommandList: in the game it has 144 bytes");
static_assert(sizeof(::rMagicCommandWord) == 128, "rMagicCommandWord: in the game it has 128 bytes");
static_assert(sizeof(::rMapSpotData) == 128, "rMapSpotData: in the game it has 128 bytes");
static_assert(sizeof(::rMapSpotStageList) == 128, "rMapSpotStageList: in the game it has 128 bytes");
static_assert(sizeof(::rMaterial) == 128, "rMaterial: in the game it has 128 bytes");
static_assert(sizeof(::rModel) == 672, "rModel: in the game it has 672 bytes");
static_assert(sizeof(::rMotionFilter) == 128, "rMotionFilter: in the game it has 128 bytes");
static_assert(sizeof(::rMotionList) == 120, "rMotionList: in the game it has 120 bytes");
static_assert(sizeof(::rMotionParam) == 128, "rMotionParam: in the game it has 128 bytes");
static_assert(sizeof(::rMsgSet) == 176, "rMsgSet: in the game it has 176 bytes");
static_assert(sizeof(::rMyRoomActParam) == 128, "rMyRoomActParam: in the game it has 128 bytes");
static_assert(sizeof(::rNPCEmoMyRoom) == 128, "rNPCEmoMyRoom: in the game it has 128 bytes");
static_assert(sizeof(::rNPCMotMyRoom) == 128, "rNPCMotMyRoom: in the game it has 128 bytes");
static_assert(sizeof(::rNPCMotionSet) == 208, "rNPCMotionSet: in the game it has 208 bytes");
static_assert(sizeof(::rNamedParam) == 128, "rNamedParam: in the game it has 128 bytes");
static_assert(sizeof(::rNavigationMesh) == 240, "rNavigationMesh: in the game it has 240 bytes");
static_assert(sizeof(::rNpcConstItem) == 128, "rNpcConstItem: in the game it has 128 bytes");
static_assert(sizeof(::rNpcCustomSkill) == 128, "rNpcCustomSkill: in the game it has 128 bytes");
static_assert(sizeof(::rNpcEditData) == 184, "rNpcEditData: in the game it has 184 bytes");
static_assert(sizeof(::rNpcIsNoSetPS3) == 128, "rNpcIsNoSetPS3: in the game it has 128 bytes");
static_assert(sizeof(::rNpcIsUseJobParamEx) == 128, "rNpcIsUseJobParamEx: in the game it has 128 bytes");
static_assert(sizeof(::rNpcLedgerList) == 144, "rNpcLedgerList: in the game it has 144 bytes");
static_assert(sizeof(::rNpcMeetingPlace) == 128, "rNpcMeetingPlace: in the game it has 128 bytes");
static_assert(sizeof(::rObjCollision) == 136, "rObjCollision: in the game it has 136 bytes");
static_assert(sizeof(::rOccluder) == 128, "rOccluder: in the game it has 128 bytes");
static_assert(sizeof(::rOccluderEx) == 144, "rOccluderEx: in the game it has 144 bytes");
static_assert(sizeof(::rOcdElectricParam) == 128, "rOcdElectricParam: in the game it has 128 bytes");
static_assert(sizeof(::rOcdImmuneParamRes) == 128, "rOcdImmuneParamRes: in the game it has 128 bytes");
static_assert(sizeof(::rOcdIrAdj) == 128, "rOcdIrAdj: in the game it has 128 bytes");
static_assert(sizeof(::rOcdIrAdjPL) == 128, "rOcdIrAdjPL: in the game it has 128 bytes");
static_assert(sizeof(::rOcdPriorityParam) == 128, "rOcdPriorityParam: in the game it has 128 bytes");
static_assert(sizeof(::rOcdStatusParamRes) == 128, "rOcdStatusParamRes: in the game it has 128 bytes");
static_assert(sizeof(::rOmKey) == 176, "rOmKey: in the game it has 176 bytes");
static_assert(sizeof(::rOmParam) == 176, "rOmParam: in the game it has 176 bytes");
static_assert(sizeof(::rOutlineParamList) == 144, "rOutlineParamList: in the game it has 144 bytes");
static_assert(sizeof(::rParentRegionStatusParam) == 128, "rParentRegionStatusParam: in the game it has 128 bytes");
static_assert(sizeof(::rPartnerPawnTalk) == 128, "rPartnerPawnTalk: in the game it has 128 bytes");
static_assert(sizeof(::rPartnerReactParam) == 128, "rPartnerReactParam: in the game it has 128 bytes");
static_assert(sizeof(::rPartsCtrlTable) == 128, "rPartsCtrlTable: in the game it has 128 bytes");
static_assert(sizeof(::rPawnAIAction) == 128, "rPawnAIAction: in the game it has 128 bytes");
static_assert(sizeof(::rPawnQuestTalk) == 144, "rPawnQuestTalk: in the game it has 144 bytes");
static_assert(sizeof(::rPlPartsInfo) == 120, "rPlPartsInfo: in the game it has 120 bytes");
static_assert(sizeof(::rPlantTree) == 128, "rPlantTree: in the game it has 128 bytes");
static_assert(sizeof(::rPlayerExpTable) == 128, "rPlayerExpTable: in the game it has 128 bytes");
static_assert(sizeof(::rPriorityThink) == 128, "rPriorityThink: in the game it has 128 bytes");
static_assert(sizeof(::rPrologueHmStatus) == 128, "rPrologueHmStatus: in the game it has 128 bytes");
static_assert(sizeof(::rPushRate) == 128, "rPushRate: in the game it has 128 bytes");
static_assert(sizeof(::rQuestHistoryData) == 128, "rQuestHistoryData: in the game it has 128 bytes");
static_assert(sizeof(::rQuestList) == 152, "rQuestList: in the game it has 152 bytes");
static_assert(sizeof(::rQuestMarkerInfo) == 152, "rQuestMarkerInfo: in the game it has 152 bytes");
static_assert(sizeof(::rQuestSequenceList) == 128, "rQuestSequenceList: in the game it has 128 bytes");
static_assert(sizeof(::rQuestTextData) == 144, "rQuestTextData: in the game it has 144 bytes");
static_assert(sizeof(::rRageTable) == 128, "rRageTable: in the game it has 128 bytes");
static_assert(sizeof(::rReaction) == 128, "rReaction: in the game it has 128 bytes");
static_assert(sizeof(::rRenderTargetTexture) == 264, "rRenderTargetTexture: in the game it has 264 bytes");
static_assert(sizeof(::rReplaceWardGmdList) == 128, "rReplaceWardGmdList: in the game it has 128 bytes");
static_assert(sizeof(::rRigidBody) == 176, "rRigidBody: in the game it has 176 bytes");
static_assert(sizeof(::rRoomWearParam) == 128, "rRoomWearParam: in the game it has 128 bytes");
static_assert(sizeof(::rScenario) == 144, "rScenario: in the game it has 144 bytes");
static_assert(sizeof(::rScheduler) == 120, "rScheduler: in the game it has 120 bytes");
static_assert(sizeof(::rShakeCtrl) == 136, "rShakeCtrl: in the game it has 136 bytes");
static_assert(sizeof(::rShlLimit) == 128, "rShlLimit: in the game it has 128 bytes");
static_assert(sizeof(::rShlParamList) == 160, "rShlParamList: in the game it has 160 bytes");
static_assert(sizeof(::rShopGoods) == 176, "rShopGoods: in the game it has 176 bytes");
static_assert(sizeof(::rShotReqInfo) == 128, "rShotReqInfo: in the game it has 128 bytes");
static_assert(sizeof(::rShotReqInfo2) == 128, "rShotReqInfo2: in the game it has 128 bytes");
static_assert(sizeof(::rShrinkBlowValue) == 128, "rShrinkBlowValue: in the game it has 128 bytes");
static_assert(sizeof(::rSituationMsgCtrl) == 144, "rSituationMsgCtrl: in the game it has 144 bytes");
static_assert(sizeof(::rSky) == 384, "rSky: in the game it has 384 bytes");
static_assert(sizeof(::rSndPitchLimit) == 128, "rSndPitchLimit: in the game it has 128 bytes");
static_assert(sizeof(::rSoundAreaInfo) == 528, "rSoundAreaInfo: in the game it has 528 bytes");
static_assert(sizeof(::rSoundAttributeSe) == 128, "rSoundAttributeSe: in the game it has 128 bytes");
static_assert(sizeof(::rSoundBank) == 160, "rSoundBank: in the game it has 160 bytes");
static_assert(sizeof(::rSoundBossBgm) == 128, "rSoundBossBgm: in the game it has 128 bytes");
static_assert(sizeof(::rSoundCurveSet) == 160, "rSoundCurveSet: in the game it has 160 bytes");
static_assert(sizeof(::rSoundDirectionalSet) == 160, "rSoundDirectionalSet: in the game it has 160 bytes");
static_assert(sizeof(::rSoundEQ) == 176, "rSoundEQ: in the game it has 176 bytes");
static_assert(sizeof(::rSoundHitInfo) == 128, "rSoundHitInfo: in the game it has 128 bytes");
static_assert(sizeof(::rSoundMotionSe) == 168, "rSoundMotionSe: in the game it has 168 bytes");
static_assert(sizeof(::rSoundOptData) == 128, "rSoundOptData: in the game it has 128 bytes");
static_assert(sizeof(::rSoundParamOfs) == 128, "rSoundParamOfs: in the game it has 128 bytes");
static_assert(sizeof(::rSoundRequest) == 232, "rSoundRequest: in the game it has 232 bytes");
static_assert(sizeof(::rSoundReverb) == 176, "rSoundReverb: in the game it has 176 bytes");
static_assert(sizeof(::rSoundSequenceSe) == 168, "rSoundSequenceSe: in the game it has 168 bytes");
static_assert(sizeof(::rSoundStreamRequest) == 264, "rSoundStreamRequest: in the game it has 264 bytes");
static_assert(sizeof(::rSoundSubMixer) == 488, "rSoundSubMixer: in the game it has 488 bytes");
static_assert(sizeof(::rSoundSubMixerSet) == 144, "rSoundSubMixerSet: in the game it has 144 bytes");
static_assert(sizeof(::rStageAdjoinList) == 184, "rStageAdjoinList: in the game it has 184 bytes");
static_assert(sizeof(::rStageConnect) == 144, "rStageConnect: in the game it has 144 bytes");
static_assert(sizeof(::rStageCustom) == 136, "rStageCustom: in the game it has 136 bytes");
static_assert(sizeof(::rStageCustomParts) == 160, "rStageCustomParts: in the game it has 160 bytes");
static_assert(sizeof(::rStageCustomPartsEx) == 224, "rStageCustomPartsEx: in the game it has 224 bytes");
static_assert(sizeof(::rStageInfo) == 528, "rStageInfo: in the game it has 528 bytes");
static_assert(sizeof(::rStageJoint) == 1064, "rStageJoint: in the game it has 1064 bytes");
static_assert(sizeof(::rStageList) == 128, "rStageList: in the game it has 128 bytes");
static_assert(sizeof(::rStageMap) == 128, "rStageMap: in the game it has 128 bytes");
static_assert(sizeof(::rStageToSpot) == 128, "rStageToSpot: in the game it has 128 bytes");
static_assert(sizeof(::rStaminaDecTbl) == 144, "rStaminaDecTbl: in the game it has 144 bytes");
static_assert(sizeof(::rStarCatalog) == 128, "rStarCatalog: in the game it has 128 bytes");
static_assert(sizeof(::rStartPos) == 144, "rStartPos: in the game it has 144 bytes");
static_assert(sizeof(::rStartPosArea) == 128, "rStartPosArea: in the game it has 128 bytes");
static_assert(sizeof(::rStatusCheck) == 128, "rStatusCheck: in the game it has 128 bytes");
static_assert(sizeof(::rStatusGainTable) == 128, "rStatusGainTable: in the game it has 128 bytes");
static_assert(sizeof(::rSwingModel) == 144, "rSwingModel: in the game it has 144 bytes");
static_assert(sizeof(::rTargetCursorOffset) == 128, "rTargetCursorOffset: in the game it has 128 bytes");
static_assert(sizeof(::rTbl2ChatMacro) == 128, "rTbl2ChatMacro: in the game it has 128 bytes");
static_assert(sizeof(::rTblMenuComm) == 152, "rTblMenuComm: in the game it has 152 bytes");
static_assert(sizeof(::rTblMenuOption) == 144, "rTblMenuOption: in the game it has 144 bytes");
static_assert(sizeof(::rTexDetailEdit) == 144, "rTexDetailEdit: in the game it has 144 bytes");
static_assert(sizeof(::rTexture) == 264, "rTexture: in the game it has 264 bytes");
static_assert(sizeof(::rTutorialDialogMessage) == 152, "rTutorialDialogMessage: in the game it has 152 bytes");
static_assert(sizeof(::rTutorialList) == 144, "rTutorialList: in the game it has 144 bytes");
static_assert(sizeof(::rTutorialQuestGroup) == 144, "rTutorialQuestGroup: in the game it has 144 bytes");
static_assert(sizeof(::rVfxLightInfluence) == 128, "rVfxLightInfluence: in the game it has 128 bytes");
static_assert(sizeof(::rVibration) == 136, "rVibration: in the game it has 136 bytes");
static_assert(sizeof(::rWarpLocation) == 128, "rWarpLocation: in the game it has 128 bytes");
static_assert(sizeof(::rWaypoint) == 176, "rWaypoint: in the game it has 176 bytes");
static_assert(sizeof(::rWaypoint2) == 208, "rWaypoint2: in the game it has 208 bytes");
static_assert(sizeof(::rWeaponOffset) == 128, "rWeaponOffset: in the game it has 128 bytes");
static_assert(sizeof(::rWeaponResTable) == 128, "rWeaponResTable: in the game it has 128 bytes");
static_assert(sizeof(::rWeatherEffectParam) == 336, "rWeatherEffectParam: in the game it has 336 bytes");
static_assert(sizeof(::rWeatherFogInfo) == 128, "rWeatherFogInfo: in the game it has 128 bytes");
static_assert(sizeof(::rWeatherInfoTbl) == 128, "rWeatherInfoTbl: in the game it has 128 bytes");
static_assert(sizeof(::rWeatherParamEfcInfo) == 128, "rWeatherParamEfcInfo: in the game it has 128 bytes");
static_assert(sizeof(::rWeatherParamInfoTbl) == 128, "rWeatherParamInfoTbl: in the game it has 128 bytes");
static_assert(sizeof(::rWeatherStageInfo) == 224, "rWeatherStageInfo: in the game it has 224 bytes");
static_assert(sizeof(::rWepCateResTbl) == 128, "rWepCateResTbl: in the game it has 128 bytes");
static_assert(sizeof(::rZone) == 256, "rZone: in the game it has 256 bytes");
static_assert(sizeof(::rkThinkData) == 1656, "rkThinkData: in the game it has 1656 bytes");
static_assert(sizeof(::CPacket) == 56, "CPacket: in the game it has 56 bytes");
static_assert(sizeof(::cCamellia) == 288, "cCamellia: in the game it has 288 bytes");
static_assert(sizeof(::SceImeEvent) == 72, "SceImeEvent: in the game it has 72 bytes");
static_assert(sizeof(::SceImeEventParam) == 64, "SceImeEventParam: in the game it has 64 bytes");
static_assert(sizeof(::SceImeKeycode) == 32, "SceImeKeycode: in the game it has 32 bytes");
static_assert(sizeof(::nIMEPS4::CandidateDispInfo) == 1136, "nIMEPS4::CandidateDispInfo: in the game it has 1136 bytes");
static_assert(sizeof(::nInputText::CandidateList) == 1136, "nInputText::CandidateList: in the game it has 1136 bytes");
static_assert(sizeof(::nInputText::Context) == 21712, "nInputText::Context: in the game it has 21712 bytes");
static_assert(sizeof(::nInputText::ConvertInfo) == 10312, "nInputText::ConvertInfo: in the game it has 10312 bytes");
static_assert(sizeof(::nInputText::cUnicodeString) == 10248, "nInputText::cUnicodeString: in the game it has 10248 bytes");
static_assert(sizeof(::sIMEPS4) == 45288, "sIMEPS4: in the game it has 45288 bytes");
static_assert(sizeof(::sInputText) == 65200, "sInputText: in the game it has 65200 bytes");
static_assert(sizeof(::sInputTextPS4) == 65200, "sInputTextPS4: in the game it has 65200 bytes");
static_assert(sizeof(::sKeyboardInterface) == 18744, "sKeyboardInterface: in the game it has 18744 bytes");
static_assert(sizeof(::uGUIInputText) == 39344, "uGUIInputText: in the game it has 39344 bytes");
static_assert(sizeof(::uGUIPopCnvWnd) == 27136, "uGUIPopCnvWnd: in the game it has 27136 bytes");