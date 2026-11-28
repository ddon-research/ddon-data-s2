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
| 0x19c | `mAddHealHate` | `f32` |  | Hate (enemy attention) added when the spell heals: 100 or 150 in four records. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cMagicChantParam::MyDTI::newInstance` (`rMagicChantParam/rMagicChantParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rMagicChantParam/rMagicChantParam.cpp`)
- `getDataNum` (`rMagicChantParam/rMagicChantParam.cpp`)
- `load` (`rMagicChantParam/rMagicChantParam.cpp`)
- `loadCore` (`rMagicChantParam/rMagicChantParam.cpp`)
- `rMagicChantParam::loadData` (`rMagicChantParam/rMagicChantParam.cpp`)
- `table_rMagicChantParam` (`derived/rMagicChantParam.save.cpp`)
- `~rTbl2` (`rMagicChantParam/rMagicChantParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMagicChantParam`](../../resource-classes/game-data-tables/rMagicChantParam.md)

<!-- data-model:generated end -->
