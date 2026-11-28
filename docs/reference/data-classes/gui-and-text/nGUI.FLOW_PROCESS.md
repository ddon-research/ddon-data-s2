# `nGUI::FLOW_PROCESS`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FLOW_PROCESS` |
| Size | 48 bytes (0x30), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pFlowProcess` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `isLoop` | `u32` |  |  |
| 0x0 | `loopStart` | `u32` |  |  |
| 0x4 | `totalFrame` | `u32` |  |  |
| 0x8 | `paramNum` | `u32` |  |  |
| 0xc | `paramIndex` | `u32` |  |  |
| 0x10 | `actionNum` | `u32` |  |  |
| 0x14 | `endConditionType` | `u32` |  |  |
| 0x18 | `endConditionParam` | `u32` |  |  |
| 0x20 | `(anonymous)` | `nGUI::FLOW_PROCESS::anonymous_type` |  |  |
| 0x20 | `nextIndex` | `u32` |  |  |
| 0x20 | `nextAdrs` | `nGUI::FLOW*` |  |  |
| 0x28 | `(anonymous)` | `nGUI::FLOW_PROCESS::anonymous_type` |  |  |
| 0x28 | `actionIndex` | `u32` |  |  |
| 0x28 | `actionAdrs` | `nGUI::ACTION*` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::moveFlowProcess` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
