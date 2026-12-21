# Versions and extensions

How a resource class names its file type and checks the file's version, family by family, for the PS4 client build 02020005. The per-class values are on the per-class pages ([Resource classes](resource-classes/index.md)); the counts here are the resource [census](glossary.md#census) over the 291 resource classes.

!!! warning "Partial"
    An [extension](glossary.md#extension) is the literal the class's own `getExt` returns in the reconstructed bodies. A version is a constant in the class's code: a `DATA_VERSION` enumerator, a `getDataVersion()` literal or a comparison in its `load`. The census found a constant for 265 classes (160 [rTbl2](glossary.md#rtbl2) and 105 others) and none for 25 (the 291st, `rAcquirement`, is not a class); it compares constants with up to 64 sampled files per extension.

## Extensions

`cResource::getExt()` ([vtable slot](glossary.md#vtable-slot) 7, the entry, counted from 0, of the class's virtual function table that a call through a base-class pointer reaches) returns the extension without a dot. The most-derived class's override decides. `sResource` appends it to the path to build the file name ([Resource lifecycle](../explanation/resources/lifecycle.md#creating-and-loading)), and its type table maps an extension back to a class. Extensions are mixed case in places, for example `damage_spAdj` and `oIp`; the [PC client](glossary.md#pc-client)'s files match them only when compared without case. `rAcquirement` has no extension: in [DWARF](glossary.md#dwarf) it is a namespace, not a class.

## Extension to class

<!-- data-model:generated begin -->
Every extension a resource class page names, with its class and the class's [DTI](glossary.md#dti) id, as the class's *At a glance* table gives them; *more* marks a page whose cell says more than the value (a note, a second extension or a lead). A class whose page names no extension is not here. Sorted by the extension without case: search the page for a DTI id.

| Extension | Class | DTI id |
| --- | --- | --- |
| `.aad` | [`rAcquirement-rAbilityAddData`](resource-classes/gui-and-text/rAcquirement-rAbilityAddData.md) | `0x3ab280a4` |
| `.abd` | [`rAcquirement-rAbilityData`](resource-classes/gui-and-text/rAcquirement-rAbilityData.md) | `0x67c828fe` |
| `.abl` | [`rAbilityList`](resource-classes/game-data-other/rAbilityList.md) | `0x46eafaf7` |
| `.ach` | [`rAchievementHeader`](resource-classes/gui-and-text/rAchievementHeader.md) | `0x7f92d75b` |
| `.acv` | [`rAchievement`](resource-classes/gui-and-text/rAchievement.md) | `0x37336731` |
| `.ajp` | [`rAdjustParam`](resource-classes/game-data-tables/rAdjustParam.md) | `0x4046f1e1` |
| `.ala` | [`rArchiveListArray`](resource-classes/archive-and-container/rArchiveListArray.md) | `0x04640630` |
| `.ali` | [`rActorLight`](resource-classes/game-data-tables/rActorLight.md) | `0x5957ff9c` |
| `.alp` | [`rAdjLimitParam`](resource-classes/game-data-tables/rAdjLimitParam.md) | `0x4e5da7ff` |
| `.aml` | [`rAnimalData`](resource-classes/game-data-tables/rAnimalData.md) | `0x41c5c0ce` |
| `.amr` | [`rAreaMasterRankData`](resource-classes/gui-and-text/rAreaMasterRankData.md) | `0x6fce0d46` |
| `.ams` | [`rAreaMasterSpotData`](resource-classes/gui-and-text/rAreaMasterSpotData.md) | `0x4b214954` |
| `.amsd` | [`rAreaMasterSpotDetailData`](resource-classes/gui-and-text/rAreaMasterSpotDetailData.md) | `0x24edcc30` |
| `.aps` | [`rAIPawnSkillParamTbl`](resource-classes/ai-and-fsm/rAIPawnSkillParamTbl.md) | `0x369bc4b5` |
| `.arc` | [`rArchive`](resource-classes/archive-and-container/rArchive.md) | `0x73850d05` |
| `.ari` | [`rAreaInfo`](resource-classes/stage-and-map/rAreaInfo.md) | `0x6ff78212` |
| `.arj` | [`rAreaInfoJointArea`](resource-classes/stage-and-map/rAreaInfoJointArea.md) | `0x61f41287` |
| `.ars` | [`rAreaInfoStage`](resource-classes/stage-and-map/rAreaInfoStage.md) | `0x71827b54` |
| `.aser` | [`rSoundAttributeSe`](resource-classes/sound/rSoundAttributeSe.md) | `0x07437cce` |
| `.atk` | [`rAttackParam`](resource-classes/game-data-tables/rAttackParam.md) | `0x6e45fabb` |
| `.bap` | [`rBowActParamList`](resource-classes/game-data-other/rBowActParamList.md) | `0x5b334013` |
| `.bft` | [`rBrowserFont`](resource-classes/gui-and-text/rBrowserFont.md) | `0x42c59a8c` |
| `.bjt` | [`rBakeJoint`](resource-classes/animation-and-motion/rBakeJoint.md) | `0x49726b60` |
| `.blow_save` | [`rBlowSaveEmLvParam`](resource-classes/game-data-tables/rBlowSaveEmLvParam.md) | `0x5e9971c1` |
| `.btb` | [`rBitTable`](resource-classes/game-data-tables/rBitTable.md) | `0x534cd42c` |
| `.caip` | [`rCaughtInfoParam`](resource-classes/game-data-other/rCaughtInfoParam.md) | `0x6aff2211` |
| `.ccp` | [`rCraftCapPass`](resource-classes/game-data-tables/rCraftCapPass.md) | `0x72490158` |
| `.cda` | [`rCalcDamageAtdmAdj`](resource-classes/game-data-tables/rCalcDamageAtdmAdj.md) | `0x7bea8828` |
| `.cdarate` | [`rCalcDamageAtdmAdjRate`](resource-classes/game-data-tables/rCalcDamageAtdmAdjRate.md) | `0x5ac4b200` |
| `.cdl` | [`rCalcDamageLvAdj`](resource-classes/game-data-tables/rCalcDamageLvAdj.md) | `0x3b5b24bb` |
| `.cdl_pawn` | [`rDmLvPawnAdjParam`](resource-classes/game-data-tables/rDmLvPawnAdjParam.md) | `0x0e17edeb` |
| `.cdrr` | [`rCaughtDamageRateRefTbl`](resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md) | `0x2ec2e88a` |
| `.cdrt` | [`rCaughtDamageRateTbl`](resource-classes/game-data-tables/rCaughtDamageRateTbl.md) | `0x7daa553d` |
| `.cdt` | [`rAIConditionTree`](resource-classes/ai-and-fsm/rAIConditionTree.md) *(more)* | `0x785e6622` |
| `.cecp` | [`rCharacterEditCameraParam`](resource-classes/gui-and-text/rCharacterEditCameraParam.md) | `0x37dbf969` |
| `.cee` | [`rCraftElementExp`](resource-classes/game-data-tables/rCraftElementExp.md) | `0x2a8e3f37` |
| `.chant` | [`rMagicChantParam`](resource-classes/game-data-tables/rMagicChantParam.md) | `0x05bcdc9d` |
| `.cip` | [`rCatchInfoParam`](resource-classes/game-data-tables/rCatchInfoParam.md) | `0x418c2ff7` |
| `.ckc` | [`rCraftSkillCost`](resource-classes/game-data-tables/rCraftSkillCost.md) | `0x7766ace5` |
| `.cks` | [`rCraftSkillSpd`](resource-classes/game-data-tables/rCraftSkillSpd.md) | `0x565490c9` |
| `.col` | [`rObjCollision`](resource-classes/collision-and-physics/rObjCollision.md) | `0x199c56c0` |
| `coll_geom` | [`rCollGeom`](resource-classes/collision-and-physics/rCollGeom.md) *(more)* | none given |
| `coll_idx` | [`rCollIndex`](resource-classes/collision-and-physics/rCollIndex.md) *(more)* | none given |
| `coll_node` | [`rCollNode`](resource-classes/collision-and-physics/rCollNode.md) *(more)* | none given |
| `.cpe` | [`rCharParamEnemy`](resource-classes/game-data-other/rCharParamEnemy.md) | `0x03c9db4e` |
| `.cpl` | [`rCameraParamList`](resource-classes/event-and-camera/rCameraParamList.md) | `0x12c3bfa7` |
| `.cqi` | [`rCycleQuestInfo`](resource-classes/game-data-other/rCycleQuestInfo.md) | `0x278f97c6` |
| `.cql` | [`rCameraQuakeList`](resource-classes/event-and-camera/rCameraQuakeList.md) | `0x3a947ac1` |
| `.cqr` | [`rCraftQuality`](resource-classes/game-data-tables/rCraftQuality.md) | `0x5cb51b78` |
| `.crs` | [`rChildRegionStatusParam`](resource-classes/game-data-tables/rChildRegionStatusParam.md) | `0x4083fa81` |
| `.csd` | [`rAcquirement-rCustomSkillData`](resource-classes/gui-and-text/rAcquirement-rCustomSkillData.md) | `0x4ee7b155` |
| `.csl` | [`rCustimShlLimit`](resource-classes/game-data-tables/rCustimShlLimit.md) | `0x65b7b85b` |
| `.ctc` | [`rCnsTinyChain`](resource-classes/animation-and-motion/rCnsTinyChain.md) | `0x535d969f` |
| `.cuex` | [`rCraftUpGradeExp`](resource-classes/game-data-tables/rCraftUpGradeExp.md) | `0x5495ecfb` |
| `.damage_save` | [`rDamageSaveEmLvParam`](resource-classes/game-data-tables/rDamageSaveEmLvParam.md) | `0x7a201f35` |
| `.damage_spAdj` | [`rDamageSpecialAdj`](resource-classes/game-data-tables/rDamageSpecialAdj.md) | `0x353bb82b` |
| `.dgm` | [`rGUIDogmaOrb`](resource-classes/gui-and-text/rGUIDogmaOrb.md) | `0x7cb7ef59` |
| `.dja` | [`rDmJobAdjParam`](resource-classes/game-data-tables/rDmJobAdjParam.md) | `0x18aaf296` |
| `.dja_pawn` | [`rDmJobPawnAdjParam`](resource-classes/game-data-tables/rDmJobPawnAdjParam.md) | `0x6ea2e537` |
| `.dme` | [`rDDOModelMontageEm`](resource-classes/model-and-mesh/rDDOModelMontageEm.md) | `0x1f789eec` |
| `.dmi` | [`rDungeonMarker`](resource-classes/stage-and-map/rDungeonMarker.md) | `0x25169b11` |
| `.dmt` | [`rDDOModelMontage`](resource-classes/model-and-mesh/rDDOModelMontage.md) | `0x2de19f3e` |
| `.dtt` | [`rEmDmgTimerTbl`](resource-classes/game-data-tables/rEmDmgTimerTbl.md) | `0x5a266dd0` |
| `.dvw` | [`rDmVecWeightParam`](resource-classes/game-data-tables/rDmVecWeightParam.md) | `0x1668faf1` |
| `.dwm` | [`rDeformWeightMap`](resource-classes/model-and-mesh/rDeformWeightMap.md) | `0x69a5c538` |
| `.e2d` | [`rEffect2D`](resource-classes/effect/rEffect2D.md) | `0x276de8b7` |
| `.ean` | [`rEffectAnim`](resource-classes/effect/rEffectAnim.md) | `0x4e397417` |
| `.ebi_sv` | [`rEmBaseInfoSv`](resource-classes/game-data-tables/rEmBaseInfoSv.md) | `0x48c6b0f2` |
| `.ebs` | [`rEnemyBloodStain`](resource-classes/game-data-tables/rEnemyBloodStain.md) | `0x5e708c5e` |
| `.ect` | [`rEmblemColorTable`](resource-classes/gui-and-text/rEmblemColorTable.md) | `0x05092448` |
| `.edt` | [`rCharacterEdit`](resource-classes/game-data-other/rCharacterEdit.md) | `0x3e894fe7` |
| `.edt_color_def` | [`rCharacterEditColorDef`](resource-classes/game-data-tables/rCharacterEditColorDef.md) | `0x19581ab6` |
| `.edt_mod_pal` | [`rCharacterEditModelPalette`](resource-classes/game-data-tables/rCharacterEditModelPalette.md) | `0x52637ee3` |
| `.edt_muscle` | [`rCharacterEditMuscle`](resource-classes/game-data-tables/rCharacterEditMuscle.md) | `0x4b0c7373` |
| `.edt_pset_pal` | [`rCharacterEditPresetPalette`](resource-classes/game-data-tables/rCharacterEditPresetPalette.md) | `0x5b5257e6` |
| `.edt_tex_pal` | [`rCharacterEditTexturePalette`](resource-classes/game-data-tables/rCharacterEditTexturePalette.md) | `0x02c13f1d` |
| `.edt_voice_pal` | [`rCharacterEditVoicePalette`](resource-classes/game-data-tables/rCharacterEditVoicePalette.md) | `0x3642de00` |
| `.edv` | [`rEmDamageDirInfo`](resource-classes/game-data-tables/rEmDamageDirInfo.md) | `0x1424c8ef` |
| `.eef` | [`rEmEffectTable`](resource-classes/effect/rEmEffectTable.md) | `0x24a96715` |
| `.efl` | [`rEffectList`](resource-classes/effect/rEffectList.md) | `0x6d5ae854` |
| `.efs` | [`rEffectStrip`](resource-classes/effect/rEffectStrip.md) | `0x02833703` |
| `.ele` | [`rEnemyLocalEst`](resource-classes/game-data-tables/rEnemyLocalEst.md) | `0x603bfc6d` |
| `.eli` | [`rVfxLightInfluence`](resource-classes/effect/rVfxLightInfluence.md) | `0x1da085fe` |
| `.em_scr_adj` | [`rEmScrAdjust`](resource-classes/game-data-tables/rEmScrAdjust.md) | `0x5c7c2df7` |
| `.ema` | [`rEnemyMaterialTable`](resource-classes/game-data-tables/rEnemyMaterialTable.md) | `0x7e85b428` |
| `.emg` | [`rEnemyGroup`](resource-classes/game-data-tables/rEnemyGroup.md) | `0x6a6070dc` |
| `.eoc` | [`rOcdElectricParam`](resource-classes/game-data-tables/rOcdElectricParam.md) | `0x06fabcc0` |
| `.epi` | [`rEquipPartsInfo`](resource-classes/game-data-other/rEquipPartsInfo.md) | `0x346dc495` |
| `.epp` | [`rEquipPresetPalette`](resource-classes/game-data-tables/rEquipPresetPalette.md) | `0x39283cc0` |
| `.epv` | [`rEffectProvider`](resource-classes/effect/rEffectProvider.md) | `0x12191ba1` |
| `.equip_preset` | [`rEquipPreset`](resource-classes/game-data-tables/rEquipPreset.md) | `0x7106d076` |
| `.equr` | [`rSoundEQ`](resource-classes/sound/rSoundEQ.md) | `0x2b40ae8f` |
| `.era` | [`rEnemyReactResEx`](resource-classes/game-data-tables/rEnemyReactResEx.md) | `0x0303719b` |
| `erb` | [`rRegionBreakInfo`](resource-classes/game-data-tables/rRegionBreakInfo.md) *(more)* | none given |
| `.ero_addTime` | [`rErosionShakeConvert`](resource-classes/game-data-tables/rErosionShakeConvert.md) | `0x2a4169e6` |
| `.eroSmall_info` | [`rErosionSmallInfoRes`](resource-classes/game-data-tables/rErosionSmallInfoRes.md) | `0x68b68e59` |
| `.eroSuper_info` | [`rErosionSuperInfoRes`](resource-classes/game-data-tables/rErosionSuperInfoRes.md) | `0x717dd443` |
| `.esa` | [`rEmStatusAdj`](resource-classes/game-data-tables/rEmStatusAdj.md) | `0x04fc5716` |
| `.esh` | [`rEnemyLocalShelTable`](resource-classes/game-data-tables/rEnemyLocalShelTable.md) | `0x670d0cda` |
| `.esl` | [`rEmScaleTable`](resource-classes/game-data-tables/rEmScaleTable.md) | `0x57caa445` |
| `.esn` | [`rEmSoundTable`](resource-classes/sound/rEmSoundTable.md) | `0x15ccaa0c` |
| `.esp` | [`rEditStageParam`](resource-classes/stage-and-map/rEditStageParam.md) | `0x20ba8e3c` |
| `.est` | [`rEnemyStatusChange`](resource-classes/game-data-tables/rEnemyStatusChange.md) | `0x4af114b6` |
| `.evl` | [`rEvaluationTable`](resource-classes/game-data-tables/rEvaluationTable.md) | `0x331f8048` |
| `.evp` | [`rEventParam`](resource-classes/event-and-camera/rEventParam.md) | `0x3934a1ba` |
| `.ewk` | [`rEmWorkRateTable`](resource-classes/game-data-tables/rEmWorkRateTable.md) | `0x599e3aea` |
| `.ewp` | [`rEmWarpParam`](resource-classes/game-data-tables/rEmWarpParam.md) | `0x16e3f85f` |
| `.exp` | [`rPlayerExpTable`](resource-classes/game-data-tables/rPlayerExpTable.md) | `0x2ea55f30` |
| `.f2p` | [`rFreeF32Tbl`](resource-classes/ai-and-fsm/rFreeF32Tbl.md) | `0x239a4d3f` |
| `.faa` | [`rFieldAreaAdjoinList`](resource-classes/stage-and-map/rFieldAreaAdjoinList.md) | `0x4c801568` |
| `.fal` | [`rFieldAreaList`](resource-classes/stage-and-map/rFieldAreaList.md) | `0x4114ac4c` |
| `.fat_adjust` | [`rFatAdjust`](resource-classes/game-data-tables/rFatAdjust.md) | `0x3a4ac634` |
| `.fbik_human2` | [`rFullbodyIKHuman2`](resource-classes/animation-and-motion/rFullbodyIKHuman2.md) | `0x6e931118` |
| `.fedt_jntpreset` | [`rFacialEditJointPreset`](resource-classes/animation-and-motion/rFacialEditJointPreset.md) | `0x06b6711a` |
| `.fmd` | [`rFieldMapData`](resource-classes/stage-and-map/rFieldMapData.md) | `0x34ff7212` |
| `.fmi` | [`rFieldAreaMarkerInfo`](resource-classes/stage-and-map/rFieldAreaMarkerInfo.md) | `0x1aa9cd93` |
| `.fnd` | [`rFurnitureData`](resource-classes/game-data-tables/rFurnitureData.md) | `0x3093161c` |
| `.fng` | [`rFurnitureGroup`](resource-classes/game-data-tables/rFurnitureGroup.md) | `0x7f65a700` |
| `.fni` | [`rFurnitureItem`](resource-classes/game-data-tables/rFurnitureItem.md) | `0x027bc061` |
| `.fnl` | [`rFurnitureLayout`](resource-classes/game-data-tables/rFurnitureLayout.md) | `0x032417b3` |
| `.fsm` | [`rAIFSM`](resource-classes/ai-and-fsm/rAIFSM.md) | `0x66b45610` |
| `.gat` | [`rGatheringItem`](resource-classes/game-data-tables/rGatheringItem.md) | `0x3ba9e8ca` |
| `.gfd` | [`rGUIFont`](resource-classes/gui-and-text/rGUIFont.md) | `0x2d462600` |
| `.gii` | [`rGUIIconInfo`](resource-classes/gui-and-text/rGUIIconInfo.md) | `0x07f768af` |
| `.gmd` | [`rGUIMessage`](resource-classes/gui-and-text/rGUIMessage.md) | `0x242bb29a` |
| `.gmp` | [`rGUIMapSetting`](resource-classes/stage-and-map/rGUIMapSetting.md) | `0x2dcfba48` |
| `.gpl` | [`rLayoutGroupParamList`](resource-classes/stage-and-map/rLayoutGroupParamList.md) | `0x2a37242d` |
| `.grs` | [`rGrass`](resource-classes/stage-and-map/rGrass.md) | `0x2739b57c` |
| `.grw` | [`rGrassWind`](resource-classes/effect/rGrassWind.md) | `0x0437bcf2` |
| `.gui` | [`rGUI`](resource-classes/gui-and-text/rGUI.md) | `0x22948394` |
| `.head_ctrl` | [`rHeadCtrl`](resource-classes/animation-and-motion/rHeadCtrl.md) | `0x481bb632` |
| `.hmcs` | [`rHumanEnemyCustomSkill`](resource-classes/game-data-tables/rHumanEnemyCustomSkill.md) | `0x6c98b385` |
| `.hmeparam` | [`rHumanEnemyParam`](resource-classes/game-data-tables/rHumanEnemyParam.md) | `0x49da82ca` |
| `.hmeq` | [`rHumanEnemyEquip`](resource-classes/game-data-tables/rHumanEnemyEquip.md) | `0x1f533df3` |
| `.hmpre` | [`rHumanEnemyPreset`](resource-classes/game-data-tables/rHumanEnemyPreset.md) | `0x11e53b6b` |
| `.ik` | [`rCnsIK`](resource-classes/animation-and-motion/rCnsIK.md) | `0x5a7fea62` |
| `.ikctrl` | [`rIKCtrl`](resource-classes/animation-and-motion/rIKCtrl.md) | `0x1d44d227` |
| `.ipa` | [`rItemList`](resource-classes/game-data-other/rItemList.md) | `0x157388d3` |
| `.ir_adj` | [`rOcdIrAdj`](resource-classes/game-data-tables/rOcdIrAdj.md) | `0x575e584a` |
| `.ir_adj_pl` | [`rOcdIrAdjPL`](resource-classes/game-data-tables/rOcdIrAdjPL.md) | `0x2af779f8` |
| `.jex2` | [`rJointEx2`](resource-classes/animation-and-motion/rJointEx2.md) | `0x36c4af0b` |
| `.jlt2` | [`rJobLevelUpTbl2`](resource-classes/game-data-tables/rJobLevelUpTbl2.md) | `0x6f98baa5` |
| `.jmc` | [`rJobMasterCtrl`](resource-classes/game-data-tables/rJobMasterCtrl.md) *(more)* | `0x32328d7f` |
| `.jmp` | [`rJumpParamTbl`](resource-classes/game-data-tables/rJumpParamTbl.md) | `0x00d156c3` |
| `.jnt_info` | [`rJointInfo`](resource-classes/animation-and-motion/rJointInfo.md) | `0x46c399c4` |
| `.jnt_order` | [`rJointOrder`](resource-classes/animation-and-motion/rJointOrder.md) | `0x4e20f443` |
| `.jobbase` | [`rJobBaseParam`](resource-classes/game-data-tables/rJobBaseParam.md) | `0x2ccce2fb` |
| `.jtq` | [`rJobTutorialQuestList`](resource-classes/game-data-other/rJobTutorialQuestList.md) | `0x39c5f515` |
| `.kcp` | [`rKeyCustomParam`](resource-classes/game-data-tables/rKeyCustomParam.md) | `0x763b5c41` |
| `.kctt` | [`rKeyConfigTextTable`](resource-classes/gui-and-text/rKeyConfigTextTable.md) | `0x48dd2e14` |
| `.lai` | [`rLandInfo`](resource-classes/stage-and-map/rLandInfo.md) | `0x00e36e23` |
| `.lcd` | [`rLocationData`](resource-classes/stage-and-map/rLocationData.md) | `0x68bfa317` |
| `.lcm` | [`rCameraList`](resource-classes/event-and-camera/rCameraList.md) | `0x39c52040` |
| `.lcp` | [`rLargeCameraParam`](resource-classes/event-and-camera/rLargeCameraParam.md) | `0x639f3ad8` |
| `.ldp` | [`rLoadingParam`](resource-classes/gui-and-text/rLoadingParam.md) | `0x41094081` |
| `.leg_ctrl` | [`rLegCtrl`](resource-classes/animation-and-motion/rLegCtrl.md) | `0x077c9d9a` |
| `.lmt` | [`rMotionList`](resource-classes/animation-and-motion/rMotionList.md) | `0x76820d81` |
| `.lop` | [`rLayoutPreset`](resource-classes/stage-and-map/rLayoutPreset.md) | `0x61300877` |
| `.lot` | [`rLayout`](resource-classes/stage-and-map/rLayout.md) | `0x15302ef4` |
| `.lrc` | [`rLanguageResIDConverter`](resource-classes/archive-and-container/rLanguageResIDConverter.md) | `0x7fd7959f` |
| `.lup` | [`rEmLvUpParam`](resource-classes/game-data-tables/rEmLvUpParam.md) | `0x44121bd3` |
| `.mcw` | [`rMagicCommandWord`](resource-classes/game-data-tables/rMagicCommandWord.md) | `0x5d5d3fb6` |
| `.mgcc` | [`rMagicCommandList`](resource-classes/game-data-other/rMagicCommandList.md) | `0x5a64b2bf` |
| `.mod` | [`rModel`](resource-classes/model-and-mesh/rModel.md) | `0x58a15856` |
| `.mot_filter` | [`rMotionFilter`](resource-classes/animation-and-motion/rMotionFilter.md) | `0x5349c868` |
| `.motparam` | [`rMotionParam`](resource-classes/animation-and-motion/rMotionParam.md) | `0x7f99f211` |
| `.mra` | [`rMyRoomActParam`](resource-classes/game-data-tables/rMyRoomActParam.md) | `0x3fbb86cc` |
| `.mrl` | [`rMaterial`](resource-classes/texture-and-material/rMaterial.md) | `0x2749c8a8` |
| `.msd` | [`rMapSpotData`](resource-classes/stage-and-map/rMapSpotData.md) | `0x71b58247` |
| `.mser` | [`rSoundMotionSe`](resource-classes/sound/rSoundMotionSe.md) | `0x4ca26828` |
| `.msl` | [`rMapSpotStageList`](resource-classes/stage-and-map/rMapSpotStageList.md) | `0x531bbe21` |
| `.mss` | [`rMsgSet`](resource-classes/gui-and-text/rMsgSet.md) | `0x133917ba` |
| `.nav` | [`rNavigationMesh`](resource-classes/stage-and-map/rNavigationMesh.md) | `0x4ef19843` |
| `.nci` | [`rNpcConstItem`](resource-classes/game-data-tables/rNpcConstItem.md) | `0x1d572fed` |
| `.ncs` | [`rNpcCustomSkill`](resource-classes/game-data-tables/rNpcCustomSkill.md) | `0x4758ba86` |
| `.ndp` | [`rNamedParam`](resource-classes/game-data-tables/rNamedParam.md) | `0x5b413821` |
| `.ned` | [`rNpcEditData`](resource-classes/game-data-other/rNpcEditData.md) | `0x4a6a1348` |
| `.nem` | [`rNPCEmoMyRoom`](resource-classes/animation-and-motion/rNPCEmoMyRoom.md) | `0x68ba0040` |
| `.nll` | [`rNpcLedgerList`](resource-classes/game-data-other/rNpcLedgerList.md) | `0x19054795` |
| `.nmm` | [`rNPCMotMyRoom`](resource-classes/animation-and-motion/rNPCMotMyRoom.md) | `0x749e6d11` |
| `.nmp` | [`rNpcMeetingPlace`](resource-classes/game-data-tables/rNpcMeetingPlace.md) | `0x52b0ad9a` |
| `.nms` | [`rNPCMotionSet`](resource-classes/animation-and-motion/rNPCMotionSet.md) | `0x0e0b53b4` |
| `.nsd` | [`rAcquirement-rNormalSkillData`](resource-classes/gui-and-text/rAcquirement-rNormalSkillData.md) | `0x77ff6b7e` |
| `.nsp` | [`rNpcIsNoSetPS3`](resource-classes/game-data-tables/rNpcIsNoSetPS3.md) | `0x1855d631` |
| `.occ` | [`rOccluder`](resource-classes/stage-and-map/rOccluder.md) | `0x6a5cdd23` |
| `.oce` | [`rOccluderEx`](resource-classes/stage-and-map/rOccluderEx.md) | `0x151b711a` |
| `.oIp` | [`rOcdImmuneParamRes`](resource-classes/game-data-tables/rOcdImmuneParamRes.md) | `0x3c987d87` |
| `.olp` | [`rOutlineParamList`](resource-classes/game-data-other/rOutlineParamList.md) | `0x069a1911` |
| `.omk` | [`rOmKey`](resource-classes/game-data-other/rOmKey.md) | `0x56a4268b` |
| `.omp` | [`rOmParam`](resource-classes/game-data-tables/rOmParam.md) | `0x51980bff` |
| `.opp` | [`rOcdPriorityParam`](resource-classes/game-data-tables/rOcdPriorityParam.md) | `0x2c526da6` |
| `.osp` | [`rOcdStatusParamRes`](resource-classes/game-data-tables/rOcdStatusParamRes.md) | `0x7f9fe4e7` |
| `.paa` | [`rPawnAIAction`](resource-classes/ai-and-fsm/rPawnAIAction.md) | `0x42307d4f` |
| `.pam` | [`rAIPawnAutoMotionTbl`](resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md) | `0x31a95c86` |
| `.pao` | [`rAIPawnOrder`](resource-classes/ai-and-fsm/rAIPawnOrder.md) | `0x3edae6e3` |
| `.pas` | [`rAIPawnActNoSwitch`](resource-classes/ai-and-fsm/rAIPawnActNoSwitch.md) | `0x7c253e96` |
| `.paw` | [`rAIPawnAutoWordTbl`](resource-classes/ai-and-fsm/rAIPawnAutoWordTbl.md) | `0x17cc6507` |
| `.peg` | [`rEmoteGroup`](resource-classes/animation-and-motion/rEmoteGroup.md) | `0x447f4b2c` |
| `.pen` | [`rkThinkData`](resource-classes/ai-and-fsm/rkThinkData.md) | `0x593653d3` |
| `.pep` | [`rAIPawnEmParam`](resource-classes/ai-and-fsm/rAIPawnEmParam.md) | `0x7eec78aa` |
| `.pho` | [`rGUIPhotoFrame`](resource-classes/gui-and-text/rGUIPhotoFrame.md) *(more)* | `0x689cd6d5` |
| `.phs` | [`rPrologueHmStatus`](resource-classes/game-data-tables/rPrologueHmStatus.md) | `0x56d164d4` |
| `.plt` | [`rPlantTree`](resource-classes/stage-and-map/rPlantTree.md) | `0x3efa7724` |
| `.ppr` | [`rPartnerReactParam`](resource-classes/game-data-tables/rPartnerReactParam.md) | `0x0875d1c5` |
| `.ppt` | [`rPartnerPawnTalk`](resource-classes/game-data-other/rPartnerPawnTalk.md) | `0x1484a7fb` |
| `.pqt` | [`rPawnQuestTalk`](resource-classes/game-data-other/rPawnQuestTalk.md) | `0x40aea00f` |
| `.prs` | [`rParentRegionStatusParam`](resource-classes/game-data-tables/rParentRegionStatusParam.md) | `0x25f75acf` |
| `.psi` | [`rPlPartsInfo`](resource-classes/game-data-other/rPlPartsInfo.md) | `0x0ee4abcd` |
| `.ptc` | [`rPartsCtrlTable`](resource-classes/animation-and-motion/rPartsCtrlTable.md) | `0x5362a636` |
| `.ptk` | [`rPriorityThink`](resource-classes/ai-and-fsm/rPriorityThink.md) | `0x1f296ec9` |
| `.push_rate` | [`rPushRate`](resource-classes/collision-and-physics/rPushRate.md) | `0x56bb00b0` |
| `.qhd` | [`rQuestHistoryData`](resource-classes/gui-and-text/rQuestHistoryData.md) | `0x3e6000f2` |
| `.qmi` | [`rQuestMarkerInfo`](resource-classes/game-data-other/rQuestMarkerInfo.md) | `0x4a93202c` |
| `.qsq` | [`rQuestSequenceList`](resource-classes/game-data-tables/rQuestSequenceList.md) | `0x317ba376` |
| `.qst` | [`rQuestList`](resource-classes/game-data-other/rQuestList.md) | `0x7284daf5` |
| `.qtd` | [`rQuestTextData`](resource-classes/gui-and-text/rQuestTextData.md) | `0x1346ab64` |
| `.rac` | [`rReaction`](resource-classes/game-data-tables/rReaction.md) | `0x7f20baca` |
| `.rag` | [`rRageTable`](resource-classes/game-data-tables/rRageTable.md) | `0x49ceb024` |
| `.rbd` | [`rRigidBody`](resource-classes/collision-and-physics/rRigidBody.md) | `0x2a4f96a8` |
| `.reg_ersion` | [`rErosionRegion`](resource-classes/game-data-tables/rErosionRegion.md) | `0x084a77d5` |
| `.reg_info` | [`rErosionInfoRes`](resource-classes/game-data-tables/rErosionInfoRes.md) | `0x67efad39` |
| `.repgmdlist` | [`rReplaceWardGmdList`](resource-classes/gui-and-text/rReplaceWardGmdList.md) | `0x0c151dd8` |
| `.revr` | [`rSoundReverb`](resource-classes/sound/rSoundReverb.md) | `0x232e228c` |
| `.rsl` | [`rChildRegionStatusParamList`](resource-classes/game-data-tables/rChildRegionStatusParamList.md) | `0x4e7a257a` |
| `.rtex` | [`rRenderTargetTexture`](resource-classes/texture-and-material/rRenderTargetTexture.md) | `0x7808ea10` |
| `.rwr` | [`rRoomWearParam`](resource-classes/game-data-tables/rRoomWearParam.md) | `0x376aa0c6` |
| `.sal` | [`rStageAdjoinList`](resource-classes/stage-and-map/rStageAdjoinList.md) | `0x09ec0f2e` |
| `.sar` | [`rSoundAreaInfo`](resource-classes/sound/rSoundAreaInfo.md) | `0x2243c1dc` |
| `.sbb` | [`rSoundBossBgm`](resource-classes/sound/rSoundBossBgm.md) | `0x75e5d582` |
| `.sbc` | [`rCollision`](resource-classes/collision-and-physics/rCollision.md) | `0x51fc779f` |
| `.sbkr` | [`rSoundBank`](resource-classes/sound/rSoundBank.md) | `0x15d782fb` |
| `.sbv` | [`rShrinkBlowValue`](resource-classes/game-data-tables/rShrinkBlowValue.md) | `0x2979ff46` |
| `.sca` | [`rStageCustom`](resource-classes/stage-and-map/rStageCustom.md) | `0x59f75535` |
| `.scc` | [`rStageConnect`](resource-classes/stage-and-map/rStageConnect.md) | `0x170feb3e` |
| `.sce` | [`rScenario`](resource-classes/event-and-camera/rScenario.md) | `0x65b275e5` |
| `.sck` | [`rStatusCheck`](resource-classes/game-data-tables/rStatusCheck.md) | `0x392c4658` |
| `.scl_change` | [`rErosionRegionScaleChange`](resource-classes/game-data-tables/rErosionRegionScaleChange.md) | `0x4aa35586` |
| `.scp` | [`rStageCustomParts`](resource-classes/stage-and-map/rStageCustomParts.md) | `0x204334c9` |
| `.scpx` | [`rStageCustomPartsEx`](resource-classes/stage-and-map/rStageCustomPartsEx.md) | `0x685cfabf` |
| `.scsr` | [`rSoundCurveSet`](resource-classes/sound/rSoundCurveSet.md) | `0x0ecd7df4` |
| `.sdl` | [`rScheduler`](resource-classes/event-and-camera/rScheduler.md) | `0x4c0db839` |
| `.sdsr` | [`rSoundDirectionalSet`](resource-classes/sound/rSoundDirectionalSet.md) | `0x0315e81f` |
| `.sdt` | [`rStaminaDecTbl`](resource-classes/game-data-other/rStaminaDecTbl.md) | `0x0f985e6b` |
| `.sg_tbl` | [`rStatusGainTable`](resource-classes/game-data-tables/rStatusGainTable.md) | `0x3a2f1717` |
| `.shake_ctrl` | [`rShakeCtrl`](resource-classes/animation-and-motion/rShakeCtrl.md) | `0x3b6c453c` |
| `.shi` | [`rSoundHitInfo`](resource-classes/sound/rSoundHitInfo.md) | `0x6c3842ed` |
| `.shl` | [`rShlParamList`](resource-classes/game-data-other/rShlParamList.md) | `0x325aaca5` |
| `.sja` | [`rStageJoint`](resource-classes/stage-and-map/rStageJoint.md) | `0x5d25e20a` |
| `.sky` | [`rSky`](resource-classes/stage-and-map/rSky.md) | `0x5ea7a3e9` |
| `.slm` | [`rShlLimit`](resource-classes/game-data-tables/rShlLimit.md) | `0x231009fd` |
| `.slt` | [`rStageList`](resource-classes/stage-and-map/rStageList.md) | `0x21502841` |
| `.smc` | [`rSituationMsgCtrl`](resource-classes/gui-and-text/rSituationMsgCtrl.md) | `0x11349ea6` |
| `.smp` | [`rStageMap`](resource-classes/stage-and-map/rStageMap.md) | `0x34ce45c5` |
| `.sms` | [`rSoundSubMixerSet`](resource-classes/sound/rSoundSubMixerSet.md) | `0x39a0d1d6` |
| `.smxr` | [`rSoundSubMixer`](resource-classes/sound/rSoundSubMixer.md) | `0x30fc745f` |
| `.sn2` | [`rAISensor`](resource-classes/ai-and-fsm/rAISensor.md) | `0x79ef41fe` |
| `.sot` | [`rSoundOptData`](resource-classes/sound/rSoundOptData.md) | `0x6b3ced04` |
| `.spg_tbl` | [`rShopGoods`](resource-classes/game-data-tables/rShopGoods.md) | `0x52445468` |
| `.spl` | [`rSndPitchLimit`](resource-classes/sound/rSndPitchLimit.md) | `0x77293528` |
| `.spo` | [`rSoundParamOfs`](resource-classes/sound/rSoundParamOfs.md) | `0x58690ce8` |
| `.sri` | [`rShotReqInfo`](resource-classes/game-data-tables/rShotReqInfo.md) | `0x26c9e638` |
| `.sri2` | [`rShotReqInfo2`](resource-classes/game-data-tables/rShotReqInfo2.md) | `0x607320f8` |
| `.srqr` | [`rSoundRequest`](resource-classes/sound/rSoundRequest.md) | `0x1bcc4966` |
| `.ssqr` | [`rSoundSequenceSe`](resource-classes/sound/rSoundSequenceSe.md) | `0x271d08fe` |
| `.sta` | [`rStartPosArea`](resource-classes/stage-and-map/rStartPosArea.md) | `0x55b04125` |
| `.stc` | [`rStarCatalog`](resource-classes/stage-and-map/rStarCatalog.md) | `0x3e356f93` |
| `.sti` | [`rStageInfo`](resource-classes/stage-and-map/rStageInfo.md) | `0x2e11e10e` |
| `.stp` | [`rStartPos`](resource-classes/stage-and-map/rStartPos.md) | `0x671f21da` |
| `.stqr` | [`rSoundStreamRequest`](resource-classes/sound/rSoundStreamRequest.md) | `0x167dbbff` |
| `.sts` | [`rStageToSpot`](resource-classes/stage-and-map/rStageToSpot.md) | `0x2e244717` |
| `.swm` | [`rSwingModel`](resource-classes/model-and-mesh/rSwingModel.md) | `0x257d2f7c` |
| `.tcm` | [`rTbl2ChatMacro`](resource-classes/gui-and-text/rTbl2ChatMacro.md) | `0x6ed89a4a` |
| `.tco` | [`rTargetCursorOffset`](resource-classes/gui-and-text/rTargetCursorOffset.md) | `0x5fc0f1e5` |
| `.tde` | [`rTexDetailEdit`](resource-classes/texture-and-material/rTexDetailEdit.md) | `0x6f62d575` |
| `.tdm` | [`rTutorialDialogMessage`](resource-classes/gui-and-text/rTutorialDialogMessage.md) | `0x7d8f00bd` |
| `.tex` | [`rTexture`](resource-classes/texture-and-material/rTexture.md) | `0x241f5deb` |
| `.tlt` | [`rTutorialList`](resource-classes/game-data-other/rTutorialList.md) | `0x4cdcd5b5` |
| `.tmc` | [`rTblMenuComm`](resource-classes/gui-and-text/rTblMenuComm.md) | `0x2ad9e88a` |
| `.tmo` | [`rTblMenuOption`](resource-classes/gui-and-text/rTblMenuOption.md) | `0x18b8fb84` |
| `.tqg` | [`rTutorialQuestGroup`](resource-classes/game-data-other/rTutorialQuestGroup.md) | `0x03576e7e` |
| `.ujp` | [`rNpcIsUseJobParamEx`](resource-classes/game-data-tables/rNpcIsUseJobParamEx.md) | `0x59c3614e` |
| `.vib` | [`rVibration`](resource-classes/effect/rVibration.md) | `0x358012e8` |
| `.wal` | [`rWarpLocation`](resource-classes/stage-and-map/rWarpLocation.md) | `0x334f284d` |
| `.wallmaria` | [`rEmWeakSafe`](resource-classes/game-data-tables/rEmWeakSafe.md) | `0x527c54a5` |
| `.wcrt` | [`rWepCateResTbl`](resource-classes/game-data-tables/rWepCateResTbl.md) | `0x410aa0f7` |
| `.wep` | [`rWeatherEffectParam`](resource-classes/effect/rWeatherEffectParam.md) | `0x6186627d` |
| `.wp2` | [`rWaypoint2`](resource-classes/ai-and-fsm/rWaypoint2.md) | `0x0ae885c2` |
| `.wpn_ofs` | [`rWeaponOffset`](resource-classes/game-data-tables/rWeaponOffset.md) | `0x30e3be3a` |
| `.wpt` | [`rWaypoint`](resource-classes/ai-and-fsm/rWaypoint.md) | `0x682be5bc` |
| `.wrt` | [`rWeaponResTable`](resource-classes/game-data-tables/rWeaponResTable.md) | `0x1c8557a3` |
| `.wsi` | [`rWeatherStageInfo`](resource-classes/stage-and-map/rWeatherStageInfo.md) | `0x14a7b5c9` |
| `.wta` | [`rWeatherInfoTbl`](resource-classes/stage-and-map/rWeatherInfoTbl.md) | `0x7e7111a3` |
| `.wte` | [`rWeatherParamEfcInfo`](resource-classes/effect/rWeatherParamEfcInfo.md) | `0x418ee289` |
| `.wtf` | [`rWeatherFogInfo`](resource-classes/stage-and-map/rWeatherFogInfo.md) | `0x2fc59f45` |
| `.wtl` | [`rWeatherParamInfoTbl`](resource-classes/stage-and-map/rWeatherParamInfoTbl.md) | `0x735d81fa` |
| `.xsew` | [`rSoundSourceMSADPCM`](resource-classes/sound/rSoundSourceMSADPCM.md) *(more)* | `0x724df879` |
| `.zon` | [`rZone`](resource-classes/stage-and-map/rZone.md) | `0x1b520b68` |
<!-- data-model:generated end -->

## Versions by family

| Family | Where the version is | Checked by |
| --- | --- | --- |
| rTbl2 (160 classes) | `u32` at 0x0 | `rTbl2<T>::loadRoot`: equal to `getDataVersion()` or the load fails ([rTbl2](formats/rtbl2.md)) |
| [XFS](glossary.md#xfs) | `u16` at 0x6, the XFS minor version; `u16` at 0x4 is the serializer's own, 15 | `MtSerializer::deserializeBinary`: equal to the version the class passes, its `DATA_VERSION` ([XFS](formats/xfs.md)) |
| Archive | `u16` at 0x4 | `rArchive::load`: equal to 7 ([Archive](formats/archive.md)) |
| Own layout | mostly `u16` or `u32` at 0x4, after a magic | the class's own `load`; for example `rGUIMessage` 0x10302, `rLayout` 0x75, `rCollision` 2011120600 |

## Where the code and the files disagree

| Class | Code | PC files |
| --- | --- | --- |
| `rStageAdjoinList` | its load accepts version 4 (the `u32` at 0x4) | 8 of 297 files hold 3; the reconstruction's host translates them |
| `rTexture` | `DATA_VERSION = 157`; the header's `version` is the low 16 bits of the `u32` at 0x4, which `getDataVersion()` sets to 0x2000 \| 157 (0x209d) with the sRGB flag and 0xa000 \| 157 without | 0x209d in 62 of 64 (`u32` at 0x4 0x2000209D, the other bits `attr`, `prebias` and `type`) |
| `rGUIMapSetting` | `DATA_VERSION = 4`, but its load compares with 6 | 6 at `u16` 0x4 in 64 of 64 |

## Classes with no version found

For 25 classes the census found no version constant: no `DATA_VERSION`, no `getDataVersion()` literal and no comparison it could attribute to the class's `load`. Most of them are sound and GUI files with a layout of their own, and six read [XFS](glossary.md#xfs). Their class pages, which read each load, give a version for 23 of them: the constant has another name (`VERSION` in `rGUIFont`, `NativeFileVersion` in the sound files), the load passes it as a literal (`rScenario`'s 6), or, for `rLayoutGroupParamList`, the comparison `ver != 64` is in `rLayoutGroupParam`'s code. Only `rAIPawnAutoMotionTbl` and `rMagicCommandList` check none.

| Class | Family | Version, from its class page |
| --- | --- | --- |
| [rAIPawnAutoMotionTbl](resource-classes/ai-and-fsm/rAIPawnAutoMotionTbl.md) | own layout | none checked by the load |
| [rActorLight](resource-classes/game-data-tables/rActorLight.md) | own layout, through `rTable` | `u16` at 0x4 = 1 (`cActorLight::DATA_VERSION`), after the `rTable` magic `TBL\0` |
| [rEffectProvider](resource-classes/effect/rEffectProvider.md) | own layout | `EP_VERSION = 20` (`u32` at 0x4, after the magic `epv\0`) |
| [rGUIFont](resource-classes/gui-and-text/rGUIFont.md) | own layout | 0x10c06 (68,614, `VERSION`): `u32` at 0x4 after the magic `GFD\0` (0x444647) |
| [rGUIIconInfo](resource-classes/gui-and-text/rGUIIconInfo.md) | own layout | 0x10000 (65,536, `VERSION`): `u32` at 0x4 after the magic `GII\0` (0x494947) |
| [rLayoutGroupParamList](resource-classes/stage-and-map/rLayoutGroupParamList.md) | own layout | 64 (`u32` at 0x4, after the magic `gpl\0`) |
| [rMagicCommandList](resource-classes/game-data-other/rMagicCommandList.md) | own layout | none |
| [rOccluderEx](resource-classes/stage-and-map/rOccluderEx.md) | XFS | `DATA_VERSION` 1, as the [XFS](formats/xfs.md) minor version (`u16` at 0x6) |
| [rQuestList](resource-classes/game-data-other/rQuestList.md) | XFS | [XFS](glossary.md#xfs) 15, minor version 117 (`DATA_VERSION`, whose value [DWARF](glossary.md#dwarf) does not give) |
| [rScenario](resource-classes/event-and-camera/rScenario.md) | XFS | 6, the XFS minor version (`u16` at 0x6) |
| [rSoundAttributeSe](resource-classes/sound/rSoundAttributeSe.md) | XFS | 3, the XFS minor version (`u16` at 0x6) |
| [rSoundBank](resource-classes/sound/rSoundBank.md) | own layout | `mVersion` (`u32` at 0x4, after the magic `SBKR`) |
| [rSoundBossBgm](resource-classes/sound/rSoundBossBgm.md) | own layout | `NativeVersion` 1 (`u32` at 0x4, after the magic `SBB\0`) |
| [rSoundCurveSet](resource-classes/sound/rSoundCurveSet.md) | own layout | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `SCSR`) |
| [rSoundDirectionalSet](resource-classes/sound/rSoundDirectionalSet.md) | own layout | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `SDSR`) |
| [rSoundEQ](resource-classes/sound/rSoundEQ.md) | own layout | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `EQUR` (`NativeFileMagic`) |
| [rSoundMotionSe](resource-classes/sound/rSoundMotionSe.md) | XFS | 9, the XFS minor version (`u16` at 0x6) |
| [rSoundRequest](resource-classes/sound/rSoundRequest.md) | own layout | `NativeFileVersion = 3` (`u32` at 0x4, after the magic `SRQR`) |
| [rSoundReverb](resource-classes/sound/rSoundReverb.md) | own layout | `NativeFileVersion = 1`: `HEADER::Version`, a `u8` at 0x4 after the magic `REVR` (`NativeFileMagic`) |
| [rSoundSequenceSe](resource-classes/sound/rSoundSequenceSe.md) | XFS | 1, the XFS minor version (`u16` at 0x6) |
| [rSoundStreamRequest](resource-classes/sound/rSoundStreamRequest.md) | own layout | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `STQR`) |
| [rSoundSubMixer](resource-classes/sound/rSoundSubMixer.md) | own layout | `NativeFileVersion = 1` (`u32` at 0x4, after the magic `SMXR`) |
| [rStarCatalog](resource-classes/stage-and-map/rStarCatalog.md) | own layout | 0 (`u32` at 0x4, after the magic `STAR`) |
| [rWeatherEffectParam](resource-classes/effect/rWeatherEffectParam.md) | own layout | 3 (`u32` at 0x4, after the magic `wep\0`), a constant in the load |
| [rWeatherStageInfo](resource-classes/stage-and-map/rWeatherStageInfo.md) | own layout | `DATA_VERSION` 7 (`u32` at 0x4, after `MAGIC_NUM = 0x5f495357`, `WSI_`) |
