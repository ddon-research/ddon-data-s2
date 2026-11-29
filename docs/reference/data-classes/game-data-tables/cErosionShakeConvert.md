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
| 0x8 | `mKeyShakesRate` | `f32` |  | How fast the player shakes the input, as a rate: 0.5 to 4.5 in steps of 0.5 over the nine records. *(inferred: the field name)* |
| 0xc | `mAddCoreTime` | `f32` |  | The core time added at that rate: 60 to 540 in steps of 60, so 120 per unit of rate. *(inferred: the field name; frames at 60 a second would make it 1 to 9 seconds, not traced)* |

## Enums

### `cErosionShakeConvert::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cErosionShakeConvert` records: 9 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKeyShakesRate` | 0x8 | 9 | 9 | `0.5` | `4.5` | `0.5` (1), `1` (1), `1.5` (1) |
| `mAddCoreTime` | 0xc | 9 | 9 | `60` | `540` | `120` (1), `180` (1), `240` (1) |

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
