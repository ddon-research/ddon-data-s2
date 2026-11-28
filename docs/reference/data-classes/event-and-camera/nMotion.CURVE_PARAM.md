# `nMotion::CURVE_PARAM`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMotion::CURVE_PARAM` |
| Size | 24 bytes (0x18), a struct |
| Header | `recompilation/src/XFramework/nMotion.h` |
| Held by | `rCameraList::CAMERA_INFO::mot_fov` |
| Reached from | [`rCameraList`](../../resource-classes/event-and-camera/rCameraList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nMotion::CURVE_PARAM::anonymous_type` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `type` | `u32` |  |  |
| 0x0 | `usage` | `u32` |  |  |
| 0x0 | `curve_type` | `u32` |  |  |
| 0x0 | `curve_no` | `u32` |  |  |
| 0x0 | `header` | `u32` |  |  |
| 0x4 | `param_size` | `u32` |  |  |
| 0x8 | `fbottom` | `f32` |  |  |
| 0xc | `frange` | `f32` |  |  |
| 0x10 | `pparam` | `void*` |  |  |

## Enums

### `nMotion::CURVE_PARAM::TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `T_UNKNOWN` | 0 |  |
| `T_FLOAT` | 1 |  |
| `T_FLOAT_CONST` | 2 |  |
| `T_FLOATKEY` | 3 |  |
| `T_FLOATKEY_16` | 4 |  |
| `T_FLOATKEY_8` | 5 |  |
| `T_PARAM_TYPE_NUM` | 6 |  |

## Where the code reads it

- `nMotion::setupCurveParam` (`shared/nMotion.cpp`)
- `rCameraList::load` (`shared/rCameraList.cpp`)

## Related

- The resource: [`rCameraList`](../../resource-classes/event-and-camera/rCameraList.md)

<!-- data-model:generated end -->
