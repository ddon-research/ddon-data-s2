---
status: reconstructed
---

# rAttackParam

The attack parameters of a character's or enemy's hit collisions: physical and magic power, element, shrink, blow, down and wind reactions, status ailments, guard, effects and sounds per attack, held by [rObjCollision](../collision-and-physics/rObjCollision.md) (`mpAttackParam`) beside the collision files *(the purpose is inferred from the member names and the owner)*.

## At a glance

| | |
| --- | --- |
| Extension | `.atk` |
| Version | `u32` at 0x0 = 110 (`getDataVersion()`, `cAttackParam::DATA_VERSION`; the class also declares `DATA_VERSION_OLD_PARAM = 108`) |
| DTI id | `0x6e45fabb` |
| Base chain | `rAttackParam : rTbl2<cAttackParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAttackParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1,305 loose files; 1,305 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1,305 of 1,305 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1,305 of 1,305 round trips (written route) |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md), with the class's own `loadCore` (0x647680, recorded): it reads the `u32` count with `rTbl2Base::readDataValue`, reallocates `mpData` as `new (16u) cAttackParam[count]` and calls `loadData` once per record, stopping at the first false. It is the default `loadCore` written out in the class's unit.

`rAttackParam::loadData` (0x646c30, recorded) reads each field with `nDDOIO::readData` at its DWARF width, in this order, which is not the member order:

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

`nativePC/rom/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk` (833 bytes): 3 records of `cAttackParam` (288 bytes each). Decoded by the reconstruction's own load (the harness's field dump, golden t663), at DWARF's offsets and widths.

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

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rObjCollision](../collision-and-physics/rObjCollision.md) | member: `mpAttackParam` at 0x80 |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1,305 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 142 hits in 8 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 840 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row: `u32` version, `u32` record count, then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010160/obj/em/em010160/collision/em010160_level0.atk` | 833 | `EM/EM010160/obj/em/em010160/collision` |
| `nativePC/rom/job03_cs12/obj/pl/pl000000/collision/job03/cs012/cs12_01.atk` | 2,483 | `job03_cs12/obj/pl/pl000000/collision/job03/cs012` |
| `job01_cs02.arc:obj\pl\pl000000\collision\job01\cs02\cs02_04` | 192 packed, 1,658 unpacked | rom root |
