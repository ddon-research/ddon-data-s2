# `cStageEpvCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cStageEpvCtrl : MtObject` |
| Size | 176 bytes (0xb0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cStageEpvCtrl.h` |
| Held by | `aStage::mStageEpvCtrl` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpEpv` | `res_ptr<rEffectProvider>` | 8 |  |
| 0x10 | `mStageEfcHandle` | `MtTypedArray<cEfcHandle>[4]` | 128 |  |
| 0x90 | `mIndexAlways` | `s32` |  |  |
| 0x94 | `mIndexDay` | `s32` |  |  |
| 0x98 | `mIndexNight` | `s32` |  |  |
| 0xa0 | `mOfsPos` | `MtVector3` | 16 |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `cStageEpvCtrl`; no value of `cStageEpvCtrl` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
