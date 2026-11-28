# `cEmDmgTimerTbl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmDmgTimerTbl : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmDmgTimerTbl.h` |
| Reached from | [`rEmDmgTimerTbl`](../../resource-classes/game-data-tables/rEmDmgTimerTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mType` | `u32` |  | The kind of damage timer, 1 to 5 *(inferred from the name)*. |
| 0xc | `mTimer` | `f32` |  | Its duration in frames; 60, 150, 300 and 600 most often *(inferred from the name)*. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmDmgTimerTbl::MyDTI::newInstance` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)
- `getDataNum` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)
- `load` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)
- `loadCore` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)
- `rEmDmgTimerTbl::loadData` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)
- `save` (`derived/rEmDmgTimerTbl.save.cpp`)
- `~rTbl2` (`rEmDmgTimerTbl/rEmDmgTimerTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmDmgTimerTbl`](../../resource-classes/game-data-tables/rEmDmgTimerTbl.md)

<!-- data-model:generated end -->
