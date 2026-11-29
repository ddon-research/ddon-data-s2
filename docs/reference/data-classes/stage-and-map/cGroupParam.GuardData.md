# `cGroupParam::GuardData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGroupParam::GuardData` |
| Size | 8 bytes (0x8), a struct |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutGroupParam.h` |
| Held by | `cGroupParam::mGuardData` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mQuestNo` | `u32` |  | The quest that guards the group, the fourth `u32` of `cGroupParam::load` *(inferred: the name)*. |
| 0x4 | `mLayoutFlagNo` | `u32` |  | The layout flag of that quest, the fifth `u32` *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `cGroupParam::GuardData`; no value of `cGroupParam::GuardData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
