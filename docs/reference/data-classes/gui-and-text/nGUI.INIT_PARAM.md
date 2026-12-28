# `nGUI::INIT_PARAM`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::INIT_PARAM` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `nGUI::INSTANCE::pInitParam`, `nGUI::OBJECT::pInitParam`, `nGUI::OBJ_SEQUENCE::pInitParam`, `rGUI::HEADER::pInitParam` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `paramType` | `u32 : 8` | 8 bits | The value's type, an `nGUI::PARAM_TYPE`: it decides which pool `pValue` points into (`setData`). |
| 0x8 | `pFunc` | `const nGUI::PROP_SETTER*` |  | The property setter the value is applied with, found by name in the owner's class (`sGUI::getPropSetter`). |
| 0x10 | `(anonymous)` | `nGUI::INIT_PARAM::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x10 | `propNameOffset` | `u32` |  | The offset of the property's name in the string pool. |
| 0x10 | `propName` | `MT_CTSTR` |  | The property the value sets (for example `setResourceId` and `setAnimationId` of `cGUIInstAnimation`, `loadEnd`). |
| 0x18 | `(anonymous)` | `nGUI::INIT_PARAM::anonymous_type` |  | A union: an offset in the file, the pointer `setData` puts in its place. |
| 0x18 | `valueOffset` | `u32` |  | The offset of the value in its pool: 8-bit for `BOOL`, 128-bit for `VECTOR`, 32-bit for the rest. |
| 0x18 | `pValue` | `u8*` |  | The value; for `PARAM_TYPE_STRING`, the string in the pool (`setData`). |
| 0x18 | `bValue` | `bool` |  | The value read as a `bool`. |
| 0x18 | `iValue` | `s32` |  | The value read as an `s32`. |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::INIT_PARAM`; no value of `nGUI::INIT_PARAM` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstance::init` (`recompilation/src/XFramework/cGUIInstance.cpp`)
- `cGUIObjChildAnimationRoot::initProperty` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObjRoot::setSequenceId` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `cGUIObject::initProperty` (`recompilation/src/XFramework/cGUIObject.cpp`)
- `nGUI::initProperty` (`recompilation/src/XFramework/nGUI.cpp`)
- `rGUI::loadEnd` (`recompilation/src/XFramework/rGUI.cpp`)
- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
