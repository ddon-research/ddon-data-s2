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
| 0x0 | `(anonymous)` | `nMotion::CURVE_PARAM::anonymous_type` |  | The union of the word at 0x0: the whole `header`, or its bit-fields `type`, `usage`, `curve_type` and `curve_no`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The union of the word at 0x0: the whole `header`, or its bit-fields `type`, `usage`, `curve_type` and `curve_no`. |
| 0x0 | `type` | `u32` |  | The curve's key format, which selects the function that reads it. *(inferred: the name, as `MOTION_PARAM`'s type)* |
| 0x0 | `usage` | `u32` |  | What the curve drives. *(inferred: the name)* |
| 0x0 | `curve_type` | `u32` |  | The curve's interpolation. *(inferred: the name)* |
| 0x0 | `curve_no` | `u32` |  | The curve's number in its owner. *(inferred: the name)* |
| 0x0 | `header` | `u32` |  | The four bit-fields as one word. |
| 0x4 | `param_size` | `u32` |  | The size of the key data at `pparam`, in bytes. *(inferred: the name)* |
| 0x8 | `fbottom` | `f32` |  | The value's lower bound, which decodes the packed keys with `frange`. *(inferred: the names)* |
| 0xc | `frange` | `f32` |  | The value's range above `fbottom`. *(inferred: the names)* |
| 0x10 | `pparam` | `void*` |  | The key data, a file offset that the owning list's `load` relocates (in [rCameraList](../../resource-classes/event-and-camera/rCameraList.md), the field of view). |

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

## Values

No `nMotion::CURVE_PARAM` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nMotion::setupCurveParam` (`shared/nMotion.cpp`)
- `rCameraList::load` (`shared/rCameraList.cpp`)

## Related

- The resource: [`rCameraList`](../../resource-classes/event-and-camera/rCameraList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).
