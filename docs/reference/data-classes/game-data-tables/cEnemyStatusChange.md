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
| 0x8 | `mGroupNo` | `u32` |  | The group of rows the change belongs to: `cpStatusChange::repeat_ExecFunc` passes it, with `mGroupSubNo`, to `setConText` and `checkNextGroup`. 0 to 8. |
| 0xc | `mGroupSubNo` | `u32` |  | The step within the group; 0 to 35. |
| 0x10 | `mNextGroupSubNo` | `u32` |  | The step that follows (`checkNextGroup`); 0 to 35. |
| 0x14 | `mNextGroupSubOneGo` | `bool` |  | The next step runs at once *(inferred from the name; `checkNextGroup` takes it)*. |
| 0x18 | `mType` | `u32` |  | The condition that triggers the change, `nStatusEnemy::CHECK_STATUS_TYPE` (2 to 21: 13 `TYPE_SETUP`, 4 HP zero, 8 `TYPE_OST`, 18 HP wide percent, 2 calm, 11 frame) *(inferred: the values fall in that enum)*. |
| 0x1c | `mTypeReverse` | `bool` |  | The condition is negated *(inferred from the name)*. |
| 0x20 | `mRepeatSetting` | `u32` |  | How often the change repeats, 1 to 6; `repeat_ExecFunc` treats 5 and 6 apart (state 4, else 3). |
| 0x24 | `mChangeStatus` | `u32` |  | The status to change: `repeat_ExecFunc` passes it, `mSelectNo` and `mBitContrlCommand` to `setChangeStatusBit`. 1 to 11. |
| 0x28 | `mSelectNo` | `u32` |  | The choice within that status, 0 to 18 (`setChangeStatusBit`). |
| 0x2c | `mParam` | `f32[2]` |  | Two condition parameters, such as an HP percentage *(inferred from the name)*. |
| 0x34 | `mSystemParam` | `f32[3]` |  | Three system parameters *(inferred from the name)*. |
| 0x40 | `mSystemParamWait` | `f32` |  | A wait; 0 in every record. |
| 0x44 | `mBitContrlCommand` | `u32` |  | How the status bit is changed, `BIT_COMMAND_TYPE` (0 set, 1 or, 2 cut, 4 not): `setChangeStatusBit`'s third argument. |

## Enums

### `cEnemyStatusChange::BIT_COMMAND_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `COMMAND_SET` | 0 | Replace the bits with the mask *(inferred from the name)*. |
| `COMMAND_OR` | 1 | Set the mask's bits *(inferred from the name)*. |
| `COMMAND_CUT` | 2 | Clear the mask's bits *(inferred from the name)*. |
| `COMMAND_AND` | 3 | Keep only the mask's bits *(inferred from the name)*. |
| `COMMAND_NOT` | 4 | Invert the mask's bits *(inferred from the name)*. |
| `COMMAND_NUM` | 5 | The number of commands, not a command. |
| `COMMAND_INVALID` | -1 | No command. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cEnemyStatusChange` records: 3786 records in 295 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mGroupNo` | 0x8 | 3786 | 9 | `0` | `8` | `1` (875), `2` (819), `0` (615) |
| `mGroupSubNo` | 0xc | 3786 | 17 | `0` | `35` | `0` (1923), `1` (1199), `2` (319) |
| `mNextGroupSubNo` | 0x10 | 3786 | 17 | `0` | `35` | `0` (2329), `1` (802), `2` (372) |
| `mNextGroupSubOneGo` | 0x14 | 3786 | 2 |  |  | `false` (3041), `true` (745) |
| `mType` | 0x18 | 3786 | 14 | `2` | `21` | `13` (671), `4` (657), `8` (518) |
| `mTypeReverse` | 0x1c | 3786 | 2 |  |  | `false` (3743), `true` (43) |
| `mRepeatSetting` | 0x20 | 3786 | 5 | `1` | `6` | `2` (1894), `1` (1505), `6` (338) |
| `mChangeStatus` | 0x24 | 3786 | 9 | `1` | `11` | `3` (737), `1` (687), `2` (672) |
| `mSelectNo` | 0x28 | 3786 | 17 | `0` | `18` | `0` (1671), `1` (780), `2` (530) |
| `mSystemParamWait` | 0x40 | 3786 | 1 | `0` | `0` | `0` (3786) |
| `mBitContrlCommand` | 0x44 | 3786 | 4 | `0` | `4` | `4` (3217), `0` (317), `2` (162) |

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
