# `cStaminaDecList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStaminaDecList : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.h` |
| Held by | `rStaminaDecTbl::mDecTbl` |
| Reached from | [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mStaminaDecList` | `MtTypedArray<cStaminaDecParam>` | 32 |  |
| 0x28 | `mStaminaType` | `u32` |  |  |
| 0x2c | `mValueType` | `nStamina::VALUE_TYPE` |  |  |
| 0x30 | `mCType` | `nStamina::CONTINUATION_TYPE` |  |  |
| 0x34 | `mExecuteType` | `nStamina::UPDATE_TYPE` |  |  |

## Enums

### `nStamina::CONTINUATION_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_ALWAYS` | 0 |  |
| `TYPE_ONE_TIME` | 1 |  |

### `nStamina::UPDATE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_DECREASE` | 0 |  |
| `TYPE_RECOVERY` | 1 |  |

### `nStamina::VALUE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_REAL` | 0 |  |
| `TYPE_RATE` | 1 |  |

## Where the code reads it

- `cStaminaDecList::MyDTI::newInstance` (`shared/rStaminaDecTbl.cpp`)
- `rStaminaDecTbl::getStaminaDecList` (`shared/rStaminaDecTbl.cpp`)
- `rStaminaDecTbl::load` (`shared/rStaminaDecTbl.cpp`)
- `rStaminaDecTbl::save` (`shared/rStaminaDecTbl.cpp`)
- `uHuman::getStaminaDecList` (`shared/uHuman.cpp`)
- `~MtTypedArray` (`shared/rStaminaDecTbl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md)

<!-- data-model:generated end -->
