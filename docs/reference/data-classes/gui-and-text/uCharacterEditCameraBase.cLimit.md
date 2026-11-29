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

No `uCharacterEditCameraBase::cLimit` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `save` (`derived/rCharacterEditCameraParam.save.cpp`)
- `uCharacterEditCameraBase::cLimit::MyDTI::newInstance` (`shared/uCharacterEdit.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).
