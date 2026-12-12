# `uCharacterEditCameraBase::cLimit`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `uCharacterEditCameraBase::cLimit : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/uCharacterEdit.h` |
| Held by | `cCharacterEditCameraParam::mLimitLength`, `cCharacterEditCameraParam::mLimitRotateX`, `cCharacterEditCameraParam::mLimitRotateY` |
| Reached from | [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `max` | `f32` |  | The upper limit. |
| 0xc | `min` | `f32` |  | The lower limit. |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `uCharacterEditCameraBase::cLimit`; no value of `uCharacterEditCameraBase::cLimit` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditCameraParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/ui/05_edit/camera_param.cecp.json`](/client/02030004-v2/character_edit_select/ui/05_edit/camera_param.cecp.json).
