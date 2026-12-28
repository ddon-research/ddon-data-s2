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
| 0x8 | `mKbc` | `u16` |  | The command bound, a number of `nKeyCustom::KB_CUSTOM`: 0 to 129, one record per command in a preset; 0 in 119 of 244 records. A command without a record gets an empty binding (`cKeyCustomManager::setResourceKeyCustomParam`). |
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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cKeyCustomParam` records: 244 records in 12 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mKbc` | 0x8 | 244 | 126 | `0` | `129` | `0` (119), `1` (1), `10` (1) |
| `mOverlapGroup` | 0xa | 244 | 15 | `0` | `20` | `0` (129), `2` (26), `1` (24) |
| `mGmdId` | 0xc | 244 | 1 | `0` | `0` | `0` (244) |
| `mKbmFlags` | 0x10 | 244 | 18 | `0` | `33294` | `0` (147), `1` (20), `513` (20) |
| `mKey` | 0x12 | 244 | 51 | `0` | `123` | `0` (121), `70` (13), `81` (13) |
| `mBtn` | 0x14 | 244 | 6 | `0` | `8192` | `0` (153), `1` (40), `2` (38) |
| `mPadFlags` | 0x16 | 244 | 11 | `0` | `32775` | `0` (162), `1` (25), `7` (17) |
| `mPadFlags2` | 0x18 | 244 | 3 | `0` | `65` | `0` (239), `65` (3), `1` (2) |
| `mPad` | 0x1c | 244 | 25 | `0` | `8388608` | `0` (162), `8192` (9), `4096` (8) |
| `mPad2` | 0x20 | 244 | 4 | `0` | `16384` | `0` (239), `2048` (2), `8192` (2) |

## Where the code reads it

- `cKeyCustom::cKeyCustom` (`recompilation/src/DD_ONLINE/prog/cKeyCustom.cpp`)
- `cKeyCustomManager::setResourceKeyCustomParam` (`recompilation/src/DD_ONLINE/prog/cKeyCustom.cpp`)
- `rKeyCustomParam::loadData` (`recompilation/src/DD_ONLINE/prog/rKeyCustomParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rKeyCustomParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rKeyCustomParam`](../../resource-classes/game-data-tables/rKeyCustomParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rKeyCustomParam`](../../resource-classes/game-data-tables/rKeyCustomParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/keycustom/key_custom/keycustom/key_custom_preset00.kcp.json`](/client/02030004-v2/keycustom/key_custom/keycustom/key_custom_preset00.kcp.json).
