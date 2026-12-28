---
status: reconstructed
---

# rAttackParam

The attack parameters of a character's or enemy's hit collisions: physical and magic power, element, shrink, blow, down and wind reactions, status ailments, guard, effects and sounds per attack, held by [rObjCollision](../collision-and-physics/rObjCollision.md) (`mpAttackParam`) beside the collision files *(the purpose is [inferred](../../glossary.md#inferred) from the member names and the owner)*.

## At a glance

| | |
| --- | --- |
| Extension | `.atk` |
| Version | `u32` at 0x0 = 110 (`getDataVersion()`, `cAttackParam::DATA_VERSION`; the class also declares `DATA_VERSION_OLD_PARAM = 108`) |
| [DTI](../../glossary.md#dti) id | `0x6e45fabb` |
| [Base chain](../../glossary.md#base-chain) | `rAttackParam : rTbl2<cAttackParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAttackParam.h`](/recompilation/src/DD_ONLINE/prog/rAttackParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1,305 loose files; 1,305 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1,305 of 1,305 files |
| Save | own 0; derived 1,305 of 1,305 [round trips](../../glossary.md#round-trip) (written route) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x647680, recorded): it reads the `u32` count with `rTbl2Base::readDataValue`, reallocates `mpData` as `new (16u) cAttackParam[count]` and calls `loadData` once per record, stopping at the first false. It is the default `loadCore` written out in the class's unit.

`rAttackParam::loadData` (0x646c30, recorded) reads each field with `nDDOIO::readData` at its [DWARF](../../glossary.md#dwarf) width, in this order, which is not the member order:

1. `mIndex` (`u16`), `mPhysAttack2` (`u16`), `mPhysAttackRate` (`f32`), `mAttackType2` (`u8`), `mWeaponBadStatusRate` (`f32`), `mIsPhysAttackOnly` (`bool`), `mMgcAttack2` (`u16`), `mMgcAttackRate` (`f32`), `mElementType2` (`u8`), `mElement` (`f32`);
2. shrink, blow, down and shake: `mShrinkRate`, `mShrinkType2`, `mBlowRate`, `mBlowType2`, `mDownRate`, `mShakesRate`;
3. climbing: `mClimbAttackFlag2`, `mClimbBonusRate`, then the four `mClimbBonusRate…` per reaction;
4. `mHpUp`, `mHpUpRate`, `mStaminaUp`, `mStaminaUpRate`, `mSPReactionType2`;
5. wind: `mWindReactionLv2`, then `SpeedZ`, `AccelerateZ`, `SpeedY`, `GravityY`; `mRangeType2`, `mAttackID`, `mWork2`, `mHitStopTime`, `mHitSlowRate`, `mHitStopFlag2`, `mDamageAngle`, `mDamageFlag`;
6. ground shrink, air shrink, ground blow and air blow, each a level (`u8`) and four `f32` (`SpeedZ`, `AccelerateZ`, `SpeedY`, `GravityY`);
7. five status ailments, each `mBadOcdUID_n` (`u32`) then `mOcdEndurance_n` (`u16`); `mGoodStatusFlag` (`u32`), `mBadStatusFlag2` (`u64`);
8. guard: `mGuardAngle`, `mGuardFlag2`, `mGuardActionRate`, `mGuardDefence2`, `mGuardAttackerReaction2`; `mMultiHit`, `mMultiHitResetTime2`, `mHitCollisionFlag2`;
9. effect and sound: `mEffectType2`, `mEffectAngle2`, `mEffectFlag2`, `mSeType2`, `mSeSize2`, `mWepCategory2`, `mSeFlag2`, `mFlag3` (`u64`);
10. `mCatchType`, `mCatchFlag2`, `mCorePointDispTime2`, `mAbilityAttackFlag`, `mFreeBit`, `mDamageMin2`.

`cAttackParam` is 0x120 bytes in memory; `mFlag2` (0x11c) is not read from the file. No `save` of its own; the reconstruction's derived save writes the fields back in the same order.

## Sample values

`nativePC/rom/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk` (833 bytes): 3 records of `cAttackParam` (288 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 |
| --- | --- | --- | --- |
| `mIndex` | 0 | 1 | 2 |
| `mPhysAttack2` | 0 | 0 | 0 |
| `mPhysAttackRate` | 0 | 1 | 1 |
| `mAttackType2` | 0 | 1 | 1 |
| `mElementType2` | 1 | 1 | 1 |
| `mMgcAttack2` | 0 | 0 | 0 |
| `mWeaponBadStatusRate` | 1 | 1 | 1 |
| `mMgcAttackRate` | 0 | 0 | 0 |
| `mElement` | 0 | 0 | 0 |
| `mShrinkRate` | 1 | 1 | 1.5 |
| `mShrinkType2` | 1 | 1 | 2 |
| `mBlowType2` | 1 | 0 | 0 |

The first 12 of 95 members.

## Data model

An `rAttackParam` (`.atk`) is the attack table of one unit or one skill set: 1,305 files, mostly a character's or an enemy's attacks (`cs04_01.atk`, the custom skills), 19,892 records. Each `cAttackParam` is one attack, and a hit node of the collision names it by number (`cHitNode::getAttackParamFromAttackNo`). The record is flat: physical and magic power rates and the element (`nDDOGame::ELEMENT_TYPE`); the stagger, knock-back, knock-down and shake powers with the motion each reaction gives a standing or an airborne target (speed, acceleration and gravity in z and y); the climbing bonus; up to five status conditions (`OCD_BAD_*`) with their power; the guard rules; the hit stop and slow; the hit effect and sound; the catch it starts (`nCatch::CATCH_TYPE`). The game code reads it in the damage path: `cBlowShrinkDmInfo::calcBaseShrinkAttack` and `calcBaseBlowAttack` multiply `mShrinkRate` and `mBlowRate` by the attacker's power, and `cpHpDamageCtrl::makeDamageAdj` adds the climbing bonus and the caught-damage rate. [Combat tables](../../../explanation/resources/combat-tables.md) puts it beside the other damage tables.

<!-- data-model:generated begin -->
The classes `rAttackParam` holds its data in: 2 types with 95 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAttackParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAttackParam`](../../data-classes/game-data-tables/cAttackParam.md) | One attack: its power, element, the stagger, knock-back and down it causes, the conditions it carries, its guard, effect and sound. | `MtObject` | 95 |
| `rAttackParam::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rAttackParam`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x7c | `mUParam32` | `u32[4]` |  |  |
| 0x90 | `mUParam64` | `u64[2]` |  |  |

### Nested types

#### `rAttackParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAttackParam` | 95 | 288 | [`cAttackParam`](../../data-classes/game-data-tables/cAttackParam.md) |

### Readers

- `cBlowShrinkDmInfo::calcBaseBlowAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `cBlowShrinkDmInfo::calcBaseShrinkAttack` (`recompilation/src/DD_ONLINE/prog/cBlowShrinkDmInfo.cpp`)
- `cDamageMsg::makeInfoFromHitNode` (`recompilation/src/DD_ONLINE/prog/cDamageMsg.cpp`)
- `cHitInfo::getAttackParam` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cHitInfo::getDefendParam` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cHitInfo::setAttackParam` (`recompilation/src/DD_ONLINE/prog/cpObjCollision.cpp`)
- `cHitInfoAfterCommon::makeInfoFromDmMsg` (`recompilation/src/DD_ONLINE/prog/cHitInfoAfter.cpp`)
- `cHitNode::cHitNode` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::getAttackParamFromAttackNo` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::setAttackParam` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::setAttackParamFromAttackNo` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cHitNode::setAttackParamRes` (`recompilation/src/DD_ONLINE/prog/cHitNode.cpp`)
- `cpActionManager::checkPriority` (`recompilation/src/DD_ONLINE/prog/cpActionManager.cpp`)
- `cpCatchCtrl::callbackCatchHit` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupOther` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::catchHitGroupPlayer` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpEnemyReact::checkCountConditions` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `cpEnemyReact::checkPlayType` (`recompilation/src/DD_ONLINE/prog/cpEnemyReact.cpp`)
- `cpErosionEnemy::callbackDamageAfter_apply` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cpErosionEnemyBase::setErosionAttackParam` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemyBase.cpp`)
- `cpHpDamageCtrl::calcBlowShrink` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::calcFinalAttack` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::calcShakeDamageCore` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::callbackHealedAfter_calc` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `cpHpDamageCtrl::checkShrinkBlow` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- and 74 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 19,892 records of `cAttackParam` in 1,305 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1,305 | 19,892 | 1 | 6 | 241 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/job#_cs#/obj/pl/pl#/collision/job#/cs#/*.atk` | 1,200 | 13,606 |
| `nativePC/rom/EM/EM#/obj/em/em#/collision/*.atk` | 65 | 6,131 |
| `nativePC/rom/job#_cs#_em#/obj/pl/pl#/collision/job#/cs#/*.atk` | 40 | 155 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIndex` | 0x8 | 19,892 | 185 | `0` | `184` | `0` (15,956), `1` (110), `2` (98) |
| `mPhysAttack2` | 0xa | 19,892 | 11 | `0` | `190` | `0` (19,881), `100` (2), `110` (1) |
| `mPhysAttackRate` | 0xc | 19,892 | 685 | `0` | `129` | `0` (14,396), `1` (471), `0.8` (231) |
| `mAttackType2` | 0x10 | 19,892 | 4 | `0` | `3` | `3` (9,730), `0` (6,631), `1` (2,482) |
| `mElementType2` | 0x11 | 19,892 | 7 | `0` | `6` | `1` (18,177), `5` (439), `4` (422) |
| `mMgcAttack2` | 0x12 | 19,892 | 4 | `0` | `100` | `0` (19,870), `5` (20), `1` (1) |
| `mWeaponBadStatusRate` | 0x14 | 19,892 | 549 | `0` | `22.4` | `0` (9,641), `1` (5,442), `1.5` (155) |
| `mMgcAttackRate` | 0x18 | 19,892 | 415 | `0` | `100` | `0` (18,359), `1` (227), `0.5` (88) |
| `mElement` | 0x1c | 19,892 | 82 | `0` | `1000` | `0` (18,545), `40` (278), `150` (179) |
| `mShrinkRate` | 0x20 | 19,892 | 669 | `0` | `150` | `0` (10,250), `1` (4,056), `1.5` (302) |
| `mShrinkType2` | 0x24 | 19,892 | 3 | `0` | `2` | `0` (10,005), `1` (7,302), `2` (2,585) |
| `mBlowType2` | 0x25 | 19,892 | 5 | `0` | `4` | `0` (12,650), `1` (6,079), `2` (701) |
| `mClimbAttackFlag2` | 0x26 | 19,892 | 2 | `0` | `1` | `0` (19,561), `1` (331) |
| `mSPReactionType2` | 0x27 | 19,892 | 3 | `0` | `2` | `0` (19,580), `2` (205), `1` (107) |
| `mBlowRate` | 0x28 | 19,892 | 594 | `0` | `150` | `0` (12,556), `1` (3,622), `1.5` (228) |
| `mDownRate` | 0x2c | 19,892 | 671 | `0` | `26.25` | `0` (10,418), `1` (4,420), `0.5` (148) |
| `mShakesRate` | 0x30 | 19,892 | 575 | `0` | `26.25` | `0` (14,013), `1` (859), `0.5` (150) |
| `mClimbBonusRate` | 0x34 | 19,892 | 4 | `0` | `2` | `0` (11,286), `1` (8,026), `0.3` (375) |
| `mClimbBonusRateShrink` | 0x38 | 19,892 | 3 | `0` | `2` | `0` (19,312), `0.3` (375), `2` (205) |
| `mClimbBonusRateBlow` | 0x3c | 19,892 | 3 | `0` | `2` | `0` (19,312), `0.3` (375), `2` (205) |
| `mClimbBonusRateShake` | 0x40 | 19,892 | 3 | `0` | `2` | `0` (19,322), `0.3` (375), `2` (195) |
| `mClimbBonusRateDown` | 0x44 | 19,892 | 3 | `0` | `2` | `0` (19,312), `0.3` (375), `2` (205) |
| `mHpUp` | 0x48 | 19,892 | 54 | `0` | `525` | `0` (19,782), `45` (20), `500` (20) |
| `mHpUpRate` | 0x4c | 19,892 | 53 | `0` | `1` | `0` (19,802), `0.0666` (20), `1` (10) |
| `mStaminaUp` | 0x50 | 19,892 | 3 | `0` | `30` | `0` (19,862), `30` (20), `1.2` (10) |
| `mStaminaUpRate` | 0x54 | 19,892 | 2 | `0` | `0.05` | `0` (19,872), `0.05` (20) |
| `mWindReactionLv2` | 0x58 | 19,892 | 4 | `0` | `3` | `0` (12,244), `1` (7,288), `2` (328) |
| `mRangeType2` | 0x59 | 19,892 | 3 | `0` | `2` | `1` (8,712), `0` (8,399), `2` (2,781) |
| `mGroundShrinkLv2` | 0x5a | 19,892 | 5 | `0` | `5` | `0` (8,665), `1` (8,018), `2` (1,776) |
| `mHitStopFlag2` | 0x5b | 19,892 | 4 | `0` | `3` | `0` (19,067), `2` (615), `1` (155) |
| `mWindReactionSpeedZ` | 0x5c | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWindReactionAccelerateZ` | 0x60 | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWindReactionSpeedY` | 0x64 | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWindReactionGravityY` | 0x68 | 19,892 | 1 | `0` | `0` | `0` (19,892) |
| `mWork2` | 0x6c | 19,892 | 65 | `0` | `146` | `0` (18,807), `12` (295), `14` (140) |
| `mAttackID` | 0x6e | 19,892 | 20 | `0` | `71` | `0` (18,670), `22` (205), `63` (170) |
| `mHitStopTime` | 0x70 | 19,892 | 18 | `0` | `23` | `0` (16,103), `3` (1,390), `1` (835) |
| `mHitSlowRate` | 0x74 | 19,892 | 20 | `0` | `1` | `0` (19,733), `0.02` (20), `0.11` (15) |
| `mDamageAngle` | 0x78 | 19,892 | 14 | `-180` | `180` | `0` (19,673), `-30` (40), `30` (40) |
| `mDamageFlag` | 0x7c | 19,892 | 7 | `0` | `8` | `0` (17,658), `1` (935), `2` (870) |
| `mGroundShrinkSpeedZ` | 0x80 | 19,892 | 39 | `-40` | `87.75` | `0` (11,132), `5` (7,632), `43` (165) |
| `mGroundShrinkAccelerateZ` | 0x84 | 19,892 | 15 | `-5` | `0` | `0` (11,122), `-0.1` (7,853), `-1` (270) |
| `mGroundShrinkSpeedY` | 0x88 | 19,892 | 5 | `-3.25` | `120` | `0` (19,817), `120` (30), `20` (20) |
| `mGroundShrinkGravityY` | 0x8c | 19,892 | 3 | `-3.25` | `0` | `0` (11,154), `-2` (8,081), `-3.25` (657) |
| `mAirShrinkLv2` | 0x90 | 19,892 | 5 | `0` | `5` | `0` (8,670), `1` (8,079), `2` (1,646) |
| `mGroundBlowLv2` | 0x91 | 19,892 | 6 | `0` | `5` | `0` (10,200), `1` (6,915), `2` (1,154) |
| `mAirBlowLv2` | 0x92 | 19,892 | 6 | `0` | `5` | `0` (10,125), `1` (6,981), `2` (1,134) |
| `mCatchFlag2` | 0x93 | 19,892 | 2 | `0` | `1` | `1` (13,813), `0` (6,079) |
| `mAirShrinkSpeedZ` | 0x94 | 19,892 | 39 | `-40` | `60` | `0` (11,042), `5` (7,693), `12.5` (230) |
| `mAirShrinkAccelerateZ` | 0x98 | 19,892 | 11 | `-3.7` | `0.2` | `0` (18,900), `-0.1` (585), `-3.25` (177) |
| `mAirShrinkSpeedY` | 0x9c | 19,892 | 24 | `0` | `60` | `0` (10,782), `5` (7,888), `15` (342) |
| `mAirShrinkGravityY` | 0xa0 | 19,892 | 12 | `-35` | `0` | `0` (10,742), `-2` (7,903), `-3.25` (872) |
| `mGroundBlowSpeedZ` | 0xa4 | 19,892 | 51 | `-13` | `68.5` | `0` (10,660), `20` (8,143), `3` (145) |
| `mGroundBlowAccelerateZ` | 0xa8 | 19,892 | 8 | `-3.25` | `0` | `0` (10,630), `-1` (8,303), `-0.1` (854) |
| `mGroundBlowSpeedY` | 0xac | 19,892 | 48 | `0` | `105` | `0` (18,783), `30` (290), `35` (90) |
| `mGroundBlowGravityY` | 0xb0 | 19,892 | 18 | `-7` | `0` | `0` (10,655), `-2` (8,138), `-3.25` (457) |
| `mAirBlowSpeedZ` | 0xb4 | 19,892 | 52 | `-13` | `68.5` | `0` (10,695), `20` (8,138), `3` (145) |
| `mAirBlowAccelerateZ` | 0xb8 | 19,892 | 8 | `-3.25` | `0` | `0` (10,710), `-1` (8,283), `-0.1` (789) |
| `mAirBlowSpeedY` | 0xbc | 19,892 | 55 | `-80` | `102.5` | `0` (10,645), `20` (8,128), `30` (255) |
| `mAirBlowGravityY` | 0xc0 | 19,892 | 18 | `-7` | `0` | `0` (10,635), `-2` (8,128), `-3.25` (452) |

And 35 fields more.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rObjCollision](../collision-and-physics/rObjCollision.md) | member: `mpAttackParam` at 0x80 |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1,305 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 142 hits in 8 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 840 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row: `u32` version, `u32` record count, then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk` | 833 | `EM/EM010160/obj/em/em010160/collision` |
| `nativePC/rom/job03_cs12/obj/pl/pl000000/collision/job03/cs012/cs12_01.atk` | 2,483 | `job03_cs12/obj/pl/pl000000/collision/job03/cs012` |
| `job01_cs02.arc:obj\pl\pl000000\collision\job01\cs02\cs02_04` | 192 packed, 1,658 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk.json`](/client/02030004-v2/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk.json).
