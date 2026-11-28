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
| 0x8 | `mCancelTimer` | `f32` |  |  |
| 0xc | `mCancelWaitTimer` | `f32` |  |  |
| 0x10 | `mScaleActiveRate` | `f32` |  |  |
| 0x14 | `mScaleInActiveMax` | `f32` |  |  |
| 0x18 | `mScaleInActiveMin` | `f32` |  |  |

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
