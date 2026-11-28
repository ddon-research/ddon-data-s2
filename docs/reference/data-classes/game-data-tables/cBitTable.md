# `cBitTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBitTable : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rBitTable.h` |
| Reached from | [`rBitTable`](../../resource-classes/game-data-tables/rBitTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBitData` | `BitData` |  |  |
| 0x10 | `mCommandType` | `u32` |  |  |

## Enums

### `cBitTable::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cBitTable::MyDTI::newInstance` (`rBitTable/rBitTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rBitTable/rBitTable.cpp`)
- `getDataNum` (`rBitTable/rBitTable.cpp`)
- `load` (`rBitTable/rBitTable.cpp`)
- `loadCore` (`rBitTable/rBitTable.cpp`)
- `rBitTable::loadData` (`rBitTable/rBitTable.cpp`)
- `save` (`derived/rBitTable.save.cpp`)
- `~rTbl2` (`rBitTable/rBitTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rBitTable`](../../resource-classes/game-data-tables/rBitTable.md)

<!-- data-model:generated end -->
