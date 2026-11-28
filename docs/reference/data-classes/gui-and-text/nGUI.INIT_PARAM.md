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
| 0x0 | `paramType` | `u32` |  |  |
| 0x8 | `pFunc` | `const nGUI::PROP_SETTER*` |  |  |
| 0x10 | `(anonymous)` | `nGUI::INIT_PARAM::anonymous_type` |  |  |
| 0x10 | `propNameOffset` | `u32` |  |  |
| 0x10 | `propName` | `MT_CTSTR` |  |  |
| 0x18 | `(anonymous)` | `nGUI::INIT_PARAM::anonymous_type` |  |  |
| 0x18 | `valueOffset` | `u32` |  |  |
| 0x18 | `pValue` | `u8*` |  |  |
| 0x18 | `bValue` | `bool` |  |  |
| 0x18 | `iValue` | `s32` |  |  |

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
