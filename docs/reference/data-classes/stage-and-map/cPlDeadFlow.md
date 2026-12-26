# `cPlDeadFlow`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPlDeadFlow : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cPlDeadFlow.h` |
| Held by | `aStage::mPlDeadFlow` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mState` | `cPlDeadFlow::FlowState` |  |  |
| 0xc | `mRno` | `u32` |  |  |
| 0x10 | `mLostWaitTimer` | `f32` |  |  |
| 0x14 | `mItemResult` | `s32` |  |  |
| 0x18 | `mReviveType` | `s32` |  |  |
| 0x20 | `mpTouchPawn` | `uDDOModel*` |  |  |
| 0x28 | `mReviveMenuWait` | `bool` |  |  |

## Enums

### `cPlDeadFlow::FlowState`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `STATE_ALIVE` | 0 |  |
| `STATE_INJURED` | 1 |  |
| `STATE_LOST` | 2 |  |
| `STATE_GAMEOVER` | 3 |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cPlDeadFlow`; no value of `cPlDeadFlow` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
