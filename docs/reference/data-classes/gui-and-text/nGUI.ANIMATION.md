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
| 0x0 | `id` | `u32` |  | The animation's id, by which an instance plays it (`rGUI::getAnimation`, `loadEnd`). |
| 0x4 | `objectNum` | `u32` |  | A bit-field: the number of objects the animation uses, from `objectIndex` on. |
| 0x4 | `sequenceNum` | `u32` |  | A bit-field: the number of sequences, from `sequenceIndex` on; each object has one `OBJ_SEQUENCE` per sequence (`setData`). |
| 0x8 | `drawableObjectNum` | `u32` |  | A bit-field: the drawable objects among them, sizing the root's object set (`loadEnd`). |
| 0x8 | `animateParamNum` | `u32` |  | A bit-field: the animated parameters, sizing the root's object set (`loadEnd`). |
| 0xc | `objectIndex` | `u32` |  | The index of its first object in the `OBJECT` table. |
| 0x10 | `(anonymous)` | `nGUI::ANIMATION::anonymous_type` |  | A union: an offset or index in the file, the pointer `setData` puts in its place. |
| 0x10 | `nameOffset` | `u32` |  | The offset of the animation's name in the string pool. |
| 0x10 | `pName` | `MT_CTSTR` |  | The animation's name. |
| 0x18 | `(anonymous)` | `nGUI::ANIMATION::anonymous_type` |  | A union: an offset or index in the file, the pointer `setData` puts in its place. |
| 0x18 | `sequenceIndex` | `u32` |  | The index of its first sequence in the `SEQUENCE` table. |
| 0x18 | `pSequence` | `nGUI::SEQUENCE*` |  | Its first sequence, `&pSequence[sequenceIndex]` (`setData`). |

## Values

No `nGUI::ANIMATION` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjRoot::setObject` (`shared/cGUIObject.cpp`)
- `rGUI::getAnimation` (`rGUI/rGUI.cpp`)
- `rGUI::loadEnd` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
