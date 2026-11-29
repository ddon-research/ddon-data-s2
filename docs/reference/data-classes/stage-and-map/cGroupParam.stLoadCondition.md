# `cGroupParam::stLoadCondition`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::stLoadCondition` |
| Size | 4 bytes (0x4), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mLoadCondition` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `cGroupParam::stLoadCondition::anonymous_type` |  | The union of the bit-fields and their word `mLoadCondition`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The union of the bit-fields and their word `mLoadCondition`. |
| 0x0 | `mLotFlag` | `u32` |  | Bit 0: the group loads only when its lot flag (`mLotFlagNo`) is set; the first `u32` boolean of `cGroupParam::load` *(the bit from the load; the meaning inferred: the name)*. |
| 0x0 | `mLayoutFlag` | `u32` |  | Bit 1: gated by the layout flag of `mGuardData` *(the bit from the load; inferred: the name)*. |
| 0x0 | `mRandomOnly` | `u32` |  | Bit 2: the group loads only by a random choice *(the bit from the load; inferred: the name)*. |
| 0x0 | `mStage` | `u32` |  | Bit 3: gated by the stage `mLoadStageNo`, read right after *(the bit from the load; inferred: the name)*. |
| 0x0 | `mVersion` | `u32` |  | A bit the load does not read: gated by `mLoadVersionNo` *(inferred: the name)*. |
| 0x0 | `mOmit` | `u32` |  | A bit the load does not read *(inferred: the group may be left out, from the name)*. |
| 0x0 | `mLoadCondition` | `u32` |  | The whole word; the load sets bits 0 to 3 through it. |

## Values

No `cGroupParam::stLoadCondition` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
