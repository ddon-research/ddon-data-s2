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
| 0x0 | `paramType` | `u32` |  |  |
| 0x0 | `keyNum` | `u32` |  |  |
| 0x8 | `pFunc` | `const nGUI::PROP_SETTER*` |  |  |
| 0x10 | `parentId` | `u32` |  |  |
| 0x18 | `(anonymous)` | `nGUI::PARAM::anonymous_type` |  |  |
| 0x18 | `propNameOffset` | `u32` |  |  |
| 0x18 | `propName` | `MT_CTSTR` |  |  |
| 0x20 | `(anonymous)` | `nGUI::PARAM::anonymous_type` |  |  |
| 0x20 | `frameOffset` | `u32` |  |  |
| 0x20 | `keyFrame` | `nGUI::KEY*` |  |  |
| 0x28 | `(anonymous)` | `nGUI::PARAM::anonymous_type` |  |  |
| 0x28 | `valueOffset` | `u32` |  |  |
| 0x28 | `keyValue` | `u8*` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
