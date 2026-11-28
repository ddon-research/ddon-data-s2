# `nMotion::KEYFRAME_INFO`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMotion::KEYFRAME_INFO` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nMotion.h` |
| Held by | `nMotion::MOTION_INFO::kf_info` |
| Reached from | [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nMotion::KEYFRAME_INFO::anonymous_type` |  |  |
| 0x0 | `info` | `u32` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `type` | `u32` |  |  |
| 0x0 | `work` | `u32` |  |  |
| 0x0 | `attr` | `u32` |  |  |
| 0x4 | `key_num` | `u32` |  |  |
| 0x8 | `key` | `nMotion::KEYINFO_U32*` |  |  |

## Where the code reads it

- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rMotionList.save.cpp`)

## Related

- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->
