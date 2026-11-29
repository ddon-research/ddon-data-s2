# `cGroupParam::stSetCondition`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::stSetCondition` |
| Size | 4 bytes (0x4), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mSetCondition` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `cGroupParam::stSetCondition::anonymous_type` |  | The union of the bit-fields and their word `mSetCondition`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The union of the bit-fields and their word `mSetCondition`. |
| 0x0 | `mAreaHit` | `u32` |  | Bit 0: the units are set when a player enters `mAreaHitShapeList` *(the bit from the load; inferred: the name)*. |
| 0x0 | `mSimpleEv` | `u32` |  | Bit 1: set by a simple event *(the bit from the load; inferred: the name)*. |
| 0x0 | `mSetMax` | `u32` |  | Bits 2 to 9 (mask 0x3fc in `load`): the most units set at once, an `s32` in the file *(inferred: the name)*. |
| 0x0 | `mSetCondition` | `u32` |  | The whole word. |

## Values

No `cGroupParam::stSetCondition` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
