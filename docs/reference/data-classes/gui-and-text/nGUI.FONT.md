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
| 0x0 | `id` | `u32` |  | The font's id, which a `PARAM_TYPE_FONT` parameter names (`rGUI::getFontFromId`). |
| 0x8 | `pFont` | `rGUIFont*` |  | The `rGUIFont` that `setData` creates from the path (the language's file first, then the plain path). |
| 0x10 | `(anonymous)` | `nGUI::FONT::anonymous_type` |  | A union: the path's offset in the file, the pointer `setData` puts in its place. |
| 0x10 | `pathOffset` | `u32` |  | The offset of the font's path in the string pool, 0xffffffff for none. |
| 0x10 | `path` | `MT_CTSTR` |  | The font's resource path. |

## Values

No `nGUI::FONT` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjMessage::getFont` (`shared/cGUIObject.cpp`)
- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::getFontFromId` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
