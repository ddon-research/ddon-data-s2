# `cCalcDamageAtdmAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCalcDamageAtdmAdj : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCalcDamage.h` |
| Reached from | [`rCalcDamageAtdmAdj`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAtdmRate` | `f32` |  |  |
| 0xc | `mDamageAdj` | `f32` |  |  |

## Enums

### `cCalcDamageAtdmAdj::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCalcDamageAtdmAdj::MyDTI::newInstance` (`shared/rCalcDamage.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rCalcDamage.cpp`)
- `getDataNum` (`shared/rCalcDamage.cpp`)
- `load` (`shared/rCalcDamage.cpp`)
- `loadCore` (`shared/rCalcDamage.cpp`)
- `rCalcDamageAtdmAdj::loadData` (`shared/rCalcDamage.cpp`)
- `save` (`derived/rCalcDamageAtdmAdj.save.cpp`)
- `~rTbl2` (`shared/rCalcDamage.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCalcDamageAtdmAdj`](../../resource-classes/game-data-tables/rCalcDamageAtdmAdj.md)

<!-- data-model:generated end -->
