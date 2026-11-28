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
| 0x8 | `mChantMot` | `u32` |  |  |
| 0xc | `mChantTime_Gi` | `f32` |  |  |
| 0x10 | `mEndType` | `u32` |  |  |
| 0x14 | `mIsChant2` | `bool` |  |  |
| 0x18 | `mChant2Mot` | `u32` |  |  |
| 0x1c | `mChant2Time_Gi` | `f32` |  |  |
| 0x20 | `mIsSetCustomChantTime` | `bool` |  |  |
| 0x24 | `mCustomChantTime_Gi` | `f32[10]` |  |  |
| 0x4c | `mSetType` | `u32` |  |  |
| 0x50 | `mIsConst` | `bool` |  |  |
| 0x54 | `mJointNo` | `s32` |  |  |
| 0x60 | `mShotPosOffset` | `MtMatrix` | 64 |  |
| 0xa0 | `mNoneLockOnPos` | `MtMatrix` | 64 |  |
| 0xe0 | `mNoneLockOnPosNext` | `MtMatrix` | 64 |  |
| 0x120 | `mShotOption` | `u32` |  |  |
| 0x124 | `mShotMot` | `u32` |  |  |
| 0x128 | `mIsMotLoop` | `bool` |  |  |
| 0x12c | `mShotLoopingTime` | `f32` |  |  |
| 0x130 | `mIsUseShotLimitXAngle` | `bool` |  |  |
| 0x134 | `mShotLimitXAngle` | `f32` |  |  |
| 0x138 | `mEndMotion` | `u32` |  |  |
| 0x13c | `mChantCameraNumber` | `u32` |  |  |
| 0x140 | `mShotCameraNumber` | `u32` |  |  |
| 0x144 | `mEndCameraNumber` | `u32` |  |  |
| 0x148 | `mShlBornFrame` | `f32` |  |  |
| 0x14c | `mShlGroupNumber` | `u32` |  |  |
| 0x150 | `mShlIndexNumber` | `u32` |  |  |
| 0x154 | `mShlGroupNumberNext` | `u32` |  |  |
| 0x158 | `mShlIndexNumberNext` | `u32` |  |  |
| 0x15c | `mIsCanMove` | `bool` |  |  |
| 0x160 | `mChantAttribute` | `u32` |  |  |
| 0x164 | `mIsUseChantCommand` | `bool` |  |  |
| 0x168 | `mChantCommandLevel` | `s32` |  |  |
| 0x16c | `mMagocCommandNo` | `s32` |  |  |
| 0x170 | `mIsUseAutoRock` | `bool` |  |  |
| 0x174 | `mAutoRockRange` | `f32` |  |  |
| 0x178 | `mAutoRockAngle` | `f32` |  |  |
| 0x17c | `mChant2EffectIndex` | `s32` |  |  |
| 0x180 | `mChant2EffectNumber` | `s32` |  |  |
| 0x184 | `mChant2EffectFrame` | `f32` |  |  |
| 0x188 | `mChant2SeFrame` | `f32` |  |  |
| 0x18c | `mIsAimTargetSpot` | `bool` |  |  |
| 0x190 | `mAimTargetSpotMaxRange` | `f32` |  |  |
| 0x194 | `mAimTargetSpotMinRange` | `f32` |  |  |
| 0x198 | `mIsNoChantSe` | `bool` |  |  |
| 0x19c | `mAddHealHate` | `f32` |  |  |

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
