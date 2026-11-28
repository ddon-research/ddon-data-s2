# `nHumanBow::cBowActParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nHumanBow::cBowActParam : MtObject` |
| Size | 424 bytes (0x1a8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nHumanBow.h` |
| Reached from | [`rBowActParamList`](../../resource-classes/game-data-other/rBowActParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `cameraNoA` | `s32` |  |  |
| 0xc | `cameraNoB` | `s32` |  |  |
| 0x10 | `cameraShotA` | `s32` |  |  |
| 0x14 | `cameraShotB` | `s32` |  |  |
| 0x18 | `cameraNoCharge` | `s32` |  |  |
| 0x1c | `camShotEndFrame` | `f32` |  |  |
| 0x20 | `shootType` | `nHumanBow::cBowActParam::SHOOT_TYPE` |  |  |
| 0x24 | `shootDirType` | `nHumanBow::cBowActParam::SHOOT_DIR_TYPE` |  |  |
| 0x28 | `shootDelayTime` | `f32` |  |  |
| 0x2c | `criticalDisNear` | `f32` |  |  |
| 0x30 | `criticalDisFar` | `f32` |  |  |
| 0x34 | `chargeFrames` | `f32[5]` |  |  |
| 0x48 | `chargeJustFrames` | `f32[5]` |  |  |
| 0x5c | `chargeArrowUseNum` | `s8[5]` |  |  |
| 0x61 | `defaultOceArrowUseNum` | `s8` |  |  |
| 0x64 | `maxChargeLv` | `u32` |  |  |
| 0x68 | `usableLv` | `u32` |  |  |
| 0x6c | `customId` | `u32` |  |  |
| 0x70 | `staminaId` | `s32` |  |  |
| 0x74 | `staminaWaitId` | `s32` |  |  |
| 0x78 | `isStaminaRecoverDisable` | `bool` |  |  |
| 0x79 | `isFastReload` | `bool` |  |  |
| 0x7a | `isFastExplosionReload` | `bool` |  |  |
| 0x7b | `isRestArrowAllUse` | `bool` |  |  |
| 0x7c | `isOcdAdjust` | `bool` |  |  |
| 0x80 | `changeSpeed` | `f32` |  |  |
| 0x84 | `shotWait` | `f32` |  |  |
| 0x88 | `chargeBgnFrameShot` | `f32` |  |  |
| 0x8c | `chargeBgnFrameChange` | `f32` |  |  |
| 0x90 | `checkLength` | `f32` |  |  |
| 0x94 | `lockOnType` | `nDDOModel::LOCKON_TARGET_TYPE` |  |  |
| 0x98 | `lockOnNum` | `u32` |  |  |
| 0x9c | `lockOnFlag` | `u32` |  |  |
| 0xa0 | `isLockOnContinue` | `bool` |  |  |
| 0xa1 | `isSlaveNoCreateShl` | `bool` |  |  |
| 0xa2 | `isNetWorkShl` | `bool` |  |  |
| 0xa3 | `isJustShot` | `bool` |  |  |
| 0xa4 | `isClacMatrix` | `bool` |  |  |
| 0xa5 | `isArrowNumScale` | `bool` |  |  |
| 0xa8 | `fallCircleRadius` | `f32` |  |  |
| 0xac | `mgcChargeSpeed` | `f32` |  |  |
| 0xb0 | `mgcBonusRate` | `f32` |  |  |
| 0xb4 | `mgcCharge1` | `f32` |  |  |
| 0xb8 | `mgcCharge2` | `f32` |  |  |
| 0xbc | `mgcChargeNearRate` | `f32` |  |  |
| 0xc0 | `mgcChargeFarRate` | `f32` |  |  |
| 0xc4 | `mgcChargeJustFrame` | `f32` |  |  |
| 0xc8 | `mgcChargeRateHumanEnemy` | `f32` |  |  |
| 0xcc | `addHealHate` | `f32` |  |  |
| 0xd0 | `mgcNoUseDamageAdjust` | `bool` |  |  |
| 0xd1 | `isCoreSearch` | `bool` |  |  |
| 0xd4 | `coreSearchRadius` | `u32` |  |  |
| 0xd8 | `coreSearchNodeNo` | `u32` |  |  |
| 0xe0 | `shootCtrlList` | `MtArray` | 32 |  |
| 0x100 | `accurateWait` | `f32` |  |  |
| 0x104 | `accurateWalk` | `f32` |  |  |
| 0x108 | `accurateRun` | `f32` |  |  |
| 0x10c | `accurateJump` | `f32` |  |  |
| 0x110 | `accurateFall` | `f32` |  |  |
| 0x114 | `asjParamType` | `nHumanBow::cBowActParam::ASJ_PARAM_TYPE` |  |  |
| 0x118 | `asjOption` | `u32` |  |  |
| 0x11c | `abilityFlag` | `u32` |  |  |
| 0x120 | `isShotRetNml` | `bool` |  |  |
| 0x121 | `isWalk` | `bool` |  |  |
| 0x122 | `isRun` | `bool` |  |  |
| 0x123 | `isMovingJump` | `bool` |  |  |
| 0x124 | `isVJump` | `bool` |  |  |
| 0x125 | `isMovingShot` | `bool` |  |  |
| 0x126 | `isAirShot` | `bool` |  |  |
| 0x127 | `isShootingJump` | `bool` |  |  |
| 0x128 | `isChangeMot` | `bool` |  |  |
| 0x129 | `isDispAimSight` | `bool` |  |  |
| 0x12a | `isUpperRotXFix` | `bool` |  |  |
| 0x12b | `isArrowCamera` | `bool` |  |  |
| 0x12c | `isAITactics` | `bool` |  |  |
| 0x12d | `isCmcPosUse` | `bool` |  |  |
| 0x12e | `isEndStamina0Wait` | `bool` |  |  |
| 0x12f | `isParabolaLine` | `bool` |  |  |
| 0x130 | `isFallCircle` | `bool` |  |  |
| 0x131 | `isNoAir` | `bool` |  |  |
| 0x132 | `motBgn_Up` | `u8` |  |  |
| 0x133 | `motBgn_Low` | `u8` |  |  |
| 0x134 | `motEnd_Up` | `u8` |  |  |
| 0x135 | `motEnd_Low` | `u8` |  |  |
| 0x136 | `motTurnL` | `u8` |  |  |
| 0x137 | `motTurnR` | `u8` |  |  |
| 0x138 | `motJumpBgn` | `u8[2]` |  |  |
| 0x13a | `motJumpNow` | `u8[2]` |  |  |
| 0x13c | `motJumpEnd` | `u8[2]` |  |  |
| 0x13e | `motFall` | `u8` |  |  |
| 0x13f | `motWait_Low` | `u8` |  |  |
| 0x140 | `motWait_Up` | `u8` |  |  |
| 0x141 | `motWaitShot_Up` | `u8` |  |  |
| 0x142 | `motWaitShot_Low` | `u8` |  |  |
| 0x143 | `motRunShotL` | `u8` |  |  |
| 0x144 | `motChange_UpWait` | `u8` |  |  |
| 0x145 | `motChange_Up` | `u8[4]` |  |  |
| 0x149 | `motChange_Low` | `u8` |  |  |
| 0x14a | `motFinishShot_Up` | `u8` |  |  |
| 0x14b | `motFinishShot_Low` | `u8` |  |  |
| 0x14c | `epvIndex` | `s8` |  |  |
| 0x14d | `epvNoCharge` | `s8` |  |  |
| 0x14e | `epvNoChargeComp` | `s8` |  |  |
| 0x14f | `epvNoChargeStart` | `s8` |  |  |
| 0x150 | `epvIndexSkill` | `s8` |  |  |
| 0x151 | `epvNoShot` | `s8` |  |  |
| 0x152 | `epvNoChargeShotCs` | `s8[5]` |  |  |
| 0x157 | `epvNoChargeCompCs` | `s8[5]` |  |  |
| 0x15c | `epvNoFilter` | `s8` |  |  |
| 0x15d | `epvNoScope` | `s8` |  |  |
| 0x15e | `epvNoJustShot` | `s8` |  |  |
| 0x160 | `cmnCSFilter` | `nHumanBow::cBowActParam::CS_FILTER` |  |  |
| 0x164 | `efOption` | `u32` |  |  |
| 0x168 | `seType` | `nHumanBow::cBowActParam::SE_TYPE` |  |  |
| 0x16c | `seNoShot` | `s16` |  |  |
| 0x16e | `seNoChargeBgn` | `s16` |  |  |
| 0x170 | `seNoChargeCmp` | `s16[5]` |  |  |
| 0x17a | `seNoChargeEnd` | `s16` |  |  |
| 0x17c | `seNoSkillBgn` | `s16` |  |  |
| 0x17e | `seNoSkillEnd` | `s16` |  |  |
| 0x180 | `seNoLockOn` | `s16` |  |  |
| 0x182 | `seNoScopeBgn` | `s16` |  |  |
| 0x184 | `seNoScopeEnd` | `s16` |  |  |
| 0x188 | `seOption` | `u32` |  |  |
| 0x18c | `castType` | `nDDOGame::ELEMENT_TYPE` |  |  |
| 0x190 | `motWalk_Low` | `u8[4]` |  |  |
| 0x194 | `motRun_Low` | `u8[4]` |  |  |
| 0x198 | `motWalk_Up` | `u8[4]` |  |  |
| 0x19c | `motRun_Up` | `u8[4]` |  |  |
| 0x1a0 | `motWalkShot` | `u8[4]` |  |  |
| 0x1a4 | `motRunShot` | `u8[4]` |  |  |

## Enums

### `nDDOGame::ELEMENT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ELEMENT_TYPE_INVALID` | 0 |  |
| `ELEMENT_TYPE_INIT` | 1 |  |
| `ELEMENT_TYPE_START_ELEMENT` | 2 |  |
| `ELEMENT_TYPE_NONE` | 1 |  |
| `ELEMENT_TYPE_FIRE` | 2 |  |
| `ELEMENT_TYPE_ICE` | 3 |  |
| `ELEMENT_TYPE_THUNDER` | 4 |  |
| `ELEMENT_TYPE_HOLY` | 5 |  |
| `ELEMENT_TYPE_DARK` | 6 |  |
| `ELEMENT_TYPE_NUM` | 7 |  |
| `ELEMENT_TYPE_ELEMENT_NUM` | 5 |  |

### `nDDOModel::LOCKON_TARGET_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_COMMON` | 0 |  |
| `TYPE_ATTACK` | 1 |  |
| `TYPE_SUPPORT` | 2 |  |
| `TYPE_NO_EFF` | 3 |  |

### `nHumanBow::cBowActParam::ASJ_PARAM_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ASJ_PARAM_NONE` | -1 |  |
| `ASJ_PARAM_0` | 0 |  |
| `ASJ_PARAM_1` | 1 |  |
| `ASJ_PARAM_2` | 2 |  |
| `ASJ_PARAM_3` | 3 |  |

### `nHumanBow::cBowActParam::CS_FILTER`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CS_FILTER_NONE` | 0 |  |
| `CS_FILTER_EFCT_0` | 1 |  |

### `nHumanBow::cBowActParam::SE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SE_SKILL` | 0 |  |
| `SE_CMN` | 1 |  |

### `nHumanBow::cBowActParam::SHOOT_DIR_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHOOT_DIR_CAMERA` | 0 |  |
| `SHOOT_DIR_BOW` | 1 |  |

### `nHumanBow::cBowActParam::SHOOT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHOOT_BOW` | 0 |  |
| `SHOOT_FALL` | 1 |  |

## Where the code reads it

- `cPlActWpnBow::searchBowActParam` (`shared/cHumanActBow.cpp`)
- `cPlActWpnBow::setUpperShotMotion` (`shared/cHumanActBow.cpp`)
- `nHumanBow::cBowActParam::MyDTI::newInstance` (`shared/nHumanBow.cpp`)
- `rBowActParamList::getParam` (`shared/rBowActParamList.cpp`)
- `sPlayerManager::getBowActParam` (`shared/sPlayerManager.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rBowActParamList`](../../resource-classes/game-data-other/rBowActParamList.md)

<!-- data-model:generated end -->
