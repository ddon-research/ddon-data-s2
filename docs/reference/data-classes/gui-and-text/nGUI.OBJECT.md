# `nGUI::OBJECT`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::OBJECT` |
| Size | 56 bytes (0x38), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pObject` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `initParamNum` | `u32` |  |  |
| 0x4 | `animateParamNum` | `u32` |  |  |
| 0x4 | `padding` | `u32` |  |  |
| 0x8 | `nextIndex` | `u32` |  |  |
| 0xc | `childIndex` | `u32` |  |  |
| 0x10 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  |  |
| 0x10 | `nameOffset` | `u32` |  |  |
| 0x10 | `pName` | `MT_CTSTR` |  |  |
| 0x18 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  |  |
| 0x18 | `dtiId` | `u32` |  |  |
| 0x18 | `pDti` | `const MtDTI*` |  |  |
| 0x20 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  |  |
| 0x20 | `initParamIndex` | `u32` |  |  |
| 0x20 | `pInitParam` | `nGUI::INIT_PARAM*` |  |  |
| 0x28 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  |  |
| 0x28 | `objSequenceIndex` | `u32` |  |  |
| 0x28 | `pObjSequence` | `nGUI::OBJ_SEQUENCE*` |  |  |
| 0x30 | `(anonymous)` | `nGUI::OBJECT::anonymous_type` |  |  |
| 0x30 | `extendDataOffset` | `u32` |  |  |
| 0x30 | `pExtendData` | `void*` |  |  |

## Where the code reads it

- `cGUIObject::setObjectInfo` (`shared/cGUIObject.cpp`)
- `rGUI::loadEnd` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
