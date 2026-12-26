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
| 0x8 | `mStaminaDecList` | `MtTypedArray<cStaminaDecParam>` | 32 | The values the row applies. |
| 0x28 | `mStaminaType` | `u32` |  | The action the row is for. *(inferred: the name)* |
| 0x2c | `mValueType` | `nStamina::VALUE_TYPE` |  | `nStamina::VALUE_TYPE`: a real value or a rate. *(inferred: the name)* |
| 0x30 | `mCType` | `nStamina::CONTINUATION_TYPE` |  | `nStamina::CONTINUATION_TYPE`: always, or once. *(inferred: the name)* |
| 0x34 | `mExecuteType` | `nStamina::UPDATE_TYPE` |  | `nStamina::UPDATE_TYPE`: whether it decreases or recovers stamina. *(inferred: the name)* |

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

## Values

The reconstruction's own `load` ran over 11 files of the resource classes that hold `cStaminaDecList`; no value of `cStaminaDecList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cStaminaCtrl::stProcParam::convertFromSequence` (`recompilation/src/DD_ONLINE/prog/cStaminaCtrl.cpp`)
- `rStaminaDecTbl::getStaminaDecList` (`recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.cpp`)
- `rStaminaDecTbl::load` (`recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.cpp`)
- `rStaminaDecTbl::save` (`recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.cpp`)
- `uHuman::getStaminaDecList` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)
- `uHuman::requestStaminaUpdate` (`recompilation/src/DD_ONLINE/prog/uHuman.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rStaminaDecTbl`](../../resource-classes/game-data-other/rStaminaDecTbl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/stamina/common.sdt.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/stamina/common.sdt.json).
