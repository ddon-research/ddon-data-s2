# `cWarpLocation`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWarpLocation : cUIResource : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWarpLocation.h` |
| Reached from | [`rWarpLocation`](../../resource-classes/stage-and-map/rWarpLocation.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mSortNo` | `u32` |  |  |
| 0x10 | `mAreaId` | `u32` |  |  |
| 0x14 | `mSpotId` | `u32` |  |  |
| 0x18 | `mStageNo` | `s32` |  |  |
| 0x1c | `mPosNo` | `u32` |  |  |
| 0x20 | `mMapPosX` | `u16` |  |  |
| 0x22 | `mMapPosY` | `u16` |  |  |
| 0x24 | `mIconType` | `u8` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cWarpLocation::MyDTI::newInstance` (`rWarpLocation/rWarpLocation.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rWarpLocation/rWarpLocation.cpp`)
- `getDataNum` (`rWarpLocation/rWarpLocation.cpp`)
- `load` (`rWarpLocation/rWarpLocation.cpp`)
- `loadCore` (`rWarpLocation/rWarpLocation.cpp`)
- `rWarpLocation::loadData` (`rWarpLocation/rWarpLocation.cpp`)
- `sGUIExt::getWarpInfo` (`shared/sGUIExt.cpp`)
- `save` (`derived/rWarpLocation.save.cpp`)
- `uGUINewspaper::questwarpCallBack` (`shared/uGUINewspaper.cpp`)
- `~rTbl2` (`rWarpLocation/rWarpLocation.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rWarpLocation`](../../resource-classes/stage-and-map/rWarpLocation.md)

<!-- data-model:generated end -->
