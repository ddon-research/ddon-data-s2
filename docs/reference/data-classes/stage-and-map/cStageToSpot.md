# `cStageToSpot`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageToSpot : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStageToSpot.h` |
| Reached from | [`rStageToSpot`](../../resource-classes/stage-and-map/rStageToSpot.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStageNo` | `u32` |  |  |
| 0xc | `mSpotId` | `u32` |  |  |
| 0x10 | `mRecommendLevel` | `u8` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cStageToSpot::MyDTI::newInstance` (`rStageToSpot/rStageToSpot.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rStageToSpot/rStageToSpot.cpp`)
- `getDataNum` (`rStageToSpot/rStageToSpot.cpp`)
- `load` (`rStageToSpot/rStageToSpot.cpp`)
- `loadCore` (`rStageToSpot/rStageToSpot.cpp`)
- `rStageToSpot::loadData` (`rStageToSpot/rStageToSpot.cpp`)
- `sGame::getStageToSpot` (`shared/sGame.cpp`)
- `save` (`derived/rStageToSpot.save.cpp`)
- `~rTbl2` (`rStageToSpot/rStageToSpot.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStageToSpot`](../../resource-classes/stage-and-map/rStageToSpot.md)

<!-- data-model:generated end -->
