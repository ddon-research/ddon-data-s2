# `nMotion::MOTION_INFO`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMotion::MOTION_INFO` |
| Size | 96 bytes (0x60), a struct |
| Header | `recompilation/src/XFramework/nMotion.h` |
| Held by | `rMotionList::MOTION_LIST_HDR::pmotion` |
| Reached from | [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `param` | `nMotion::MOTION_PARAM*` |  |  |
| 0x8 | `param_num` | `u32` |  |  |
| 0xc | `frame_num` | `u32` |  |  |
| 0x10 | `loop_frame` | `s32` |  |  |
| 0x20 | `base_trans` | `MtVector3` | 16 |  |
| 0x30 | `base_quat` | `MtQuaternion` | 16 |  |
| 0x40 | `(anonymous)` | `nMotion::MOTION_INFO::anonymous_type` |  |  |
| 0x40 | `(anonymous)` | `anonymous_type` |  |  |
| 0x40 | `attr` | `u32` |  |  |
| 0x40 | `kf_num` | `u32` |  |  |
| 0x40 | `seq_num` | `u32` |  |  |
| 0x40 | `duplicate` | `u32` |  |  |
| 0x40 | `reserved` | `u32` |  |  |
| 0x40 | `info` | `u32` |  |  |
| 0x44 | `padding` | `u32` |  |  |
| 0x48 | `seq_info` | `nMotion::SEQUENCE_INFO*` |  |  |
| 0x50 | `kf_info` | `nMotion::KEYFRAME_INFO*` |  |  |

## Enums

### `nMotion::MOTION_INFO::DUPLICATE_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `D_MOTION` | 1 |  |
| `D_SEQUENCE` | 2 |  |
| `D_KEYFRAME` | 4 |  |

### `nMotion::MOTION_INFO::MOTION_ATTRIBUTE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `A_SCALE_GLOBAL` | 1 |  |
| `A_SCALE_INHERIT_WDIR` | 2 |  |
| `A_DIFF_MOTION` | 4 |  |
| `A_NON_COMPRESS` | 128 |  |

## Where the code reads it

- `rMotionList::getMotionInfo` (`shared/rMotionList.cpp`)
- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rMotionList.save.cpp`)
- `uDDOModel::getMotionInfo` (`shared/uDDOModel.cpp`)
- `uMockUpModel::getMotionMaxFrame` (`shared/uMockUpModel.cpp`)
- `uModel::setupMotionParam` (`shared/uModel.cpp`)

## Related

- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->
