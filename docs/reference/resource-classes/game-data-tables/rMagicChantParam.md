---
status: reconstructed
---

# rMagicChantParam

How each spell of a magic job is chanted and cast: per spell, the chant motion and time (and a second chant [stage](../../glossary.md#stage)), where the shot comes from and where it aims without a lock-on, the shot and end motions and cameras, the shell it fires, whether the caster can move, the chant command, auto-aim, effects and sounds. One file per job (`job04.chant`, `job05.chant`), also under human enemies' `obj/hmem/magic_chant` *([inferred](../../glossary.md#inferred) from the member and file names; `Magoc` and `AutoRock` are [DWARF](../../glossary.md#dwarf)'s spellings)*.

## At a glance

| | |
| --- | --- |
| Extension | `.chant` |
| Version | `u32` at 0x0 = 17 (`getDataVersion()`, `cMagicChantParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x05bcdc9d` |
| [Base chain](../../glossary.md#base-chain) | `rMagicChantParam : rTbl2<cMagicChantParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicChantParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 23 loose files; 23 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 23 of 23 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 23 of 23 [round trips](../../glossary.md#round-trip) (written route) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cMagicChantParam>::load` (0x1a9bc00), the default `loadCore` (0x1a9bd10), then `rMagicChantParam::loadData` (0x6a0290, recorded) per record, 370 bytes on disk (`job04.chant` in `EM011003`: 14 records, 5,188 bytes; `job05.chant`: 8 records, 2,968 bytes; `job04` in `job04.arc`: 16 records, 5,928 bytes). Every field goes through `nDDOIO::readData`; the three chant times go through a local `f32` and a setter (`setChantTime`, `setChant2Time`, `setCustomChantTime`, which ignores an index of 10 or more). The order differs from the member order:

1. `mChantMot` (`u32`, 0x8), the chant time into `mChantTime_Gi` (`f32`, 0xc), `mEndType` (`u32`, 0x10), `mIsChant2` (`bool`, 0x14), `mChant2Mot` (`u32`, 0x18), the second chant time into `mChant2Time_Gi` (`f32`, 0x1c);
2. `mSetType` (`u32`, 0x4c), `mIsConst` (`bool`, 0x50), `mJointNo` (`s32`, 0x54), `mShotOption` (`u32`, 0x120);
3. three `MtMatrix` of 64 bytes: `mShotPosOffset` (0x60), `mNoneLockOnPos` (0xa0), `mNoneLockOnPosNext` (0xe0);
4. the shot: `mShotMot` (`u32`), `mIsMotLoop` (`bool`), `mShotLoopingTime` (`f32`), `mIsUseShotLimitXAngle` (`bool`), `mShotLimitXAngle` (`f32`), `mEndMotion` (`u32`), 0x124 to 0x138;
5. the cameras `mChantCameraNumber`, `mShotCameraNumber`, `mEndCameraNumber` (`u32`, 0x13c to 0x144);
6. the shell: `mShlBornFrame` (`f32`, 0x148), `mShlGroupNumber`, `mShlIndexNumber`, `mShlGroupNumberNext`, `mShlIndexNumberNext` (`u32`, 0x14c to 0x158);
7. `mIsCanMove` (`bool`, 0x15c), `mChantAttribute` (`u32`, 0x160), `mIsUseChantCommand` (`bool`, 0x164), `mChantCommandLevel` and `mMagocCommandNo` (`s32`, 0x168, 0x16c);
8. `mIsUseAutoRock` (`bool`, 0x170), `mAutoRockRange` and `mAutoRockAngle` (`f32`, 0x174, 0x178);
9. `mChant2EffectIndex`, `mChant2EffectNumber` (`s32`, 0x17c, 0x180), `mChant2EffectFrame`, `mChant2SeFrame` (`f32`, 0x184, 0x188);
10. `mIsSetCustomChantTime` (`bool`, 0x20), then ten times into `mCustomChantTime_Gi[0..9]` (`f32`, 0x24);
11. `mIsAimTargetSpot` (`bool`, 0x18c), `mAimTargetSpotMaxRange`, `mAimTargetSpotMinRange` (`f32`, 0x190, 0x194), `mIsNoChantSe` (`bool`, 0x198), `mAddHealHate` (`f32`, 0x19c).

No `save` of its own; the reconstruction's derived save writes the same fields back in this order (the written route). The chant command words a spell may use are in [rMagicCommandWord](rMagicCommandWord.md) *(inferred from `mIsUseChantCommand` and the file names)*.

## Sample values

`nativePC/rom/EM/EM011003/obj/hmem/magic_chant/job04.chant` (5,188 bytes): 14 records of `cMagicChantParam` (416 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mChantMot` | 100 | 112 | 112 | 100 | 100 |
| `mChantTime_Gi` | 120 | 90 | 90 | 90 | 90 |
| `mEndType` | 1 | 3 | 3 | 1 | 1 |
| `mIsChant2` | false | false | false | false | false |
| `mChant2Mot` | 0 | 0 | 0 | 0 | 0 |
| `mChant2Time_Gi` | 0 | 0 | 0 | 0 | 0 |
| `mIsSetCustomChantTime` | false | false | false | false | false |
| `mCustomChantTime_Gi` † | [0, 0, 0, 0, …] (10) | [0, 0, 0, 0, …] (10) | [0, 0, 0, 0, …] (10) | [0, 0, 0, 0, …] (10) | [0, 0, 0, 0, …] (10) |

The first 8 of 46 members. † [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 574 values compared.

## Data model

How a magic job's spells are chanted and released: each [`cMagicChantParam`](../../data-classes/game-data-tables/cMagicChantParam.md) is one spell, with the chant's motion and time, an optional second stage, the shot's joint, offset and aim without lock-on, the shell it fires, the cameras, the auto-aim and the command word ([rMagicCommandWord](rMagicCommandWord.md)). One file per job and per magic-using human enemy, 23 files, 305 spells. See [Human enemies and jobs](../../../explanation/resources/human-enemies-and-jobs.md).

<!-- data-model:generated begin -->
The classes `rMagicChantParam` holds its data in, from the DWARF layout records: 2 types with 46 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rMagicChantParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cMagicChantParam`](../../data-classes/game-data-tables/cMagicChantParam.md) | One record per spell of a magic job or human enemy. | `MtObject` | 46 |
| `rMagicChantParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rMagicChantParam`

No data members.

### Nested types

#### `rMagicChantParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cMagicChantParam` | 46 | 416 | [`cMagicChantParam`](../../data-classes/game-data-tables/cMagicChantParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cMagicChantParam::MyDTI::newInstance` (`rMagicChantParam/rMagicChantParam.cpp`)
- `cpJobBase::setMagicChantParam` (`shared/cpJobBase.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rMagicChantParam/rMagicChantParam.cpp`)
- `getDataNum` (`rMagicChantParam/rMagicChantParam.cpp`)
- `load` (`rMagicChantParam/rMagicChantParam.cpp`)
- `loadCore` (`rMagicChantParam/rMagicChantParam.cpp`)
- `save` (`derived/rMagicChantParam.save.cpp`)
- `table_rMagicChantParam` (`derived/rMagicChantParam.save.cpp`)
- `uHuman::getMagicChantParam` (`shared/uHuman.cpp`)
- `uHuman::setMagicChantParam` (`shared/uHuman.cpp`)
- `~rTbl2` (`rMagicChantParam/rMagicChantParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 23 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 7 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM011003/obj/hmem/magic_chant/job04.chant` | 5,188 | `EM/EM011003/obj/hmem/magic_chant` |
| `nativePC/rom/EM/EM011024/obj/hmem/magic_chant/job05.chant` | 2,968 | `EM/EM011024/obj/hmem/magic_chant` |
| `job04.arc:obj\pl\pl000000\param\magicchantparam\job04` | 472 packed, 5,928 unpacked | `.` |
