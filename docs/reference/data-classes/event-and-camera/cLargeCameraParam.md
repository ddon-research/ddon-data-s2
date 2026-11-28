# `cLargeCameraParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cLargeCameraParam : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLargeCameraParam.h` |
| Reached from | [`rLargeCameraParam`](../../resource-classes/event-and-camera/rLargeCameraParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmId` | `u32` |  |  |
| 0xc | `mRange1` | `f32` |  |  |
| 0x10 | `mRange2` | `f32` |  |  |
| 0x14 | `mCamera` | `u32` |  |  |
| 0x18 | `mGroup` | `bool` |  |  |

## Enums

### `cLargeCameraParam::CAMERA_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_D_CAMERA` | 0 |  |
| `TYPE_E_CAMERA` | 1 |  |
| `TYPE_F_CAMERA` | 2 |  |
| `TYPE_G_CAMERA` | 3 |  |
| `TYPE_H_CAMERA` | 4 |  |
| `TYPE_I_CAMERA` | 5 |  |
| `TYPE_J_CAMERA` | 6 |  |
| `TYPE_K_CAMERA` | 7 |  |
| `TYPE_L_CAMERA` | 8 |  |
| `TYPE_M_CAMERA` | 9 |  |

### `cLargeCameraParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cLargeCameraParam::MyDTI::newInstance` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `getDataNum` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `load` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `loadCore` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `rLargeCameraParam::loadData` (`rLargeCameraParam/rLargeCameraParam.cpp`)
- `save` (`derived/rLargeCameraParam.save.cpp`)
- `~rTbl2` (`rLargeCameraParam/rLargeCameraParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rLargeCameraParam`](../../resource-classes/event-and-camera/rLargeCameraParam.md)

<!-- data-model:generated end -->
