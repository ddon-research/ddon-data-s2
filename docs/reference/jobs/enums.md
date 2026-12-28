# Job enums

Every named enum of the job, skill and ability classes' headers (`recompilation/src/DD_ONLINE/prog/`: `cpJob01.h` to `cpjob10.h`, `cpJobBase.h`, `nJobParam.h`, `rAcquirement.h`, `rGUIDogmaOrb.h`, `rJobMasterCtrl.h`, `uGUISkill.h`, `uGUIJobSelect.h`, `Protocol/PacketData/Skill.h`, `JobMaster.h`, `JobOrbTree.h`, and the job's enums of `generated/shared/nHuman.h`), with its enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value. The meanings are in the enumerators' names; where a page draws more from them it says so ([Jobs, skills and abilities](../../explanation/features/jobs.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator, qualified or not. A [stub](../glossary.md#stub) names nothing, a value the code compares by number is not counted (the [packets](../glossary.md#packet) carry the job as a `u8`, `m_ucJob`), and an identifier two enums share counts for both, so a count is a floor of the code that reads the value.

The job number itself is `nHuman::JOB_ENUM`: `JOB_ID_01` 1 to `JOB_ID_10` 10, `JOB_ID_NUM` 10, `JOB_ID_NONE` 255. The enums of the action components (`cpJob02` to `cpJob10`) name one vocation's own mechanics: the Priest's chant circles (`cpJob04::CUSTOM_WORK_*_CURCLE_TYPE`), the Shield Sage's element modes and walls (`cpJob05::CHANGE_ELEMENT_MODE`, `cSaintWallInfo::WALL_LEVEL`), the Alchemist's alchemy input (`cpJob09::SP_ALCHEMY_STAT`, `ELEMENT_BUTTON`), the Spirit Lancer's boost and spirits (`cpJob10::BOOST_MODE`, `cSpiritManager::SPIRIT_STATE`).

Generated from the export's headers and rendered bodies; do not edit by hand.

<!-- feature:jobs-enums begin -->
<!-- generated: 28 enums, 406 enumerators -->

### `cpJob01::GUARD_COLL_INDEX`

1 enumerator, 0 named by a rendered body; header `cpJob01.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GUARD_COLL_NORMAL` | 8 | 0 |  |

### `cpJob02::eCS12CounterType`

3 enumerators, 3 named by a rendered body; header `cpJob02.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `eCs12CounterInvalid` | 0 | 1 | `cJob02Custom12::init` |
| `eCS12CounterSmall` | 1 | 1 | `cpJob02::checkReplaceInfo` |
| `eCS12CounterLarge` | 2 | 1 | `cpJob02::checkReplaceInfo` |

### `cpJob02::cKaenKoromoInfo::eExecPhase`

3 enumerators, 3 named by a rendered body; header `cpJob02.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `eExecSetup` | 0 | 2 | `cpJob02::cKaenKoromoInfo::setup`, `cpJob02::cKaenKoromoInfo::update` |
| `eExecUpdate` | 1 | 1 | `cpJob02::cKaenKoromoInfo::update` |
| `eExecNone` | 2 | 1 | `cpJob02::cKaenKoromoInfo::clear` |

### `cpJob03::CHANGE_REASON`

4 enumerators, 4 named by a rendered body; header `cpJob03.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REASON_NONE` | 0 | 2 | `cpJob03::before`, `cpJob03::cpJob03` |
| `REASON_NORMAL` | 1 | 1 | `cpJob03::changeArrowType` |
| `REASON_RESET` | 2 | 1 | `cpJob03::before` |
| `REASON_REJECT` | 3 | 1 | `cpJob03::changeArrowType` |

### `cpJob04::CUSTOM_WORK_NORMAL_CURCLE_TYPE`

3 enumerators, 2 named by a rendered body; header `cpJob04.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CUSTOM_WORK_NORMAL_NONE` | 0 | 0 |  |
| `CUSTOM_WORK_NORMAL_HEAL` | 2 | 1 | `cpJob04::update` |
| `CUSTOM_WORK_NORMAL_SAINT` | 4 | 1 | `cpJob04::update` |

### `cpJob04::CUSTOM_WORK_CUSTOM_CURCLE_TYPE`

5 enumerators, 4 named by a rendered body; header `cpJob04.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CUSTOM_WORK_CUSTOM_NONE` | 0 | 0 |  |
| `CUSTOM_WORK_CUSTOM_ATTACK` | 2 | 1 | `cpJob04::update` |
| `CUSTOM_WORK_CUSTOM_DEFENCE` | 4 | 1 | `cpJob04::update` |
| `CUSTOM_WORK_CUSTOM_IRON` | 8 | 1 | `cpJob04::update` |
| `CUSTOM_WORK_CUSTOM_SOLACE` | 16 | 1 | `cpJob04::update` |

### `cpJob05::CHANGE_ELEMENT_MODE`

2 enumerators, 2 named by a rendered body; header `cpJob05.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CE_MODE_A` | 0 | 1 | `cpJob05::changeElement` |
| `CE_MODE_B` | 1 | 1 | `cpJob05::changeElement` |

### `cpJob05::eElementGuardShlIndex`

2 enumerators, 0 named by a rendered body; header `cpJob05.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `eEGSIndexOffsetLv2` | 12 | 0 |  |
| `eEGSIndexOffsetJust` | 6 | 0 |  |

### `cpJob05::GUARD_COLL_INDEX`

3 enumerators, 0 named by a rendered body; header `cpJob05.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GUARD_COLL_MANUAL_GUARD` | 2 | 0 |  |
| `GUARD_COLL_SAINT_WALL_LV1` | 16 | 0 |  |
| `GUARD_COLL_SAINT_WALL_LV2` | 17 | 0 |  |

### `cpJob05::cSaintWallInfo::WALL_LEVEL`

2 enumerators, 1 named by a rendered body; header `cpJob05.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WL_1` | 0 | 0 |  |
| `WL_2` | 1 | 4 | `cpJob05::callSaintWallLoopEffect`, `cpJob05::callbackGuardEffect`, `cpJob05::setupSaintWall` |

### `cpJob09::JOB09_SHL_TYPE`

7 enumerators, 7 named by a rendered body; header `cpJob09.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `J09ST_UNDEFINED` | 0 | 1 | `cpJob09::addShl` |
| `J09ST_CS_04` | 1 | 1 | `cJob09Custom04::createShl` |
| `J09ST_CS_05` | 2 | 1 | `cJob09Custom05Finish::createShl` |
| `J09ST_CS_06_LAND` | 3 | 2 | `cJob09Custom06::createShl`, `cJob09Custom06::requestShlSe` |
| `J09ST_CS_06_AIR` | 4 | 2 | `cJob09Custom06Air::createShl`, `cJob09Custom06Air::requestShlSe` |
| `J09ST_CS_07` | 5 | 1 | `cJob09Custom07::createShl` |
| `J09ST_CS_10` | 6 | 1 | `cJob09Custom10ComAction::createShl` |

### `cpJob09::GUI_STATE`

3 enumerators, 2 named by a rendered body; header `cpJob09.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GS_NONE` | 0 | 3 | `cStateJob09ElementChange::final`, `cStateJob09ElementChange::move`, `cpJob09::updateMedalType` |
| `GS_MEDAL_CHANGE` | 1 | 0 |  |
| `GS_ELEMENT_CHANGE` | 2 | 4 | `cStateJob09ElementChange::final`, `cStateJob09ElementChange::move`, `cpJob09::initElementChange` |

### `cpJob09::ELEMENT_BUTTON`

4 enumerators, 2 named by a rendered body; header `cpJob09.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EB_ATTACK1` | 0 | 1 | `cpJob09::initElementChange` |
| `EB_ATTACK2` | 1 | 1 | `cpJob09::initElementChange` |
| `EB_ATTACK3` | 2 | 0 |  |
| `EB_ATTACK4` | 3 | 0 |  |

### `cpJob09::SPAlCHEMY_INPUT_TYPE`

2 enumerators, 2 named by a rendered body; header `cpJob09.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SPAlCHEMY_INPUT_TYPE_ATTACK1` | 0 | 3 | `cHumanActBase::init`, `cHumanActEnemyClimbBase::init`, `cpJob09::after` |
| `SPAlCHEMY_INPUT_TYPE_ATTACK2` | 1 | 3 | `cHumanActBase::init`, `cHumanActEnemyClimbBase::init`, `cpJob09::after` |

### `cpJob09::SP_ALCHEMY_STAT`

3 enumerators, 3 named by a rendered body; header `cpJob09.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `STAT_LAND` | 0 | 6 | `cHumanActBase::init`, `cHumanActEnemyClimbBase::init`, `cHumanCustomBase::init` |
| `STAT_AIR` | 1 | 6 | `cHumanActBase::init`, `cHumanActBase::move`, `cHumanActEnemyClimbBase::init` |
| `STAT_CLIMB` | 2 | 10 | `cHumanActBase::final`, `cHumanActBase::init`, `cHumanActBase::move` |

### `cpJob09::SPALCHEMY_INPUT_STATE`

3 enumerators, 0 named by a rendered body; header `cpJob09.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SPALCHEMY_LOOP_STATE_NO_INPUT` | 0 | 0 |  |
| `SPALCHEMY_LOOP_STATE_INPUT_JUST` | 1 | 0 |  |
| `SPALCHEMY_LOOP_STATE_INPUT_MISS` | 2 | 0 |  |

### `cpJob10::BOOST_MODE`

4 enumerators, 4 named by a rendered body; header `cpjob10.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BOOST_MODE_NORMAL` | 0 | 9 | `cPrioThkCmdRetStaminaHealAct::checkHealJob10NormalSup`, `cpJob10::cSpiritManager::cSpiritState::getBoostMode`, `cpJob10::cSpiritManager::decreaseSpirit` |
| `BOOST_MODE_NUKE` | 1 | 11 | `cJob10Custom03Finish::move`, `cJob10Custom04Atk::move`, `cJob10ExecuteBoost::init` |
| `BOOST_MODE_SUPPORT` | 2 | 14 | `cJob10AirSupportAct::init`, `cJob10Custom07Shl::init`, `cJob10Custom08Shot::init` |
| `BOOST_MODE_BREAK` | 3 | 1 | `cStateJob10LimitBreak::final` |

### `cpJob10::CS08_SHL_SIZE`

6 enumerators, 6 named by a rendered body; header `cpjob10.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CS08_SHL_SIZE_1` | 0 | 2 | `cpJob10::getCs08ShlSize`, `cpShlSelectorJob10Cs08::initSub` |
| `CS08_SHL_SIZE_2` | 1 | 2 | `cpJob10::getCs08ShlSize`, `cpShlSelectorJob10Cs08::initSub` |
| `CS08_SHL_SIZE_3` | 2 | 2 | `cpJob10::getCs08ShlSize`, `cpShlSelectorJob10Cs08::initSub` |
| `CS08_SHL_SIZE_4` | 3 | 2 | `cpJob10::getCs08ShlSize`, `cpShlSelectorJob10Cs08::initSub` |
| `CS08_SHL_SIZE_5` | 4 | 2 | `cpJob10::getCs08ShlSize`, `cpShlSelectorJob10Cs08::initSub` |
| `CS08_SHL_SIZE_6` | 5 | 2 | `cpJob10::getCs08ShlSize`, `cpShlSelectorJob10Cs08::initSub` |

### `cpJob10::RAMPAGE_TYPE`

3 enumerators, 0 named by a rendered body; header `cpjob10.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RAMPAGE_FAILED` | 0 | 0 |  |
| `RAMPAGE_SMALL` | 1 | 0 |  |
| `RAMPAGE_BIG` | 2 | 0 |  |

### `cpJob10::cSpiritManager::SPIRIT_STATE`

2 enumerators, 2 named by a rendered body; header `cpjob10.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SPIRIT_STATE_NORMAL` | 0 | 3 | `cpJob10::cSpiritManager::cSpiritState::getSpiritState`, `cpJob10::canReqBoost`, `cpJob10::reqBoostMode` |
| `SPIRIT_STATE_BOOST` | 1 | 7 | `cpJob10::cSpiritManager::boostEndCheck`, `cpJob10::cSpiritManager::cSpiritStateBoost::getSpiritState`, `cpJob10::canEndureInClimb` |

### `uGUISkill::SKL_GUIDE_BIT`

9 enumerators, 2 named by a rendered body; header `uGUISkill.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SKL_CATCH` | 1 | 0 |  |
| `SKL_SUBME` | 2 | 0 |  |
| `SKL_DECIDE` | 4 | 0 |  |
| `SKL_SET` | 8 | 0 |  |
| `SKL_CHANGE` | 16 | 0 |  |
| `SKL_CHG_SET` | 32 | 0 |  |
| `SKL_GROUP_SWITCH` | 64 | 0 |  |
| `SKL_CHANGE_PP_MODE` | 128 | 1 | `uGUISkill::adjustJobCursor` |
| `SKL_BIT_MAX` | 8 | 1 | `uGUISkill::uGUISkill` |

### `uGUIJobSelect::PR`

4 enumerators, 4 named by a rendered body; header `uGUIJobSelect.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_SELECT` | 0 | 12 | `uGUIEntryBoard::evCtrlBtnClick`, `uGUIEntryBoardInfo::evCtrlClick`, `uGUIEntryBoardInfo::evCtrlDecide` |
| `PR_WARNING` | 1 | 2 | `uGUIJobSelect::moveEvent`, `uGUIJobSelect::moveInput` |
| `PR_END` | 2 | 6 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit`, `uGUICharacterEdit::setProc` |
| `PR_MAX` | 3 | 4 | `uGUICharacterEdit::evCtrlMouseClickMain`, `uGUICharacterEdit::getVPos`, `uGUICharacterEdit::moveInput` |

### `uGUIJobSelect::EDIT_DIALOG_ROUTINE`

3 enumerators, 3 named by a rendered body; header `uGUIJobSelect.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_DIALOG_INIT` | 0 | 6 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit`, `uGUICharacterEdit::uGUICharacterEdit` |
| `EDIT_DIALOG_WAIT` | 1 | 1 | `uGUIJobSelect::moveDialog` |
| `EDIT_DIALOG_END` | 2 | 3 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit`, `uGUIJobSelect::moveDialog` |

### `uGUIJobSelect::EDIT_GMD_SECOND_TYPE`

3 enumerators, 1 named by a rendered body; header `uGUIJobSelect.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_GMD_TYPE_SECOND_SKILL` | 0 | 1 | `uGUIJobSelect::setupInstObj` |
| `EDIT_GMD_TYPE_SECOND_WEAPON_CATEGORY` | 1 | 0 |  |
| `EDIT_GMD_TYPE_SECOND_NUM` | 2 | 0 |  |

### `uGUIJobSelect::EDIT_GMD_TYPE`

5 enumerators, 2 named by a rendered body; header `uGUIJobSelect.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_GMD_TYPE_JOB_INFO` | 0 | 0 |  |
| `EDIT_GMD_TYPE_JOB` | 1 | 1 | `uGUIJobSelect::setupInstObj` |
| `EDIT_GMD_TYPE_HELP` | 2 | 1 | `uGUIJobSelect::setupInstObj` |
| `EDIT_GMD_TYPE_DIALOG` | 3 | 0 |  |
| `EDIT_GMD_TYPE_NUM` | 4 | 0 |  |

### `nHuman::ACT_NO_JOB`

298 enumerators, 98 named by a rendered body; header `generated/shared/nHuman.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACT_JOB_01_BASE_S_01` | 8192 | 0 |  |
| `ACT_JOB_01_BASE_S_02` | 8193 | 0 |  |
| `ACT_JOB_01_BASE_S_03` | 8194 | 0 |  |
| `ACT_JOB_01_BASE_L_CHARGE_00` | 8195 | 0 |  |
| `ACT_JOB_01_BASE_L_CHARGE_01` | 8196 | 3 | `cJob01AttackL_Charge_Loop::init`, `cStateActJob01AttackL::init`, `cStateActJob01AttackL::setKeyCommand` |
| `ACT_JOB_01_BASE_L_CHARGE_BEGIN` | 8197 | 0 |  |
| `ACT_JOB_01_BASE_L_CHARGE_LOOP` | 8198 | 0 |  |
| `ACT_JOB_01_BASE_AIR_S` | 8199 | 0 |  |
| `ACT_JOB_01_BASE_AIR_L_00` | 8200 | 0 |  |
| `ACT_JOB_01_BASE_AIR_L_01` | 8201 | 0 |  |
| `ACT_JOB_01_GUARD_START` | 8202 | 2 | `cStateJob01Guard::move`, `cpJob01::updateGuardInfo` |
| `ACT_JOB_01_GUARD_START_SP` | 8203 | 0 |  |
| `ACT_JOB_01_GUARD_END` | 8204 | 0 |  |
| `ACT_JOB_01_GUARD_JUMP` | 8205 | 1 | `cpJob01::updateGuardInfo` |
| `ACT_JOB_01_GUARD_LAND` | 8206 | 1 | `cStateJob01Guard::init` |
| `ACT_JOB_01_GUARD` | 8207 | 2 | `cStateJob01Guard::init`, `cpJob01::updateGuardInfo` |
| `ACT_JOB_01_GUARD_AIR_START` | 8208 | 2 | `cStateJob01Guard::move`, `cpJob01::updateGuardInfo` |
| `ACT_JOB_01_GUARD_AIR_END` | 8209 | 0 |  |
| `ACT_JOB_01_GUARD_REACTION` | 8210 | 1 | `cpJob01::updateGuardInfo` |
| `ACT_JOB_01_GUARD_AIR_REACTION` | 8211 | 1 | `cpJob01::updateGuardInfo` |
| `ACT_JOB_01_GUARD_COUNTER` | 8212 | 0 |  |
| `ACT_JOB_01_GUARD_COUNTER_AIR` | 8213 | 0 |  |
| `ACT_JOB_01_GUARD_COUNTER_HMEM` | 8214 | 0 |  |
| `ACT_JOB_01_CLIMB_ENEMY_ATTACK_LOOP` | 8215 | 1 | `cJob01Custom13::init` |
| `ACT_JOB_01_CLIMB_ENEMY_ATTACK_END` | 8216 | 1 | `cJob01ClimeEnemyAttackLoop::move` |
| `ACT_JOB_01_DELAY_COMBO` | 8217 | 0 |  |
| `ACT_JOB_01_DELAY_COMBO_1` | 8218 | 0 |  |
| `ACT_JOB_01_DELAY_COMBO_2` | 8219 | 0 |  |
| `ACT_JOB_01_UKEMI` | 8220 | 1 | `uHuman::isEnableTransUkemiAction` |
| `_ACT_JOB_01_JOB_NUM` | 8221 | 0 |  |
| `ACT_JOB_01_JOB_NUM` | 29 | 0 |  |
| `ACT_JOB_02_BASE_S_00` | 8192 | 0 |  |
| `ACT_JOB_02_BASE_S_01` | 8193 | 0 |  |
| `ACT_JOB_02_BASE_S_02` | 8194 | 0 |  |
| `ACT_JOB_02_BASE_L_00` | 8195 | 1 | `cPawnActInterActRapid::isLoopEnd` |
| `ACT_JOB_02_BASE_L_END_00` | 8196 | 0 |  |
| `ACT_JOB_02_BASE_AIR_S_00` | 8197 | 0 |  |
| `ACT_JOB_02_BASE_AIR_S_01` | 8198 | 0 |  |
| `ACT_JOB_02_BASE_AIR_L_00` | 8199 | 0 |  |
| `ACT_JOB_02_BASE_AIR_L_LAND_00` | 8200 | 1 | `cJob02Custom14_ZentyuLoop::init` |
| `ACT_JOB_02_BASE_EVASION_00` | 8201 | 2 | `cPawnActInterEscapeNotice::updateTypeEvasion`, `cpJob02::callbackDamageTest` |
| `ACT_JOB_02_BASE_EVASION_FALL` | 8202 | 1 | `cJob02Evasion00::init` |
| `ACT_JOB_02_SECOND_JUMP_VERT` | 8203 | 1 | `uHuman::checkCliffHang` |
| `ACT_JOB_02_SECOND_JUMP` | 8204 | 1 | `uHuman::checkCliffHang` |
| `ACT_JOB_02_FALL_FROM_CS06_VERT` | 8205 | 0 |  |
| `ACT_JOB_02_FALL_FROM_CS06` | 8206 | 0 |  |
| `ACT_JOB_02_WIRE_READY` | 8207 | 0 |  |
| `ACT_JOB_02_WIRE_READY_AIR` | 8208 | 0 |  |
| `ACT_JOB_02_WIRE_WAIT` | 8209 | 0 |  |
| `ACT_JOB_02_WIRE_WAIT_AIT` | 8210 | 0 |  |
| `ACT_JOB_02_WIRE_THROW` | 8211 | 2 | `cPawnActInterMove::updateInterWire`, `cpJob02::updateLockOnMode` |
| `ACT_JOB_02_WIRE_THROW_AIR` | 8212 | 1 | `cpJob02::updateLockOnMode` |
| `ACT_JOB_02_WIRE_JUMP` | 8213 | 2 | `cpJob02::updateLockOnMode`, `uHuman::checkCliffHang` |
| `ACT_JOB_02_WIRE_JUMP_AIR` | 8214 | 2 | `cpJob02::updateLockOnMode`, `uHuman::checkCliffHang` |
| `ACT_JOB_02_WIRE_READY_END` | 8215 | 0 |  |
| `ACT_JOB_02_WIRE_LAND` | 8216 | 0 |  |
| `ACT_JOB_02_WIRE_JUMPHIT_KICK` | 8217 | 2 | `cPawnActInterMove::updateInterEx`, `cpJob02::updateLockOnMode` |
| `ACT_JOB_02_WIRE_JUMPHIT_LAND` | 8218 | 0 |  |
| `ACT_JOB_02_WIRE_JUMPNO_HIT_LAND` | 8219 | 0 |  |
| `ACT_JOB_02_WIRE_JUMP_ATTACK_S` | 8220 | 0 |  |
| `ACT_JOB_02_WIRE_JUMP_ATTACK_L` | 8221 | 0 |  |
| `ACT_JOB_02_WIRE_FALL` | 8222 | 0 |  |
| `ACT_JOB_02_CLIMB_ENEMY_ATTACK` | 8223 | 0 |  |
| `ACT_JOB_02_CLIMB_ENEMY_ATTACK_END` | 8224 | 0 |  |
| `ACT_JOB_02_DELAY_COMBO` | 8225 | 0 |  |
| `ACT_JOB_02_DELAY_COMBO_1` | 8226 | 0 |  |
| `ACT_JOB_02_DELAY_COMBO_2` | 8227 | 0 |  |
| `ACT_JOB_02_DELAY_COMBO_3` | 8228 | 0 |  |
| `ACT_JOB_02_WALL_JUMP_FRONT_VERT` | 8229 | 0 |  |
| `ACT_JOB_02_WALL_JUMP_FRONT_VERT_MOVE` | 8230 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_FRONT_FRONT` | 8231 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_FRONT_FRONT_R` | 8232 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_RIGHT_VERT` | 8233 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_RIGHT_VERT_MOVE` | 8234 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_LEFT_VERT` | 8235 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_LEFT_VERT_MOVE` | 8236 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_RIGHT_FRONT` | 8237 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_RIGHT_LEFT` | 8238 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_LEFT_FRONT` | 8239 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_LEFT_RIGHT` | 8240 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_LEFT_LEFT` | 8241 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_RIGHT_RIGHT` | 8242 | 1 | `uHuman::checkWallJumpAction` |
| `ACT_JOB_02_WALL_JUMP_VERT` | 8243 | 1 | `uHuman::checkCliffHang` |
| `ACT_JOB_02_WALL_JUMP_NORMAL` | 8244 | 1 | `uHuman::checkCliffHang` |
| `_ACT_JOB_02_JOB_NUM` | 8245 | 0 |  |
| `ACT_JOB_02_JOB_NUM` | 53 | 0 |  |
| `ACT_JOB_03_BASE_00` | 8192 | 0 |  |
| `ACT_JOB_03_BASE_01` | 8193 | 0 |  |
| `ACT_JOB_03_BOW` | 8194 | 0 |  |
| `ACT_JOB_03_BOW_UP` | 8195 | 0 |  |
| `ACT_JOB_03_KICK` | 8196 | 0 |  |
| `ACT_JOB_03_KICK_SECOND` | 8197 | 0 |  |
| `ACT_JOB_03_KICK_AIR` | 8198 | 0 |  |
| `ACT_JOB_03_KICK_AIR_SECOND` | 8199 | 0 |  |
| `ACT_JOB_03_ARROW_RELOAD` | 8200 | 1 | `uHuman::adjustAbilityDamageDefenceInfo` |
| `ACT_JOB_03_ARROW_RELOAD_END` | 8201 | 1 | `uHuman::adjustAbilityDamageDefenceInfo` |
| `ACT_JOB_03_ARROW_CHANGE` | 8202 | 1 | `cPawnActInterBase::moveArrowChange` |
| `ACT_JOB_03_ARROW_CHANGE_AIR` | 8203 | 1 | `cPawnActInterBase::moveArrowChange` |
| `ACT_JOB_03_CLIMB_ATTACK` | 8204 | 0 |  |
| `ACT_JOB_03_CLIMB_ATTACK_END` | 8205 | 0 |  |
| `_ACT_JOB_03_JOB_NUM` | 8206 | 0 |  |
| `ACT_JOB_03_JOB_NUM` | 14 | 0 |  |
| `ACT_JOB_04_BASE_PRE_S` | 8192 | 1 | `uShlJob04CS14::updateSub` |
| `ACT_JOB_04_BASE_S_LV1` | 8193 | 1 | `uShlJob04CS14::updateSub` |
| `ACT_JOB_04_BASE_S_LV2` | 8194 | 1 | `uShlJob04CS14::updateSub` |
| `ACT_JOB_04_BASE_S_LV3` | 8195 | 1 | `uShlJob04CS14::updateSub` |
| `ACT_JOB_04_BASE_AIR_PRE_S` | 8196 | 1 | `uShlJob04CS14::updateSub` |
| `ACT_JOB_04_BASE_AIR_S` | 8197 | 1 | `uShlJob04CS14::updateSub` |
| `ACT_JOB_04_BASE_L_ARIA` | 8198 | 0 |  |
| `ACT_JOB_04_BASE_PRE_L` | 8199 | 0 |  |
| `ACT_JOB_04_BASE_L` | 8200 | 3 | `cPawnActInterActBindAnchor::initInter`, `cPawnActInterSearchCorePoint::updateInterJob04`, `cPawnActInterSearchMaskPoint::updateInterJob04` |
| `ACT_JOB_04_BASE_L_END` | 8201 | 0 |  |
| `ACT_JOB_04_BASE_AIR_L_END` | 8202 | 0 |  |
| `ACT_JOB_04_PRE_CLIMEB_HEAL` | 8203 | 1 | `cJob04PreClimbEnemyAttack::move` |
| `ACT_JOB_04_PRE_CLIMEB_SAINT` | 8204 | 2 | `cJob04PreClimbEnemyAttack::move`, `uHuman::isLimitedSaintCircle` |
| `ACT_JOB_04_FLOATING` | 8205 | 1 | `cContextPlayerInfo::checkValidAbility` |
| `ACT_JOB_04_VERTICAL_FLOATING` | 8206 | 1 | `cContextPlayerInfo::checkValidAbility` |
| `ACT_JOB_04_SOUL_IMPACT` | 8207 | 0 |  |
| `ACT_JOB_04_SAINT_CIRCLE` | 8208 | 1 | `uHuman::isLimitedSaintCircle` |
| `ACT_JOB_04_SAINT_CIRCLE_SHOT_PRE` | 8209 | 1 | `uHuman::isLimitedSaintCircle` |
| `ACT_JOB_04_SAINT_CIRCLE_SHOT` | 8210 | 1 | `uHuman::isLimitedSaintCircle` |
| `ACT_JOB_04_SAINT_CIRCLE_END` | 8211 | 0 |  |
| `ACT_JOB_04_SAINT_CIRCLE_AIR_END` | 8212 | 0 |  |
| `ACT_JOB_04_CIRCLE_SHIFT_BEGIN` | 8213 | 0 |  |
| `ACT_JOB_04_CIRCLE_SHIFT` | 8214 | 1 | `cpJob04::circleHateProc` |
| `ACT_JOB_04_CIRCLE_SHIFT_END` | 8215 | 0 |  |
| `ACT_JOB_04_ALL_CIRCLE_END` | 8216 | 0 |  |
| `ACT_JOB_04_ALL_CIRCLE_AIR_END` | 8217 | 0 |  |
| `_ACT_JOB_04_JOB_NUM` | 8218 | 0 |  |
| `ACT_JOB_04_JOB_NUM` | 26 | 0 |  |
| `ACT_JOB_05_BASE_S_01` | 8192 | 1 | `cpJob05::checkSkillLevel` |
| `ACT_JOB_05_BASE_S_02` | 8193 | 1 | `cpJob05::checkSkillLevel` |
| `ACT_JOB_05_BASE_AIR_S_01` | 8194 | 0 |  |
| `ACT_JOB_05_PROVOKE_START` | 8195 | 0 |  |
| `ACT_JOB_05_PROVOKE_LOOP_00` | 8196 | 2 | `cPawnActInterActNo::checkEndCheckSpAttract`, `cStateJob05Provoke::init` |
| `ACT_JOB_05_PROVOKE_END_00` | 8197 | 0 |  |
| `ACT_JOB_05_PROVOKE_LOOP_AIR` | 8198 | 0 |  |
| `ACT_JOB_05_PROVOKE_END_AIR` | 8199 | 0 |  |
| `ACT_JOB_05_PROVOKE_LAND` | 8200 | 0 |  |
| `ACT_JOB_05_GUARD_START` | 8201 | 1 | `cStateJob05Guard::move` |
| `ACT_JOB_05_GUARD_END` | 8202 | 0 |  |
| `ACT_JOB_05_GUARD_JUMP` | 8203 | 0 |  |
| `ACT_JOB_05_GUARD_LAND` | 8204 | 1 | `cStateJob05Guard::init` |
| `ACT_JOB_05_GUARD` | 8205 | 1 | `cStateJob05Guard::init` |
| `ACT_JOB_05_GUARD_AIR_START` | 8206 | 1 | `cStateJob05Guard::move` |
| `ACT_JOB_05_GUARD_AIR_END` | 8207 | 0 |  |
| `ACT_JOB_05_GUARD_AIR_REACTION` | 8208 | 0 |  |
| `ACT_JOB_05_GUARD_AUTO_REACTION` | 8209 | 0 |  |
| `ACT_JOB_05_GUARD_AUTO_AIR_REACTION` | 8210 | 0 |  |
| `ACT_JOB_05_GUARD_AIR` | 8211 | 0 |  |
| `ACT_JOB_05_GUARD_JUST_AIR_REACTION` | 8212 | 0 |  |
| `ACT_JOB_05_GC_HATE_ATTACK_PRE` | 8213 | 2 | `cpJob05::checkGCAction`, `cpJob05::checkSkillLevel` |
| `ACT_JOB_05_GC_HATE_ATTACK` | 8214 | 2 | `cPawnActInterGuardCancel::updateTypeGCHate`, `cpJob05::checkSkillLevel` |
| `ACT_JOB_05_GC_BACK_STEP` | 8215 | 3 | `cPawnActInterGuardCancel::updateTypeGCBackStep`, `cpJob05::checkGCAction`, `cpJob05::checkSkillLevel` |
| `ACT_JOB_05_ELEMENT_ATTACK_PRE` | 8216 | 0 |  |
| `ACT_JOB_05_ELEMENT_ATTACK` | 8217 | 0 |  |
| `ACT_JOB_05_ELEMENT_ATTACK_AIR_PRE` | 8218 | 0 |  |
| `ACT_JOB_05_ELEMENT_ATTACK_AIR` | 8219 | 0 |  |
| `ACT_JOB_05_ELEMENT_CHANGE_LOOP_A` | 8220 | 3 | `cPawnActInterActEnchant::updateEnchantSelectSubJob05`, `cPawnActInterCommon::updateInter`, `cpJob05::getElementChangeLV` |
| `ACT_JOB_05_ELEMENT_CHANGE_AIR_LOOP_A` | 8221 | 1 | `cPawnActInterCommon::updateInter` |
| `ACT_JOB_05_ELEMENT_CHANGE_LOOP_B` | 8222 | 1 | `cPawnActInterCommon::updateInter` |
| `ACT_JOB_05_ELEMENT_CHANGE_AIR_LOOP_B` | 8223 | 1 | `cPawnActInterCommon::updateInter` |
| `ACT_JOB_05_ELEMENT_CHANGE_LAND_A` | 8224 | 1 | `cPawnActInterCommon::updateInter` |
| `ACT_JOB_05_ELEMENT_CHANGE_LAND_B` | 8225 | 1 | `cPawnActInterCommon::updateInter` |
| `ACT_JOB_05_ELEMENT_CHANGE_END` | 8226 | 2 | `cJob05ElementChangeEnd::move`, `cStateJob05ElementChange::move` |
| `ACT_JOB_05_ELEMENT_CHANGE_AIR_END` | 8227 | 1 | `cStateJob05ElementChange::move` |
| `ACT_JOB_05_ELEMENT_ENCHANT` | 8228 | 2 | `cJob05EelementEnchant::preInit`, `cPawnActInterActEnchant::updateEnchantSelectSubJob05` |
| `ACT_JOB_05_ELEMENT_ENCHANT_WEEK` | 8229 | 1 | `cPawnActInterActEnchant::updateEnchantSelectSubJob05` |
| `ACT_JOB_05_ELEMENT_ENCHANT_PRE` | 8230 | 0 |  |
| `ACT_JOB_05_ELEMENT_ENCHANT_AIR` | 8231 | 1 | `cJob05EelementEnchantAir::preInit` |
| `ACT_JOB_05_ELEMENT_ENCHANT_AIR_WEEK` | 8232 | 0 |  |
| `ACT_JOB_05_ELEMENT_ENCHANT_AIR_PRE` | 8233 | 0 |  |
| `ACT_JOB_05_CLIMB_ENEMY_ATTACK_START` | 8234 | 0 |  |
| `ACT_JOB_05_CLIMB_ENEMY_ATTACK_LOOP` | 8235 | 0 |  |
| `ACT_JOB_05_CLIMB_ENEMY_ATTACK_FORCE_LOOP` | 8236 | 0 |  |
| `ACT_JOB_05_CLIMB_ENEMY_ATTACK_END` | 8237 | 0 |  |
| `_ACT_JOB_05_JOB_NUM` | 8238 | 0 |  |
| `ACT_JOB_05_JOB_NUM` | 46 | 0 |  |
| `ACT_JOB_06_CHANT_S` | 8192 | 0 |  |
| `ACT_JOB_06_CHANT_S_WALK` | 8193 | 0 |  |
| `ACT_JOB_06_SHOT_READY_S` | 8194 | 0 |  |
| `ACT_JOB_06_SHOT_S_00` | 8195 | 0 |  |
| `ACT_JOB_06_SHOT_READY_S_01` | 8196 | 0 |  |
| `ACT_JOB_06_SHOT_S_01` | 8197 | 0 |  |
| `ACT_JOB_06_CHANT_L` | 8198 | 0 |  |
| `ACT_JOB_06_CHANT_L_WALK` | 8199 | 0 |  |
| `ACT_JOB_06_SHOT_READY_L` | 8200 | 0 |  |
| `ACT_JOB_06_SHOT_L_00` | 8201 | 0 |  |
| `ACT_JOB_06_CLIMB_CHANT` | 8202 | 0 |  |
| `ACT_JOB_06_CLIMB_ATTACK_PRE` | 8203 | 0 |  |
| `ACT_JOB_06_CLIMB_ATTACK` | 8204 | 1 | `cJob06PreClimbEnemyAttack::move` |
| `ACT_JOB_06_CLIMB_ATTACK_END` | 8205 | 0 |  |
| `ACT_JOB_06_FLOATING` | 8206 | 1 | `cContextPlayerInfo::checkValidAbility` |
| `ACT_JOB_06_VERTICAL_FLOATING` | 8207 | 1 | `cContextPlayerInfo::checkValidAbility` |
| `ACT_JOB_06_BACKSTEP` | 8208 | 2 | `cPawnActInterEscapeNotice::calcEscaleTypeNotice1BackStep`, `cPawnActInterEscapeNotice::updateTypeBackStep` |
| `ACT_JOB_06_BACKSTEP_NEXT` | 8209 | 4 | `cHmMagicChantCustomBegin::init`, `cHmMagicChantCustomNextChant::init`, `cJob06BackStep::move` |
| `_ACT_JOB_06_JOB_NUM` | 8210 | 0 |  |
| `ACT_JOB_06_JOB_NUM` | 18 | 0 |  |
| `ACT_JOB_07_BASE_S_01` | 8192 | 0 |  |
| `ACT_JOB_07_BASE_S_02` | 8193 | 0 |  |
| `ACT_JOB_07_BASE_S_03` | 8194 | 0 |  |
| `ACT_JOB_07_BASE_S_DELAY_01` | 8195 | 0 |  |
| `ACT_JOB_07_BASE_S_DELAY_02` | 8196 | 0 |  |
| `ACT_JOB_07_BASE_S_DELAY_03` | 8197 | 0 |  |
| `ACT_JOB_07_BASE_AIR_S_00` | 8198 | 0 |  |
| `ACT_JOB_07_BASE_AIR_L_00` | 8199 | 0 |  |
| `ACT_JOB_07_BASE_AIR_L_00_VERTICAL` | 8200 | 0 |  |
| `ACT_JOB_07_BASE_AIR_L_01` | 8201 | 0 |  |
| `ACT_JOB_07_BASE_L_CHARGE` | 8202 | 1 | `cpJob07::makeDamageAttackInfo` |
| `ACT_JOB_07_BASE_L_CHARGE_NEXT` | 8203 | 0 |  |
| `ACT_JOB_07_BASE_L_CHARGE_FINAL` | 8204 | 0 |  |
| `ACT_JOB_07_BASE_L_RELEASE_C00_F00` | 8205 | 2 | `cStateActJob07AttackL::move`, `cpJob07::makeDamageAttackInfo` |
| `ACT_JOB_07_BASE_L_RELEASE_C00_F01` | 8206 | 1 | `cStateActJob07AttackL::move` |
| `ACT_JOB_07_BASE_L_RELEASE_C01_F00` | 8207 | 0 |  |
| `ACT_JOB_07_BASE_L_RELEASE_C01_F01` | 8208 | 0 |  |
| `ACT_JOB_07_BASE_L_RELEASE_C01_F02` | 8209 | 0 |  |
| `ACT_JOB_07_BASE_L_RELEASE_C01_F00_JUST` | 8210 | 0 |  |
| `ACT_JOB_07_BASE_L_RELEASE_C01_F01_JUST` | 8211 | 0 |  |
| `ACT_JOB_07_BASE_L_RELEASE_C01_F02_JUST` | 8212 | 1 | `cpJob07::makeDamageAttackInfo` |
| `ACT_JOB_07_ENDURE` | 8213 | 1 | `cPawnActInterDisableMgr::getDTI` |
| `ACT_JOB_07_CLIMB_ENEMY_ATTACK_START` | 8214 | 0 |  |
| `ACT_JOB_07_CLIMB_ENEMY_ATTACK_START_NEXT` | 8215 | 0 |  |
| `ACT_JOB_07_CLIMB_ENEMY_ATTACK` | 8216 | 0 |  |
| `ACT_JOB_07_CLIMB_ENEMY_ATTACK_END` | 8217 | 0 |  |
| `ACT_JOB_07_CLIMB_ENEMY_ATTACK_L` | 8218 | 0 |  |
| `ACT_JOB_07_CLIMB_ENEMY_ATTACK_L_JUST` | 8219 | 0 |  |
| `ACT_JOB_07_UKEMI` | 8220 | 1 | `uHuman::isEnableTransUkemiAction` |
| `_ACT_JOB_07_JOB_NUM` | 8221 | 0 |  |
| `ACT_JOB_07_JOB_NUM` | 29 | 0 |  |
| `ACT_JOB_08_MAGIC_BOW` | 8192 | 0 |  |
| `ACT_JOB_08_IYASHI_BOW` | 8193 | 0 |  |
| `ACT_JOB_08_MY_HEAL` | 8194 | 0 |  |
| `ACT_JOB_08_MY_HEAL_AIR` | 8195 | 0 |  |
| `ACT_JOB_08_CLIMB_ATTACK` | 8196 | 0 |  |
| `ACT_JOB_08_KICK` | 8197 | 0 |  |
| `ACT_JOB_08_KICK_BACK` | 8198 | 0 |  |
| `ACT_JOB_08_KICK_AIR` | 8199 | 0 |  |
| `ACT_JOB_08_KICK_AIR_BACK` | 8200 | 0 |  |
| `_ACT_JOB_08_JOB_NUM` | 8201 | 0 |  |
| `ACT_JOB_08_JOB_NUM` | 9 | 0 |  |
| `ACT_JOB_09_ATTACK_S_1` | 8192 | 1 | `cJob09AttackS::move` |
| `ACT_JOB_09_ATTACK_S_2` | 8193 | 0 |  |
| `ACT_JOB_09_ATTACK_S_3` | 8194 | 0 |  |
| `ACT_JOB_09_RELEASE_ALCHEMY_PRE` | 8195 | 0 |  |
| `ACT_JOB_09_RELEASE_ALCHEMY` | 8196 | 0 |  |
| `ACT_JOB_09_RELEASE_ALCHEMY_PRE_AIR` | 8197 | 0 |  |
| `ACT_JOB_09_RELEASE_ALCHEMY_AIR` | 8198 | 0 |  |
| `ACT_JOB_09_AVOID_ALCHEMY` | 8199 | 0 |  |
| `ACT_JOB_09_AVOID_ALCHEMY_WITH_LEVER` | 8200 | 0 |  |
| `ACT_JOB_09_SP_ALCHEMY_START` | 8201 | 3 | `cpJob09::after`, `nGUIActionPalette::getMsgIdxNormalSkill`, `uGUIFKeyPalette::getMsgIdxNormalSkill` |
| `ACT_JOB_09_SP_ALCHEMY_LOOP` | 8202 | 0 |  |
| `ACT_JOB_09_SP_ALCHEMY_FINISH` | 8203 | 0 |  |
| `ACT_JOB_09_SP_ALCHEMY_STOP` | 8204 | 0 |  |
| `ACT_JOB_09_AIR_SP_ALCHEMY_START` | 8205 | 1 | `cpJob09::after` |
| `ACT_JOB_09_AIR_SP_ALCHEMY_LOOP` | 8206 | 0 |  |
| `ACT_JOB_09_AIR_SP_ALCHEMY_FINISH` | 8207 | 0 |  |
| `ACT_JOB_09_AIR_SP_ALCHEMY_STOP` | 8208 | 0 |  |
| `ACT_JOB_09_CLIMB_SP_ALCHEMY_START` | 8209 | 1 | `cpJob09::after` |
| `ACT_JOB_09_CLIMB_SP_ALCHEMY_LOOP` | 8210 | 0 |  |
| `ACT_JOB_09_CLIMB_SP_ALCHEMY_FINISH` | 8211 | 0 |  |
| `ACT_JOB_09_CLIMB_SP_ALCHEMY_STOP` | 8212 | 0 |  |
| `ACT_JOB_09_SP_AIR_ATTACK_UNDER` | 8213 | 0 |  |
| `ACT_JOB_09_SP_AIR_ATTACK_FORWARD` | 8214 | 0 |  |
| `ACT_JOB_09_DELAY_ATTACK_1` | 8215 | 0 |  |
| `ACT_JOB_09_DELAY_ATTACK_2` | 8216 | 0 |  |
| `ACT_JOB_09_DELAY_ATTACK_3` | 8217 | 0 |  |
| `ACT_JOB_09_SECOND_JUMP` | 8218 | 2 | `cpJob09::checkCndEnableSecondJump`, `uHuman::checkCliffHang` |
| `_ACT_JOB_09_JOB_NUM` | 8219 | 0 |  |
| `ACT_JOB_09_JOB_NUM` | 27 | 0 |  |
| `ACT_JOB_10_ATTACK_S_1` | 8192 | 0 |  |
| `ACT_JOB_10_ATTACK_S_2` | 8193 | 0 |  |
| `ACT_JOB_10_ATTACK_S_3` | 8194 | 0 |  |
| `ACT_JOB_10_ATTACK_S_1_CHARGED` | 8195 | 0 |  |
| `ACT_JOB_10_ATTACK_S_2_CHARGED` | 8196 | 0 |  |
| `ACT_JOB_10_ATTACK_S_3_CHARGED` | 8197 | 0 |  |
| `ACT_JOB_10_DODGE` | 8198 | 1 | `cPawnActInterEscapeNotice::updateTypeEvasion` |
| `ACT_JOB_10_AIR_ATTACK_1` | 8199 | 0 |  |
| `ACT_JOB_10_AIR_ATTACK_2` | 8200 | 0 |  |
| `ACT_JOB_10_AIR_ATTACK_3` | 8201 | 0 |  |
| `ACT_JOB_10_SUPPORT_PRE` | 8202 | 2 | `cPawnActInterSearchCorePoint::updateInterJob10`, `cPawnActInterSearchMaskPoint::updateInterJob10` |
| `ACT_JOB_10_SUPPORT` | 8203 | 0 |  |
| `ACT_JOB_10_AIR_SUPPORT_PRE` | 8204 | 0 |  |
| `ACT_JOB_10_AIR_SUPPORT` | 8205 | 0 |  |
| `ACT_JOB_10_CLIMB_ATTACK` | 8206 | 0 |  |
| `ACT_JOB_10_CLIMB_ATTACK_END` | 8207 | 0 |  |
| `ACT_JOB_10_NUKE_BOOST_MODE` | 8208 | 2 | `cpJob10::cSpiritManager::decreaseSpirit`, `cpJob10::callbackFantasticBoost` |
| `ACT_JOB_10_SUPPORT_BOOST_MODE` | 8209 | 1 | `cpJob10::cSpiritManager::decreaseSpirit` |
| `ACT_JOB10_RAMPAGE_BEGIN` | 8210 | 0 |  |
| `ACT_JOB10_RAMPAGE_BEGIN_LAND` | 8211 | 0 |  |
| `ACT_JOB10_RAMPAGE_SMALL` | 8212 | 0 |  |
| `ACT_JOB10_RAMPAGE_BIG_00` | 8213 | 0 |  |
| `ACT_JOB10_RAMPAGE_BIG_01` | 8214 | 0 |  |
| `ACT_JOB10_RAMPAGE_BIG_02` | 8215 | 0 |  |
| `ACT_JOB10_LIMIT_BREACK_SUPPORT_PRE` | 8216 | 0 |  |
| `ACT_JOB10_LIMIT_BREACK_SUPPORT` | 8217 | 0 |  |
| `ACT_JOB_10_UKEMI` | 8218 | 1 | `uHuman::isEnableTransUkemiAction` |
| `_ACT_JOB_10_JOB_NUM` | 8219 | 0 |  |
| `ACT_JOB_10_JOB_NUM` | 27 | 0 |  |

### `nHuman::HUMAN_JOB_ROLE`

4 enumerators, 4 named by a rendered body; header `generated/shared/nHuman.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `JOB_ROLE_TANKER` | 0 | 1 | `uHuman::getJobRole` |
| `JOB_ROLE_ATTACKER` | 1 | 1 | `uHuman::getJobRole` |
| `JOB_ROLE_HEALER` | 2 | 1 | `uHuman::getJobRole` |
| `JOB_ROLE_NUM` | 3 | 1 | `cMenuQuickMatch::checkJobBalance` |

### `nHuman::JOB_ENUM`

15 enumerators, 15 named by a rendered body; header `generated/shared/nHuman.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `JOB_ID_NONE` | 255 | 86 | `cContextPlayerInfo::calcBadStatus`, `cContextPlayerInfo::calcGoodStatus`, `cContextPlayerInfo::getDefenseTotal` |
| `JOB_ID_ERROR` | 0 | 13 | `cContextPlayerInfo::calcBadStatus`, `cContextPlayerInfo::calcGoodStatus`, `cContextPlayerInfo::getDefenseTotal` |
| `JOB_ID_TOP` | 1 | 29 | `cCharacterData::stPawnData::setDefaultData`, `cContextPlayerInfo::getDefenseTotal`, `cContextPlayerInfo::reset` |
| `JOB_ID_01` | 1 | 23 | `cCharacterData::stPawnData::setDefaultData`, `cContextInstHm::reset`, `cContextInstPl::reset` |
| `JOB_ID_02` | 2 | 18 | `cPawnActInterActNo::isComboEndCheck`, `cPawnActInterActRapid::isLoopEnd`, `cPawnActInterDamage::isUseKamae` |
| `JOB_ID_03` | 3 | 44 | `cGUIUtility::isEnableEquipIcon`, `cHmActCatchSuccess::init`, `cHumanActEnemyClimbEnd::init` |
| `JOB_ID_04` | 4 | 31 | `cContextPlayerInfo::checkValidAbility`, `cEnemyThinkName::cEnemyThink::checkJob04CsS`, `cHmActCatchSuccess::init` |
| `JOB_ID_05` | 5 | 30 | `cHmActCatchSuccess::init`, `cHumanActEnemyClimbEnd::init`, `cPawnActInterActEnchant::isEnableActInterPre` |
| `JOB_ID_06` | 6 | 42 | `cContextPlayerInfo::checkValidAbility`, `cHmActCatchSuccess::init`, `cHmFreeMagic::final` |
| `JOB_ID_07` | 7 | 25 | `cContextPlayerInfo::checkValidAbility`, `cHmActCatchSuccess::init`, `cHumanActShrinkLanding::init` |
| `JOB_ID_08` | 8 | 17 | `cPlActWpnBow::checkUp_Shot`, `cPlActWpnBow::getMoveSpeed`, `cPlActWpnBow::initCharge` |
| `JOB_ID_09` | 9 | 23 | `cGUIUtility::isEnableEquipIcon`, `cPawnActInterActEnchant::isEnableActInterPre`, `cPawnActInterCommon::updateInter` |
| `JOB_ID_10` | 10 | 34 | `cContextPlayerInfo::setNormalSkillLvJob`, `cHumanActShrinkLanding::init`, `cJob10AirSupportAct::init` |
| `JOB_ID_END` | 11 | 22 | `cCharacterData::stPawnData::setDefaultData`, `cContextPlayerInfo::reset`, `cContextPlayerInfo::resetCustomSkillLv` |
| `JOB_ID_NUM` | 10 | 10 | `cContextPlayerInfo::getDefenseTotal`, `cContextPlayerInfo::reset`, `cHumanActId::getCustomSkillActNo` |
<!-- feature:jobs-enums end -->
