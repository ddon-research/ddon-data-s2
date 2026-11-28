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
| 0x8 | `mKbc` | `u16` |  |  |
| 0xa | `mOverlapGroup` | `u16` |  |  |
| 0xc | `mGmdId` | `u32` |  |  |
| 0x10 | `mKbmFlags` | `u16` |  |  |
| 0x12 | `mKey` | `u16` |  |  |
| 0x14 | `mBtn` | `u16` |  |  |
| 0x16 | `mPadFlags` | `u16` |  |  |
| 0x18 | `mPadFlags2` | `u16` |  |  |
| 0x1c | `mPad` | `u32` |  |  |
| 0x20 | `mPad2` | `u32` |  |  |

## Enums

### `cKeyCustomParam::KBM_FLAG_BIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `KBM_FLAG_BIT_VALID_KEY` | 1 |  |
| `KBM_FLAG_BIT_VALID_BTN` | 2 |  |
| `KBM_FLAG_BIT_DISABLE_CHANGE` | 4 |  |
| `KBM_FLAG_BIT_DISABLE_BLANK` | 8 |  |
| `KBM_FLAG_BIT_CTRL` | 16 |  |
| `KBM_FLAG_BIT_SHIFT` | 32 |  |
| `KBM_FLAG_BIT_ALT` | 64 |  |
| `KBM_FLAG_BIT_TOGGLE` | 128 |  |
| `KBM_FLAG_BIT_TAB` | 256 |  |
| `KBM_FLAG_BIT_DISABLE_2STROKE` | 512 |  |
| `KBM_FLAG_BIT_LONG_PRESS` | 16384 |  |
| `KBM_FLAG_BIT_BOTH_INPUT_MODE` | 32768 |  |

### `cKeyCustomParam::PAD_FLAG_BIT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PAD_FLAG_BIT_VALID_PAD` | 1 |  |
| `PAD_FLAG_BIT_DISABLE_CHANGE` | 2 |  |
| `PAD_FLAG_BIT_DISABLE_BLANK` | 4 |  |
| `PAD_FLAG_BIT_LB` | 8 |  |
| `PAD_FLAG_BIT_LT` | 16 |  |
| `PAD_FLAG_BIT_LS` | 32 |  |
| `PAD_FLAG_BIT_RB` | 64 |  |
| `PAD_FLAG_BIT_RT` | 128 |  |
| `PAD_FLAG_BIT_RS` | 256 |  |
| `PAD_FLAG_BIT_LONG_PRESS` | 16384 |  |
| `PAD_FLAG_BIT_BOTH_INPUT_MODE` | 32768 |  |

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
