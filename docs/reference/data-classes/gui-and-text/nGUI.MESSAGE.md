# `nGUI::MESSAGE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::MESSAGE` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pMessage` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The message package's id, which a `PARAM_TYPE_MESSAGE` parameter names (`rGUI::getMessageFromId`). |
| 0x8 | `pMessage` | `void*` |  | The `rGUIMessage` (`.gmd`) that `setData` creates from the path, the language's file first. |
| 0x10 | `(anonymous)` | `nGUI::MESSAGE::anonymous_type` |  | A union: the path's offset in the file, the pointer `setData` puts in its place. |
| 0x10 | `pathOffset` | `u32` |  | The offset of the package's path in the string pool, 0xffffffff for none. |
| 0x10 | `path` | `MT_CTSTR` |  | The message package's path. |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::MESSAGE`; no value of `nGUI::MESSAGE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstMessage::getMessageResource` (`recompilation/src/XFramework/cGUIInstMessage.cpp`)
- `cGUIObjMessage::getMessageResource` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::clear` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::getMessageFromId` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
