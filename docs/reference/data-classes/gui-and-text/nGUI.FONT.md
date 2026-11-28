# `nGUI::FONT`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::FONT` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pFont` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  |  |
| 0x8 | `pFont` | `rGUIFont*` |  |  |
| 0x10 | `(anonymous)` | `nGUI::FONT::anonymous_type` |  |  |
| 0x10 | `pathOffset` | `u32` |  |  |
| 0x10 | `path` | `MT_CTSTR` |  |  |

## Where the code reads it

- `cGUIObjMessage::getFont` (`shared/cGUIObject.cpp`)
- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::getFontFromId` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
