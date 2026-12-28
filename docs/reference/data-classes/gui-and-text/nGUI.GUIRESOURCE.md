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

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::GUIRESOURCE`; no value of `nGUI::GUIRESOURCE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstAnimation::getAnimationResource` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `rGUI::clear` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::getGUIResourceFromId` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::loadEnd` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
