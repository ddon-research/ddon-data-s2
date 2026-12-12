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
| 0x0, bit 0 | `mLotFlag` | `u32 : 1` | 1 bits | Bit 0: the group is removed when its lot flag changes *(the bit from the load; inferred: the name)*. |
| 0x0, bit 1 | `mLayoutFlag` | `u32 : 1` | 1 bits | Bit 1: removed by the layout flag *(the bit from the load; inferred: the name)*. |
| 0x0 | `mDeleteCondition` | `u32` |  | The whole word. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam::stDeleteCondition`; no value of `cGroupParam::stDeleteCondition` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
