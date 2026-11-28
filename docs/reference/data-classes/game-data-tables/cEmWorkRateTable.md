# `cEmWorkRateTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmWorkRateTable : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmWorkRateTable.h` |
| Reached from | [`rEmWorkRateTable`](../../resource-classes/game-data-tables/rEmWorkRateTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWorkRate` | `f32` |  |  |
| 0xc | `mWorkRateStatus` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmWorkRateCtrl::changeWorkRateNo` (`shared/cEmWorkRateCtrl.cpp`)
- `cEmWorkRateTable::MyDTI::newInstance` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `getDataNum` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `load` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `loadCore` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `rEmWorkRateTable::loadData` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)
- `save` (`derived/rEmWorkRateTable.save.cpp`)
- `~rTbl2` (`rEmWorkRateTable/rEmWorkRateTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmWorkRateTable`](../../resource-classes/game-data-tables/rEmWorkRateTable.md)

<!-- data-model:generated end -->
