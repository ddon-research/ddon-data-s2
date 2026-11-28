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
| 0x8 | `mReferenceIndex` | `u32` |  |  |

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
