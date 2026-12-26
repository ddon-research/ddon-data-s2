# `cCaughtDamageRate`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCaughtDamageRate : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtDamageRateTbl.h` |
| Reached from | [`rCaughtDamageRateTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mDamageRate` | `f32` |  | The damage multiplier on a caught unit, chosen through the reference table: `sObjCollision::getCaughtDamageRate(CATCH_TYPE)` holds a `cCaughtDamageRateReference* pRefData` and a `cCaughtDamageRate* pDmRate` (a stub: its DWARF locals). Row 2 is 1.1 (used by `CATCH_TYPE_HUMAN_BEARDOWN`), row 3 is 1.5 (`CATCH_TYPE_BIND_ANCHOR`), the other 9 rows 1. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCaughtDamageRate` records: 11 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageRate` | 0x8 | 11 | 3 | `1` | `1.5` | `1` (9), `1.1` (1), `1.5` (1) |

## Where the code reads it

- `rCaughtDamageRateTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rCaughtDamageRateTbl.cpp`)
- `sObjCollision::getCaughtDamageRate` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCaughtDamageRateTbl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCaughtDamageRateTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCaughtDamageRateTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/caughtdamageratetbl.cdrt.json`](/client/02030004-v2/game_common/param/caughtdamageratetbl.cdrt.json).
