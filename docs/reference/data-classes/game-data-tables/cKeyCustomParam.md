# `cKeyCustomParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cKeyCustomParam : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rKeyCustomParam.h` |
| Reached from | [`rKeyCustomParam`](../../resource-classes/game-data-tables/rKeyCustomParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKbc` | `u16` |  | The command bound (keyboard command number): 0 to 129, one record per command in a preset; 0 in 119 of 244 records. *(inferred: the field name, `Kbc` read as keyboard command)* |
| 0xa | `mOverlapGroup` | `u16` |  | The group of commands that may share a key: 0 to 20. *(inferred: the field name)* |
| 0xc | `mGmdId` | `u32` |  | The GMD message of the command's name; 0 in every record. *(inferred: the field name)* |
| 0x10 | `mKbmFlags` | `u16` |  | Keyboard-and-mouse flags, `KBM_FLAG_BIT_*`: valid key, valid button, no change, no blank, Ctrl, Shift, Alt, toggle, Tab, no two-stroke, long press, both input modes. *(enumerators)* |
| 0x12 | `mKey` | `u16` |  | The keyboard key: 0 to 123 (70 and 81 the most common). *(inferred: the field name; the key code table is not traced)* |
| 0x14 | `mBtn` | `u16` |  | The mouse button, a bit (1, 2, 4, 4096, 8192). *(inferred: the field name and values)* |
| 0x16 | `mPadFlags` | `u16` |  | Pad flags, `PAD_FLAG_BIT_*`: valid pad, no change, no blank, LB, LT, LS, RB, RT, RS held, long press, both input modes. *(enumerators)* |
| 0x18 | `mPadFlags2` | `u16` |  | The flags of the second pad binding (0, 1, 65). *(inferred: the field name; the same `PAD_FLAG_BIT_*` bits)* |
| 0x1c | `mPad` | `u32` |  | The pad button, a bit (4, 256, 1024, 4096, 8192, 16384, 32768). *(inferred: the field name and values)* |
| 0x20 | `mPad2` | `u32` |  | A second pad button: 0 in 239. *(inferred: the field name)* |

## Enums

### `cKeyCustomParam::KBM_FLAG_BIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KBM_FLAG_BIT_VALID_KEY` | 1 | The key binding is set. *(the enumerator)* |
| `KBM_FLAG_BIT_VALID_BTN` | 2 | The mouse-button binding is set. *(the enumerator)* |
| `KBM_FLAG_BIT_DISABLE_CHANGE` | 4 | The player cannot rebind it. *(the enumerator)* |
| `KBM_FLAG_BIT_DISABLE_BLANK` | 8 | The player cannot leave it unbound. *(the enumerator)* |
| `KBM_FLAG_BIT_CTRL` | 16 | With Ctrl. *(the enumerator)* |
| `KBM_FLAG_BIT_SHIFT` | 32 | With Shift. *(the enumerator)* |
| `KBM_FLAG_BIT_ALT` | 64 | With Alt. *(the enumerator)* |
| `KBM_FLAG_BIT_TOGGLE` | 128 | A toggle. *(the enumerator)* |
| `KBM_FLAG_BIT_TAB` | 256 | With Tab. *(the enumerator)* |
| `KBM_FLAG_BIT_DISABLE_2STROKE` | 512 | No two-key combination. *(the enumerator)* |
| `KBM_FLAG_BIT_LONG_PRESS` | 16384 | On a long press. *(the enumerator)* |
| `KBM_FLAG_BIT_BOTH_INPUT_MODE` | 32768 | In both input modes. *(the enumerator)* |

### `cKeyCustomParam::PAD_FLAG_BIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PAD_FLAG_BIT_VALID_PAD` | 1 | The pad binding is set. *(the enumerator)* |
| `PAD_FLAG_BIT_DISABLE_CHANGE` | 2 | The player cannot rebind it. *(the enumerator)* |
| `PAD_FLAG_BIT_DISABLE_BLANK` | 4 | The player cannot leave it unbound. *(the enumerator)* |
| `PAD_FLAG_BIT_LB` | 8 | With LB held. *(the enumerator)* |
| `PAD_FLAG_BIT_LT` | 16 | With LT held. *(the enumerator)* |
| `PAD_FLAG_BIT_LS` | 32 | With the left stick pressed. *(the enumerator)* |
| `PAD_FLAG_BIT_RB` | 64 | With RB held. *(the enumerator)* |
| `PAD_FLAG_BIT_RT` | 128 | With RT held. *(the enumerator)* |
| `PAD_FLAG_BIT_RS` | 256 | With the right stick pressed. *(the enumerator)* |
| `PAD_FLAG_BIT_LONG_PRESS` | 16384 | On a long press. *(the enumerator)* |
| `PAD_FLAG_BIT_BOTH_INPUT_MODE` | 32768 | In both input modes. *(the enumerator)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cKeyCustom::MyDTI::newInstance` (`shared/cKeyCustom.cpp`)
- `cKeyCustom::cKeyCustom` (`shared/cKeyCustom.cpp`)
- `cKeyCustomParam::MyDTI::newInstance` (`rKeyCustomParam/rKeyCustomParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rKeyCustomParam/rKeyCustomParam.cpp`)
- `getDataNum` (`rKeyCustomParam/rKeyCustomParam.cpp`)
- `load` (`rKeyCustomParam/rKeyCustomParam.cpp`)
- `loadCore` (`rKeyCustomParam/rKeyCustomParam.cpp`)
- `rKeyCustomParam::loadData` (`rKeyCustomParam/rKeyCustomParam.cpp`)
- `save` (`derived/rKeyCustomParam.save.cpp`)
- `~rTbl2` (`rKeyCustomParam/rKeyCustomParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rKeyCustomParam`](../../resource-classes/game-data-tables/rKeyCustomParam.md)

<!-- data-model:generated end -->
