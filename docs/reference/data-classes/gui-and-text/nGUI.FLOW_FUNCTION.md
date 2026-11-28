# `nGUI::FLOW_FUNCTION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_FUNCTION` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW::functionAdrs`, `rGUI::HEADER::pFlowFunction` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nGUI::FLOW_FUNCTION::anonymous_type` |  |  |
| 0x0 | `startIndex` | `u32` |  |  |
| 0x0 | `startAdrs` | `nGUI::FLOW*` |  |  |
| 0x8 | `(anonymous)` | `nGUI::FLOW_FUNCTION::anonymous_type` |  |  |
| 0x8 | `nextIndex` | `u32` |  |  |
| 0x8 | `nextAdrs` | `nGUI::FLOW*` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::moveFlowFunction` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
