# `cGroupParam::stDeleteCondition`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::stDeleteCondition` |
| Size | 4 bytes (0x4), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mDeleteCondition` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `cGroupParam::stDeleteCondition::anonymous_type` |  | The union of the bit-fields and their word `mDeleteCondition`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The union of the bit-fields and their word `mDeleteCondition`. |
| 0x0 | `mLotFlag` | `u32` |  | Bit 0: the group is removed when its lot flag changes *(the bit from the load; inferred: the name)*. |
| 0x0 | `mLayoutFlag` | `u32` |  | Bit 1: removed by the layout flag *(the bit from the load; inferred: the name)*. |
| 0x0 | `mDeleteCondition` | `u32` |  | The whole word. |

## Values

No `cGroupParam::stDeleteCondition` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
