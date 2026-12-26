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
| 0x0 | `param` | `nMotion::MOTION_PARAM*` |  | The motion's curves, one `MOTION_PARAM` per animated joint channel, an offset that `rMotionList::load` relocates. |
| 0x8 | `param_num` | `u32` |  | The number of curves at `param`. |
| 0xc | `frame_num` | `u32` |  | The motion's length in frames. *(inferred: the name)* |
| 0x10 | `loop_frame` | `s32` |  | The frame the motion loops back to, or -1 when it does not loop. *(inferred: the name)* |
| 0x20 | `base_trans` | `MtVector3` | 16 | The root's translation the motion starts from. *(inferred: the name)* |
| 0x30 | `base_quat` | `MtQuaternion` | 16 | The root's rotation it starts from. *(inferred: the name)* |
| 0x40 | `(anonymous)` | `nMotion::MOTION_INFO::anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, the word or its bit-fields. |
| 0x40 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, the word or its bit-fields. |
| 0x40, bit 0 | `attr` | `u32 : 16` | 16 bits | Attribute bits of the motion, 16 bits. *(inferred: the name)* |
| 0x40, bit 16 | `kf_num` | `u32 : 5` | 5 bits | The number of key frame tracks at `kf_info`, 5 bits. |
| 0x40, bit 21 | `seq_num` | `u32 : 3` | 3 bits | The number of sequence pages, 3 bits. *(inferred: the name)* |
| 0x40, bit 24 | `duplicate` | `u32 : 3` | 3 bits | 3 bits that say which parts the motion shares with another, so `load` leaves them alone: `D_MOTION` 1 (the curves), `D_SEQUENCE` 2, `D_KEYFRAME` 4. |
| 0x40, bit 27 | `reserved` | `u32 : 5` | 5 bits | 5 unused bits. |
| 0x40 | `info` | `u32` |  | The bit-fields as one word. |
| 0x44 | `padding` | `u32` |  | Padding. |
| 0x48 | `seq_info` | `nMotion::SEQUENCE_INFO*` |  | The motion's sequence data, `SEQUENCE_INFO` per page, relocated by `load`. |
| 0x50 | `kf_info` | `nMotion::KEYFRAME_INFO*` |  | The key frame tracks, `kf_num` `KEYFRAME_INFO`, relocated by `load`. |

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

## Values

The reconstruction's own `load` ran over 1,818 files of the resource classes that hold `nMotion::MOTION_INFO`; no value of `nMotion::MOTION_INFO` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cPlActWpnBow::setLowerWaitMotion` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `rMotionList::getMotionInfo` (`recompilation/src/XFramework/rMotionList.cpp`)
- `rMotionList::load` (`recompilation/src/XFramework/rMotionList.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionList`, which the export leaves out
- `uDDOModel::getMotionInfo` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uMockUpModel::getMotionMaxFrame` (`recompilation/src/DD_ONLINE/prog/uMockUpModel.cpp`)
- `uModel::setupMotionParam` (`recompilation/src/XFramework/uModelMotion.cpp`)

## Related

- The resource class: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json).
