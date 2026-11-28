# `cErosionRegionScaleChange`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionRegionScaleChange : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegionScaleChange.h` |
| Reached from | [`rErosionRegionScaleChange`](../../resource-classes/game-data-tables/rErosionRegionScaleChange.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mInitScale` | `MtVector3` | 16 |  |
| 0x20 | `mChangeFrame` | `f32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionRegionScaleChange::MyDTI::newInstance` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `getDataNum` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `load` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `loadCore` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `rErosionRegionScaleChange::loadData` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)
- `save` (`derived/rErosionRegionScaleChange.save.cpp`)
- `~rTbl2` (`rErosionRegionScaleChange/rErosionRegionScaleChange.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionRegionScaleChange`](../../resource-classes/game-data-tables/rErosionRegionScaleChange.md)

<!-- data-model:generated end -->
