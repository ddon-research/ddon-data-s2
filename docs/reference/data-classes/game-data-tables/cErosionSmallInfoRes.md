# `cErosionSmallInfoRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionSmallInfoRes : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionSmallInfoRes`](../../resource-classes/game-data-tables/rErosionSmallInfoRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCancelTimer` | `f32` |  | When a small enemy's erosion is cancelled: 360, 480 or 600. *(inferred: the field name; 6, 8 or 10 seconds if frames, not traced)* |
| 0xc | `mCancelWaitTimer` | `f32` |  | The wait before the cancel; equal to `mCancelTimer` in all 14 files. *(inferred: the field name)* |
| 0x10 | `mScaleActiveRate` | `f32` |  | The enemy's scale while eroded: 1.14 to 1.3, so eroded enemies grow by 14% to 30%. *(inferred: the field name and values)* |
| 0x14 | `mScaleInActiveMax` | `f32` |  | The upper bound of the scale while the erosion is inactive: 0.88 to 1.07. *(inferred: the field name)* |
| 0x18 | `mScaleInActiveMin` | `f32` |  | The lower bound of that scale: 0.77 to 1. *(inferred: the field name)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionSmallInfoRes::MyDTI::newInstance` (`shared/rErosionRegion.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rErosionRegion.cpp`)
- `getDataNum` (`shared/rErosionRegion.cpp`)
- `load` (`shared/rErosionRegion.cpp`)
- `loadCore` (`shared/rErosionRegion.cpp`)
- `rErosionSmallInfoRes::loadData` (`shared/rErosionRegion.cpp`)
- `save` (`derived/rErosionSmallInfoRes.save.cpp`)
- `~rTbl2` (`shared/rErosionRegion.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionSmallInfoRes`](../../resource-classes/game-data-tables/rErosionSmallInfoRes.md)

<!-- data-model:generated end -->
