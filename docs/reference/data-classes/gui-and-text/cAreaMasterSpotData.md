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
| 0x8 | `mSpotId` | `u32` |  | The spot's id, the `SPOT_NAME_<id>` key of `spot_name.gmd`. *(inferred: the extractor's lookup)* |
| 0xc | `mCategoryNo` | `u32` |  | The spot's category, message `mCategoryNo - 1` of `spot_category.gmd` (1 is "General"). *(inferred: the extractor's lookup)* |
| 0x10 | `mMessageId` | `u32` |  | The spot's description, a message index into `area<n>_spot_info.gmd` of the file's area. *(inferred: the extractor's lookup)* |
| 0x14 | `mStageNoMap` | `s32` |  | The stage whose map shows the spot, a stage number of the stage list. *(inferred: the name and the extractor's lookup)* |
| 0x18 | `mPosX` | `f32` |  | The spot's x position on the stage. *(inferred: the name)* |
| 0x1c | `mPosY` | `f32` |  | The spot's y position. *(inferred: the name)* |
| 0x20 | `mPosZ` | `f32` |  | The spot's z position. *(inferred: the name)* |
| 0x24 | `mImageId` | `u16` |  | The spot's picture. *(inferred: the name)* |
| 0x26 | `mRecommendLevel` | `u8` |  | The recommended level. *(inferred: the name)* |
| 0x27 | `mKeyType` | `u8` |  | What unlocks the spot. *(inferred: the name)* |
| 0x28 | `mMaskType` | `u8` |  | How the spot is masked on the map until found. *(inferred: the name)* |
| 0x29 | `mPosHide` | `bool` |  | Whether the spot's position is hidden. *(inferred: the name)* |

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
