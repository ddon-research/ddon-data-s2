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

- `allocData` (`shared/rTbl2.cpp`)
- `cCaughtDamageRateReference::MyDTI::newInstance` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `getDataNum` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `load` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `loadCore` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `rCaughtDamageRateRefTbl::loadData` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)
- `save` (`derived/rCaughtDamageRateRefTbl.save.cpp`)
- `~rTbl2` (`rCaughtDamageRateRefTbl/rCaughtDamageRateRefTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCaughtDamageRateRefTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateRefTbl.md)

<!-- data-model:generated end -->
