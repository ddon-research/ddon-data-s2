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
| 0x8 | `mWeight` | `f32` |  | The weight threshold: `getDmVecWeightParam(weight)` returns the last row whose `mWeight` is below the unit's weight. 0, 40 and 90. |
| 0xc | `mWeightAdjSpeedXZ` | `f32` |  | The multiplier on horizontal knock-back speed for that weight; 1. |
| 0x10 | `mWeightAdjSpeedY` | `f32` |  | The multiplier on vertical speed; 1 to 1.05. |
| 0x14 | `mWeightAdjAccXZ` | `f32` |  | The multiplier on horizontal acceleration; 1 to 1.2. |
| 0x18 | `mWeightAdjAccY` | `f32` |  | The multiplier on vertical acceleration; 1 to 1.2. |

## Enums

### `cDmVecWeightParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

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
