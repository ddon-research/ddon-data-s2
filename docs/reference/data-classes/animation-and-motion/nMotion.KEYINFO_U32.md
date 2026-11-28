# `nMotion::KEYINFO_U32`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMotion::KEYINFO_U32` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/nMotion.h` |
| Held by | `nMotion::KEYFRAME_INFO::key` |
| Reached from | [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  |  |
| 0x0 | `opt` | `u32` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `curve` | `u32` |  |  |
| 0x0 | `frame` | `u32` |  |  |
| 0x0 | `reserved` | `u32` |  |  |
| 0x4 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  |  |
| 0x4 | `value` | `u32` |  |  |
| 0x4 | `valS32` | `s32` |  |  |
| 0x4 | `valF32` | `f32` |  |  |
| 0x8 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  |  |
| 0x8 | `paramU` | `u32[2]` |  |  |
| 0x8 | `paramS` | `s32[2]` |  |  |
| 0x8 | `paramF` | `f32[2]` |  |  |

## Where the code reads it

- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rMotionList.save.cpp`)

## Related

- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->
