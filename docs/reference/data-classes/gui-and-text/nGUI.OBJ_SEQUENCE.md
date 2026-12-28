# `nGUI::OBJ_SEQUENCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::OBJ_SEQUENCE` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::OBJECT::pObjSequence`, `rGUI::HEADER::pObjSequence` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `attr` | `u32 : 16` | 16 bits | A bit-field: `ATTR_LOOP`, the sequence repeats, and `ATTR_FIX_FRAME`, which fixes the object's frame (`cGUIObjRoot::setSequenceId`). |
| 0x0, bit 16 | `initParamNum` | `u32 : 8` | 8 bits | A bit-field: the number of initial parameters for this object in this sequence. |
| 0x0, bit 24 | `paramNum` | `u32 : 8` | 8 bits | A bit-field: the number of animated parameters. |
| 0x4, bit 0 | `loopStart` | `u32 : 16` | 16 bits | A bit-field: the frame the loop restarts at (`cGUIObjRoot::setSequenceId`). |
| 0x4, bit 16 | `frameCount` | `u32 : 16` | 16 bits | A bit-field: the sequence's length in frames for this object (`cGUIObjRoot::setSequenceId`). |
| 0x8 | `(anonymous)` | `nGUI::OBJ_SEQUENCE::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x8 | `initParamIndex` | `u32` |  | The index of the first initial parameter. |
| 0x8 | `pInitParam` | `nGUI::INIT_PARAM*` |  | The first initial parameter (`setData`). |
| 0x10 | `(anonymous)` | `nGUI::OBJ_SEQUENCE::anonymous_type` |  | A union: an index in the file, the pointer `setData` puts in its place. |
| 0x10 | `paramIndex` | `u32` |  | The index of the first animated parameter. |
| 0x10 | `pParam` | `nGUI::PARAM*` |  | The first animated parameter (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::OBJ_SEQUENCE`; no value of `nGUI::OBJ_SEQUENCE` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjRoot::setSequenceId` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
