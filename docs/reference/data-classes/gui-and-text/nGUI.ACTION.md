# `nGUI::ACTION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::ACTION` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::FLOW_PROCESS::actionAdrs`, `rGUI::HEADER::pAction` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `type` | `u32` |  |  |
| 0x4 | `objectIndex` | `u32` |  |  |
| 0x8 | `(anonymous)` | `nGUI::ACTION::anonymous_type` |  |  |
| 0x8 | `substitutionIndex` | `u32` |  |  |
| 0x8 | `value` | `s32` |  |  |
| 0x10 | `(anonymous)` | `nGUI::ACTION::anonymous_type` |  |  |
| 0x10 | `propNameOffset` | `u32` |  |  |
| 0x10 | `propName` | `MT_CTSTR` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::doAction` (`shared/uGUI.cpp`)
- `uGUI::moveFlowProcess` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
