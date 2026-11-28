# `cDmVecWeightParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cDmVecWeightParam : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rDmVecWeightParam.h` |
| Reached from | [`rDmVecWeightParam`](../../resource-classes/game-data-tables/rDmVecWeightParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWeight` | `f32` |  |  |
| 0xc | `mWeightAdjSpeedXZ` | `f32` |  |  |
| 0x10 | `mWeightAdjSpeedY` | `f32` |  |  |
| 0x14 | `mWeightAdjAccXZ` | `f32` |  |  |
| 0x18 | `mWeightAdjAccY` | `f32` |  |  |

## Enums

### `cDmVecWeightParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cDmVecWeightParam::MyDTI::newInstance` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `getDataNum` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `load` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `loadCore` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `rDmVecWeightParam::loadData` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)
- `sObjCollision::getDmVecWeightParam` (`shared/sObjCollision.cpp`)
- `save` (`derived/rDmVecWeightParam.save.cpp`)
- `~rTbl2` (`rDmVecWeightParam/rDmVecWeightParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rDmVecWeightParam`](../../resource-classes/game-data-tables/rDmVecWeightParam.md)

<!-- data-model:generated end -->
