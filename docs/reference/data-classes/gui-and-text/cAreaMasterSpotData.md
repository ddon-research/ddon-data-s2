# `cAreaMasterSpotData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAreaMasterSpotData : cUIResource : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Reached from | [`rAreaMasterSpotData`](../../resource-classes/gui-and-text/rAreaMasterSpotData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSpotId` | `u32` |  |  |
| 0xc | `mCategoryNo` | `u32` |  |  |
| 0x10 | `mMessageId` | `u32` |  |  |
| 0x14 | `mStageNoMap` | `s32` |  |  |
| 0x18 | `mPosX` | `f32` |  |  |
| 0x1c | `mPosY` | `f32` |  |  |
| 0x20 | `mPosZ` | `f32` |  |  |
| 0x24 | `mImageId` | `u16` |  |  |
| 0x26 | `mRecommendLevel` | `u8` |  |  |
| 0x27 | `mKeyType` | `u8` |  |  |
| 0x28 | `mMaskType` | `u8` |  |  |
| 0x29 | `mPosHide` | `bool` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cAreaMasterSpotData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAreaMasterSpotData.cpp`)
- `getDataNum` (`shared/rAreaMasterSpotData.cpp`)
- `load` (`shared/rAreaMasterSpotData.cpp`)
- `loadCore` (`shared/rAreaMasterSpotData.cpp`)
- `rAreaMasterSpotData::loadData` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterSpotData.save.cpp`)
- `~rTbl2` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterSpotData`](../../resource-classes/gui-and-text/rAreaMasterSpotData.md)

<!-- data-model:generated end -->
