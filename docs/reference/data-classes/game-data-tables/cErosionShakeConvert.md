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

- `rErosionShakeConvert::loadData` (`recompilation/src/DD_ONLINE/prog/rCalcDamage.cpp`)
- `sObjCollision::findErosionCoreAddTime` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rErosionShakeConvert`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rErosionShakeConvert`](../../resource-classes/game-data-tables/rErosionShakeConvert.md)

<!-- data-model:generated end -->

## Sample

A file of [`rErosionShakeConvert`](../../resource-classes/game-data-tables/rErosionShakeConvert.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime.json`](/client/02030004-v2/em_common/obj/em/emParams/erosionShakeConvert.ero_addTime.json).
