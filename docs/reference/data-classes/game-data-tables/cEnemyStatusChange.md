# `cEnemyStatusChange`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEnemyStatusChange : MtObject` |
| Size | 72 bytes (0x48), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEnemyStatusChange.h` |
| Reached from | [`rEnemyStatusChange`](../../resource-classes/game-data-tables/rEnemyStatusChange.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mGroupNo` | `u32` |  |  |
| 0xc | `mGroupSubNo` | `u32` |  |  |
| 0x10 | `mNextGroupSubNo` | `u32` |  |  |
| 0x14 | `mNextGroupSubOneGo` | `bool` |  |  |
| 0x18 | `mType` | `u32` |  |  |
| 0x1c | `mTypeReverse` | `bool` |  |  |
| 0x20 | `mRepeatSetting` | `u32` |  |  |
| 0x24 | `mChangeStatus` | `u32` |  |  |
| 0x28 | `mSelectNo` | `u32` |  |  |
| 0x2c | `mParam` | `f32[2]` |  |  |
| 0x34 | `mSystemParam` | `f32[3]` |  |  |
| 0x40 | `mSystemParamWait` | `f32` |  |  |
| 0x44 | `mBitContrlCommand` | `u32` |  |  |

## Enums

### `cEnemyStatusChange::BIT_COMMAND_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `COMMAND_SET` | 0 |  |
| `COMMAND_OR` | 1 |  |
| `COMMAND_CUT` | 2 |  |
| `COMMAND_AND` | 3 |  |
| `COMMAND_NOT` | 4 |  |
| `COMMAND_NUM` | 5 |  |
| `COMMAND_INVALID` | -1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEnemyStatusChange::MyDTI::newInstance` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `cpStatusChange::repeat_ExecFunc` (`shared/cpStatusChange.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `getDataNum` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `load` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `loadCore` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `rEnemyStatusChange::loadData` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)
- `save` (`derived/rEnemyStatusChange.save.cpp`)
- `~rTbl2` (`rEnemyStatusChange/rEnemyStatusChange.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEnemyStatusChange`](../../resource-classes/game-data-tables/rEnemyStatusChange.md)

<!-- data-model:generated end -->
