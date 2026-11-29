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

No `cGroupParam::GuardData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
