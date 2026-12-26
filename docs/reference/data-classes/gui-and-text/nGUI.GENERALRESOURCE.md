# `nGUI::GENERALRESOURCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::GENERALRESOURCE` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pGeneralResource` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  | The resource's id (`rGUI::getGeneralResourceFromId`). |
| 0x4 | `dtiId` | `u32` |  | The DTI id of the resource's class; `setData` creates the resource of that class. |
| 0x8 | `pResource` | `void*` |  | The resource `setData` creates. |
| 0x10 | `(anonymous)` | `nGUI::GENERALRESOURCE::anonymous_type` |  | A union: the path's offset in the file, the pointer `setData` puts in its place. |
| 0x10 | `pathOffset` | `u32` |  | The offset of the resource's path in the string pool, 0xffffffff for none. |
| 0x10 | `path` | `MT_CTSTR` |  | The resource's path. |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::GENERALRESOURCE`; no value of `nGUI::GENERALRESOURCE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjSoundReq::setResourceId` (`recompilation/src/DD_ONLINE/prog/cGUIObjSoundReq.cpp`)
- `rGUI::clear` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::getGeneralResourceFromId` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
