# `cChildRegionStatusParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cChildRegionStatusParam : MtObject` |
| Size | 352 bytes (0x160), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |
| Reached from | [`rChildRegionStatusParam`](../../resource-classes/game-data-tables/rChildRegionStatusParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNo` | `u32` |  |  |
| 0xc | `mParentNo` | `u32[2]` |  |  |
| 0x14 | `mAttackTolerance` | `f32[4]` |  |  |
| 0x24 | `mMagicTolerance` | `f32[7]` |  |  |
| 0x40 | `mShrinkAdj` | `f32` |  |  |
| 0x44 | `mBlowAdj` | `f32` |  |  |
| 0x48 | `mDownAdj` | `f32` |  |  |
| 0x4c | `mShrinkDamageRatePhys` | `f32[4]` |  |  |
| 0x5c | `mShrinkDamageRateMagic` | `f32[7]` |  |  |
| 0x78 | `mBlowDamageRatePhys` | `f32[4]` |  |  |
| 0x88 | `mBlowDamageRateMagic` | `f32[7]` |  |  |
| 0xa4 | `mDownDamageRatePhys` | `f32[4]` |  |  |
| 0xb4 | `mDownDamageRateMagic` | `f32[7]` |  |  |
| 0xd0 | `mRageShrinkAdj` | `f32` |  |  |
| 0xd4 | `mOcdAdj` | `f32` |  |  |
| 0xd8 | `mShakeAdjPhys` | `f32[4]` |  |  |
| 0xe8 | `mShakeAdjMagic` | `f32[7]` |  |  |
| 0x104 | `mShakeAdjShake` | `f32` |  |  |
| 0x108 | `mHitStopAdj` | `f32` |  |  |
| 0x10c | `mHitSlowAdj` | `f32` |  |  |
| 0x110 | `mHitStopDefenceAttr` | `u32` |  |  |
| 0x114 | `mCorePointType` | `u32` |  |  |
| 0x118 | `mCorePointID` | `s32` |  |  |
| 0x11c | `mCoreJointNo` | `s32` |  |  |
| 0x120 | `mCoreJointOffset` | `MtVector3` | 16 |  |
| 0x130 | `mCoreEpvIndex` | `s32` |  |  |
| 0x134 | `mCoreEpvElementNo` | `s32` |  |  |
| 0x138 | `mSurface` | `u32` |  |  |
| 0x13c | `mIsClimbBonus` | `bool` |  |  |
| 0x13d | `mIsDownWeakRegion` | `bool` |  |  |
| 0x140 | `mAttackReactionType` | `u32[4]` |  |  |
| 0x150 | `mIsElementWeakRegion` | `bool[7]` |  |  |

## Where the code reads it

- `allocData` (`shared/rRegionStatusParam.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cChildRegionStatus::setParamFromRes` (`shared/cChildRegionStatus.cpp`)
- `cChildRegionStatusParam::MyDTI::newInstance` (`shared/rRegionStatusParam.cpp`)
- `cpHpDamageCtrl::addChildRegion` (`shared/cpHpDamageCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rRegionStatusParam.cpp`)
- `getDataNum` (`shared/rRegionStatusParam.cpp`)
- `load` (`shared/rRegionStatusParam.cpp`)
- `loadCore` (`shared/rRegionStatusParam.cpp`)
- `rChildRegionStatusParam::loadData` (`shared/rRegionStatusParam.cpp`)
- `save` (`derived/rChildRegionStatusParam.save.cpp`)
- `table_rChildRegionStatusParam` (`derived/rChildRegionStatusParamList.save.cpp`)
- `~rTbl2` (`shared/rRegionStatusParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rChildRegionStatusParam`](../../resource-classes/game-data-tables/rChildRegionStatusParam.md)

<!-- data-model:generated end -->
