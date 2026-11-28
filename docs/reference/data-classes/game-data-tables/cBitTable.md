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
| 0x8 | `mBitData` | `BitData` |  | A bit mask, up to 64 bits, that the command applies to a unit's bit set (collision, montage, sync, work-rate, local, scale and parts bits: the file names) *(inferred: the names `BitData` and `mCommandType`)*. |
| 0x10 | `mCommandType` | `u32` |  | How `mBitData` is applied, 0 to 4 (0 in 1,678, 1 in 707, 2 in 520, 4 in 25 records), the same numbers as `cEnemyStatusChange::BIT_COMMAND_TYPE` (set, or, cut, and, not) *(inferred: the numbering matches)*. |

## Enums

### `cBitTable::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 2 | The file version: `load` fails unless the `u32` at offset 0 equals it (`getDataVersion()`, [rTbl2](../../formats/rtbl2.md)). |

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
