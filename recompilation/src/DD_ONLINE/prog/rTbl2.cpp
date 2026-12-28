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
#include "cConstModelParam.h"
#include "cEnumDef.h"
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
#include "rAtDfRateRaid.h"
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
#include "rCharacterEditPersonalityPalette.h"
#include "rCharacterEditPresetPalette.h"
#include "rCharacterEditTalkLvPalette.h"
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
#include "rEmCategory.h"
#include "rEmDamageDirInfo.h"
#include "rEmDmgTimerTbl.h"
#include "rEmLvUpParam.h"
#include "rEmResTable.h"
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
#include "rFunctionList.h"
#include "rFurnitureData.h"
#include "rFurnitureItem.h"
#include "rGUIDogmaOrb.h"
#include "rGUIPhotoFrame.h"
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
#include "rTbl2ClanEmblemTextureId.h"
#include "rTbl2ItemIconId.h"
#include "rTutorialTargetList.h"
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

inline rTbl2Base::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTbl2Base::MyDTI rTbl2Base::DTI("rTbl2Base", &::cResource::DTI, 112ul, 0u, 0u);

MtObject* rTbl2Base::MyDTI::newInstance() const {
    return new (16u) rTbl2Base;
}

void rTbl2Base::operator delete(void* p_addr) {
    rTbl2Base::getAllocator()->memFree(p_addr);
}

rTbl2Base::rTbl2Base() {
}

void rTbl2Base::readDataValue(MtDataReader& r, u32& data) {
    nDDOIO::readData(r, data);
}

const MtDTI& rTbl2Base::getDTI() const {
    return rTbl2Base::DTI;
}

template nJobParam::cJobInfo* rTbl2<nJobParam::cJobInfo>::getData(unsigned int);

template bool rTbl2<nJobParam::cJobInfo>::load(MtStream&);

template bool rTbl2<nJobParam::cJobInfo>::loadCore(MtDataReader&);

template const nJobParam::cJobInfo* rTbl2<nJobParam::cJobInfo>::getData(unsigned int) const;

template unsigned int rTbl2<nJobParam::cJobInfo>::getDataNum() const;

template rTbl2<nJobParam::cJobInfo>::~rTbl2();

