# `nMotion::MOTION_PARAM`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMotion::MOTION_PARAM` |
| Size | 48 bytes (0x30), a struct |
| Header | `recompilation/src/XFramework/nMotion.h` |
| Held by | `nMotion::MOTION_INFO::param`, `rCameraList::CAMERA_INFO::mot_pos`, `rCameraList::CAMERA_INFO::mot_quat`, `rCameraList::CAMERA_INFO::mot_target` |
| Reached from | [`rCameraList`](../../resource-classes/event-and-camera/rCameraList.md), [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nMotion::MOTION_PARAM::anonymous_type` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `type` | `u32` |  |  |
| 0x0 | `usage` | `u32` |  |  |
| 0x0 | `jnt_type` | `u32` |  |  |
| 0x0 | `jnt_no` | `u32` |  |  |
| 0x0 | `header` | `u32` |  |  |
| 0x4 | `weight` | `f32` |  |  |
| 0x8 | `param_size` | `u32` |  |  |
| 0xc | `padding` | `u32` |  |  |
| 0x10 | `pparam` | `void*` |  |  |
| 0x18 | `value` | `MtFloat4` | 16 |  |
| 0x28 | `pparamex` | `void*` |  |  |

## Enums

### `nMotion::MOTION_PARAM::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `T_UNKNOWN` | 0 |  |
| `T_VECTOR3_CONST` | 1 |  |
| `T_QUATERNION3_CONST` | 2 |  |
| `T_LINEARKEY` | 3 |  |
| `T_LINEARKEY_16` | 4 |  |
| `T_LINEARKEY_8` | 5 |  |
| `T_POLAR3KEY` | 6 |  |
| `T_POLAR3KEY_32` | 7 |  |
| `T_VECTOR3` | 8 |  |
| `T_QUATERNION4` | 9 |  |
| `T_POLAR3` | 10 |  |
| `T_QAXIS_X_32` | 11 |  |
| `T_QAXIS_Y_32` | 12 |  |
| `T_QAXIS_Z_32` | 13 |  |
| `T_QUATKEY_48` | 14 |  |
| `T_QUATKEY_40` | 15 |  |
| `T_HERMITE3` | 16 |  |
| `T_SMALLEST3` | 17 |  |
| `T_PARAM_TYPE_NUM` | 18 |  |

## Values

No `nMotion::MOTION_PARAM` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nMotion::setupParam` (`shared/nMotion.cpp`)
- `rCameraList::load` (`shared/rCameraList.cpp`)
- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rCameraList.save.cpp`)
- `save` (`derived/rMotionList.save.cpp`)

## Related

- The resource: [`rCameraList`](../../resource-classes/event-and-camera/rCameraList.md)
- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).
