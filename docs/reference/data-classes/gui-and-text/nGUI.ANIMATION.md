# `nGUI::ANIMATION`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::ANIMATION` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pAnimation` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `objectNum` | `u32` |  |  |
| 0x4 | `sequenceNum` | `u32` |  |  |
| 0x8 | `drawableObjectNum` | `u32` |  |  |
| 0x8 | `animateParamNum` | `u32` |  |  |
| 0xc | `objectIndex` | `u32` |  |  |
| 0x10 | `(anonymous)` | `nGUI::ANIMATION::anonymous_type` |  |  |
| 0x10 | `nameOffset` | `u32` |  |  |
| 0x10 | `pName` | `MT_CTSTR` |  |  |
| 0x18 | `(anonymous)` | `nGUI::ANIMATION::anonymous_type` |  |  |
| 0x18 | `sequenceIndex` | `u32` |  |  |
| 0x18 | `pSequence` | `nGUI::SEQUENCE*` |  |  |

## Where the code reads it

- `cGUIObjRoot::setObject` (`shared/cGUIObject.cpp`)
- `rGUI::getAnimation` (`rGUI/rGUI.cpp`)
- `rGUI::loadEnd` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
