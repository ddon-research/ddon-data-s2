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
| 0x0 | `attr` | `u32` |  |  |
| 0x0 | `initParamNum` | `u32` |  |  |
| 0x0 | `paramNum` | `u32` |  |  |
| 0x4 | `loopStart` | `u32` |  |  |
| 0x4 | `frameCount` | `u32` |  |  |
| 0x8 | `(anonymous)` | `nGUI::OBJ_SEQUENCE::anonymous_type` |  |  |
| 0x8 | `initParamIndex` | `u32` |  |  |
| 0x8 | `pInitParam` | `nGUI::INIT_PARAM*` |  |  |
| 0x10 | `(anonymous)` | `nGUI::OBJ_SEQUENCE::anonymous_type` |  |  |
| 0x10 | `paramIndex` | `u32` |  |  |
| 0x10 | `pParam` | `nGUI::PARAM*` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
