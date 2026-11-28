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
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `dtiId` | `u32` |  |  |
| 0x8 | `pResource` | `void*` |  |  |
| 0x10 | `(anonymous)` | `nGUI::GENERALRESOURCE::anonymous_type` |  |  |
| 0x10 | `pathOffset` | `u32` |  |  |
| 0x10 | `path` | `MT_CTSTR` |  |  |

## Where the code reads it

- `rGUI::clear` (`rGUI/rGUI.cpp`)
- `rGUI::getGeneralResourceFromId` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
