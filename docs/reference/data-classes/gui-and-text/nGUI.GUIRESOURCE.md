# `nGUI::GUIRESOURCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::GUIRESOURCE` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pGUIResource` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The included screen's id, which `cGUIInstAnimation::setResourceId` names (`rGUI::getGUIResourceFromId`, `loadEnd`). |
| 0x8 | `pResource` | `void*` |  | The included screen, an `rGUI` that `setData` loads at once (`MODE_BLOCKING`). |
| 0x10 | `(anonymous)` | `nGUI::GUIRESOURCE::anonymous_type` |  | A union: the path's offset in the file, the pointer `setData` puts in its place. |
| 0x10 | `pathOffset` | `u32` |  | The offset of the screen's path in the string pool, 0xffffffff for none. |
| 0x10 | `path` | `MT_CTSTR` |  | The included screen's path. |

## Values

No `nGUI::GUIRESOURCE` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstAnimation::setAnimationId` (`shared/cGUIInstance.cpp`)
- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::getGUIResourceFromId` (`rGUI/rGUI.cpp`)
- `rGUI::loadEnd` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
