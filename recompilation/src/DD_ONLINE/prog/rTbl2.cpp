// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rTbl2.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cAIObject.h"
#include "cCharacterEditPaletteBase.h"
#include "cOcdParamRes.h"
#include "cOcdPriority.h"
#include "../../XFramework/cResource.h"
#include "cpEnemyThink.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "nJobParam.h"
#include "rAIPawnActNoSwitch.h"
#include "rAIPawnAutoWordTbl.h"
#include "rAIPawnEmParam.h"
#include "rAIPawnOrder.h"
#include "rAIPawnSkillParam.h"
#include "rAchievement.h"
#include "rAcquirement.h"
#include "rAdjustParam.h"
#include "rAnimalData.h"
#include "rAreaMasterSpotData.h"
#include "rAttackParam.h"
#include "rBakeJoint.h"
#include "rBitTable.h"
#include "rCalcDamage.h"
#include "rCatchInfoParam.h"
#include "rCaughtDamageRateRefTbl.h"
#include "rCaughtDamageRateTbl.h"
#include "rCaughtInfoParam.h"
#include "rCharacterEditCameraParam.h"
#include "rCharacterEditColorDef.h"
#include "rCharacterEditModelPalette.h"
#include "rCharacterEditMuscle.h"
#include "rCharacterEditPresetPalette.h"
#include "rCharacterEditTexturePalette.h"
#include "rCharacterEditVoicePalette.h"
#include "rCollGeom.h"
#include "rCollIndex.h"
#include "rCollNode.h"
#include "rCraftCapPass.h"
#include "rCraftElementExp.h"
#include "rCraftQuality.h"
#include "rCraftSkillCost.h"
#include "rCraftSkillSpd.h"
#include "rCraftUpGradeExp.h"
#include "rDmVecWeightParam.h"
#include "rEmBaseInfoSv.h"
#include "rEmDamageDirInfo.h"
#include "rEmDmgTimerTbl.h"
#include "rEmLvUpParam.h"
#include "rEmScaleTable.h"
#include "rEmScrAdjust.h"
#include "rEmSoundTable.h"
#include "rEmStatusAdj.h"
#include "rEmWarpParam.h"
#include "rEmWeakSafe.h"
#include "rEmWorkRateTable.h"
#include "rEmblemColorTable.h"
#include "rEnemyBloodStain.h"
#include "rEnemyGroup.h"
#include "rEnemyLocalEst.h"
#include "rEnemyLocalShelTable.h"
#include "rEnemyMaterialTable.h"
#include "rEnemyReactResEx.h"
#include "rEnemyStatusChange.h"
#include "rEquipPreset.h"
#include "rEquipPresetPalette.h"
#include "rErosionRegion.h"
#include "rErosionRegionScaleChange.h"
#include "rEvaluationTable.h"
#include "rEventParam.h"
#include "rFacialEditJointPreset.h"
#include "rFatAdjust.h"
#include "rFurnitureData.h"
#include "rFurnitureItem.h"
#include "rGUIDogmaOrb.h"
#include "rGatheringItem.h"
#include "rHeadCtrl.h"
#include "rHumanEnemyCustomSkill.h"
#include "rHumanEnemyEquip.h"
#include "rHumanEnemyParam.h"
#include "rHumanEnemyPreset.h"
#include "rIKCtrl.h"
#include "rJobLevelUpTbl.h"
#include "rJobMasterCtrl.h"
#include "rJointEx2.h"
#include "rJointInfo.h"
#include "rJointOrder.h"
#include "rJumpParamTbl.h"
#include "rKeyConfigTextTable.h"
#include "rKeyCustomParam.h"
#include "rLargeCameraParam.h"
#include "rLayoutPreset.h"
#include "rLegCtrl.h"
#include "rMagicChantParam.h"
#include "rMagicCommandWord.h"
#include "rMotionFilter.h"
#include "rMotionParam.h"
#include "rMyRoomActParam.h"
#include "rNamedParam.h"
#include "rNpcConstItem.h"
#include "rNpcCustomSkill.h"
#include "rNpcIsNoSetPS3.h"
#include "rNpcIsUseJobParamEx.h"
#include "rNpcMeetingPlace.h"
#include "rOcdElectricParam.h"
#include "rOcdIrAdj.h"
#include "rOmLoadList.h"
#include "rPartnerReactParam.h"
#include "rPartsCtrlTable.h"
#include "rPawnAI.h"
#include "rPlayerExpTable.h"
#include "rPriorityThink.h"
#include "rPrologueHmStatus.h"
#include "rPushRate.h"
#include "rQuestHistoryData.h"
#include "rQuestSequenceList.h"
#include "rReaction.h"
#include "rRegionBreakInfo.h"
#include "rRegionStatusParam.h"
#include "rReplaceWardGmdList.h"
#include "rRoomWearParam.h"
#include "rShakeCtrl.h"
#include "rShlLimit.h"
#include "rShotReqInfo.h"
#include "rShotReqInfo2.h"
#include "rSndPitchLimit.h"
#include "rSoundOptData.h"
#include "rSoundParamOfs.h"
#include "rStageMap.h"
#include "rStageToSpot.h"
#include "rStartPosArea.h"
#include "rStatusCheck.h"
#include "rStatusGainTable.h"
#include "rTargetCursorOffset.h"
#include "rTbl2ChatMacro.h"
#include "rWarpLocation.h"
#include "rWeaponOffset.h"
#include "rWeaponResTable.h"
#include "rWeatherInfo.h"
#include "rWeatherScript.h"
#include "rWepCateResTbl.h"
#include "res_ptr.h"
#include "sEffectExt.h"
#include "uCharacterEdit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cCollNode>::deleteData();
extern template __attribute__((noinline)) void rTbl2<cJointOrder>::deleteData();
#endif

const MtDTI& rTbl2Base::getDTI() const {
    return rTbl2Base::DTI;
}

__attribute__((weak)) void rTbl2Base::operator delete(void* p_addr) {
    rTbl2Base::getAllocator()->memFree(p_addr);
}

rTbl2Base::rTbl2Base() {
}

__attribute__((weak)) void rTbl2Base::readDataValue(MtDataReader& r, u32& data) {
    nDDOIO::readData(r, data);
}

inline rTbl2Base::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTbl2Base::MyDTI rTbl2Base::DTI("rTbl2Base", &::cResource::DTI, 112ul, 0u, 0u);

MtObject* rTbl2Base::MyDTI::newInstance() const {
    return new (16u) rTbl2Base;
}

template nJobParam::cJobInfo* rTbl2<nJobParam::cJobInfo>::getData(unsigned int);

template bool rTbl2<nJobParam::cJobInfo>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<nJobParam::cJobInfo>::loadCore(MtDataReader&);

template const nJobParam::cJobInfo* rTbl2<nJobParam::cJobInfo>::getData(unsigned int) const;

template unsigned int rTbl2<nJobParam::cJobInfo>::getDataNum() const;

// Approximate from the ELF
template rTbl2<nJobParam::cJobInfo>::~rTbl2();

// Approximate from the ELF
template void rTbl2<cAIPawnActNoSwitch>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAIPawnAutoWordNode>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAIPawnEmNode>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAIPawnOrderParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAIPawnSkillParamNode>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAnimalData>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAreaMasterSpotDetailData>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cAttackParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cBakeJoint>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCaughtInfoParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCharacterEditModelPalette>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCharacterEditPresetPalette>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCharacterEditTexturePalette>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCharacterEditVoicePalette>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cChildRegionStatusParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cChildRegionStatusParamList>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCollGeom>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCollNode>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cDmJobAdjParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cEmLvUpParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cEnemyReactRes>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cEquipPreset>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cErosionRegionRes>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cEventParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cFacialEditJointPreset>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cFatAdjust>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cFurnitureData>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cHeadCtrl>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cIKCtrl>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cJointEx2>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cJointOrder>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cJumpParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cLegCtrl>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cMyRoomActParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cParentRegionStatusParam>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cPawnAIAction>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cPrioThkCode>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cReaction>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cShakeCtrl>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cShotReqInfo>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cWeatherInfo>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cWeatherParamEfcInfo>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<rAcquirement::cAbilityAddData>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<rAcquirement::cCustomSkillData>::allocData(unsigned int);

template void rTbl2<cAchievementData>::allocData(unsigned int);

template void rTbl2<cAchievementHeaderData>::allocData(unsigned int);

template void rTbl2<cAdjLimitParam>::allocData(unsigned int);

template void rTbl2<cAdjustParam>::allocData(unsigned int);

template void rTbl2<cAreaMasterRankData>::allocData(unsigned int);

template void rTbl2<cAreaMasterSpotData>::allocData(unsigned int);

template void rTbl2<cBitTable>::allocData(unsigned int);

template void rTbl2<cBlowSaveEmLvParam>::allocData(unsigned int);

template void rTbl2<cCalcDamageAtdmAdj>::allocData(unsigned int);

template void rTbl2<cCalcDamageAtdmAdjRate>::allocData(unsigned int);

template void rTbl2<cCalcDamageLvAdj>::allocData(unsigned int);

template void rTbl2<cCatchInfoParam>::allocData(unsigned int);

template void rTbl2<cCaughtDamageRate>::allocData(unsigned int);

template void rTbl2<cCaughtDamageRateReference>::allocData(unsigned int);

template void rTbl2<cCharacterEditCameraParam>::allocData(unsigned int);

template void rTbl2<cCharacterEditColorDef>::allocData(unsigned int);

template void rTbl2<cCharacterEditMuscle>::allocData(unsigned int);

template void rTbl2<cCollIndex>::allocData(unsigned int);

template void rTbl2<cCraftCapPassData>::allocData(unsigned int);

template void rTbl2<cCraftElementExpData>::allocData(unsigned int);

template void rTbl2<cCraftQualityData>::allocData(unsigned int);

template void rTbl2<cCraftSkillCostData>::allocData(unsigned int);

template void rTbl2<cCraftSkillSpdData>::allocData(unsigned int);

template void rTbl2<cCraftUpGradeExpData>::allocData(unsigned int);

template void rTbl2<cCustomShlLimit>::allocData(unsigned int);

template void rTbl2<cDamageSaveEmLvParam>::allocData(unsigned int);

template void rTbl2<cDamageSpecialAdj>::allocData(unsigned int);

template void rTbl2<cDmJobPawnAdjParam>::allocData(unsigned int);

template void rTbl2<cDmLvPawnAdjParam>::allocData(unsigned int);

template void rTbl2<cDmVecWeightParam>::allocData(unsigned int);

template void rTbl2<cEmBaseInfoSv>::allocData(unsigned int);

template void rTbl2<cEmDamageDirInfo>::allocData(unsigned int);

template void rTbl2<cEmDmgTimerTbl>::allocData(unsigned int);

template void rTbl2<cEmScaleTable>::allocData(unsigned int);

template void rTbl2<cEmScrAdjust>::allocData(unsigned int);

template void rTbl2<cEmSoundTable>::allocData(unsigned int);

template void rTbl2<cEmStatusAdj>::allocData(unsigned int);

template void rTbl2<cEmWarpParam>::allocData(unsigned int);

template void rTbl2<cEmWeakSafe>::allocData(unsigned int);

template void rTbl2<cEmWorkRateTable>::allocData(unsigned int);

template void rTbl2<cEmblemColorTable>::allocData(unsigned int);

template void rTbl2<cEnemyBloodStain>::allocData(unsigned int);

template void rTbl2<cEnemyGroup>::allocData(unsigned int);

template void rTbl2<cEnemyLocalEstTable>::allocData(unsigned int);

template void rTbl2<cEnemyLocalShelTable>::allocData(unsigned int);

template void rTbl2<cEnemyMaterialTable>::allocData(unsigned int);

template void rTbl2<cEnemyStatusChange>::allocData(unsigned int);

template void rTbl2<cEquipPresetPalette>::allocData(unsigned int);

template void rTbl2<cErosionInfoRes>::allocData(unsigned int);

template void rTbl2<cErosionRegionScaleChange>::allocData(unsigned int);

template void rTbl2<cErosionShakeConvert>::allocData(unsigned int);

template void rTbl2<cErosionSmallInfoRes>::allocData(unsigned int);

template void rTbl2<cErosionSuperInfoRes>::allocData(unsigned int);

template void rTbl2<cEvaluationTable>::allocData(unsigned int);

template void rTbl2<cFurnitureGroup>::allocData(unsigned int);

template void rTbl2<cFurnitureItem>::allocData(unsigned int);

template void rTbl2<cFurnitureLayout>::allocData(unsigned int);

template void rTbl2<cGUIDogmaOrbRes>::allocData(unsigned int);

template void rTbl2<cGatheringItem>::allocData(unsigned int);

template void rTbl2<cHumanEnemyCustomSkill>::allocData(unsigned int);

template void rTbl2<cHumanEnemyEquip>::allocData(unsigned int);

template void rTbl2<cHumanEnemyParam>::allocData(unsigned int);

template void rTbl2<cHumanEnemyPreset>::allocData(unsigned int);

template void rTbl2<cIncreaseParam2>::allocData(unsigned int);

template void rTbl2<cJobMasterCtrl>::allocData(unsigned int);

template void rTbl2<cJointInfo>::allocData(unsigned int);

template void rTbl2<cKeyCustomParam>::allocData(unsigned int);

template void rTbl2<cLargeCameraParam>::allocData(unsigned int);

template void rTbl2<cLayoutPreset>::allocData(unsigned int);

template void rTbl2<cMagicChantParam>::allocData(unsigned int);

template void rTbl2<cMagicCommandWord>::allocData(unsigned int);

template void rTbl2<cMotionFilter>::allocData(unsigned int);

template void rTbl2<cMotionParam>::allocData(unsigned int);

template void rTbl2<cNamedParam>::allocData(unsigned int);

template void rTbl2<cNpcConstItem>::allocData(unsigned int);

template void rTbl2<cNpcCustomSkill>::allocData(unsigned int);

template void rTbl2<cNpcIsNoSetPS3>::allocData(unsigned int);

template void rTbl2<cNpcIsUseJobParamEx>::allocData(unsigned int);

template void rTbl2<cNpcMeetingPlace>::allocData(unsigned int);

template void rTbl2<cOcdElectricParam>::allocData(unsigned int);

template void rTbl2<cOcdImmuneParamRes>::allocData(unsigned int);

template void rTbl2<cOcdIrAdj>::allocData(unsigned int);

template void rTbl2<cOcdIrAdjPL>::allocData(unsigned int);

template void rTbl2<cOcdPriorityParam>::allocData(unsigned int);

template void rTbl2<cOcdStatusParamRes>::allocData(unsigned int);

template void rTbl2<cOmLoadList>::allocData(unsigned int);

template void rTbl2<cPartnerReactParam>::allocData(unsigned int);

template void rTbl2<cPartsCtrlTable>::allocData(unsigned int);

template void rTbl2<cPlayerExpTable>::allocData(unsigned int);

template void rTbl2<cPrologueHmStatus>::allocData(unsigned int);

template void rTbl2<cPushRate>::allocData(unsigned int);

template void rTbl2<cQuestHistoryData>::allocData(unsigned int);

template void rTbl2<cQuestSequence>::allocData(unsigned int);

template void rTbl2<cRage>::allocData(unsigned int);

template void rTbl2<cRegionBreakInfo>::allocData(unsigned int);

template void rTbl2<cReplaceWardGmdList>::allocData(unsigned int);

template void rTbl2<cRoomWearParam>::allocData(unsigned int);

template void rTbl2<cShlLimit>::allocData(unsigned int);

template void rTbl2<cShotReqInfo2>::allocData(unsigned int);

template void rTbl2<cShrinkBlowValue>::allocData(unsigned int);

template void rTbl2<cSndPitchLimitData>::allocData(unsigned int);

template void rTbl2<cSoundOptData>::allocData(unsigned int);

template void rTbl2<cSoundParamOfs>::allocData(unsigned int);

template void rTbl2<cStageMap>::allocData(unsigned int);

template void rTbl2<cStageToSpot>::allocData(unsigned int);

template void rTbl2<cStartPosArea>::allocData(unsigned int);

template void rTbl2<cStatusCheck>::allocData(unsigned int);

template void rTbl2<cStatusGain>::allocData(unsigned int);

template void rTbl2<cTargetCursorOffset>::allocData(unsigned int);

template void rTbl2<cTbl2ChatMacro>::allocData(unsigned int);

template void rTbl2<cVfxLightInfluence>::allocData(unsigned int);

template void rTbl2<cWarpLocation>::allocData(unsigned int);

template void rTbl2<cWeaponOffset>::allocData(unsigned int);

template void rTbl2<cWeaponResTable>::allocData(unsigned int);

template void rTbl2<cWeatherFogInfo>::allocData(unsigned int);

template void rTbl2<cWeatherParamInfo>::allocData(unsigned int);

template void rTbl2<cWepCateResTbl>::allocData(unsigned int);

template void rTbl2<nJobParam::cJobInfo>::allocData(unsigned int);

template void rTbl2<nKeyConfigTextTable::cKeyText>::allocData(unsigned int);

template void rTbl2<rAcquirement::cAbilityData>::allocData(unsigned int);

template void rTbl2<rAcquirement::cNormalSkillData>::allocData(unsigned int);

// Approximate from the ELF
template void rTbl2<cCollNode>::deleteData();

// Approximate from the ELF
template void rTbl2<cEnemyGroup>::deleteData();

// Approximate from the ELF
template void rTbl2<cJointOrder>::deleteData();

// Approximate from the ELF
template void rTbl2<cOmLoadList>::deleteData();

// Approximate from the ELF
template void rTbl2<cStageMap>::deleteData();

// Approximate from the ELF
template void rTbl2<cWeaponResTable>::deleteData();

// Approximate from the ELF
template void rTbl2<cWepCateResTbl>::deleteData();

template void rTbl2<cAIPawnActNoSwitch>::deleteData();

template void rTbl2<cAIPawnAutoWordNode>::deleteData();

template void rTbl2<cAIPawnEmNode>::deleteData();

template void rTbl2<cAIPawnOrderParam>::deleteData();

template void rTbl2<cAIPawnSkillParamNode>::deleteData();

template void rTbl2<cAchievementData>::deleteData();

template void rTbl2<cAchievementHeaderData>::deleteData();

template void rTbl2<cAdjLimitParam>::deleteData();

template void rTbl2<cAdjustParam>::deleteData();

template void rTbl2<cAnimalData>::deleteData();

template void rTbl2<cAreaMasterRankData>::deleteData();

template void rTbl2<cAreaMasterSpotData>::deleteData();

template void rTbl2<cAreaMasterSpotDetailData>::deleteData();

template void rTbl2<cAttackParam>::deleteData();

template void rTbl2<cBakeJoint>::deleteData();

template void rTbl2<cBitTable>::deleteData();

template void rTbl2<cBlowSaveEmLvParam>::deleteData();

template void rTbl2<cCalcDamageAtdmAdj>::deleteData();

template void rTbl2<cCalcDamageAtdmAdjRate>::deleteData();

template void rTbl2<cCalcDamageLvAdj>::deleteData();

template void rTbl2<cCatchInfoParam>::deleteData();

template void rTbl2<cCaughtDamageRate>::deleteData();

template void rTbl2<cCaughtDamageRateReference>::deleteData();

template void rTbl2<cCaughtInfoParam>::deleteData();

template void rTbl2<cCharacterEditCameraParam>::deleteData();

template void rTbl2<cCharacterEditColorDef>::deleteData();

template void rTbl2<cCharacterEditModelPalette>::deleteData();

template void rTbl2<cCharacterEditMuscle>::deleteData();

template void rTbl2<cCharacterEditPresetPalette>::deleteData();

template void rTbl2<cCharacterEditTexturePalette>::deleteData();

template void rTbl2<cCharacterEditVoicePalette>::deleteData();

template void rTbl2<cChildRegionStatusParam>::deleteData();

template void rTbl2<cChildRegionStatusParamList>::deleteData();

template void rTbl2<cCollGeom>::deleteData();

template void rTbl2<cCollIndex>::deleteData();

template void rTbl2<cCraftCapPassData>::deleteData();

template void rTbl2<cCraftElementExpData>::deleteData();

template void rTbl2<cCraftQualityData>::deleteData();

template void rTbl2<cCraftSkillCostData>::deleteData();

template void rTbl2<cCraftSkillSpdData>::deleteData();

template void rTbl2<cCraftUpGradeExpData>::deleteData();

template void rTbl2<cCustomShlLimit>::deleteData();

template void rTbl2<cDamageSaveEmLvParam>::deleteData();

template void rTbl2<cDamageSpecialAdj>::deleteData();

template void rTbl2<cDmJobAdjParam>::deleteData();

template void rTbl2<cDmJobPawnAdjParam>::deleteData();

template void rTbl2<cDmLvPawnAdjParam>::deleteData();

template void rTbl2<cDmVecWeightParam>::deleteData();

template void rTbl2<cEmBaseInfoSv>::deleteData();

template void rTbl2<cEmDamageDirInfo>::deleteData();

template void rTbl2<cEmDmgTimerTbl>::deleteData();

template void rTbl2<cEmLvUpParam>::deleteData();

template void rTbl2<cEmScaleTable>::deleteData();

template void rTbl2<cEmScrAdjust>::deleteData();

template void rTbl2<cEmSoundTable>::deleteData();

template void rTbl2<cEmStatusAdj>::deleteData();

template void rTbl2<cEmWarpParam>::deleteData();

template void rTbl2<cEmWeakSafe>::deleteData();

template void rTbl2<cEmWorkRateTable>::deleteData();

template void rTbl2<cEmblemColorTable>::deleteData();

template void rTbl2<cEnemyBloodStain>::deleteData();

template void rTbl2<cEnemyLocalEstTable>::deleteData();

template void rTbl2<cEnemyLocalShelTable>::deleteData();

template void rTbl2<cEnemyMaterialTable>::deleteData();

template void rTbl2<cEnemyReactRes>::deleteData();

template void rTbl2<cEnemyStatusChange>::deleteData();

template void rTbl2<cEquipPreset>::deleteData();

template void rTbl2<cEquipPresetPalette>::deleteData();

template void rTbl2<cErosionInfoRes>::deleteData();

template void rTbl2<cErosionRegionRes>::deleteData();

template void rTbl2<cErosionRegionScaleChange>::deleteData();

template void rTbl2<cErosionShakeConvert>::deleteData();

template void rTbl2<cErosionSmallInfoRes>::deleteData();

template void rTbl2<cErosionSuperInfoRes>::deleteData();

template void rTbl2<cEvaluationTable>::deleteData();

template void rTbl2<cEventParam>::deleteData();

template void rTbl2<cFacialEditJointPreset>::deleteData();

template void rTbl2<cFatAdjust>::deleteData();

template void rTbl2<cFurnitureData>::deleteData();

template void rTbl2<cFurnitureGroup>::deleteData();

template void rTbl2<cFurnitureItem>::deleteData();

template void rTbl2<cFurnitureLayout>::deleteData();

template void rTbl2<cGUIDogmaOrbRes>::deleteData();

template void rTbl2<cGatheringItem>::deleteData();

template void rTbl2<cHeadCtrl>::deleteData();

template void rTbl2<cHumanEnemyCustomSkill>::deleteData();

template void rTbl2<cHumanEnemyEquip>::deleteData();

template void rTbl2<cHumanEnemyParam>::deleteData();

template void rTbl2<cHumanEnemyPreset>::deleteData();

template void rTbl2<cIKCtrl>::deleteData();

template void rTbl2<cIncreaseParam2>::deleteData();

template void rTbl2<cJobMasterCtrl>::deleteData();

template void rTbl2<cJointEx2>::deleteData();

template void rTbl2<cJointInfo>::deleteData();

template void rTbl2<cJumpParam>::deleteData();

template void rTbl2<cKeyCustomParam>::deleteData();

template void rTbl2<cLargeCameraParam>::deleteData();

template void rTbl2<cLayoutPreset>::deleteData();

template void rTbl2<cLegCtrl>::deleteData();

template void rTbl2<cMagicChantParam>::deleteData();

template void rTbl2<cMagicCommandWord>::deleteData();

template void rTbl2<cMotionFilter>::deleteData();

template void rTbl2<cMotionParam>::deleteData();

template void rTbl2<cMyRoomActParam>::deleteData();

template void rTbl2<cNamedParam>::deleteData();

template void rTbl2<cNpcConstItem>::deleteData();

template void rTbl2<cNpcCustomSkill>::deleteData();

template void rTbl2<cNpcIsNoSetPS3>::deleteData();

template void rTbl2<cNpcIsUseJobParamEx>::deleteData();

template void rTbl2<cNpcMeetingPlace>::deleteData();

template void rTbl2<cOcdElectricParam>::deleteData();

template void rTbl2<cOcdImmuneParamRes>::deleteData();

template void rTbl2<cOcdIrAdj>::deleteData();

template void rTbl2<cOcdIrAdjPL>::deleteData();

template void rTbl2<cOcdPriorityParam>::deleteData();

template void rTbl2<cOcdStatusParamRes>::deleteData();

template void rTbl2<cParentRegionStatusParam>::deleteData();

template void rTbl2<cPartnerReactParam>::deleteData();

template void rTbl2<cPartsCtrlTable>::deleteData();

template void rTbl2<cPawnAIAction>::deleteData();

template void rTbl2<cPlayerExpTable>::deleteData();

template void rTbl2<cPrioThkCode>::deleteData();

template void rTbl2<cPrologueHmStatus>::deleteData();

template void rTbl2<cPushRate>::deleteData();

template void rTbl2<cQuestHistoryData>::deleteData();

template void rTbl2<cQuestSequence>::deleteData();

template void rTbl2<cRage>::deleteData();

template void rTbl2<cReaction>::deleteData();

template void rTbl2<cRegionBreakInfo>::deleteData();

template void rTbl2<cReplaceWardGmdList>::deleteData();

template void rTbl2<cRoomWearParam>::deleteData();

template void rTbl2<cShakeCtrl>::deleteData();

template void rTbl2<cShlLimit>::deleteData();

template void rTbl2<cShotReqInfo2>::deleteData();

template void rTbl2<cShotReqInfo>::deleteData();

template void rTbl2<cShrinkBlowValue>::deleteData();

template void rTbl2<cSndPitchLimitData>::deleteData();

template void rTbl2<cSoundOptData>::deleteData();

template void rTbl2<cSoundParamOfs>::deleteData();

template void rTbl2<cStageToSpot>::deleteData();

template void rTbl2<cStartPosArea>::deleteData();

template void rTbl2<cStatusCheck>::deleteData();

template void rTbl2<cStatusGain>::deleteData();

template void rTbl2<cTargetCursorOffset>::deleteData();

template void rTbl2<cTbl2ChatMacro>::deleteData();

template void rTbl2<cVfxLightInfluence>::deleteData();

template void rTbl2<cWarpLocation>::deleteData();

template void rTbl2<cWeaponOffset>::deleteData();

template void rTbl2<cWeatherFogInfo>::deleteData();

template void rTbl2<cWeatherInfo>::deleteData();

template void rTbl2<cWeatherParamEfcInfo>::deleteData();

template void rTbl2<cWeatherParamInfo>::deleteData();

template void rTbl2<nJobParam::cJobInfo>::deleteData();

template void rTbl2<nKeyConfigTextTable::cKeyText>::deleteData();

template void rTbl2<rAcquirement::cAbilityAddData>::deleteData();

template void rTbl2<rAcquirement::cAbilityData>::deleteData();

template void rTbl2<rAcquirement::cCustomSkillData>::deleteData();

template void rTbl2<rAcquirement::cNormalSkillData>::deleteData();

