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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cDmVecWeightParam` records: 3 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mWeight` | 0x8 | 3 | 3 | `0` | `90` | `0` (1), `40` (1), `90` (1) |
| `mWeightAdjSpeedXZ` | 0xc | 3 | 1 | `1` | `1` | `1` (3) |
| `mWeightAdjSpeedY` | 0x10 | 3 | 3 | `1` | `1.05` | `1` (1), `1.02` (1), `1.05` (1) |
| `mWeightAdjAccXZ` | 0x14 | 3 | 3 | `1` | `1.2` | `1` (1), `1.1` (1), `1.2` (1) |
| `mWeightAdjAccY` | 0x18 | 3 | 3 | `1` | `1.2` | `1` (1), `1.1` (1), `1.2` (1) |

## Where the code reads it

- `rDmVecWeightParam::loadData` (`recompilation/src/DD_ONLINE/prog/rDmVecWeightParam.cpp`)
- `sObjCollision::getDmVecWeightParam` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDmVecWeightParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rDmVecWeightParam`](../../resource-classes/game-data-tables/rDmVecWeightParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rDmVecWeightParam`](../../resource-classes/game-data-tables/rDmVecWeightParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/dmWeightParam.dvw.json`](/client/02030004-v2/game_common/etc/dmWeightParam.dvw.json).
