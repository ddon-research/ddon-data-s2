# `cCalcDamageAtdmAdjRate`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCalcDamageAtdmAdjRate : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rCalcDamageAtdmAdjRate`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdjRate.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyValue` | `f32` |  |  |
| 0xc | `mAtdmAdjRate` | `f32` |  |  |

## Enums

### `cCalcDamageAtdmAdjRate::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCalcDamageAtdmAdjRate::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rCalcDamageAtdmAdjRate::loadData` (`shared/rCalcDamage.cpp`)
- `save` (`derived/rCalcDamageAtdmAdjRate.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCalcDamageAtdmAdjRate`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdjRate.md)

<!-- data-model:generated end -->
