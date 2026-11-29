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
| 0x0 | `id` | `u32` |  | The sequence's id. |
| 0x4 | `frameCount` | `u32` |  | The sequence's length in frames. *(inferred: the name)* |
| 0x8 | `(anonymous)` | `nGUI::SEQUENCE::anonymous_type` |  | A union: the name's offset in the file, the pointer `setData` puts in its place. |
| 0x8 | `nameOffset` | `u32` |  | The offset of the sequence's name in the string pool. |
| 0x8 | `pName` | `MT_CTSTR` |  | The sequence's name. |

## Values

No `nGUI::SEQUENCE` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjRoot::setSequence` (`shared/cGUIObject.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
