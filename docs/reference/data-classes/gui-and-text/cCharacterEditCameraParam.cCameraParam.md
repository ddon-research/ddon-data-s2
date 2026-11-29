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

No `cCharacterEditCameraParam::cCameraParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cCharacterEditCameraParam::cCameraParam::MyDTI::newInstance` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `save` (`derived/rCharacterEditCameraParam.save.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).
