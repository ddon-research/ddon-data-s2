# `nGUI::SEQUENCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::SEQUENCE` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::ANIMATION::pSequence`, `rGUI::HEADER::pSequence` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `frameCount` | `u32` |  |  |
| 0x8 | `(anonymous)` | `nGUI::SEQUENCE::anonymous_type` |  |  |
| 0x8 | `nameOffset` | `u32` |  |  |
| 0x8 | `pName` | `MT_CTSTR` |  |  |

## Where the code reads it

- `cGUIObjRoot::setSequence` (`shared/cGUIObject.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
