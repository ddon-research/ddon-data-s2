# `cShlParamBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cShlParamBase : MtObject` |
| Size | 352 bytes (0x160), a class |
| Header | `recompilation/src/DD_ONLINE/prog/uShlBase.h` |
| Reached from | [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `axis` | `nShlBase::SHL_AXIS` |  | The axis it moves along (`nShlBase::SHL_AXIS`). *(inferred: the name)* |
| 0xc | `shlSetType` | `cShlParamBase::SET_TYPE` |  | How it is placed when it spawns (`SET_TYPE`). *(inferred: the name)* |
| 0x10 | `groundCkHeight` | `f32` |  | The height above which it checks for ground. *(inferred: the name)* |
| 0x14 | `groundOfs` | `f32` |  | Its offset from the ground. *(inferred: the name)* |
| 0x20 | `rotSpd` | `MtVector3` | 16 | Its spin per axis. *(inferred: the name)* |
| 0x30 | `isNoUseScale` | `bool` |  | It ignores the owner's scale. *(inferred: the name)* |
| 0x34 | `scale` | `f32` |  | Its scale. *(inferred: the name)* |
| 0x38 | `initWaitFrame` | `f32` |  | Frames before it starts. *(inferred: the name)* |
| 0x3c | `camResType` | `cShlParamBase::CAM_RES_TYPE` |  | Where its camera data comes from (`CAM_RES_TYPE`). *(inferred: the name)* |
| 0x40 | `cameraNo` | `s32` |  | The camera it uses. *(inferred: the name)* |
| 0x44 | `limitID` | `nShlBase::LIMIT_ID` |  | The limit group that caps how many exist (`nShlBase::LIMIT_ID`). *(inferred: the name)* |
| 0x48 | `shlID` | `nShlBase::SHL_ID` |  | The projectile's kind (`nShlBase::SHL_ID`). *(inferred: the name)* |
| 0x4c | `shlOption` | `u32` |  | Option bits. *(inferred: the name)* |
| 0x50 | `shlAbilityOption` | `u32` |  | Augment option bits. *(inferred: the name)* |
| 0x54 | `shlDeleteBit` | `u32` |  | When it is deleted. *(inferred: the name)* |
| 0x58 | `noDamageShlID` | `nShlBase::SHL_ID` |  | The kind it turns into on no damage. *(inferred: the name)* |
| 0x5c | `noHitShlID` | `nShlBase::SHL_ID` |  | The kind it turns into on no hit. *(inferred: the name)* |
| 0x60 | `isTimeDie` | `bool` |  | It dies after `dieFrame`. *(inferred: the name)* |
| 0x64 | `dieFrame` | `f32` |  | Its life in frames. *(inferred: the name)* |
| 0x68 | `shlNoDie` | `s32` |  | The projectile it spawns on death. *(inferred: the name)* |
| 0x6c | `findGroundHeight` | `f32` |  | How far down it looks for ground. *(inferred: the name)* |
| 0x70 | `dieFramePutTypeEx` | `f32` |  | A second life for a placed projectile. *(inferred: the name)* |
| 0x74 | `isBreak` | `bool` |  | It can be broken. *(inferred: the name)* |
| 0x78 | `shlNoBreak` | `s32` |  | The projectile it spawns when broken. *(inferred: the name)* |
| 0x7c | `dmgShlNo` | `s32` |  | The projectile its damage spawns. *(inferred: the name)* |
| 0x80 | `dmgShlInterval` | `f32` |  | The interval of that damage. *(inferred: the name)* |
| 0x84 | `damageAttr` | `u32` |  | Damage attribute bits. *(inferred: the name)* |
| 0x88 | `isUseHitGroup` | `bool` |  | It uses a hit group. *(inferred: the name)* |
| 0x8c | `hitGroup` | `u32` |  | The hit group: one hit per group. *(inferred: the name)* |
| 0x90 | `isAtkFlgKibakuNoHit` | `bool` |  | An explosion (kibaku) does not hit with it. *(inferred: the name)* |
| 0x91 | `isShotWallCheck` | `bool` |  | It checks for walls when shot. *(inferred: the name)* |
| 0x94 | `shotWallJnt` | `s32` |  | The joint the wall check starts from. *(inferred: the name)* |
| 0x98 | `changeActToDieFrame` | `f32` |  | Frames before it switches to dying. *(inferred: the name)* |
| 0x9c | `seq_0` | `s32` |  | The first attack's sequence. *(inferred: the name)* |
| 0xa0 | `at_0` | `s32` |  | The first attack's attack id. *(inferred: the name)* |
| 0xa4 | `shared_uid_0` | `s32` |  | The first attack's shared id. *(inferred: the name)* |
| 0xa8 | `colTimer_0` | `f32` |  | The first attack's collision timer. *(inferred: the name)* |
| 0xac | `seq_1` | `s32` |  | The second attack's sequence. *(inferred: the name)* |
| 0xb0 | `at_1` | `s32` |  | The second attack's attack id. *(inferred: the name)* |
| 0xb4 | `shared_uid_1` | `s32` |  | The second attack's shared id. *(inferred: the name)* |
| 0xb8 | `colTimer_1` | `f32` |  | The second attack's collision timer. *(inferred: the name)* |
| 0xbc | `seq_2` | `s32` |  | The third attack's sequence. *(inferred: the name)* |
| 0xc0 | `at_2` | `s32` |  | The third attack's attack id. *(inferred: the name)* |
| 0xc4 | `shared_uid_2` | `s32` |  | The third attack's shared id. *(inferred: the name)* |
| 0xc8 | `noticeType` | `nShlBase::NOTICE_SHL_ID` |  | The warning it raises (`NOTICE_SHL_ID`). *(inferred: the name)* |
| 0xcc | `noticeTime` | `f32` |  | The warning's lead time. *(inferred: the name)* |
| 0xd0 | `maxHitCount` | `s32` |  | The most hits it lands. *(inferred: the name)* |
| 0xd4 | `isMaxHitDie` | `bool` |  | It dies at `maxHitCount`. *(inferred: the name)* |
| 0xd8 | `colCustomId` | `s32` |  | A custom collision id. *(inferred: the name)* |
| 0xdc | `criticalBit` | `u8` |  | Critical-hit bits. *(inferred: the name)* |
| 0xe0 | `epvResType` | `cShlParamBase::RESOURCE_TYPE` |  | Which effect provider it uses (`RESOURCE_TYPE`). *(inferred: the name)* |
| 0xe4 | `epvIndex` | `s32` |  | The effect set's index. *(inferred: the name)* |
| 0xe8 | `epvNoShot` | `s32` |  | The effect when shot. *(inferred: the name)* |
| 0xec | `epvNoShl` | `s32` |  | The effect while flying. *(inferred: the name)* |
| 0xf0 | `epvNoHit` | `s32` |  | The effect on a hit. *(inferred: the name)* |
| 0xf4 | `epvNoFinish` | `s32` |  | The effect when it ends. *(inferred: the name)* |
| 0xf8 | `epvNoCheckIn` | `s32` |  | The effect on a check. *(inferred: the name)* |
| 0xfc | `epvCheckInterval` | `f32` |  | The interval of that check. *(inferred: the name)* |
| 0x100 | `hitMarkType` | `cShlParamBase::HIT_MARK_TYPE` |  | The hit mark it leaves (`HIT_MARK_TYPE`). *(inferred: the name)* |
| 0x104 | `efOption` | `u32` |  | Effect options. *(inferred: the name)* |
| 0x108 | `padVib` | `s32` |  | The pad vibration when shot. *(inferred: the name)* |
| 0x10c | `padVibHit` | `s32` |  | The vibration on a hit. *(inferred: the name)* |
| 0x110 | `padVibEnd` | `s32` |  | The vibration when it ends. *(inferred: the name)* |
| 0x114 | `padVibOption` | `u32` |  | Vibration options. *(inferred: the name)* |
| 0x118 | `seResType` | `cShlParamBase::RESOURCE_TYPE` |  | Which sound request it uses. *(inferred: the name)* |
| 0x11c | `seHitResType` | `cShlParamBase::RESOURCE_TYPE` |  | Which sound request its hits use. *(inferred: the name)* |
| 0x120 | `seNoShot` | `s32` |  | The sound when shot. *(inferred: the name)* |
| 0x124 | `seNoHit` | `s32` |  | The sound on a hit. *(inferred: the name)* |
| 0x128 | `seNoLoop` | `s32` |  | The looping sound in flight. *(inferred: the name)* |
| 0x12c | `seNoLoopStop` | `s32` |  | The sound that stops the loop. *(inferred: the name)* |
| 0x130 | `seLoopJoint` | `s32` |  | The joint the loop plays at. *(inferred: the name)* |
| 0x134 | `seNoFinish` | `s32` |  | The sound when it ends. *(inferred: the name)* |
| 0x138 | `seNoCheckIn` | `s32` |  | The sound on a check. *(inferred: the name)* |
| 0x13c | `seCheckInterval` | `f32` |  | The interval of that check. *(inferred: the name)* |
| 0x140 | `seOption` | `u32` |  | Sound options. *(inferred: the name)* |
| 0x144 | `isUseModel` | `bool` |  | It draws a model. *(inferred: the name)* |
| 0x148 | `modelResPath` | `MtString` | 8 | The model's path. *(inferred: the name)* |
| 0x150 | `modelDrawMode` | `u32` |  | How the model draws. *(inferred: the name)* |
| 0x154 | `groundCkUnderHeight` | `f32` |  | How far below it checks for ground. *(inferred: the name)* |
| 0x158 | `pGroupParam` | `const cShlGroupParam*` |  | The group it belongs to. *(inferred: the name)* |

## Enums

### `cShlParamBase::CAM_RES_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CAM_RES_CMN` | 0 |  |
| `CAM_RES_MW` | 1 |  |
| `CAM_RES_SW` | 2 |  |

### `cShlParamBase::HIT_MARK_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `HIT_MARK_TYPE_NORMAL` | 0 |  |
| `HIT_MARK_TYPE_INV_MOVE` | 1 |  |
| `HIT_MARK_TYPE_AXIS_Y` | 2 |  |
| `HIT_MARK_TYPE_HIT_NORMAL` | 3 |  |
| `HIT_MARK_TYPE_LAND_NORMAL_MOVE` | 4 |  |

### `cShlParamBase::RESOURCE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RESOURCE_TYPE_0` | 0 |  |
| `RESOURCE_TYPE_1` | 1 |  |
| `RESOURCE_TYPE_CMN` | 2 |  |
| `RESOURCE_TYPE_NONE` | 3 |  |
| `RESOURCE_TYPE_JOB_SHARE` | 4 |  |

### `cShlParamBase::SET_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SET_TYPE_NORMAL` | 0 |  |
| `SET_TYPE_GROUND` | 1 |  |
| `SET_TYPE_GROUND_DIR` | 2 |  |

### `nShlBase::LIMIT_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LIMIT_ID_NONE` | -1 |  |
| `LIMIT_ID_JOB04_CS03` | 0 |  |
| `LIMIT_ID_JOB04_CS04` | 1 |  |
| `LIMIT_ID_JOB03_UP_SHOT` | 2 |  |
| `LIMIT_ID_JOB08_CS01` | 3 |  |
| `LIMIT_ID_JOB08_CS02` | 4 |  |
| `LIMIT_ID_JOB08_CS05` | 5 |  |
| `LIMIT_ID_JOB08_CS06` | 6 |  |
| `LIMIT_ID_JOB08_CLIMB_ATK` | 7 |  |
| `LIMIT_ID_JOB04_CS07_1` | 8 |  |
| `LIMIT_ID_JOB04_CS07_2` | 9 |  |
| `LIMIT_ID_JOB04_CS07_3` | 10 |  |
| `LIMIT_ID_JOB04_CS07_4` | 11 |  |
| `LIMIT_ID_JOB04_CS07_5` | 12 |  |
| `LIMIT_ID_JOB06_ATK_L` | 13 |  |
| `LIMIT_ID_JOB06_CLIMB_ATK` | 14 |  |
| `LIMIT_ID_JOB08_CS09` | 15 |  |
| `LIMIT_ID_JOB04_CS10` | 16 |  |
| `LIMIT_ID_JOB09_ALCHEMY` | 17 |  |
| `LIMIT_ID_JOB09_CS03` | 18 |  |
| `LIMIT_ID_JOB09_CS04` | 19 |  |
| `LIMIT_ID_JOB09_CS05` | 20 |  |
| `LIMIT_ID_JOB09_CS06` | 21 |  |
| `LIMIT_ID_JOB09_CS06_AIR` | 22 |  |
| `LIMIT_ID_JOB09_CS07` | 23 |  |
| `LIMIT_ID_JOB06_CS14` | 24 |  |
| `LIMIT_ID_JOB04_CS14` | 25 |  |
| `LIMIT_ID_JOB09_CS10` | 26 |  |
| `LIMIT_ID_JOB04_CS14_2` | 27 |  |
| `LIMIT_ID_JOB08_CS14` | 28 |  |
| `LIMIT_ID_JOB10_SUPPORT` | 29 |  |
| `LIMIT_ID_JOB10_CS08` | 30 |  |
| `LIMIT_ID_JOB10_CS05` | 31 |  |
| `LIMIT_ID_JOB10_CS06` | 32 |  |
| `LIMIT_ID_JOB10_CS07` | 33 |  |
| `LIMIT_ID_NUM` | 34 |  |

### `nShlBase::NOTICE_SHL_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHL_NOTICE_ID_NONE` | 0 |  |
| `SHL_NOTICE_ID_SPHERE_S` | 12 |  |
| `SHL_NOTICE_ID_SPHERE_M` | 13 |  |
| `SHL_NOTICE_ID_SPHERE_L` | 14 |  |
| `SHL_NOTICE_ID_CAPSULE_S` | 15 |  |
| `SHL_NOTICE_ID_CAPSULE_M` | 16 |  |
| `SHL_NOTICE_ID_CAPSULE_L` | 17 |  |
| `SHL_NOTICE2_ID_SPHERE_S` | 18 |  |
| `SHL_NOTICE2_ID_SPHERE_M` | 19 |  |
| `SHL_NOTICE2_ID_SPHERE_L` | 20 |  |
| `SHL_NOTICE2_ID_CAPSULE_S` | 21 |  |
| `SHL_NOTICE2_ID_CAPSULE_M` | 22 |  |
| `SHL_NOTICE2_ID_CAPSULE_L` | 23 |  |

### `nShlBase::SHL_AXIS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHL_AXIS_XY` | 513 |  |
| `SHL_AXIS_XZ` | 258 |  |
| `SHL_AXIS_YX` | 528 |  |
| `SHL_AXIS_YZ` | 18 |  |
| `SHL_AXIS_ZX` | 288 |  |
| `SHL_AXIS_ZY` | 33 |  |
| `SHL_AXIS_XY_M` | 4609 |  |
| `SHL_AXIS_XZ_M` | 4354 |  |
| `SHL_AXIS_YX_M` | 4624 |  |
| `SHL_AXIS_YZ_M` | 4114 |  |
| `SHL_AXIS_ZX_M` | 4384 |  |
| `SHL_AXIS_ZY_M` | 4129 |  |

### `nShlBase::SHL_ID`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SHL_ID_NONE` | 0 |  |
| `SHL_ID_JOB04_CS03` | 1 |  |
| `SHL_ID_JOB04_CS04` | 2 |  |
| `SHL_ID_JOB08_CS01` | 3 |  |
| `SHL_ID_JOB08_CS02` | 4 |  |
| `SHL_ID_JOB08_CS05` | 5 |  |
| `SHL_ID_JOB08_CS06` | 6 |  |
| `SHL_ID_JOB06_CLIMEB_AT` | 7 |  |
| `SHL_ID_JOB03_NML_01` | 8 |  |
| `SHL_ID_JOB03_NML_02` | 9 |  |
| `SHL_ID_JOB08_NML_01` | 10 |  |
| `SHL_ID_JOB08_NML_02` | 11 |  |
| `SHL_ID_JOB08_NML_03` | 12 |  |
| `SHL_ID_JOB05_NML_01` | 13 |  |
| `SHL_ID_JOB04_AT_S` | 14 |  |
| `SHL_ID_JOB06_AT_S` | 15 |  |
| `SHL_ID_JOB06_AT_L` | 16 |  |
| `SHL_ID_JOB04_HEAL_CIRCLE` | 17 |  |
| `SHL_ID_JOB04_CS07_1` | 18 |  |
| `SHL_ID_JOB04_CS07_2` | 19 |  |
| `SHL_ID_JOB04_CS07_3` | 20 |  |
| `SHL_ID_JOB04_CS07_4` | 21 |  |
| `SHL_ID_JOB04_CS07_5` | 22 |  |
| `SHL_ID_JOB08_CS09` | 23 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_HEAL` | 24 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_SAINT` | 25 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_ATTACK` | 26 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_DEFENCE` | 27 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_IRON` | 28 |  |
| `SHL_ID_JOB04_SHIFT_BIT_HEAL` | 29 |  |
| `SHL_ID_JOB04_SHIFT_BIT_SAINT` | 30 |  |
| `SHL_ID_JOB04_SHIFT_BIT_ATTACK` | 31 |  |
| `SHL_ID_JOB04_SHIFT_BIT_DEFENCE` | 32 |  |
| `SHL_ID_JOB04_SHIFT_BIT_IRON` | 33 |  |
| `SHL_ID_JOB04_SHIFT_BIT_RANGE` | 34 |  |
| `SHL_ID_JOB04_ENEGY_SPOT` | 35 |  |
| `SHL_ID_JOB04_SAINT_CIRCLE` | 36 |  |
| `SHL_ID_JOB08_CS12` | 37 |  |
| `SHL_ID_JOB03_NML2_HIBANA` | 38 |  |
| `SHL_ID_JOB08_CS11_SHOT` | 39 |  |
| `SHL_ID_JOB08_CS11_CONST` | 40 |  |
| `SHL_ID_JOB09_AVOID_ALCHEMY` | 41 |  |
| `SHL_ID_JOB09_CS03` | 42 |  |
| `SHL_ID_JOB09_CS04` | 43 |  |
| `SHL_ID_JOB09_CS07` | 44 |  |
| `SHL_ID_JOB09_CS05` | 45 |  |
| `SHL_ID_JOB09_CS06_LAND` | 46 |  |
| `SHL_ID_JOB09_CS06_AIR` | 47 |  |
| `SHL_ID_JOB04_CIRCLE_SHIFT_SOLACE` | 48 |  |
| `SHL_ID_JOB04_SHIFT_BIT_SOLACE` | 49 |  |
| `SHL_ID_BLOOD_ORB` | 50 |  |
| `SHL_ID_JOB06_CS14` | 51 |  |
| `SHL_ID_JOB04_CS14` | 52 |  |
| `SHL_ID_JOB04_CS14_BIG` | 53 |  |
| `SHL_ID_JOB06_CS13` | 54 |  |
| `SHL_ID_JOB04_CS14_BIG_SECOND` | 55 |  |
| `SHL_ID_JOB09_CS10` | 56 |  |
| `SHL_ID_JOB04_CS12` | 57 |  |
| `SHL_ID_JOB05_CS12` | 58 |  |
| `SHL_ID_JOB08_CS05_HOMING` | 59 |  |
| `SHL_ID_JOB05_CS11` | 60 |  |
| `SHL_ID_JOB06_CS13_OBJ_HIT` | 61 |  |
| `SHL_ID_JOB10_ATTACK_BOOST` | 62 |  |
| `SHL_ID_JOB10_CS07_SET` | 63 |  |
| `SHL_ID_JOB10_CS05` | 64 |  |
| `SHL_ID_JOB10_CS05_LV2` | 65 |  |
| `SHL_ID_JOB10_CS06` | 66 |  |
| `SHL_ID_JOB10_CS07_CONST` | 67 |  |
| `SHL_ID_JOB10_CS07_CONST_BOOST` | 68 |  |
| `SHL_ID_JOB10_CS06_SE` | 69 |  |
| `SHL_ID_JOB10_CS06_LV2` | 70 |  |
| `SHL_ID_NOT_USE_03` | 71 |  |
| `SHL_ID_JOB10_SHIFT_BIT_STAMINA` | 72 |  |
| `SHL_ID_JOB10_SUP_LIMIT_BREAK` | 73 |  |
| `SHL_ID_JOB10_SUP_LIMIT_BREAK_EFECT` | 74 |  |
| `SHL_ID_JOB10_CS08_ITEM_SPHERE` | 75 |  |
| `SHL_ID_JOB10_NORMAL_SUPPORT` | 76 |  |
| `SHL_ID_JOB10_NORMAL_SUPPORT_BOOST` | 77 |  |
| `SHL_ID_JOB10_CS06_AULA` | 78 |  |
| `SHL_ID_JOB10_CS08` | 79 |  |
| `SHL_ID_JOB10_CS08_BOOST` | 80 |  |
| `SHL_ID_JOB10_CS07_SET_BOOST` | 81 |  |
| `SHL_ID_JOB10_OCD_REDIST_AURA` | 82 |  |
| `SHL_ID_NOT_USE_05` | 83 |  |
| `SHL_ID_SPIRIT_DRAGON_ATK_OM_SHL` | 84 |  |

## Values

The reconstruction's own `load` ran over 329 files of the resource classes that hold `cShlParamBase`; no value of `cShlParamBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cShlGroupParam::getParam` (`recompilation/src/DD_ONLINE/prog/rShlParamList.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::MyDTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::newInstance` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createProperty` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createPropertyEffect` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getDTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getShlDTI` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::operator delete` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::operator new` (`recompilation/src/DD_ONLINE/prog/uShlAlchemCol.cpp`)
- `cShlParamAlchemy::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemy.cpp`)
- `cShlParamAlchemyCS03::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemy.cpp`)
- `cShlParamAlchemyObj::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemyObj.cpp`)
- `cShlParamAlchemyTrap::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemyTrap.cpp`)
- `cShlParamAlchemyTrapAttack::copy` (`recompilation/src/DD_ONLINE/prog/uShlAlchemyTrap.cpp`)
- `cShlParamArrow::copy` (`recompilation/src/DD_ONLINE/prog/uShlArrow.cpp`)
- `cShlParamArrowInc::copy` (`recompilation/src/DD_ONLINE/prog/uShlArrow.cpp`)
- `cShlParamArrowRainCtrl::copy` (`recompilation/src/DD_ONLINE/prog/uShlArrowRainCtrl.cpp`)
- `cShlParamBakuensen::copy` (`recompilation/src/DD_ONLINE/prog/uShlBakuensen.cpp`)
- `cShlParamBreath::copy` (`recompilation/src/DD_ONLINE/prog/uShlBreath.cpp`)
- `cShlParamComponentCtrl::copy` (`recompilation/src/DD_ONLINE/prog/uShlComponentCtrl.cpp`)
- `cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::MyDTI cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::DTI` (`recompilation/src/DD_ONLINE/prog/uShlCondition.cpp`)
- `cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::MyDTI::MyDTI` (`recompilation/src/DD_ONLINE/prog/uShlCondition.cpp`)
- and 93 more

## Related

- Base: `MtObject`
- The resource class: [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rShlParamList`](../../resource-classes/game-data-other/rShlParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010103/obj/em/em010103/params/em_010103_00.shl.json`](/client/02030004-v2/EM/EM010103/obj/em/em010103/params/em_010103_00.shl.json).
