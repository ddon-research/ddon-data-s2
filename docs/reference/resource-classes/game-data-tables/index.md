---
icon: lucide/table
---

# Game data tables

The game's parameter tables, most of them `rTbl2` tables of one record type ([rTbl2](../../formats/rtbl2.md)): damage and level adjustments, crafting, character-editor palettes, enemy levels and scales, jobs, items and many more. It is the largest category.

Five counts describe these tables, and each counts something else:

- **110 roots** of the 291 ([root](../../glossary.md#root)): the 109 classes below and `rAcquirement`, a namespace of four tables with no files of its own, whose pages are under [GUI and text](../gui-and-text/rAcquirement.md), where their files sit;
- **110 rows** below: the 109 roots with a page here and [rRegionBreakInfo](rRegionBreakInfo.md), a table that lives only inside `.prs` files;
- **112 classes** in the [resource graph](../../glossary.md#resource-graph): the 110 roots and two classes that only other files name by type id, `rCraftRecipe` and `rRegionStatusCtrlTable`, which have no page;
- **114 data classes reached from 108** of these classes: the records the tables hold ([Game data tables data classes](../../data-classes/game-data-tables/index.md));
- **160 classes** of the `rTbl2` family ([rTbl2](../../formats/rtbl2.md)), across categories, since a class's category comes from its extension, its type chain and the folders its files sit in, not from its base.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rActorLight](rActorLight.md) | `.ali` | reconstructed | Character point lights per [stage](../../glossary.md#stage) (an `rTable`) |
| [rAdjLimitParam](rAdjLimitParam.md) | `.alp` | reconstructed | Bounds of the damage formula's adjustments |
| [rAdjustParam](rAdjustParam.md) | `.ajp` | reconstructed | Player adjustment factors, one `f32` per record |
| [rAnimalData](rAnimalData.md) | `.aml` | reconstructed | Animal positions and angles in the player's room |
| [rAttackParam](rAttackParam.md) | `.atk` | reconstructed | Per-attack power, reactions, ailments, guard and effects |
| [rBitTable](rBitTable.md) | `.btb` | reconstructed | Per-enemy bit sets keyed by command type |
| [rBlowSaveEmLvParam](rBlowSaveEmLvParam.md) | `.blow_save` | reconstructed | Blow-damage save rate per enemy level |
| [rCalcDamageAtdmAdj](rCalcDamageAtdmAdj.md) | `.cda` | reconstructed | Damage adjustment curve by rate key |
| [rCalcDamageAtdmAdjRate](rCalcDamageAtdmAdjRate.md) | `.cdarate` | reconstructed | Rate keys scaling the damage adjustment |
| [rCalcDamageLvAdj](rCalcDamageLvAdj.md) | `.cdl` | reconstructed | Damage adjustment by level difference |
| [rCatchInfoParam](rCatchInfoParam.md) | `.cip` | reconstructed | Catch and grab behaviour per model |
| [rCaughtDamageRateRefTbl](rCaughtDamageRateRefTbl.md) | `.cdrr` | reconstructed | Index into the caught-damage rates |
| [rCaughtDamageRateTbl](rCaughtDamageRateTbl.md) | `.cdrt` | reconstructed | Damage rates while caught |
| [rCharacterEditColorDef](rCharacterEditColorDef.md) | `.edt_color_def` | reconstructed | Editor colour palettes (hair, make-up, skin) |
| [rCharacterEditModelPalette](rCharacterEditModelPalette.md) | `.edt_mod_pal` | reconstructed | Editor model choices, each naming an [rModel](../model-and-mesh/rModel.md) |
| [rCharacterEditMuscle](rCharacterEditMuscle.md) | `.edt_muscle` | reconstructed | Editor body-shape vectors per sex |
| [rCharacterEditPresetPalette](rCharacterEditPresetPalette.md) | `.edt_pset_pal` | reconstructed | Editor face-part presets |
| [rCharacterEditTexturePalette](rCharacterEditTexturePalette.md) | `.edt_tex_pal` | reconstructed | Editor texture choices, each naming an [rTexture](../texture-and-material/rTexture.md) |
| [rCharacterEditVoicePalette](rCharacterEditVoicePalette.md) | `.edt_voice_pal` | reconstructed | Editor voice choices |
| [rChildRegionStatusParam](rChildRegionStatusParam.md) | `.crs` | reconstructed | Enemy hit regions: tolerances, reactions, core point |
| [rChildRegionStatusParamList](rChildRegionStatusParamList.md) | `.rsl` | reconstructed | Enemy region states, each with a nested region table |
| [rCraftCapPass](rCraftCapPass.md) | `.ccp` | reconstructed | Crafting level caps per recipe |
| [rCraftElementExp](rCraftElementExp.md) | `.cee` | reconstructed | Crafting experience and price per level |
| [rCraftQuality](rCraftQuality.md) | `.cqr` | reconstructed | Crafting quality bonuses per item |
| [rCraftSkillCost](rCraftSkillCost.md) | `.ckc` | reconstructed | Crafting skill cost rates |
| [rCraftSkillSpd](rCraftSkillSpd.md) | `.cks` | reconstructed | Crafting skill speed rates |
| [rCraftUpGradeExp](rCraftUpGradeExp.md) | `.cuex` | reconstructed | Experience per upgrade level |
| [rCustimShlLimit](rCustimShlLimit.md) | `.csl` | reconstructed | Custom limits on live shells |
| [rDamageSaveEmLvParam](rDamageSaveEmLvParam.md) | `.damage_save` | reconstructed | Damage-save parameters per enemy level |
| [rDamageSpecialAdj](rDamageSpecialAdj.md) | `.damage_spAdj` | reconstructed | Special damage rates for enemies |
| [rDmJobAdjParam](rDmJobAdjParam.md) | `.dja` | reconstructed | Damage adjustments per player job |
| [rDmJobPawnAdjParam](rDmJobPawnAdjParam.md) | `.dja_pawn` | reconstructed | Damage adjustments per [pawn](../../glossary.md#pawn) job |
| [rDmLvPawnAdjParam](rDmLvPawnAdjParam.md) | `.cdl_pawn` | reconstructed | Pawn damage adjustment per level |
| [rDmVecWeightParam](rDmVecWeightParam.md) | `.dvw` | reconstructed | Knock-back weight classes |
| [rEmBaseInfoSv](rEmBaseInfoSv.md) | `.ebi_sv` | reconstructed | Enemy id to enemy category |
| [rEmDamageDirInfo](rEmDamageDirInfo.md) | `.edv` | reconstructed | Damage-reaction direction rules per enemy category |
| [rEmDmgTimerTbl](rEmDmgTimerTbl.md) | `.dtt` | reconstructed | Per-enemy damage timers |
| [rEmLvUpParam](rEmLvUpParam.md) | `.lup` | reconstructed | Enemy stat growth per level |
| [rEmScaleTable](rEmScaleTable.md) | `.esl` | reconstructed | Per-enemy bone scales over time |
| [rEmScrAdjust](rEmScrAdjust.md) | `.em_scr_adj` | reconstructed | Enemy terrain-collision sizes |
| [rEmStatusAdj](rEmStatusAdj.md) | `.esa` | reconstructed | Enemy attack multipliers in a raised state |
| [rEmWarpParam](rEmWarpParam.md) | `.ewp` | reconstructed | Warp distances of a teleporting enemy |
| [rEmWeakSafe](rEmWeakSafe.md) | `.wallmaria` | reconstructed | Protected weak-point spheres per enemy |
| [rEmWorkRateTable](rEmWorkRateTable.md) | `.ewk` | reconstructed | Enemy work rates per status |
| [rEnemyBloodStain](rEnemyBloodStain.md) | `.ebs` | reconstructed | Blood-stain levels by HP rate and body region |
| [rEnemyGroup](rEnemyGroup.md) | `.emg` | reconstructed | The game's enemy groups and their enemy ids |
| [rEnemyLocalEst](rEnemyLocalEst.md) | `.ele` | reconstructed | Enemy local event bits and controls |
| [rEnemyLocalShelTable](rEnemyLocalShelTable.md) | `.esh` | reconstructed | Enemy local shells and their sync flags |
| [rEnemyMaterialTable](rEnemyMaterialTable.md) | `.ema` | reconstructed | Enemy material changes per weak point |
| [rEnemyReactResEx](rEnemyReactResEx.md) | `.era` | reconstructed | One enemy reaction rule: conditions, counts, result |
| [rEnemyStatusChange](rEnemyStatusChange.md) | `.est` | reconstructed | Enemy status changes as grouped steps |
| [rEquipPreset](rEquipPreset.md) | `.equip_preset` | reconstructed | Item ids of an equipment preset |
| [rEquipPresetPalette](rEquipPresetPalette.md) | `.epp` | reconstructed | The editor's palette of equipment presets |
| [rErosionInfoRes](rErosionInfoRes.md) | `.reg_info` | reconstructed | Erosion regeneration and cancel timers |
| [rErosionRegion](rErosionRegion.md) | `.reg_ersion` | reconstructed | Erosion regions: joints and break and regrow shells |
| [rErosionRegionScaleChange](rErosionRegionScaleChange.md) | `.scl_change` | reconstructed | Erosion region scale changes over frames |
| [rErosionShakeConvert](rErosionShakeConvert.md) | `.ero_addTime` | reconstructed | Key-shake rate to added core time |
| [rErosionSmallInfoRes](rErosionSmallInfoRes.md) | `.eroSmall_info` | reconstructed | Erosion timers and scales of a small enemy |
| [rErosionSuperInfoRes](rErosionSuperInfoRes.md) | `.eroSuper_info` | reconstructed | Erosion core points of a large enemy |
| [rEvaluationTable](rEvaluationTable.md) | `.evl` | reconstructed | Enemy evaluation categories and their decay |
| [rFatAdjust](rFatAdjust.md) | `.fat_adjust` | reconstructed | Body-fat rotation and translation corrections |
| [rFurnitureData](rFurnitureData.md) | `.fnd` | reconstructed | Furniture positions and angles in the player's room |
| [rFurnitureGroup](rFurnitureGroup.md) | `.fng` | reconstructed | Furniture groups, their cameras and names |
| [rFurnitureItem](rFurnitureItem.md) | `.fni` | reconstructed | Item id to furniture layout slot and object |
| [rFurnitureLayout](rFurnitureLayout.md) | `.fnl` | reconstructed | Furniture slots of the player's room |
| [rGatheringItem](rGatheringItem.md) | `.gat` | reconstructed | Gatherable items and their gathering type |
| [rHumanEnemyCustomSkill](rHumanEnemyCustomSkill.md) | `.hmcs` | reconstructed | Human-enemy custom-skill lists |
| [rHumanEnemyEquip](rHumanEnemyEquip.md) | `.hmeq` | reconstructed | Human-enemy equipment lists |
| [rHumanEnemyParam](rHumanEnemyParam.md) | `.hmeparam` | reconstructed | Human-enemy stats per level |
| [rHumanEnemyPreset](rHumanEnemyPreset.md) | `.hmpre` | reconstructed | Human-enemy presets: skill list, equipment, flags |
| [rJobBaseParam](rJobBaseParam.md) | `.jobbase` | reconstructed | Base stats of the player's jobs |
| [rJobLevelUpTbl2](rJobLevelUpTbl2.md) | `.jlt2` | reconstructed | A job's attack and defence gains per level |
| [rJobMasterCtrl](rJobMasterCtrl.md) | `.jmc` | reconstructed | Job masters: talks, tutorial [quests](../../glossary.md#quest), area |
| [rJumpParamTbl](rJumpParamTbl.md) | `.jmp` | reconstructed | The player's jump speeds and gravity |
| [rKeyCustomParam](rKeyCustomParam.md) | `.kcp` | reconstructed | Key and pad binding presets |
| [rMagicChantParam](rMagicChantParam.md) | `.chant` | reconstructed | How each spell of a magic job is chanted and cast |
| [rMagicCommandWord](rMagicCommandWord.md) | `.mcw` | reconstructed | Command-word sequences of chanted magic |
| [rMyRoomActParam](rMyRoomActParam.md) | `.mra` | reconstructed | NPC actions in the player's room |
| [rNamedParam](rNamedParam.md) | `.ndp` | reconstructed | Stat sheets keyed by id: HP, attack, defence, endurances |
| [rNpcConstItem](rNpcConstItem.md) | `.nci` | reconstructed | NPC tag and offset pairs |
| [rNpcCustomSkill](rNpcCustomSkill.md) | `.ncs` | reconstructed | NPC custom skills and levels per think id |
| [rNpcIsNoSetPS3](rNpcIsNoSetPS3.md) | `.nsp` | reconstructed | NPC placements not set on PS3 |
| [rNpcIsUseJobParamEx](rNpcIsUseJobParamEx.md) | `.ujp` | reconstructed | NPC placements that use the extended job parameters |
| [rNpcMeetingPlace](rNpcMeetingPlace.md) | `.nmp` | reconstructed | Stage and start position where an NPC is met |
| [rOcdElectricParam](rOcdElectricParam.md) | `.eoc` | reconstructed | Per-enemy joints for the electric Ocd state |
| [rOcdImmuneParamRes](rOcdImmuneParamRes.md) | `.oIp` | reconstructed | Per-enemy immunity to each Ocd state |
| [rOcdIrAdj](rOcdIrAdj.md) | `.ir_adj` | reconstructed | Ocd rank per level |
| [rOcdIrAdjPL](rOcdIrAdjPL.md) | `.ir_adj_pl` | reconstructed | Ocd rank per item rank |
| [rOcdPriorityParam](rOcdPriorityParam.md) | `.opp` | reconstructed | Ocd classes, ranks, stacking and which states annihilate which |
| [rOcdStatusParamRes](rOcdStatusParamRes.md) | `.osp` | reconstructed | How each Ocd state behaves: endurance, times, cure |
| [rOmParam](rOmParam.md) | `.omp` | reconstructed | Stage-object catalogue: resources and physics per object |
| [rParentRegionStatusParam](rParentRegionStatusParam.md) | `.prs` | reconstructed | Body parts' HP, reaction gauges and break info |
| [rPartnerReactParam](rPartnerReactParam.md) | `.ppr` | reconstructed | Partner reactions in the player's room |
| [rPlayerExpTable](rPlayerExpTable.md) | `.exp` | reconstructed | Player experience and job points per level |
| [rPrologueHmStatus](rPrologueHmStatus.md) | `.phs` | reconstructed | Prologue character stats and skills per job |
| [rQuestSequenceList](rQuestSequenceList.md) | `.qsq` | reconstructed | Quest order: sequence number to quest id |
| [rRageTable](rRageTable.md) | `.rag` | reconstructed | Enemy rage: HP band and mind status |
| [rReaction](rReaction.md) | `.rac` | reconstructed | Enemy reactions: trigger, conditions, actions |
| [rRegionBreakInfo](rRegionBreakInfo.md) | `erb` | Partial: not a [root](../../glossary.md#root), no files measured | A body region's break joints, inside `.prs` files |
| [rRoomWearParam](rRoomWearParam.md) | `.rwr` | reconstructed | Clothes worn in the player's room |
| [rShlLimit](rShlLimit.md) | `.slm` | reconstructed | Limits on shells alive at once |
| [rShopGoods](rShopGoods.md) | `.spg_tbl` | reconstructed | Shop goods: price, dates, stock |
| [rShotReqInfo](rShotReqInfo.md) | `.sri` | reconstructed | Enemy shot origins: shot, joint, offset |
| [rShotReqInfo2](rShotReqInfo2.md) | `.sri2` | reconstructed | Enemy shot origins, three requests per record |
| [rShrinkBlowValue](rShrinkBlowValue.md) | `.sbv` | reconstructed | Knock-back speeds and gravity per damage type and level |
| [rStatusCheck](rStatusCheck.md) | `.sck` | reconstructed | Per-enemy status checks and results |
| [rStatusGainTable](rStatusGainTable.md) | `.sg_tbl` | reconstructed | Stat gains per dogma spent |
| [rWeaponOffset](rWeaponOffset.md) | `.wpn_ofs` | reconstructed | Weapon attach joints and offsets per pose |
| [rWeaponResTable](rWeaponResTable.md) | `.wrt` | reconstructed | Weapon resources: models, montages, effects, sounds |
| [rWepCateResTbl](rWepCateResTbl.md) | `.wcrt` | reconstructed | Effects and sounds per weapon category |
