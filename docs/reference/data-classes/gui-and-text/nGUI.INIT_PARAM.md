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
| 0x0 | `paramType` | `u32` |  | The value's type, an `nGUI::PARAM_TYPE`: it decides which pool `pValue` points into (`setData`). |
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

No `nGUI::INIT_PARAM` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cGUIInstAnimation::init` (`shared/cGUIInstance.cpp`)
- `cGUIInstance::init` (`shared/cGUIInstance.cpp`)
- `cGUIObjChildAnimationRoot::initProperty` (`shared/cGUIObject.cpp`)
- `cGUIObject::initProperty` (`shared/cGUIObject.cpp`)
- `nGUI::initProperty` (`shared/nGUI.cpp`)
- `rGUI::loadEnd` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
