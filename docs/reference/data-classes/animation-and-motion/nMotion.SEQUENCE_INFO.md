# `nMotion::SEQUENCE_INFO`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nMotion::SEQUENCE_INFO` |
| Size | 80 bytes (0x50), a struct |
| Header | `recompilation/src/XFramework/nMotion.h` |
| Held by | `nMotion::MOTION_INFO::seq_info` |
| Reached from | [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `work` | `u16[32]` |  |  |
| 0x40 | `seq_num` | `u32` |  |  |
| 0x44 | `padding` | `u32` |  |  |
| 0x48 | `seq` | `u32*` |  |  |

## Where the code reads it

- `rMotionList::load` (`shared/rMotionList.cpp`)

## Related

- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->
