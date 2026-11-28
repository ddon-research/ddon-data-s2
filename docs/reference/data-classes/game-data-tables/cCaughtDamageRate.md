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
| 0x8 | `mDamageRate` | `f32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCaughtDamageRate::MyDTI::newInstance` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `getDataNum` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `load` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `loadCore` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `rCaughtDamageRateTbl::loadData` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)
- `save` (`derived/rCaughtDamageRateTbl.save.cpp`)
- `~rTbl2` (`rCaughtDamageRateTbl/rCaughtDamageRateTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCaughtDamageRateTbl`](../../resource-classes/game-data-tables/rCaughtDamageRateTbl.md)

<!-- data-model:generated end -->
