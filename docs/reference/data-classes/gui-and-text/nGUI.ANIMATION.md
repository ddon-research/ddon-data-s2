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
| 0x4, bit 0 | `objectNum` | `u32 : 16` | 16 bits | A bit-field: the number of objects the animation uses, from `objectIndex` on. |
| 0x4, bit 16 | `sequenceNum` | `u32 : 16` | 16 bits | A bit-field: the number of sequences, from `sequenceIndex` on; each object has one `OBJ_SEQUENCE` per sequence (`setData`). |
| 0x8, bit 0 | `drawableObjectNum` | `u32 : 16` | 16 bits | A bit-field: the drawable objects among them, sizing the root's object set (`loadEnd`). |
| 0x8, bit 16 | `animateParamNum` | `u32 : 16` | 16 bits | A bit-field: the animated parameters, sizing the root's object set (`loadEnd`). |
| 0xc | `objectIndex` | `u32` |  | The index of its first object in the `OBJECT` table. |
| 0x10 | `(anonymous)` | `nGUI::ANIMATION::anonymous_type` |  | A union: an offset or index in the file, the pointer `setData` puts in its place. |
| 0x10 | `nameOffset` | `u32` |  | The offset of the animation's name in the string pool. |
| 0x10 | `pName` | `MT_CTSTR` |  | The animation's name. |
| 0x18 | `(anonymous)` | `nGUI::ANIMATION::anonymous_type` |  | A union: an offset or index in the file, the pointer `setData` puts in its place. |
| 0x18 | `sequenceIndex` | `u32` |  | The index of its first sequence in the `SEQUENCE` table. |
| 0x18 | `pSequence` | `nGUI::SEQUENCE*` |  | Its first sequence, `&pSequence[sequenceIndex]` (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::ANIMATION`; no value of `nGUI::ANIMATION` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstAnimation::createAnimation` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIObjRoot::setObject` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::getAnimation` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::loadEnd` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
