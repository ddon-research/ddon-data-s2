# `cCharacterEditCameraParam::cCameraParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditCameraParam::cCameraParam : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.h` |
| Held by | `cCharacterEditCameraParam::mFar`, `cCharacterEditCameraParam::mNear` |
| Reached from | [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mAttachJoint` | `s32` |  | The joint the camera follows. *(inferred: the name)* |
| 0x10 | `mGlobalOffset` | `MtVector3` | 16 | An offset in world space. *(inferred: the name)* |
| 0x20 | `mCameraOffset` | `MtVector3` | 16 | The camera's offset from the joint. *(inferred: the name)* |
| 0x30 | `mTargetOffset` | `MtVector3` | 16 | The look-at point's offset from the joint. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cCharacterEditCameraParam::cCameraParam`; no value of `cCharacterEditCameraParam::cCameraParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditCameraParam`, which the export leaves out
- `uCharacterEditCameraBase::updateCameraData` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/ui/05_edit/camera_param.cecp.json`](/client/02030004-v2/character_edit_select/ui/05_edit/camera_param.cecp.json).
