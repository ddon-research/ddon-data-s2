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

No `nGUI::GENERALRESOURCE` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::getGeneralResourceFromId` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
