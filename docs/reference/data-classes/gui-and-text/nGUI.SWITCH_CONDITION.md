# `nGUI::SWITCH_CONDITION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::SWITCH_CONDITION` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW_SWITCH::conditionAdrs`, `rGUI::HEADER::pSwitchCondition` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `type` | `u32` |  | The kind of comparison. *(inferred: the name)* |
| 0x4 | `operatorNum` | `u32` |  | The number of operators, from `operatorIndex` on. |
| 0x8 | `(anonymous)` | `nGUI::SWITCH_CONDITION::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x8 | `nextIndex` | `u32` |  | The flow node the switch goes to when the condition holds, 0xffffffff for none. |
| 0x8 | `nextAdrs` | `nGUI::FLOW*` |  | That flow node (`setData`). |
| 0x10 | `(anonymous)` | `nGUI::SWITCH_CONDITION::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x10 | `operatorIndex` | `u32` |  | The index of the first `SWITCH_OPERATOR`, 0xffffffff for none. |
| 0x10 | `operatorAdrs` | `nGUI::SWITCH_OPERATOR*` |  | The first operator (`setData`). |

## Values

No `nGUI::SWITCH_CONDITION` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::checkSwitchCondition` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
