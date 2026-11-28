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
| 0x0 | `type` | `u32` |  |  |
| 0x4 | `operatorNum` | `u32` |  |  |
| 0x8 | `(anonymous)` | `nGUI::SWITCH_CONDITION::anonymous_type` |  |  |
| 0x8 | `nextIndex` | `u32` |  |  |
| 0x8 | `nextAdrs` | `nGUI::FLOW*` |  |  |
| 0x10 | `(anonymous)` | `nGUI::SWITCH_CONDITION::anonymous_type` |  |  |
| 0x10 | `operatorIndex` | `u32` |  |  |
| 0x10 | `operatorAdrs` | `nGUI::SWITCH_OPERATOR*` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::checkSwitchCondition` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
