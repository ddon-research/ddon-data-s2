# `cOcdIrAdjPL`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdIrAdjPL : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h` |
| Reached from | [`rOcdIrAdjPL`](../../resource-classes/game-data-tables/rOcdIrAdjPL.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemLank` | `u32` |  |  |
| 0xc | `mOcdRank` | `f32` |  |  |

## Enums

### `cOcdIrAdjPL::RES_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdIrAdjPL::MyDTI::newInstance` (`shared/rOcdIrAdj.cpp`)
- `cpOcdCtrl::calcOcdIrAdj` (`shared/cpOcdCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rOcdIrAdj.cpp`)
- `getDataNum` (`shared/rOcdIrAdj.cpp`)
- `load` (`shared/rOcdIrAdj.cpp`)
- `loadCore` (`shared/rOcdIrAdj.cpp`)
- `rOcdIrAdjPL::loadData` (`shared/rOcdIrAdj.cpp`)
- `sObjCondition::getOcdIrAdjPLData` (`shared/sObjCondition.cpp`)
- `save` (`derived/rOcdIrAdjPL.save.cpp`)
- `~rTbl2` (`shared/rOcdIrAdj.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOcdIrAdjPL`](../../resource-classes/game-data-tables/rOcdIrAdjPL.md)

<!-- data-model:generated end -->
