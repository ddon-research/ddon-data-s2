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
| 0x8 | `mId` | `u32` |  | The warp location's id, 1 to 67. |
| 0xc | `mSortNo` | `u32` |  | Its place in the list, 0 to 210 in steps of 10. |
| 0x10 | `mAreaId` | `u32` |  | Its area, 0 to 17: an `rLandInfo` area (ddon-extractor names 1 Hidell Plains, 3 Mysree Forest). |
| 0x14 | `mSpotId` | `u32` |  | Its spot, 450 to 1026, each once; ddon-extractor names the spots from their GMD (Outside the Audience Chamber, Craft Room). |
| 0x18 | `mStageNo` | `s32` |  | The stage the warp leads to: 100 Lestania (33), 200 The White Dragon Temple (8), 120 Farana Plains. |
| 0x1c | `mPosNo` | `u32` |  | The start position in that stage (`rStartPos`), 0 to 197. |
| 0x20 | `mMapPosX` | `u16` |  | The icon's X on the map screen, in pixels, 60 to 309 *(inferred: the name and range)*. |
| 0x22 | `mMapPosY` | `u16` |  | The icon's Y, 8 to 421 *(inferred: the name and range)*. |
| 0x24 | `mIconType` | `u8` |  | The icon shown, 0 to 3 (3 ×39, 2 ×21) *(inferred: the name)*. |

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
