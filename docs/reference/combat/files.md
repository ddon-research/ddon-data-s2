# Combat files

Where the combat tables are, measured over every entry of the PC build 02030004 (the dump's index `02030004.csv`): entries, the archives holding them, how many of those are enemy archives, and the two most common paths (`<id>` an enemy archive's own id, `N` a digit) ([Combat](../../explanation/features/combat.md#the-resources)).


| Class | Entries | Archives | In `EM` archives | Most common paths |
| --- | --- | --- | --- | --- |
| `rCalcDamageAtdmAdj` | 2 | 1 | 0 | `etc\calcDamageAdjAtDmEm.cda` (1); `etc\calcDamageAdjAtDm.cda` (1) |
| `rCalcDamageAtdmAdjRate` | 1 | 1 | 0 | `etc\calcDamageAtdmAdjRate.cdarate` (1) |
| `rCalcDamageLvAdj` | 1 | 1 | 0 | `etc\calcDamageAdjLv.cdl` (1) |
| `rDamageSpecialAdj` | 1 | 1 | 0 | `obj\em\emParams\damageSpAdj.damage_spAdj` (1) |
| `rDmVecWeightParam` | 1 | 1 | 0 | `etc\dmWeightParam.dvw` (1) |
| `rCatchInfoParam` | 80 | 80 | 79 | `obj\catchparam\emNNNNNN.cip` (56); `obj\catchparam\<id>.cip` (18) |
| `rCaughtDamageRateRefTbl` | 1 | 1 | 0 | `param\caughtdamageratereftbl.cdrr` (1) |
| `rCaughtDamageRateTbl` | 1 | 1 | 0 | `param\caughtdamageratetbl.cdrt` (1) |
| `rCaughtInfoParam` | 197 | 197 | 168 | `obj\catchparam\humanenemy.caip` (52); `obj\catchparam\em_goblin_s.caip` (41) |
| `rShrinkBlowValue` | 1 | 1 | 0 | `etc\shrinkBlowValue.sbv` (1) |
| `rStaminaDecTbl` | 11 | 11 | 0 | `obj\pl\plNNNNNN\param\stamina\jobNN.sdt` (10); `obj\pl\plNNNNNN\param\stamina\common.sdt` (1) |
| `rAttackParam` | 1305 | 146 | 22 | `obj\pl\plNNNNNN\collision\jobNN\csNN\csNN_NN.atk` (860); `obj\pl\plNNNNNN\collision\jobNN\csNNN\csNN_NN.atk` (380) |
| `rReaction` | 25 | 25 | 25 | `obj\em\<id>\params\<id>.rac` (15); `obj\em\emNNNNNN\params\emNNNNNN.rac` (10) |
| `rOcdElectricParam` | 191 | 191 | 191 | `obj\em\emNNNNNN\params\emNNNNNN.eoc` (151); `obj\em\<id>\params\<id>.eoc` (40) |
| `rOcdImmuneParamRes` | 315 | 315 | 315 | `obj\em\emNNNNNN\params\emNNNNNN.oIp` (151); `obj\em\<id>\params\<id>.oIp` (150) |
| `rOcdIrAdj` | 1 | 1 | 0 | `obj\em\emParams\ocdIrAdj.ir_adj` (1) |
| `rOcdIrAdjPL` | 1 | 1 | 0 | `obj\em\emParams\ocdIrAdjPl.ir_adj_pl` (1) |
| `rOcdPriorityParam` | 1 | 1 | 0 | `etc\ocdPriority.opp` (1) |
| `rOcdStatusParamRes` | 376 | 373 | 371 | `obj\em\<id>\params\<id>_status.osp` (162); `obj\em\emNNNNNN\params\emNNNNNN_status.osp` (140) |
| `rStatusCheck` | 41 | 41 | 41 | `obj\em\<id>\params\<id>.sck` (23); `obj\em\emNNNNNN\params\emNNNNNN.sck` (18) |
| `rStatusGainTable` | 4 | 1 | 0 | `obj\pl\plNNNNNN\param\etc\ability_gain_table.sg_tbl` (1); `obj\pl\plNNNNNN\param\etc\stamina_gain_table.sg_tbl` (1) |
| `rShotReqInfo` | 138 | 138 | 138 | `obj\em\<id>\params\<id>.sri` (90); `obj\em\emNNNNNN\params\emNNNNNN.sri` (48) |
| `rShotReqInfo2` | 27 | 27 | 27 | `obj\em\<id>\params\<id>.sriN` (20); `obj\em\emNNNNNN\params\emNNNNNN.sriN` (7) |
| `rShlLimit` | 1 | 1 | 0 | `param\shl_limit.slm` (1) |
| `rCustimShlLimit` | 1 | 1 | 0 | `param\shl_limit.csl` (1) |
| `rShlParamList` | 329 | 326 | 164 | `obj\em\<id>\params\em_NNNNNN_NN.shl` (120); `obj\pl\plNNNNNN\param\shellparam\jobNN.shl` (119) |
| `rBowActParamList` | 2 | 1 | 0 | `obj\pl\plNNNNNN\param\bowparam\jobNN_bow_param.bap` (2) |
| `rAdjLimitParam` | 1 | 1 | 0 | `etc\dmAdjLimitParam.alp` (1) |
| `rAdjustParam` | 98 | 90 | 0 | `obj\pl\plNNNNNN\param\arcdummy\dummy.ajp` (76); `obj\pl\plNNNNNN\param\adjustparam\jobNNparam.ajp` (15) |
