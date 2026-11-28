# `cOcdIrAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdIrAdj : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h` |
| Reached from | [`rOcdIrAdj`](../../resource-classes/game-data-tables/rOcdIrAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv` | `u32` |  |  |
| 0xc | `mOcdRank` | `f32` |  |  |

## Enums

### `cOcdIrAdj::RES_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdIrAdj::MyDTI::newInstance` (`shared/rOcdIrAdj.cpp`)
- `cpOcdCtrl::calcOcdIrAdj` (`shared/cpOcdCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rOcdIrAdj.cpp`)
- `getDataNum` (`shared/rOcdIrAdj.cpp`)
- `load` (`shared/rOcdIrAdj.cpp`)
- `loadCore` (`shared/rOcdIrAdj.cpp`)
- `rOcdIrAdj::loadData` (`shared/rOcdIrAdj.cpp`)
- `sObjCondition::getOcdIrAdjData` (`shared/sObjCondition.cpp`)
- `save` (`derived/rOcdIrAdj.save.cpp`)
- `~rTbl2` (`shared/rOcdIrAdj.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rOcdIrAdj`](../../resource-classes/game-data-tables/rOcdIrAdj.md)

<!-- data-model:generated end -->
