# `cMagicChantParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMagicChantParam : MtObject` |
| Size | 416 bytes (0x1a0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicChantParam.h` |
| Reached from | [`rMagicChantParam`](../../resource-classes/game-data-tables/rMagicChantParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mChantMot` | `u32` |  | The motion played while chanting. *(inferred: the field name)* |
| 0xc | `mChantTime_Gi` | `f32` |  | The chant time: 45 to 330, 90 the most common. *(inferred: the field name; `_Gi` is not resolved)* |
| 0x10 | `mEndType` | `u32` |  | How the chant ends, 0 to 3. *(inferred: the field name)* |
| 0x14 | `mIsChant2` | `bool` |  | Whether the spell has a second chant stage: true in 41 of 305. *(inferred: the field name)* |
| 0x18 | `mChant2Mot` | `u32` |  | The second stage's motion. *(inferred: the field name)* |
| 0x1c | `mChant2Time_Gi` | `f32` |  | The second stage's time: 240 in 41. *(inferred: the field name)* |
| 0x20 | `mIsSetCustomChantTime` | `bool` |  | Whether the ten custom chant times apply: true in 12. *(inferred: the field name)* |
| 0x24 | `mCustomChantTime_Gi` | `f32[10]` |  | Ten chant times, one per step. *(inferred: the field name; what selects a step is not traced)* |
| 0x4c | `mSetType` | `u32` |  | 0 or 1; 1 in 79 of 305. *(inferred: the field name; what it sets is not traced)* |
| 0x50 | `mIsConst` | `bool` |  | Whether the shot position is held constant. *(inferred: the field name)* |
| 0x54 | `mJointNo` | `s32` |  | The joint the shot starts from; 255 (none) in 183. *(inferred: the field name and values)* |
| 0x60 | `mShotPosOffset` | `MtMatrix` | 64 | The shot's offset from that joint, a matrix (its translation row 0 to 300 up and 0 to 1000 forward). *(inferred: the field name and values)* |
| 0xa0 | `mNoneLockOnPos` | `MtMatrix` | 64 | Where the spell aims without a lock-on, a matrix relative to the caster. *(inferred: the field name)* |
| 0xe0 | `mNoneLockOnPosNext` | `MtMatrix` | 64 | The same for the next shot. *(inferred: the field name)* |
| 0x120 | `mShotOption` | `u32` |  | A shot option of `CHANT_SHOT_OPTION`: 0 none, 1 go to the target (39 of 305). *(names: the enum through ddon-extractor)* |
| 0x124 | `mShotMot` | `u32` |  | The motion of the shot. *(inferred: the field name)* |
| 0x128 | `mIsMotLoop` | `bool` |  | Whether the shot motion loops. *(inferred: the field name)* |
| 0x12c | `mShotLoopingTime` | `f32` |  | How long a looping shot lasts: 0 to 181. *(inferred: the field name)* |
| 0x130 | `mIsUseShotLimitXAngle` | `bool` |  | Whether the shot's pitch is limited. *(inferred: the field name)* |
| 0x134 | `mShotLimitXAngle` | `f32` |  | The pitch limit, 15 to 75 (degrees). *(inferred: the field name and values)* |
| 0x138 | `mEndMotion` | `u32` |  | The motion after the shot. *(inferred: the field name)* |
| 0x13c | `mChantCameraNumber` | `u32` |  | The camera during the chant; 0xFFFFFFFF none. *(inferred: the field name)* |
| 0x140 | `mShotCameraNumber` | `u32` |  | The camera during the shot. *(inferred: the field name)* |
| 0x144 | `mEndCameraNumber` | `u32` |  | The camera at the end. *(inferred: the field name)* |
| 0x148 | `mShlBornFrame` | `f32` |  | The frame of the shot motion at which the shell is created. *(inferred: the field name)* |
| 0x14c | `mShlGroupNumber` | `u32` |  | The shell's group in the job's shell list. *(inferred: the field name)* |
| 0x150 | `mShlIndexNumber` | `u32` |  | The shell's index in that group. *(inferred: the field name)* |
| 0x154 | `mShlGroupNumberNext` | `u32` |  | The next shell's group. *(inferred: the field name)* |
| 0x158 | `mShlIndexNumberNext` | `u32` |  | The next shell's index. *(inferred: the field name)* |
| 0x15c | `mIsCanMove` | `bool` |  | Whether the caster can move while chanting: true in 98 of 305. *(inferred: the field name)* |
| 0x160 | `mChantAttribute` | `u32` |  | The spell's attribute, 0 to 6. *(inferred: the field name; the element mapping is not traced)* |
| 0x164 | `mIsUseChantCommand` | `bool` |  | Whether the chant uses a command word ([`cMagicCommandWord`](cMagicCommandWord.md)): true in 123. *(inferred: the field name)* |
| 0x168 | `mChantCommandLevel` | `s32` |  | The command's difficulty, `CHANT_COMMAND_EASY`, `_NORMAL` or `_HARD` (0, 1, 2). *(names: the enum through ddon-extractor)* |
| 0x16c | `mMagocCommandNo` | `s32` |  | The command word's index; -1 none. *(inferred: the field name; `Magoc` is DWARF's spelling)* |
| 0x170 | `mIsUseAutoRock` | `bool` |  | Whether auto-aim (auto lock) is on: true in 144. *(inferred: the field name; `Rock` reads as lock)* |
| 0x174 | `mAutoRockRange` | `f32` |  | The auto-aim's range, 1400 to 3500. *(inferred: the field name)* |
| 0x178 | `mAutoRockAngle` | `f32` |  | The auto-aim's angle, 15 to 60 (degrees). *(inferred: the field name)* |
| 0x17c | `mChant2EffectIndex` | `s32` |  | The effect of the second chant stage; -1 none. *(inferred: the field name)* |
| 0x180 | `mChant2EffectNumber` | `s32` |  | The effect number of the second stage; -1 none. *(inferred: the field name)* |
| 0x184 | `mChant2EffectFrame` | `f32` |  | The frame the second stage's effect starts. *(inferred: the field name)* |
| 0x188 | `mChant2SeFrame` | `f32` |  | The frame its sound starts. *(inferred: the field name)* |
| 0x18c | `mIsAimTargetSpot` | `bool` |  | Whether the spell aims at a target spot: true in 78. *(inferred: the field name)* |
| 0x190 | `mAimTargetSpotMaxRange` | `f32` |  | The spot's maximum range, 1000 to 2000. *(inferred: the field name)* |
| 0x194 | `mAimTargetSpotMinRange` | `f32` |  | The spot's minimum range, 50 to 200. *(inferred: the field name)* |
| 0x198 | `mIsNoChantSe` | `bool` |  | Turns off the chant sound: true in 6. *(inferred: the field name)* |
| 0x19c | `mAddHealHate` | `f32` |  | Hate (enemy attention) for healing that the caster gains when the spell is cast (`cHmMagicChantCustomShot::preInit`): 100 or 150 in four records. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cMagicChantParam` records: 305 records in 23 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mChantMot` | 0x8 | 305 | 8 | `0` | `151` | `100` (182), `10` (26), `151` (26) |
| `mChantTime_Gi` | 0xc | 305 | 14 | `0` | `540` | `90` (69), `210` (40), `120` (33) |
| `mEndType` | 0x10 | 305 | 4 | `0` | `3` | `1` (189), `3` (74), `0` (36) |
| `mIsChant2` | 0x14 | 305 | 2 |  |  | `false` (264), `true` (41) |
| `mChant2Mot` | 0x18 | 305 | 5 | `0` | `189` | `0` (263), `152` (17), `155` (9) |
| `mChant2Time_Gi` | 0x1c | 305 | 3 | `0` | `240` | `0` (263), `240` (41), `180` (1) |
| `mIsSetCustomChantTime` | 0x20 | 305 | 2 |  |  | `false` (293), `true` (12) |
| `mSetType` | 0x4c | 305 | 2 | `0` | `1` | `0` (226), `1` (79) |
| `mIsConst` | 0x50 | 305 | 2 |  |  | `false` (272), `true` (33) |
| `mJointNo` | 0x54 | 305 | 5 | `0` | `255` | `255` (183), `0` (79), `11` (18) |
| `mShotOption` | 0x120 | 305 | 2 | `0` | `1` | `0` (266), `1` (39) |
| `mShotMot` | 0x124 | 305 | 25 | `0` | `210` | `130` (33), `0` (30), `14` (25) |
| `mIsMotLoop` | 0x128 | 305 | 2 |  |  | `false` (174), `true` (131) |
| `mShotLoopingTime` | 0x12c | 305 | 24 | `0` | `181` | `0` (173), `60` (32), `30` (20) |
| `mIsUseShotLimitXAngle` | 0x130 | 305 | 2 |  |  | `false` (262), `true` (43) |
| `mShotLimitXAngle` | 0x134 | 305 | 5 | `0` | `75` | `0` (246), `15` (17), `30` (17) |
| `mEndMotion` | 0x138 | 305 | 18 | `0` | `196` | `0` (165), `12` (17), `145` (12) |
| `mChantCameraNumber` | 0x13c | 305 | 5 | `0` | `4294967295` | `0` (221), `4` (40), `111` (39) |
| `mShotCameraNumber` | 0x140 | 305 | 12 | `0` | `4294967295` | `4294967295` (153), `0` (44), `17` (25) |
| `mEndCameraNumber` | 0x144 | 305 | 12 | `0` | `4294967295` | `4294967295` (153), `0` (44), `17` (25) |
| `mShlBornFrame` | 0x148 | 305 | 34 | `0` | `500000` | `20` (42), `0` (33), `30` (24) |
| `mShlGroupNumber` | 0x14c | 305 | 18 | `0` | `17` | `0` (47), `3` (26), `5` (23) |
| `mShlIndexNumber` | 0x150 | 305 | 5 | `0` | `4` | `0` (270), `1` (17), `4` (16) |
| `mShlGroupNumberNext` | 0x154 | 305 | 18 | `0` | `17` | `0` (47), `3` (26), `5` (23) |
| `mShlIndexNumberNext` | 0x158 | 305 | 8 | `0` | `8` | `1` (164), `0` (47), `3` (36) |
| `mIsCanMove` | 0x15c | 305 | 2 |  |  | `false` (207), `true` (98) |
| `mChantAttribute` | 0x160 | 305 | 6 | `0` | `6` | `5` (114), `0` (82), `2` (36) |
| `mIsUseChantCommand` | 0x164 | 305 | 2 |  |  | `false` (182), `true` (123) |
| `mChantCommandLevel` | 0x168 | 305 | 3 | `0` | `2` | `0` (246), `2` (43), `1` (16) |
| `mMagocCommandNo` | 0x16c | 305 | 16 | `-1` | `14` | `-1` (182), `0` (18), `1` (9) |
| `mIsUseAutoRock` | 0x170 | 305 | 2 |  |  | `false` (161), `true` (144) |
| `mAutoRockRange` | 0x174 | 305 | 10 | `0` | `3500` | `0` (153), `1500` (50), `2000` (33) |
| `mAutoRockAngle` | 0x178 | 305 | 6 | `0` | `60` | `0` (153), `15` (58), `20` (37) |
| `mChant2EffectIndex` | 0x17c | 305 | 2 | `-1` | `0` | `-1` (270), `0` (35) |
| `mChant2EffectNumber` | 0x180 | 305 | 3 | `-1` | `2` | `-1` (270), `0` (27), `2` (8) |
| `mChant2EffectFrame` | 0x184 | 305 | 5 | `-1` | `59` | `0` (262), `59` (18), `39` (9) |
| `mChant2SeFrame` | 0x188 | 305 | 4 | `-1` | `60` | `0` (262), `60` (26), `40` (9) |
| `mIsAimTargetSpot` | 0x18c | 305 | 2 |  |  | `false` (227), `true` (78) |
| `mAimTargetSpotMaxRange` | 0x190 | 305 | 5 | `0` | `2000` | `0` (227), `1500` (44), `2000` (17) |
| `mAimTargetSpotMinRange` | 0x194 | 305 | 4 | `0` | `200` | `0` (227), `100` (62), `200` (8) |
| `mIsNoChantSe` | 0x198 | 305 | 2 |  |  | `false` (299), `true` (6) |
| `mAddHealHate` | 0x19c | 305 | 3 | `0` | `150` | `0` (301), `150` (3), `100` (1) |

## Where the code reads it

- `cHmMagicChantCustomNextChant::move` (`recompilation/src/DD_ONLINE/prog/cHmMagicChantAction.cpp`)
- `cHmMagicChantCustomShot::preInit` (`recompilation/src/DD_ONLINE/prog/cHmMagicChantAction.cpp`)
- `cHmMagicChantNormalShot::preInit` (`recompilation/src/DD_ONLINE/prog/cHmMagicChantAction.cpp`)
- `cStateMagicChant::job04Init` (`recompilation/src/DD_ONLINE/prog/cStateHuman.cpp`)
- `cStateMagicChant::job06Init` (`recompilation/src/DD_ONLINE/prog/cStateHuman.cpp`)
- `rMagicChantParam::loadData` (`recompilation/src/DD_ONLINE/prog/rMagicChantParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMagicChantParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rMagicChantParam`](../../resource-classes/game-data-tables/rMagicChantParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rMagicChantParam`](../../resource-classes/game-data-tables/rMagicChantParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM011003/obj/hmem/magic_chant/job04.chant.json`](/client/02030004-v2/EM/EM011003/obj/hmem/magic_chant/job04.chant.json).
