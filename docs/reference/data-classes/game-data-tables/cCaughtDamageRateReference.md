# `cCaughtDamageRateReference`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCaughtDamageRateReference : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCaughtDamageRateRefTbl.h` |
| Reached from | [`rCaughtDamageRateRefTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mReferenceIndex` | `u32` |  | The row of [rCaughtDamageRateTbl](../../resource-classes/game-data-tables/rCaughtDamageRateTbl.md) for the catch type that is this row's number (22 rows = `nCatch::CATCH_TYPE_NUM`): 2 for row 1 `HUMAN_BEARDOWN`, 3 for row 10 `BIND_ANCHOR`, 1 for the rest *(the indexing: inferred from `getCaughtDamageRate`'s locals and the counts)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCaughtDamageRateReference` records: 22 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mReferenceIndex` | 0x8 | 22 | 3 | `1` | `3` | `1` (20), `2` (1), `3` (1) |

## Where the code reads it

- `rCaughtDamageRateRefTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rCaughtDamageRateRefTbl.cpp`)
- `sObjCollision::getCaughtDamageRate` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCaughtDamageRateRefTbl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCaughtDamageRateRefTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCaughtDamageRateRefTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/param/caughtdamageratereftbl.cdrr.json`](/client/02030004-v2/game_common/param/caughtdamageratereftbl.cdrr.json).
