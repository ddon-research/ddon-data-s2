# `cErosionShakeConvert`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cErosionShakeConvert : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rErosionShakeConvert`](../../resource-classes/game-data-tables/rErosionShakeConvert.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyShakesRate` | `f32` |  |  |
| 0xc | `mAddCoreTime` | `f32` |  |  |

## Enums

### `cErosionShakeConvert::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cErosionShakeConvert::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rErosionShakeConvert::loadData` (`shared/rCalcDamage.cpp`)
- `sObjCollision::findErosionCoreAddTime` (`shared/sObjCollision.cpp`)
- `save` (`derived/rErosionShakeConvert.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rErosionShakeConvert`](../../resource-classes/game-data-tables/rErosionShakeConvert.md)

<!-- data-model:generated end -->
