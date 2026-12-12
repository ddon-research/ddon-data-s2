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
| 0x0, bit 0 | `mLotFlag` | `u32 : 1` | 1 bits | Bit 0: the group loads only when its lot flag (`mLotFlagNo`) is set; the first `u32` boolean of `cGroupParam::load` *(the bit from the load; the meaning inferred: the name)*. |
| 0x0, bit 1 | `mLayoutFlag` | `u32 : 1` | 1 bits | Bit 1: gated by the layout flag of `mGuardData` *(the bit from the load; inferred: the name)*. |
| 0x0, bit 2 | `mRandomOnly` | `u32 : 1` | 1 bits | Bit 2: the group loads only by a random choice *(the bit from the load; inferred: the name)*. |
| 0x0, bit 3 | `mStage` | `u32 : 1` | 1 bits | Bit 3: gated by the stage `mLoadStageNo`, read right after *(the bit from the load; inferred: the name)*. |
| 0x0, bit 4 | `mVersion` | `u32 : 1` | 1 bits | A bit the load does not read: gated by `mLoadVersionNo` *(inferred: the name)*. |
| 0x0, bit 5 | `mOmit` | `u32 : 1` | 1 bits | A bit the load does not read *(inferred: the group may be left out, from the name)*. |
| 0x0 | `mLoadCondition` | `u32` |  | The whole word; the load sets bits 0 to 3 through it. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam::stLoadCondition`; no value of `cGroupParam::stLoadCondition` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
