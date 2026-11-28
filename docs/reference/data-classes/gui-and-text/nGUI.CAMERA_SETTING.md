# `nGUI::CAMERA_SETTING`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::CAMERA_SETTING` |
| Size | 56 bytes (0x38), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pCameraSetting` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `nGUI::CAMERA_SETTING_ID` |  |  |
| 0x4 | `nearPlane` | `f32` |  |  |
| 0x8 | `farPlane` | `f32` |  |  |
| 0xc | `cameraPos` | `MtFloat3` | 12 |  |
| 0x18 | `targetPos` | `MtFloat3` | 12 |  |
| 0x24 | `cameraUp` | `MtFloat3` | 12 |  |
| 0x30 | `(anonymous)` | `nGUI::CAMERA_SETTING::anonymous_type` |  |  |
| 0x30 | `nameOffset` | `u32` |  |  |
| 0x30 | `pName` | `MT_CTSTR` |  |  |

## Where the code reads it

- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
