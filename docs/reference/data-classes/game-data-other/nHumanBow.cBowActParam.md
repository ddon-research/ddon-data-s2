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
| 0x8 | `cameraNoA` | `s32` |  | The first aiming camera. *(inferred: the name)* |
| 0xc | `cameraNoB` | `s32` |  | The second aiming camera. *(inferred: the name)* |
| 0x10 | `cameraShotA` | `s32` |  | The first camera after the shot. *(inferred: the name)* |
| 0x14 | `cameraShotB` | `s32` |  | The second camera after the shot. *(inferred: the name)* |
| 0x18 | `cameraNoCharge` | `s32` |  | The camera while charging. *(inferred: the name)* |
| 0x1c | `camShotEndFrame` | `f32` |  | The frame the shot camera ends. *(inferred: the name)* |
| 0x20 | `shootType` | `nHumanBow::cBowActParam::SHOOT_TYPE` |  | How it shoots (`SHOOT_TYPE`). *(inferred: the name)* |
| 0x24 | `shootDirType` | `nHumanBow::cBowActParam::SHOOT_DIR_TYPE` |  | Where it aims (`SHOOT_DIR_TYPE`). *(inferred: the name)* |
| 0x28 | `shootDelayTime` | `f32` |  | The delay before the arrow leaves. *(inferred: the name)* |
| 0x2c | `criticalDisNear` | `f32` |  | The near end of the critical range. *(inferred: the name)* |
| 0x30 | `criticalDisFar` | `f32` |  | The far end of the critical range. *(inferred: the name)* |
| 0x34 | `chargeFrames` | `f32[5]` |  | The frames of each of five charge levels. *(inferred: the name)* |
| 0x48 | `chargeJustFrames` | `f32[5]` |  | The perfect-timing window of each level. *(inferred: the name)* |
| 0x5c | `chargeArrowUseNum` | `s8[5]` |  | The arrows each level uses. *(inferred: the name)* |
| 0x61 | `defaultOceArrowUseNum` | `s8` |  | The arrows used without charge. *(inferred: the name)* |
| 0x64 | `maxChargeLv` | `u32` |  | The highest charge level. *(inferred: the name)* |
| 0x68 | `usableLv` | `u32` |  | The level needed to use it. *(inferred: the name)* |
| 0x6c | `customId` | `u32` |  | A custom skill id. *(inferred: the name)* |
| 0x70 | `staminaId` | `s32` |  | The stamina cost row. *(inferred: the name)* |
| 0x74 | `staminaWaitId` | `s32` |  | The stamina cost row while waiting. *(inferred: the name)* |
| 0x78 | `isStaminaRecoverDisable` | `bool` |  | Stamina does not recover meanwhile. *(inferred: the name)* |
| 0x79 | `isFastReload` | `bool` |  | Fast reload. *(inferred: the name)* |
| 0x7a | `isFastExplosionReload` | `bool` |  | Fast reload of explosive arrows. *(inferred: the name)* |
| 0x7b | `isRestArrowAllUse` | `bool` |  | The last shot uses all remaining arrows. *(inferred: the name)* |
| 0x7c | `isOcdAdjust` | `bool` |  | The damage adjustment is on. *(inferred: the name)* |
| 0x80 | `changeSpeed` | `f32` |  | The speed of the change of motion. *(inferred: the name)* |
| 0x84 | `shotWait` | `f32` |  | The wait after a shot. *(inferred: the name)* |
| 0x88 | `chargeBgnFrameShot` | `f32` |  | The frame charging starts after a shot. *(inferred: the name)* |
| 0x8c | `chargeBgnFrameChange` | `f32` |  | The frame charging starts after a change. *(inferred: the name)* |
| 0x90 | `checkLength` | `f32` |  | The aim check's length. *(inferred: the name)* |
| 0x94 | `lockOnType` | `nDDOModel::LOCKON_TARGET_TYPE` |  | The targets it locks on to (`nDDOModel::LOCKON_TARGET_TYPE`). *(inferred: the name)* |
| 0x98 | `lockOnNum` | `u32` |  | The most targets locked at once. *(inferred: the name)* |
| 0x9c | `lockOnFlag` | `u32` |  | Lock-on flags. *(inferred: the name)* |
| 0xa0 | `isLockOnContinue` | `bool` |  | The lock-on stays. *(inferred: the name)* |
| 0xa1 | `isSlaveNoCreateShl` | `bool` |  | A copy on another client creates no projectile. *(inferred: the name)* |
| 0xa2 | `isNetWorkShl` | `bool` |  | The projectile is synced over the network. *(inferred: the name)* |
| 0xa3 | `isJustShot` | `bool` |  | A perfect-timing shot exists. *(inferred: the name)* |
| 0xa4 | `isClacMatrix` | `bool` |  | The aim matrix is calculated. *(inferred: the name)* |
| 0xa5 | `isArrowNumScale` | `bool` |  | Damage scales with the arrows. *(inferred: the name)* |
| 0xa8 | `fallCircleRadius` | `f32` |  | The radius of the landing circle. *(inferred: the name)* |
| 0xac | `mgcChargeSpeed` | `f32` |  | The speed of a magick charge. *(inferred: the name)* |
| 0xb0 | `mgcBonusRate` | `f32` |  | The bonus of a magick charge. *(inferred: the name)* |
| 0xb4 | `mgcCharge1` | `f32` |  | The first magick charge level. *(inferred: the name)* |
| 0xb8 | `mgcCharge2` | `f32` |  | The second magick charge level. *(inferred: the name)* |
| 0xbc | `mgcChargeNearRate` | `f32` |  | The charge rate near. *(inferred: the name)* |
| 0xc0 | `mgcChargeFarRate` | `f32` |  | The charge rate far. *(inferred: the name)* |
| 0xc4 | `mgcChargeJustFrame` | `f32` |  | The perfect-timing window of the magick charge. *(inferred: the name)* |
| 0xc8 | `mgcChargeRateHumanEnemy` | `f32` |  | The charge rate against human enemies. *(inferred: the name)* |
| 0xcc | `addHealHate` | `f32` |  | The aggro a heal adds. *(inferred: the name)* |
| 0xd0 | `mgcNoUseDamageAdjust` | `bool` |  | No damage adjustment for magick. *(inferred: the name)* |
| 0xd1 | `isCoreSearch` | `bool` |  | It searches for a weak point (core). *(inferred: the name)* |
| 0xd4 | `coreSearchRadius` | `u32` |  | The search radius. *(inferred: the name)* |
| 0xd8 | `coreSearchNodeNo` | `u32` |  | The node the search starts from. *(inferred: the name)* |
| 0xe0 | `shootCtrlList` | `MtArray` | 32 | The shot controls. *(inferred: the name)* |
| 0x100 | `accurateWait` | `f32` |  | The accuracy while standing. *(inferred: the name)* |
| 0x104 | `accurateWalk` | `f32` |  | The accuracy while walking. *(inferred: the name)* |
| 0x108 | `accurateRun` | `f32` |  | The accuracy while running. *(inferred: the name)* |
| 0x10c | `accurateJump` | `f32` |  | The accuracy while jumping. *(inferred: the name)* |
| 0x110 | `accurateFall` | `f32` |  | The accuracy while falling. *(inferred: the name)* |
| 0x114 | `asjParamType` | `nHumanBow::cBowActParam::ASJ_PARAM_TYPE` |  | The kind of auto aim (`ASJ_PARAM_TYPE`). *(inferred: the name)* |
| 0x118 | `asjOption` | `u32` |  | Auto-aim options. *(inferred: the name)* |
| 0x11c | `abilityFlag` | `u32` |  | Augment flags. *(inferred: the name)* |
| 0x120 | `isShotRetNml` | `bool` |  | It returns to normal after the shot. *(inferred: the name)* |
| 0x121 | `isWalk` | `bool` |  | It can walk while aiming. *(inferred: the name)* |
| 0x122 | `isRun` | `bool` |  | It can run while aiming. *(inferred: the name)* |
| 0x123 | `isMovingJump` | `bool` |  | It can jump while moving. *(inferred: the name)* |
| 0x124 | `isVJump` | `bool` |  | It can jump straight up. *(inferred: the name)* |
| 0x125 | `isMovingShot` | `bool` |  | It can shoot while moving. *(inferred: the name)* |
| 0x126 | `isAirShot` | `bool` |  | It can shoot in the air. *(inferred: the name)* |
| 0x127 | `isShootingJump` | `bool` |  | It can jump while shooting. *(inferred: the name)* |
| 0x128 | `isChangeMot` | `bool` |  | It changes motion. *(inferred: the name)* |
| 0x129 | `isDispAimSight` | `bool` |  | It shows the sight. *(inferred: the name)* |
| 0x12a | `isUpperRotXFix` | `bool` |  | The upper body's pitch is fixed. *(inferred: the name)* |
| 0x12b | `isArrowCamera` | `bool` |  | The camera follows the arrow. *(inferred: the name)* |
| 0x12c | `isAITactics` | `bool` |  | Pawns use it. *(inferred: the name)* |
| 0x12d | `isCmcPosUse` | `bool` |  | It uses the camera position. *(inferred: the name)* |
| 0x12e | `isEndStamina0Wait` | `bool` |  | It waits when stamina runs out. *(inferred: the name)* |
| 0x12f | `isParabolaLine` | `bool` |  | It shows the arc. *(inferred: the name)* |
| 0x130 | `isFallCircle` | `bool` |  | It shows the landing circle. *(inferred: the name)* |
| 0x131 | `isNoAir` | `bool` |  | Not in the air. *(inferred: the name)* |
| 0x132 | `motBgn_Up` | `u8` |  | The upper body's start motion. *(inferred: the name)* |
| 0x133 | `motBgn_Low` | `u8` |  | The lower body's start motion. *(inferred: the name)* |
| 0x134 | `motEnd_Up` | `u8` |  | The upper body's end motion. *(inferred: the name)* |
| 0x135 | `motEnd_Low` | `u8` |  | The lower body's end motion. *(inferred: the name)* |
| 0x136 | `motTurnL` | `u8` |  | The turn left motion. *(inferred: the name)* |
| 0x137 | `motTurnR` | `u8` |  | The turn right motion. *(inferred: the name)* |
| 0x138 | `motJumpBgn` | `u8[2]` |  | The jump's start motions. *(inferred: the name)* |
| 0x13a | `motJumpNow` | `u8[2]` |  | The jump's motions in the air. *(inferred: the name)* |
| 0x13c | `motJumpEnd` | `u8[2]` |  | The jump's landing motions. *(inferred: the name)* |
| 0x13e | `motFall` | `u8` |  | The fall motion. *(inferred: the name)* |
| 0x13f | `motWait_Low` | `u8` |  | The lower body's wait motion. *(inferred: the name)* |
| 0x140 | `motWait_Up` | `u8` |  | The upper body's wait motion. *(inferred: the name)* |
| 0x141 | `motWaitShot_Up` | `u8` |  | The upper body's shot from waiting. *(inferred: the name)* |
| 0x142 | `motWaitShot_Low` | `u8` |  | The lower body's shot from waiting. *(inferred: the name)* |
| 0x143 | `motRunShotL` | `u8` |  | The shot while running. *(inferred: the name)* |
| 0x144 | `motChange_UpWait` | `u8` |  | The upper body's change from waiting. *(inferred: the name)* |
| 0x145 | `motChange_Up` | `u8[4]` |  | The upper body's change motions. *(inferred: the name)* |
| 0x149 | `motChange_Low` | `u8` |  | The lower body's change motion. *(inferred: the name)* |
| 0x14a | `motFinishShot_Up` | `u8` |  | The upper body's finishing shot. *(inferred: the name)* |
| 0x14b | `motFinishShot_Low` | `u8` |  | The lower body's finishing shot. *(inferred: the name)* |
| 0x14c | `epvIndex` | `s8` |  | The effect set. *(inferred: the name)* |
| 0x14d | `epvNoCharge` | `s8` |  | The charging effect. *(inferred: the name)* |
| 0x14e | `epvNoChargeComp` | `s8` |  | The full-charge effect. *(inferred: the name)* |
| 0x14f | `epvNoChargeStart` | `s8` |  | The charge's start effect. *(inferred: the name)* |
| 0x150 | `epvIndexSkill` | `s8` |  | The skill's effect set. *(inferred: the name)* |
| 0x151 | `epvNoShot` | `s8` |  | The shot's effect. *(inferred: the name)* |
| 0x152 | `epvNoChargeShotCs` | `s8[5]` |  | The shot effect per charge level. *(inferred: the name)* |
| 0x157 | `epvNoChargeCompCs` | `s8[5]` |  | The full-charge effect per level. *(inferred: the name)* |
| 0x15c | `epvNoFilter` | `s8` |  | The screen filter effect. *(inferred: the name)* |
| 0x15d | `epvNoScope` | `s8` |  | The scope effect. *(inferred: the name)* |
| 0x15e | `epvNoJustShot` | `s8` |  | The perfect-timing shot's effect. *(inferred: the name)* |
| 0x160 | `cmnCSFilter` | `nHumanBow::cBowActParam::CS_FILTER` |  | The shared charge filter (`CS_FILTER`). *(inferred: the name)* |
| 0x164 | `efOption` | `u32` |  | Effect options. *(inferred: the name)* |
| 0x168 | `seType` | `nHumanBow::cBowActParam::SE_TYPE` |  | The sound set (`SE_TYPE`). *(inferred: the name)* |
| 0x16c | `seNoShot` | `s16` |  | The shot's sound. *(inferred: the name)* |
| 0x16e | `seNoChargeBgn` | `s16` |  | The charge's start sound. *(inferred: the name)* |
| 0x170 | `seNoChargeCmp` | `s16[5]` |  | The full-charge sound per level. *(inferred: the name)* |
| 0x17a | `seNoChargeEnd` | `s16` |  | The charge's end sound. *(inferred: the name)* |
| 0x17c | `seNoSkillBgn` | `s16` |  | The skill's start sound. *(inferred: the name)* |
| 0x17e | `seNoSkillEnd` | `s16` |  | The skill's end sound. *(inferred: the name)* |
| 0x180 | `seNoLockOn` | `s16` |  | The lock-on sound. *(inferred: the name)* |
| 0x182 | `seNoScopeBgn` | `s16` |  | The scope's start sound. *(inferred: the name)* |
| 0x184 | `seNoScopeEnd` | `s16` |  | The scope's end sound. *(inferred: the name)* |
| 0x188 | `seOption` | `u32` |  | Sound options. *(inferred: the name)* |
| 0x18c | `castType` | `nDDOGame::ELEMENT_TYPE` |  | The element it casts (`nDDOGame::ELEMENT_TYPE`). *(inferred: the name)* |
| 0x190 | `motWalk_Low` | `u8[4]` |  | The lower body's walk motions. *(inferred: the name)* |
| 0x194 | `motRun_Low` | `u8[4]` |  | The lower body's run motions. *(inferred: the name)* |
| 0x198 | `motWalk_Up` | `u8[4]` |  | The upper body's walk motions. *(inferred: the name)* |
| 0x19c | `motRun_Up` | `u8[4]` |  | The upper body's run motions. *(inferred: the name)* |
| 0x1a0 | `motWalkShot` | `u8[4]` |  | The shots while walking. *(inferred: the name)* |
| 0x1a4 | `motRunShot` | `u8[4]` |  | The shots while running. *(inferred: the name)* |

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

## Values

The reconstruction's own `load` ran over 2 files of the resource classes that hold `nHumanBow::cBowActParam`; no value of `nHumanBow::cBowActParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPlActWpnBow::checkUp_Change` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::moveUp_Change` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::searchBowActParam` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::setUpperShotMotion` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `rBowActParamList::getParam` (`recompilation/src/DD_ONLINE/prog/rBowActParamList.cpp`)
- `sPlayerManager::getBowActParam` (`recompilation/src/DD_ONLINE/prog/sPlayerManager.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rBowActParamList`](../../resource-classes/game-data-other/rBowActParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rBowActParamList`](../../resource-classes/game-data-other/rBowActParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap.json`](/client/02030004-v2/game_common/obj/pl/pl000000/param/bowparam/job03_bow_param.bap.json).
