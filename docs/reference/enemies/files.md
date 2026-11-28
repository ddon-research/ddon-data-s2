# Enemy files

What the enemy archives hold, measured over every entry of the 374 archives `EM\EM%06X.arc` of the PC build 02030004 (the dump's index `02030004.csv`), and where the enemy feature's other tables are ([Enemies](../../explanation/features/enemies.md#the-resources)). In a path, `<id>` is the archive's own id and `N` a digit; a path with `emNNNNNN` where `<id>` could stand names another enemy's id, which is how a variant reuses its base enemy's files.

## In the enemy archives

| Class | Extensions | Archives | Entries | Most common paths (`<id>` the archive's own id) |
| --- | --- | --- | --- | --- |
| `rMotionList` | .lmt | 374 | 1102 | `obj\em\emNNNNNN\motion\emNNNNNN_dm\emNNNNNN_dm.lmt` (254); `obj\em\emNNNNNN\motion\emNNNNNN_co\emNNNNNN_co.lmt` (244) |
| `rSoundBank` | .sbkr | 374 | 1515 | `sound\se\em\<id>\se\<id>.sbkr` (242); `sound\se\com\lfe\com_lfe.sbkr` (166) |
| `rSoundMotionSe` | .mser | 374 | 374 | `sound\se\em\<id>\<id>.mser` (246); `sound\se\em\emNNNNNN\emNNNNNN.mser` (72) |
| `rSoundRequest` | .srqr | 374 | 1245 | `sound\se\em\<id>\se\<id>.srqr` (246); `sound\se\em\<id>\vo\<id>_vo.srqr` (151) |
| `rSoundSourceMSADPCM` | .xsew | 374 | 27464 | `sound\se\shl\em_share\rock_appear\wave\em_shl_rock_appearN.xsew` (239); `sound\se\em\emNNNNNN\se\wave\emNNNNNN_down.xsew` (235) |
| `rEffectAnim` | .ean | 373 | 5220 | `effect\tex\cm\t_cmNN_NN.ean` (5220) |
| `rEffectList` | .efl | 373 | 10104 | `effect\efl\em\ecm\ecmNNN\l_ecmNNN_NN_NN.efl` (6333); `effect\efl\cm\cmNNN\l_cmNNN_NN.efl` (2954) |
| `rEffectProvider` | .epv | 373 | 632 | `effect\epv\em\emNNNN\p_emNNNN.epv` (321); `effect\epv\em\emNNNN\p_<id>.epv` (174) |
| `rParentRegionStatusParam` | .prs | 373 | 373 | `obj\em\<id>\params\<id>.prs` (219); `obj\em\emNNNNNN\params\emNNNNNN.prs` (85) |
| `rTexture` | .tex | 373 | 17500 | `effect\tex\cm\t_cmNN_NN_BM.tex` (5028); `effect\mod\cm\m_cmNN_NN\m_cmNN_NN_NN_BM.tex` (1828) |
| `rAISensor` | .sn2 | 371 | 371 | `obj\em\emNNNNNN\params\emNNNN.snN` (201); `pw\sensor.snN` (56) |
| `rOcdStatusParamRes` | .osp | 371 | 371 | `obj\em\<id>\params\<id>_status.osp` (162); `obj\em\emNNNNNN\params\emNNNNNN_status.osp` (140) |
| `rkThinkData` | .pen | 370 | 370 | `obj\em\emParams\thinkVerN_NNNNNN.pen` (76); `obj\em\emParams\thinkNNNNNN.pen` (71) |
| `rMotionParam` | .motparam | 364 | 1062 | `obj\em\emNNNNNN\motion\emNNNNNN_dm\emNNNNNN_dm.motparam` (254); `obj\em\emNNNNNN\motion\emNNNNNN_co\emNNNNNN_co.motparam` (253) |
| `rAIPawnEmParam` | .pep | 356 | 356 | `obj\em\<id>\params\<id>.pep` (209); `obj\em\emNNNNNN\params\emNNNNNN.pep` (91) |
| `rMaterial` | .mrl | 329 | 3736 | `effect\mod\cm\m_cmNN_NN\m_cmNN_NN_NN.mrl` (3134); `obj\em\<id>\model\<id>.mrl` (174) |
| `rModel` | .mod | 329 | 3667 | `effect\mod\cm\m_cmNN_NN\m_cmNN_NN_NN.mod` (3134); `effect\mod\cm\m_cmNN_NN\m_cmNN_NN.mod` (157) |
| `rObjCollision` | .col | 321 | 803 | `obj\em\emNNNNNN\collision\emNNNNNN.col` (202); `obj\em\<id>\collision\<id>_atk.col` (169) |
| `rCharParamEnemy` | .cpe | 318 | 318 | `obj\em\<id>\params\<id>.cpe` (251); `obj\em\emNNNNNN\params\emNNNNNN.cpe` (67) |
| `rChildRegionStatusParamList` | .rsl | 317 | 317 | `obj\em\<id>\params\<id>.rsl` (235); `obj\em\emNNNNNN\params\emNNNNNN.rsl` (69) |
| `rJointInfo` | .jnt_info | 317 | 317 | `obj\em\<id>\params\<id>_jnt.jnt_info` (194); `obj\em\emNNNNNN\params\emNNNNNN_jnt.jnt_info` (117) |
| `rDDOModelMontageEm` | .dme | 316 | 316 | `obj\em\<id>\model\<id>.dme` (246); `obj\em\emNNNNNN\model\emNNNNNN.dme` (66) |
| `rEmLvUpParam` | .lup | 316 | 316 | `obj\em\EmLvUp\s_phy_b_ma_c.lup` (43); `obj\em\EmLvUp\s_phy_c_ma_c.lup` (30) |
| `rOcdImmuneParamRes` | .oIp | 315 | 315 | `obj\em\emNNNNNN\params\emNNNNNN.oIp` (151); `obj\em\<id>\params\<id>.oIp` (150) |
| `rEmDmgTimerTbl` | .dtt | 302 | 302 | `obj\em\emNNNNNN\params\emNNNNNN.dtt` (207); `obj\em\<id>\params\<id>.dtt` (95) |
| `rBitTable` | .btb | 300 | 1237 | `obj\em\<id>\params\montageBit.btb` (195); `obj\em\emNNNNNN\params\collisionBit.btb` (147) |
| `rEnemyStatusChange` | .est | 295 | 295 | `obj\em\<id>\params\<id>.est` (169); `obj\em\emNNNNNN\params\emNNNNNN.est` (126) |
| `rShakeCtrl` | .shake_ctrl | 261 | 403 | `obj\em\emNNNNNN\ik\emNNNNNN_damage.shake_ctrl` (233); `obj\em\emNNNNNN\ik\emNNNNNN_shake.shake_ctrl` (124) |
| `rHeadCtrl` | .head_ctrl | 259 | 259 | `obj\em\emNNNNNN\ik\emNNNNNN.head_ctrl` (237); `obj\em\<id>\ik\<id>.head_ctrl` (21) |
| `rIKCtrl` | .ikctrl | 258 | 258 | `obj\em\emNNNNNN\ik\emNNNNNN.ikctrl` (236); `obj\em\<id>\ik\<id>.ikctrl` (21) |
| `rRenderTargetTexture` | .rtex | 254 | 254 | `scr\sky\DDCubeN_CM.rtex` (254) |
| `rLegCtrl` | .leg_ctrl | 245 | 245 | `obj\em\emNNNNNN\ik\emNNNNNN.leg_ctrl` (226); `obj\em\<id>\ik\<id>.leg_ctrl` (18) |
| `rJointOrder` | .jnt_order | 242 | 242 | `obj\em\emNNNNNN\params\emNNNNNN.jnt_order` (224); `obj\em\<id>\params\<id>.jnt_order` (18) |
| `rEnemyLocalEst` | .ele | 224 | 224 | `obj\em\<id>\params\<id>.ele` (149); `obj\em\emNNNNNN\params\emNNNNNN.ele` (75) |
| `rEnemyMaterialTable` | .ema | 203 | 203 | `obj\em\<id>\params\<id>.ema` (131); `obj\em\emNNNNNN\params\emNNNNNN.ema` (72) |
| `rOcdElectricParam` | .eoc | 191 | 191 | `obj\em\emNNNNNN\params\emNNNNNN.eoc` (151); `obj\em\<id>\params\<id>.eoc` (40) |
| `rCaughtInfoParam` | .caip | 168 | 168 | `obj\catchparam\humanenemy.caip` (52); `obj\catchparam\em_goblin_s.caip` (41) |
| `rEmWorkRateTable` | .ewk | 165 | 165 | `obj\em\<id>\params\<id>.ewk` (113); `obj\em\emNNNNNN\params\emNNNNNN.ewk` (51) |
| `rShlParamList` | .shl | 164 | 166 | `obj\em\<id>\params\em_NNNNNN_NN.shl` (120); `obj\em\emNNNNNN\params\em_NNNNNN_NN.shl` (45) |
| `rCameraParamList` | .cpl | 148 | 148 | `camera\cam\em\emNNNNNN.cpl` (78); `camera\cam\em\<id>.cpl` (70) |
| `rEmEffectTable` | .eef | 141 | 141 | `obj\em\<id>\params\<id>.eef` (90); `obj\em\emNNNNNN\params\emNNNNNN.eef` (51) |
| `rShotReqInfo` | .sri | 138 | 138 | `obj\em\<id>\params\<id>.sri` (90); `obj\em\emNNNNNN\params\emNNNNNN.sri` (48) |
| `rVibration` | .vib | 129 | 129 | `obj\em\emParams\em_common.vib` (126); `obj\em\emParams\em_common_NN.vib` (3) |
| `rEmWeakSafe` | .wallmaria | 127 | 127 | `obj\em\emNNNNNN\params\emNNNNNN.wallmaria` (96); `obj\em\<id>\params\<id>.wallmaria` (31) |
| `rEmSoundTable` | .esn | 126 | 126 | `obj\em\<id>\params\<id>.esn` (83); `obj\em\emNNNNNN\params\emNNNNNN.esn` (43) |
| `rJointEx2` | .jex2 | 119 | 119 | `obj\em\emNNNNNN\model\emNNNNNN.jexN` (69); `obj\em\<id>\model\<id>.jexN` (46) |
| `rRageTable` | .rag | 105 | 105 | `obj\em\<id>\params\<id>.rag` (76); `obj\em\emNNNNNN\params\emNNNNNN.rag` (29) |
| `rEmStatusAdj` | .esa | 96 | 96 | `obj\em\emStatus_rage\EM_GRIFFIN_phy.esa` (16); `obj\em\emStatus_rage\EM_CYCLOPS_phy.esa` (15) |
| `rEmScaleTable` | .esl | 95 | 95 | `obj\em\<id>\params\<id>.esl` (57); `obj\em\emNNNNNN\params\emNNNNNN.esl` (38) |
| `rPartsCtrlTable` | .ptc | 85 | 85 | `obj\em\<id>\params\<id>.ptc` (58); `obj\em\emNNNNNN\params\emNNNNNN.ptc` (27) |
| `rCatchInfoParam` | .cip | 79 | 79 | `obj\catchparam\emNNNNNN.cip` (56); `obj\catchparam\<id>.cip` (18) |
| `rEnemyReactResEx` | .era | 65 | 69 | `obj\em\<id>\params\<id>_NN.era` (17); `obj\em\emNNNNNN\params\emNNNNNN_NN.era` (13) |
| `rChildRegionStatusParam` | .crs | 56 | 56 | `obj\hmem\region\hmem_child_regionN.crs` (36); `obj\hmem\region\hmem_child_region.crs` (20) |
| `rHumanEnemyParam` | .hmeparam | 56 | 56 | `obj\hmem\<id>\params\<id>.hmeparam` (46); `obj\hmem\emNNNNNN\params\emNNNNNN.hmeparam` (10) |
| `rCnsTinyChain` | .ctc | 46 | 46 | `obj\em\<id>\model\<id>.ctc` (22); `obj\em\emNNNNNN\model\emNNNNNN.ctc` (21) |
| `rStatusCheck` | .sck | 41 | 41 | `obj\em\<id>\params\<id>.sck` (23); `obj\em\emNNNNNN\params\emNNNNNN.sck` (18) |
| `rShotReqInfo2` | .sri2 | 27 | 27 | `obj\em\<id>\params\<id>.sriN` (20); `obj\em\emNNNNNN\params\emNNNNNN.sriN` (7) |
| `rReaction` | .rac | 25 | 25 | `obj\em\<id>\params\<id>.rac` (15); `obj\em\emNNNNNN\params\emNNNNNN.rac` (10) |
| `rAttackParam` | .atk | 22 | 65 | `obj\em\<id>\collision\<id>_levelN.atk` (54); `obj\em\emNNNNNN\collision\emNNNNNN_levelN.atk` (11) |
| `rMagicChantParam` | .chant | 20 | 20 | `obj\hmem\magic_chant\jobNN.chant` (19); `obj\hmem\magic_chant\<id>.chant` (1) |
| `rErosionSmallInfoRes` | .eroSmall_info | 14 | 14 | `obj\em\<id>\params\<id>.eroSmall_info` (8); `obj\em\emNNNNNN\params\emNNNNNN.eroSmall_info` (6) |
| `rErosionInfoRes` | .reg_info | 8 | 8 | `obj\em\<id>\params\<id>.reg_info` (8) |
| `rErosionRegion` | .reg_ersion | 8 | 8 | `obj\em\<id>\params\<id>.reg_ersion` (7); `obj\em\emNNNNNN\params\emNNNNNN.reg_ersion` (1) |
| `rDeformWeightMap` | .dwm | 7 | 7 | `obj\em\emNNNNNN\model\emNNNNNN_NN.dwm` (3); `obj\em\<id>\model\<id>.dwm` (2) |
| `rEmWarpParam` | .ewp | 5 | 5 | `obj\em\emNNNNNN\params\emNNNNNN.ewp` (3); `obj\em\<id>\params\<id>.ewp` (2) |
| `rEnemyBloodStain` | .ebs | 4 | 4 | `obj\em\<id>\params\<id>_blood.ebs` (2); `obj\em\emNNNNNN\params\emNNNNNN_blood.ebs` (2) |
| `rErosionSuperInfoRes` | .eroSuper_info | 3 | 3 | `obj\em\<id>\params\<id>.eroSuper_info` (2); `obj\em\<id>\params\emNNNNNN.eroSuper_info` (1) |
| `rLinkageEnemy` | .lae | 3 | 3 | `obj\em\<id>\le\<id>.lae` (3) |
| `rGrassWind` | .grw | 2 | 2 | `effect\grw\g_cmNN_NN.grw` (2) |
| `rEnemyLocalShelTable` | .esh | 1 | 1 | `obj\em\<id>\params\<id>.esh` (1) |

## The feature's tables in the whole dump



| Class | Entries | Archives | In `EM` archives | Most common paths |
| --- | --- | --- | --- | --- |
| `rCharParamEnemy` | 318 | 318 | 318 | `obj\em\<id>\params\<id>.cpe` (251); `obj\em\emNNNNNN\params\emNNNNNN.cpe` (67) |
| `rEmBaseInfoSv` | 1 | 1 | 0 | `obj\em\emParams\emBaseInfo.ebi_sv` (1) |
| `rEmDamageDirInfo` | 2 | 2 | 0 | `obj\em\emParams\emDamageDirInfo.edv` (2) |
| `rEmDmgTimerTbl` | 302 | 302 | 302 | `obj\em\emNNNNNN\params\emNNNNNN.dtt` (207); `obj\em\<id>\params\<id>.dtt` (95) |
| `rEmEffectTable` | 141 | 141 | 141 | `obj\em\<id>\params\<id>.eef` (90); `obj\em\emNNNNNN\params\emNNNNNN.eef` (51) |
| `rEmLvUpParam` | 316 | 316 | 316 | `obj\em\EmLvUp\s_phy_b_ma_c.lup` (43); `obj\em\EmLvUp\s_phy_c_ma_c.lup` (30) |
| `rEmScaleTable` | 95 | 95 | 95 | `obj\em\<id>\params\<id>.esl` (57); `obj\em\emNNNNNN\params\emNNNNNN.esl` (38) |
| `rEmScrAdjust` | 1 | 1 | 0 | `obj\em\emParams\em.em_scr_adj` (1) |
| `rEmSoundTable` | 126 | 126 | 126 | `obj\em\<id>\params\<id>.esn` (83); `obj\em\emNNNNNN\params\emNNNNNN.esn` (43) |
| `rEmStatusAdj` | 96 | 96 | 96 | `obj\em\emStatus_rage\EM_GRIFFIN_phy.esa` (16); `obj\em\emStatus_rage\EM_CYCLOPS_phy.esa` (15) |
| `rEmWarpParam` | 5 | 5 | 5 | `obj\em\emNNNNNN\params\emNNNNNN.ewp` (3); `obj\em\<id>\params\<id>.ewp` (2) |
| `rEmWeakSafe` | 127 | 127 | 127 | `obj\em\emNNNNNN\params\emNNNNNN.wallmaria` (96); `obj\em\<id>\params\<id>.wallmaria` (31) |
| `rEmWorkRateTable` | 165 | 165 | 165 | `obj\em\<id>\params\<id>.ewk` (113); `obj\em\emNNNNNN\params\emNNNNNN.ewk` (51) |
| `rEnemyBloodStain` | 4 | 4 | 4 | `obj\em\<id>\params\<id>_blood.ebs` (2); `obj\em\emNNNNNN\params\emNNNNNN_blood.ebs` (2) |
| `rEnemyGroup` | 1 | 1 | 0 | `param\enemy_group.emg` (1) |
| `rEnemyLocalEst` | 224 | 224 | 224 | `obj\em\<id>\params\<id>.ele` (149); `obj\em\emNNNNNN\params\emNNNNNN.ele` (75) |
| `rEnemyLocalShelTable` | 1 | 1 | 1 | `obj\em\<id>\params\<id>.esh` (1) |
| `rEnemyMaterialTable` | 203 | 203 | 203 | `obj\em\<id>\params\<id>.ema` (131); `obj\em\emNNNNNN\params\emNNNNNN.ema` (72) |
| `rEnemyReactResEx` | 69 | 65 | 65 | `obj\em\<id>\params\<id>_NN.era` (17); `obj\em\emNNNNNN\params\emNNNNNN_NN.era` (13) |
| `rEnemyStatusChange` | 295 | 295 | 295 | `obj\em\<id>\params\<id>.est` (169); `obj\em\emNNNNNN\params\emNNNNNN.est` (126) |
| `rHumanEnemyCustomSkill` | 1 | 1 | 0 | `param\hmem\customlist.hmcs` (1) |
| `rHumanEnemyEquip` | 1 | 1 | 0 | `param\hmem\equiplist.hmeq` (1) |
| `rHumanEnemyParam` | 76 | 57 | 56 | `obj\hmem\<id>\params\<id>.hmeparam` (46); `obj\hmem\emNNNNNN\params\emNNNNNN.hmeparam` (10) |
| `rHumanEnemyPreset` | 1 | 1 | 0 | `param\hmem\preset.hmpre` (1) |
| `rBlowSaveEmLvParam` | 1 | 1 | 0 | `obj\em\emParams\BlowDamageSave.blow_save` (1) |
| `rDamageSaveEmLvParam` | 1 | 1 | 0 | `obj\em\emParams\DamageSaveEm.damage_save` (1) |
| `rDDOModelMontageEm` | 336 | 327 | 316 | `obj\em\<id>\model\<id>.dme` (246); `obj\em\emNNNNNN\model\emNNNNNN.dme` (67) |
| `rErosionInfoRes` | 8 | 8 | 8 | `obj\em\<id>\params\<id>.reg_info` (8) |
| `rErosionRegion` | 8 | 8 | 8 | `obj\em\<id>\params\<id>.reg_ersion` (7); `obj\em\emNNNNNN\params\emNNNNNN.reg_ersion` (1) |
| `rErosionRegionScaleChange` | 1 | 1 | 0 | `obj\em\emParams\emErosionScaleChange.scl_change` (1) |
| `rErosionShakeConvert` | 1 | 1 | 0 | `obj\em\emParams\erosionShakeConvert.ero_addTime` (1) |
| `rErosionSmallInfoRes` | 14 | 14 | 14 | `obj\em\<id>\params\<id>.eroSmall_info` (8); `obj\em\emNNNNNN\params\emNNNNNN.eroSmall_info` (6) |
| `rErosionSuperInfoRes` | 3 | 3 | 3 | `obj\em\<id>\params\<id>.eroSuper_info` (2); `obj\em\<id>\params\emNNNNNN.eroSuper_info` (1) |
| `rRageTable` | 105 | 105 | 105 | `obj\em\<id>\params\<id>.rag` (76); `obj\em\emNNNNNN\params\emNNNNNN.rag` (29) |

