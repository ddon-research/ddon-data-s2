# `cErosionSuperInfoRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionSuperInfoRes : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionSuperInfoRes`](../../resource-classes/game-data-tables/rErosionSuperInfoRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCorepointType` | `s32` |  |  |
| 0xc | `mAdjustDamageRate` | `f32` |  |  |
| 0x10 | `mApearTime` | `f32` |  |  |
| 0x14 | `mRegionCategory` | `s32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionSuperInfoRes::MyDTI::newInstance` (`shared/rErosionRegion.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rErosionRegion.cpp`)
- `getDataNum` (`shared/rErosionRegion.cpp`)
- `load` (`shared/rErosionRegion.cpp`)
- `loadCore` (`shared/rErosionRegion.cpp`)
- `rErosionSuperInfoRes::loadData` (`shared/rErosionRegion.cpp`)
- `save` (`derived/rErosionSuperInfoRes.save.cpp`)
- `~rTbl2` (`shared/rErosionRegion.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionSuperInfoRes`](../../resource-classes/game-data-tables/rErosionSuperInfoRes.md)

<!-- data-model:generated end -->
