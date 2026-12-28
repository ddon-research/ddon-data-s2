# `nGUI::PARAM`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::PARAM` |
| Size | 48 bytes (0x30), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::OBJ_SEQUENCE::pParam`, `rGUI::HEADER::pInstExeParam`, `rGUI::HEADER::pParam` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `paramType` | `u32 : 8` | 8 bits | A bit-field: the value's type, an `nGUI::PARAM_TYPE`, which picks the value pool. |
| 0x0, bit 8 | `keyNum` | `u32 : 9` | 9 bits | A bit-field: the number of keys. |
| 0x8 | `pFunc` | `const nGUI::PROP_SETTER*` |  | The property setter the value is applied with (`sGUI::getPropSetter`). |
| 0x10 | `parentId` | `u32` |  | The id of the parameter's parent. *(inferred: the name)* |
| 0x18 | `(anonymous)` | `nGUI::PARAM::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x18 | `propNameOffset` | `u32` |  | The offset of the property's name in the string pool. |
| 0x18 | `propName` | `MT_CTSTR` |  | The property the parameter animates. |
| 0x20 | `(anonymous)` | `nGUI::PARAM::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x20 | `frameOffset` | `u32` |  | The index of its first key in the `KEY` table. |
| 0x20 | `keyFrame` | `nGUI::KEY*` |  | Its first key, `&pKey[frameOffset]` (`setData`). |
| 0x28 | `(anonymous)` | `nGUI::PARAM::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x28 | `valueOffset` | `u32` |  | The offset of its key values in their pool. |
| 0x28 | `keyValue` | `u8*` |  | Its key values, one per key; for strings, pointers into the string pool (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::PARAM`; no value of `nGUI::PARAM` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIObjRoot::setSequenceId` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObject::setCurrentFrame` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
