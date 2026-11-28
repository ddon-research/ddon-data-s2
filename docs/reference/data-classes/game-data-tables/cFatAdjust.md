# `cFatAdjust`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFatAdjust : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFatAdjust.h` |
| Reached from | [`rFatAdjust`](../../resource-classes/game-data-tables/rFatAdjust.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mThreshold` | `f32` |  |  |
| 0x10 | `mRot` | `MtVector3` | 16 |  |
| 0x20 | `mTrans` | `MtVector3` | 16 |  |

## Where the code reads it

- `allocData` (`rFatAdjust/rFatAdjust.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cFatAdjust::MyDTI::newInstance` (`rFatAdjust/rFatAdjust.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rFatAdjust/rFatAdjust.cpp`)
- `getDataNum` (`rFatAdjust/rFatAdjust.cpp`)
- `load` (`rFatAdjust/rFatAdjust.cpp`)
- `loadCore` (`rFatAdjust/rFatAdjust.cpp`)
- `rFatAdjust::loadData` (`rFatAdjust/rFatAdjust.cpp`)
- `save` (`derived/rFatAdjust.save.cpp`)
- `~rTbl2` (`rFatAdjust/rFatAdjust.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rFatAdjust`](../../resource-classes/game-data-tables/rFatAdjust.md)

<!-- data-model:generated end -->
