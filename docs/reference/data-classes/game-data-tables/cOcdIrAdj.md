# `cOcdIrAdj`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdIrAdj : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h` |
| Reached from | [`rOcdIrAdj`](../../resource-classes/game-data-tables/rOcdIrAdj.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv` | `u32` |  | The level the row starts at: 1, 6, 11 and so on to 96. *(values)* |
| 0xc | `mOcdRank` | `f32` |  | The condition rank at that level: 1 to 20. *(inferred: the field name)* |

## Enums

### `cOcdIrAdj::RES_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdIrAdj` records: 20 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLv` | 0x8 | 20 | 20 | `1` | `96` | `1` (1), `11` (1), `16` (1) |
| `mOcdRank` | 0xc | 20 | 20 | `1` | `20` | `1` (1), `10` (1), `11` (1) |

## Where the code reads it

- `cpOcdCtrl::calcOcdIrAdj` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `rOcdIrAdj::loadData` (`recompilation/src/DD_ONLINE/prog/rOcdIrAdj.cpp`)
- `sObjCondition::getOcdIrAdjData` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdIrAdj`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rOcdIrAdj`](../../resource-classes/game-data-tables/rOcdIrAdj.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOcdIrAdj`](../../resource-classes/game-data-tables/rOcdIrAdj.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/ocdIrAdj.ir_adj.json`](/client/02030004-v2/em_common/obj/em/emParams/ocdIrAdj.ir_adj.json).
