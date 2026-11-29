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
| 0x0 | `(anonymous)` | `nMotion::KEYFRAME_INFO::anonymous_type` |  | The union of the word at 0x0: the whole `info`, or its bit-fields `type`, `work` and `attr`. |
| 0x0 | `info` | `u32` |  | The three bit-fields as one word. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | The union of the word at 0x0: the whole `info`, or its bit-fields `type`, `work` and `attr`. |
| 0x0 | `type` | `u32` |  | The key frame track's kind, 8 bits. *(inferred: the name)* |
| 0x0 | `work` | `u32` |  | A 16-bit value for the game's use. *(inferred: the name)* |
| 0x0 | `attr` | `u32` |  | Attribute bits, 8 bits. *(inferred: the name)* |
| 0x4 | `key_num` | `u32` |  | The number of keys at `key`. *(inferred: the name)* |
| 0x8 | `key` | `nMotion::KEYINFO_U32*` |  | The keys, a file offset that `rMotionList::load` relocates unless the motion shares them (`D_KEYFRAME`). |

## Values

No `nMotion::KEYFRAME_INFO` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rMotionList.save.cpp`)

## Related

- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->
