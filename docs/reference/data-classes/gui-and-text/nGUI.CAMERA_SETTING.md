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
| 0x0 | `id` | `nGUI::CAMERA_SETTING_ID` |  | The camera setting's id (`nGUI::CAMERA_SETTING_ID`). |
| 0x4 | `nearPlane` | `f32` |  | The near clip plane. *(inferred: the name)* |
| 0x8 | `farPlane` | `f32` |  | The far clip plane. *(inferred: the name)* |
| 0xc | `cameraPos` | `MtFloat3` | 12 | The camera's position. *(inferred: the name)* |
| 0x18 | `targetPos` | `MtFloat3` | 12 | The point the camera looks at. *(inferred: the name)* |
| 0x24 | `cameraUp` | `MtFloat3` | 12 | The camera's up vector. *(inferred: the name)* |
| 0x30 | `(anonymous)` | `nGUI::CAMERA_SETTING::anonymous_type` |  | A union: the name's offset in the file, the pointer `setData` puts in its place. |
| 0x30 | `nameOffset` | `u32` |  | The offset of the setting's name in the string pool, 0xffffffff for none. |
| 0x30 | `pName` | `MT_CTSTR` |  | The setting's name, or null (`setData`). |

## Values

The reconstruction's own `load` ran over 484 files of the resource classes that hold `nGUI::CAMERA_SETTING`; no value of `nGUI::CAMERA_SETTING` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rGUI::setData` (`recompilation/src/XFramework/rGUI.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUI`, which the export leaves out

## Related

- The resource class: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->

## Sample

A file of [`rGUI`](../../resource-classes/gui-and-text/rGUI.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json`](/client/02030004-v2/event/st0110/st0110ev000/ui/04_event/event_title.gui.json).
