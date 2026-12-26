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
| 0x0, bit 0 | `type` | `u32 : 8` | 8 bits | The key frame track's kind, 8 bits. *(inferred: the name)* |
| 0x0, bit 8 | `work` | `u32 : 16` | 16 bits | A 16-bit value for the game's use. *(inferred: the name)* |
| 0x0, bit 24 | `attr` | `u32 : 8` | 8 bits | Attribute bits, 8 bits. *(inferred: the name)* |
| 0x4 | `key_num` | `u32` |  | The number of keys at `key`. *(inferred: the name)* |
| 0x8 | `key` | `nMotion::KEYINFO_U32*` |  | The keys, a file offset that `rMotionList::load` relocates unless the motion shares them (`D_KEYFRAME`). |

## Values

The reconstruction's own `load` ran over 1,818 files of the resource classes that hold `nMotion::KEYFRAME_INFO`; no value of `nMotion::KEYFRAME_INFO` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rMotionList::load` (`recompilation/src/XFramework/rMotionList.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionList`, which the export leaves out
- `uModel::Motion::calcKeyFrame` (`recompilation/src/XFramework/uModelMotion.cpp`)

## Related

- The resource class: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json).
