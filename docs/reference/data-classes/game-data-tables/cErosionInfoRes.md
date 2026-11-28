# `cErosionInfoRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionInfoRes : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rErosionRegion.h` |
| Reached from | [`rErosionInfoRes`](../../resource-classes/game-data-tables/rErosionInfoRes.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mRegenerateTimer` | `f32[4]` |  | Four regeneration timers of the erosion, one per stage of its regrowth; all four read per record. *(inferred: the field name; the unit is not traced)* |
| 0x18 | `mCancelTimer` | `f32[5]` |  | Five timers after which the erosion is cancelled. *(inferred: the field name; the unit is not traced)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionInfoRes::MyDTI::newInstance` (`shared/rErosionRegion.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rErosionRegion.cpp`)
- `getDataNum` (`shared/rErosionRegion.cpp`)
- `load` (`shared/rErosionRegion.cpp`)
- `loadCore` (`shared/rErosionRegion.cpp`)
- `rErosionInfoRes::loadData` (`shared/rErosionRegion.cpp`)
- `save` (`derived/rErosionInfoRes.save.cpp`)
- `~rTbl2` (`shared/rErosionRegion.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionInfoRes`](../../resource-classes/game-data-tables/rErosionInfoRes.md)

<!-- data-model:generated end -->
