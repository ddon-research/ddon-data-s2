# `nStage::stEventParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nStage::stEventParam` |
| Size | 10 bytes (0xa), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/nStage.h` |
| Held by | `aStage::mExecEventParam` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mEventId` | `s16` |  |  |
| 0x2 | `mType` | `u16` |  |  |
| 0x4 | `mStartStage` | `s16` |  |  |
| 0x6 | `mStartPosNo` | `s16` |  |  |
| 0x8 | `mStartFadeType` | `u8` |  |  |
| 0x9 | `mEndFadeType` | `u8` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `nStage::stEventParam`; no value of `nStage::stEventParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aStage::requestEventPlay` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)

## Related

- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
