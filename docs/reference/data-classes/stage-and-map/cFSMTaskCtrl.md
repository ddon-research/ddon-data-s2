# `cFSMTaskCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFSMTaskCtrl : MtObject` |
| Size | 56 bytes (0x38), a class |
| Header | `recompilation/src/DD_ONLINE/prog/uFSMTask.h` |
| Held by | `aStage::mpFSMTaskCtrl` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIsStopFSM` | `bool` |  |  |
| 0x9 | `mIsStopFSM_mix` | `bool` |  |  |
| 0x10 | `mFSMTaskList` | `MtArray` | 32 |  |
| 0x30 | `mpStage` | `aStage*` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cFSMTaskCtrl`; no value of `cFSMTaskCtrl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `aStage::init` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
