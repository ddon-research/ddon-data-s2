# `cOcdIrAdjPL`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cOcdIrAdjPL : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdIrAdj.h` |
| Reached from | [`rOcdIrAdjPL`](../../resource-classes/game-data-tables/rOcdIrAdjPL.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemLank` | `u32` |  | The item rank the row starts at: 1 to 236. *(inferred: the field name; `Lank` is DWARF's spelling)* |
| 0xc | `mOcdRank` | `f32` |  | The condition rank for it: 1 to 28. *(inferred: the field name)* |

## Enums

### `cOcdIrAdjPL::RES_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cOcdIrAdjPL` records: 28 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItemLank` | 0x8 | 28 | 28 | `1` | `236` | `1` (1), `10` (1), `101` (1) |
| `mOcdRank` | 0xc | 28 | 28 | `1` | `28` | `1` (1), `10` (1), `11` (1) |

## Where the code reads it

- `cpOcdCtrl::calcOcdIrAdj` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `rOcdIrAdjPL::loadData` (`recompilation/src/DD_ONLINE/prog/rOcdIrAdj.cpp`)
- `sObjCondition::getOcdIrAdjPLData` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdIrAdjPL`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rOcdIrAdjPL`](../../resource-classes/game-data-tables/rOcdIrAdjPL.md)

<!-- data-model:generated end -->

## Sample

A file of [`rOcdIrAdjPL`](../../resource-classes/game-data-tables/rOcdIrAdjPL.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl.json`](/client/02030004-v2/em_common/obj/em/emParams/ocdIrAdjPl.ir_adj_pl.json).
