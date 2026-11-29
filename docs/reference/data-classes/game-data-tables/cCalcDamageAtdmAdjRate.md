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
| 0x8 | `mKeyValue` | `f32` |  | A key, 100 to 400 in steps of 100 *(inferred from the name)*. |
| 0xc | `mAtdmAdjRate` | `f32` |  | The scale of the attack-to-defence adjustment at that key; 1 in all four rows *(inferred from the name)*. |

## Enums

### `cCalcDamageAtdmAdjRate::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCalcDamageAtdmAdjRate` records: 4 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyValue` | 0x8 | 4 | 4 | `100` | `400` | `100` (1), `200` (1), `300` (1) |
| `mAtdmAdjRate` | 0xc | 4 | 1 | `1` | `1` | `1` (4) |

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
