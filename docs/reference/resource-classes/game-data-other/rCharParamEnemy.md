---
status: reconstructed
---

# rCharParamEnemy

An enemy's character parameters: base and weapon attack and defence (physical and magic), power and weight, guard values, sound and push groups, jump attacks, fall damage, motion blending, guard counters and scale; a flying enemy has more *([inferred](../../glossary.md#inferred) from the members and the folders `obj/em/<id>/params`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cpe` |
| Version | 10 (`DATA_VERSION`): `u32` at 0x4 after the magic `cpe\0` (0x657063); 10 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x03c9db4e` |
| [Base chain](../../glossary.md#base-chain) | `rCharParamEnemy : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCharParamEnemy.h`](/recompilation/src/DD_ONLINE/prog/rCharParamEnemy.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 318 loose; 318 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 318 of 318 files |
| Save | own 318 of 318 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rCharParamEnemy::load` (0x655160, a [recorded body](../../glossary.md#recorded-body)) reads the magic and the version (either wrong returns false), then `mFlgEnemyFly` (0x70). It creates a `cCharParamEnemyFly` when that flag is set and a `cCharParamEnemy` otherwise, as `mpCharParamEnemy`, and reads its fields one by one with `nDDOIO::readData`: `mAttackBasePhys`, `mAttackBaseMagic`, `mAttackWepPhys`, `mAttackWepMagic`, the four defence values, `mPower`, `mWeight`, the three guard values, `mWeaponTypeSe`, `mEnemyBodySizeSe`, `mPushGroup`, `mScrAdjustType`, `mScrAdjustSize`, `mShakeCureRateRage`, four `mJumpAttackSpeed` entries (valid flag, speed Z and Y, gravity), `mFallDamageCheckHeight`, the motion blend and history settings, `mReturnTerritoryContTime`, `mBeardownEffective`, ten `mGuardCounter` entries (times, percent), `mGuardReactionCheckType`, `mEnemyScaleBase`, `mEnemyScaleThinkTable` and further fields, with the flying ones last for a flying enemy.

`rCharParamEnemy::save` (0x655ad0) writes the magic, the version, the flag and the same fields in the same order with `nDDOIO::writeData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.cpe` (289 bytes): one record. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 |
| --- | --- |
| `CharParamEnemy` | {AttackBaseMagic: 40, AttackBasePhys: 40, AttackWepMagic: 120, AttackWepPhys: 120, …} |
| `FlgEnemyFly` | false |
| `ScaleDispGui` | 1 |

## Data model

The combat parameters of one enemy model: attack and defence, base and weapon, physical and magic, strength and weight, guarding and counters, the AI's link radius and threat weights per player job, the down gauge and enchantments; 318 files, one per enemy model (`em010100.cpe` is the goblin). A flying enemy's file builds the subclass `cCharParamEnemyFly`, which adds its hover levels and flight speed and altitude.

<!-- data-model:generated begin -->
The classes `rCharParamEnemy` holds its data in: 6 types with 61 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCharParamEnemy.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCharParamEnemy`](../../data-classes/game-data-other/cCharParamEnemy.md) | The combat parameters of one enemy model (`em010100.cpe` for the goblin): 318 files. | `cCharParam` | 48 |
| [`cCharParamEnemyFly`](../../data-classes/game-data-other/cCharParamEnemyFly.md) | The same with the flight values, for an enemy that flies (`mFlgEnemyFly`). | `cCharParamEnemy` | 6 |
| `rCharParamEnemy::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rCharParamEnemy`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mFlgEnemyFly` | `bool` |  | True when the file holds a flying enemy's parameters, so the load builds a `cCharParamEnemyFly`. *(inferred: the name)* |
| 0x78 | `mpCharParamEnemy` | `cCharParamEnemy*` |  | The parameters. *(read: the load)* |

### Nested types

#### `rCharParamEnemy::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCharParam` | 1 | 16 | [`cCharParam`](../../data-classes/game-data-other/cCharParam.md) |
| `cCharParamEnemy` | 48 | 480 | [`cCharParamEnemy`](../../data-classes/game-data-other/cCharParamEnemy.md) |
| `cCharParamEnemy::cGuardCounter` | 2 | 16 | [`cCharParamEnemy::cGuardCounter`](../../data-classes/game-data-other/cCharParamEnemy.cGuardCounter.md) |
| `cCharParamEnemy::cJumpAttackSpeed` | 4 | 24 | [`cCharParamEnemy::cJumpAttackSpeed`](../../data-classes/game-data-other/cCharParamEnemy.cJumpAttackSpeed.md) |
| `cCharParamEnemyFly` | 6 | 520 | [`cCharParamEnemyFly`](../../data-classes/game-data-other/cCharParamEnemyFly.md) |

### Readers

- `cEmActAtkJump::setSpeedParam` (`recompilation/src/DD_ONLINE/prog/cEmActAttack.cpp`)
- `cpAltitudeFallCtrl::setCharParamEnemy` (`recompilation/src/DD_ONLINE/prog/cpAltitudeFallCtrl.cpp`)
- `cpEmParamCtrl::update` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpFlightCtrl::setCharParamEnemyFly` (`recompilation/src/DD_ONLINE/prog/cpFlightCtrl.cpp`)
- `cpHpDamageCtrl::calcFinalAttack` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpJob02::checkReplaceInfo` (`recompilation/src/DD_ONLINE/prog/cpJob02.cpp`)
- `uEnemy::callbackAttackBefore` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::callbackChanceDown` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::callbackGuard_apply` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::getCharaParamEnemyObj` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::getEnemyGuiDispRate` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setEmParamFromResToContext` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uEnemy::setupEnemyScale` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 318 records in 318 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 318 | 318 | 1 | 1 | 1 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.cpe` | 318 | 318 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `CharParamEnemy.AttackBaseMagic` |  | 318 | 22 | `0.0` | `350.0` | `40.0` (102), `50.0` (37), `200.0` (24) |
| `CharParamEnemy.AttackBasePhys` |  | 318 | 20 | `0.0` | `300.0` | `40.0` (64), `50.0` (42), `200.0` (36) |
| `CharParamEnemy.AttackWepMagic` |  | 318 | 4 | `0.0` | `120.0` | `120.0` (311), `0.0` (5), `10.0` (1) |
| `CharParamEnemy.AttackWepPhys` |  | 318 | 4 | `0.0` | `120.0` | `120.0` (311), `0.0` (5), `10.0` (1) |
| `CharParamEnemy.BeardownEffective` |  | 318 | 2 | `0` | `2` | `0` (312), `2` (6) |
| `CharParamEnemy.DamageBounisFlag` |  | 318 | 2 | `0` | `2` | `0` (235), `2` (83) |
| `CharParamEnemy.DamageSpecialAdjType` |  | 318 | 2 | `0` | `1` | `0` (235), `1` (83) |
| `CharParamEnemy.DefenceBaseMagic` |  | 318 | 6 | `0.0` | `150.0` | `90.0` (163), `120.0` (114), `150.0` (35) |
| `CharParamEnemy.DefenceBasePhys` |  | 318 | 6 | `0.0` | `150.0` | `120.0` (169), `150.0` (72), `90.0` (71) |
| `CharParamEnemy.DefenceWepMagic` |  | 318 | 2 | `0.0` | `10.0` | `0.0` (317), `10.0` (1) |
| `CharParamEnemy.DefenceWepPhys` |  | 318 | 2 | `0.0` | `10.0` | `0.0` (317), `10.0` (1) |
| `CharParamEnemy.DownPerformanceOff` |  | 318 | 2 |  |  | `false` (293), `true` (25) |
| `CharParamEnemy.EnchantType` |  | 318 | 6 | `1` | `6` | `1` (295), `2` (5), `4` (5) |
| `CharParamEnemy.EnemyBodySizeSe` |  | 318 | 4 | `0` | `3` | `0` (139), `1` (117), `2` (50) |
| `CharParamEnemy.EnemyLinkRadiusA` |  | 318 | 4 | `500.0` | `3000.0` | `1000.0` (275), `2000.0` (33), `3000.0` (9) |
| `CharParamEnemy.EnemyLinkRadiusB` |  | 318 | 2 | `500.0` | `1000.0` | `1000.0` (317), `500.0` (1) |
| `CharParamEnemy.EnemyLinkRadiusBOn` |  | 318 | 2 |  |  | `false` (294), `true` (24) |
| `CharParamEnemy.EnemyScaleBase` |  | 318 | 20 | `0.2` | `2.5` | `1.0` (158), `1.2` (21), `1.4` (21) |
| `CharParamEnemy.EnemyScaleThinkTable` |  | 318 | 1 | `1.0` | `1.0` | `1.0` (318) |
| `CharParamEnemy.EvaluationPLJobs` |  | 318 | 10 |  |  | `[1.0, 1.0, 1.0, 1.0, 1.0, 1.0, …]` (282), `[1.0, 1.0, 2.0, 2.0, 1.0, 2.0, …]` (10), `[1.0, 1.0, 2.5, 1.0, 1.0, 3.0, …]` (5) |
| `CharParamEnemy.EvaluationPLSex` |  | 318 | 3 |  |  | `[1.0, 1.0]` (315), `[1.0, 2.0]` (2), `[2.0, 1.0]` (1) |
| `CharParamEnemy.FallDamageCheckHeight` |  | 318 | 5 | `1000.0` | `10000.0` | `1000.0` (133), `3000.0` (95), `5000.0` (39) |
| `CharParamEnemy.GuardAttackBase` |  | 318 | 5 | `0.0` | `330.0` | `50.0` (223), `10.0` (45), `0.0` (28) |
| `CharParamEnemy.GuardCounter[].Percent` |  | 3,180 | 7 | `0` | `100` | `0` (3,050), `100` (87), `50` (17) |
| `CharParamEnemy.GuardCounter[].Times` |  | 3,180 | 7 | `0` | `10` | `0` (3,049), `3` (61), `5` (29) |
| `CharParamEnemy.GuardDefenceBase` |  | 318 | 7 | `0.0` | `999999.0` | `330.0` (251), `10.0` (29), `100.0` (25) |
| `CharParamEnemy.GuardDefenceWep` |  | 318 | 4 | `0.0` | `330.0` | `0.0` (213), `330.0` (61), `10.0` (22) |
| `CharParamEnemy.GuardReactionCheckType` |  | 318 | 2 | `0` | `1` | `0` (315), `1` (3) |
| `CharParamEnemy.HangdType` |  | 318 | 2 | `0` | `1` | `0` (288), `1` (30) |
| `CharParamEnemy.IsDispDownGuage` |  | 318 | 2 |  |  | `false` (304), `true` (14) |
| `CharParamEnemy.IsNoneAdbantageBGM` |  | 318 | 2 |  |  | `false` (294), `true` (24) |
| `CharParamEnemy.IsShakedActionEnemy` |  | 318 | 2 |  |  | `false` (220), `true` (98) |
| `CharParamEnemy.IsUseEnchant` |  | 318 | 2 |  |  | `false` (295), `true` (23) |
| `CharParamEnemy.JumpAttackSpeed[].Gravity` |  | 1,272 | 8 | `-6.5` | `0.0` | `-3.0` (1,204), `-2.0` (34), `-5.0` (13) |
| `CharParamEnemy.JumpAttackSpeed[].IsValid` |  | 1,272 | 2 |  |  | `false` (1,122), `true` (150) |
| `CharParamEnemy.JumpAttackSpeed[].SpeedY` |  | 1,272 | 15 | `0.0` | `55.0` | `35.0` (1,129), `20.0` (58), `15.0` (24) |
| `CharParamEnemy.JumpAttackSpeed[].SpeedZ` |  | 1,272 | 17 | `-70.0` | `42.0` | `10.0` (1,174), `20.0` (23), `15.0` (13) |
| `CharParamEnemy.McThinkMgrScaleParam` |  | 318 | 16 | `0.0` | `2.0` | `1.0` (225), `1.4` (20), `0.9` (15) |
| `CharParamEnemy.Power` |  | 318 | 4 | `0.0` | `50.0` | `50.0` (308), `40.0` (8), `0.0` (1) |
| `CharParamEnemy.PushGroup` |  | 318 | 4 | `0` | `3` | `0` (139), `2` (99), `1` (64) |
| `CharParamEnemy.ReturnTerritoryContTime` |  | 318 | 2 | `0.0` | `5400.0` | `5400.0` (317), `0.0` (1) |
| `CharParamEnemy.ScrAdjustSize` |  | 318 | 7 | `0` | `6` | `0` (202), `1` (80), `2` (20) |
| `CharParamEnemy.ScrAdjustType` |  | 318 | 3 | `3` | `6` | `3` (200), `4` (87), `6` (31) |
| `CharParamEnemy.ShakeCureRateRage` |  | 318 | 4 | `0.001` | `1.0` | `1.0` (223), `0.001` (82), `0.01` (12) |
| `CharParamEnemy.ShakeRateSequence` |  | 318 | 12 | `0.8` | `15.0` | `1.0` (221), `2.5` (57), `1.5` (13) |
| `CharParamEnemy.ShrinkBounisShakeRate` |  | 318 | 6 | `0.0` | `0.5` | `0.0` (221), `0.3` (34), `0.2` (29) |
| `CharParamEnemy.UseMotionBlendNum` |  | 318 | 2 | `1` | `2` | `1` (313), `2` (5) |
| `CharParamEnemy.UseMotionHistory` |  | 318 | 2 |  |  | `false` (184), `true` (134) |
| `CharParamEnemy.UseMotionHistoryNum` |  | 318 | 2 | `0` | `1` | `0` (184), `1` (134) |
| `CharParamEnemy.WeaponTypeSe` |  | 318 | 3 | `0` | `2` | `0` (146), `1` (142), `2` (30) |
| `CharParamEnemy.Weight` |  | 318 | 5 | `10.0` | `110.0` | `10.0` (282), `60.0` (22), `100.0` (9) |
| `FlgEnemyFly` |  | 318 | 2 |  |  | `false` (249), `true` (69) |
| `ScaleDispGui` |  | 318 | 1 | `1.0` | `1.0` | `1.0` (318) |
| `CharParamEnemy.FlyAltitude` |  | 69 | 5 | `0.0` | `500.0` | `0.0` (40), `500.0` (11), `300.0` (10) |
| `CharParamEnemy.FlySpeed` |  | 69 | 1 | `0.0` | `0.0` | `0.0` (69) |
| `CharParamEnemy.HoverAltitude` |  | 69 | 18 |  |  | `[500.0, 0.0, 0.0, 0.0]` (16), `[450.0, 450.0, 450.0, 450.0]` (10), `[500.0, 500.0, 500.0, 0.0]` (8) |
| `CharParamEnemy.HoverLevelMax` |  | 69 | 4 | `1` | `4` | `2` (32), `3` (21), `1` (15) |
| `CharParamEnemy.HoverLevelRange` |  | 69 | 2 | `25` | `50` | `50` (47), `25` (22) |
| `CharParamEnemy.HoverSpeed` |  | 69 | 8 | `0.0` | `1500.0` | `0.0` (24), `100.0` (20), `30.0` (5) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `CharParamEnemy` | 249 |
| `CharParamEnemyFly` | 69 |
| `CharParamEnemyGuardCounter` | 3,180 |
| `CharParamEnemyJumpAttackSpeed` | 1,272 |
| `CharParamEnemyTable` | 318 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.cpe`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 318 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 33 in 12 of 24 sampled `.ala` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.cpe` | 289 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015850/obj/em/em015850/params/em015850.cpe` | 289 | `EM/EM015850/obj/em/em015850/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 96 packed, 289 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.cpe.json).
