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
| 0x8 | `mAtdmRate` | `f32` |  | The key: the attack-to-defence balance, -200 to 200 in steps of 1 (401 rows per file) *(inferred: "atdm" = attack/defence, from the names)*. |
| 0xc | `mDamageAdj` | `f32` |  | The damage multiplier at that balance, 0.16 at -200 to 6.19 at 200 *(the curve: the file's values)*. The `Em` file holds the curve for enemies *(inferred from the file name)*. |

## Enums

### `cCalcDamageAtdmAdj::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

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
