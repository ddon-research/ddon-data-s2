# `cCharacterEditCameraParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditCameraParam : MtObject` |
| Size | 208 bytes (0xd0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.h` |
| Reached from | [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mName` | `MtString` | 8 |  |
| 0x10 | `mUseFarParam` | `bool` |  |  |
| 0x14 | `mNearFarParcent` | `f32` |  |  |
| 0x18 | `mDefaultLength` | `f32` |  |  |
| 0x20 | `mLimitRotateX` | `uCharacterEditCameraBase::cLimit` | 16 |  |
| 0x30 | `mLimitRotateY` | `uCharacterEditCameraBase::cLimit` | 16 |  |
| 0x40 | `mLimitLength` | `uCharacterEditCameraBase::cLimit` | 16 |  |
| 0x50 | `mNear` | `cCharacterEditCameraParam::cCameraParam` | 64 |  |
| 0x90 | `mFar` | `cCharacterEditCameraParam::cCameraParam` | 64 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCharacterEditCameraParam::MyDTI::newInstance` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `getDataNum` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `load` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `loadCore` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `rCharacterEditCameraParam::loadData` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)
- `save` (`derived/rCharacterEditCameraParam.save.cpp`)
- `uCharacterEditCameraBase::getCameraParam` (`shared/uCharacterEdit.cpp`)
- `uCharacterSelectCamera::updateCameraParam` (`shared/uCharacterSelect.cpp`)
- `~rTbl2` (`rCharacterEditCameraParam/rCharacterEditCameraParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md)

<!-- data-model:generated end -->
