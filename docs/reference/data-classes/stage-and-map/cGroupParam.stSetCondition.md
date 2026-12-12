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
| 0x0, bit 0 | `mAreaHit` | `u32 : 1` | 1 bits | Bit 0: the units are set when a player enters `mAreaHitShapeList` *(the bit from the load; inferred: the name)*. |
| 0x0, bit 1 | `mSimpleEv` | `u32 : 1` | 1 bits | Bit 1: set by a simple event *(the bit from the load; inferred: the name)*. |
| 0x0, bit 2 | `mSetMax` | `u32 : 8` | 8 bits | Bits 2 to 9 (mask 0x3fc in `load`): the most units set at once, an `s32` in the file *(inferred: the name)*. |
| 0x0 | `mSetCondition` | `u32` |  | The whole word. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam::stSetCondition`; no value of `cGroupParam::stSetCondition` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
