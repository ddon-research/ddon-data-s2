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
| 0x0 | `work` | `u16[32]` |  | 32 values for the game's use on this page. *(inferred: the name)* |
| 0x40 | `seq_num` | `u32` |  | The number of sequence words at `seq`. *(inferred: the name)* |
| 0x44 | `padding` | `u32` |  | Padding. |
| 0x48 | `seq` | `u32*` |  | The page's sequence words, flags per frame range that the game reads to time actions during the motion, relocated by `load` unless shared (`D_SEQUENCE`). *(inferred: the name, as `rHeadCtrl`'s `mSeqPage`)* |

## Values

The reconstruction's own `load` ran over 1,818 files of the resource classes that hold `nMotion::SEQUENCE_INFO`; no value of `nMotion::SEQUENCE_INFO` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cStaminaCtrl::stProcParam::convertFromSequence` (`recompilation/src/DD_ONLINE/prog/cStaminaCtrl.cpp`)
- `rMotionList::load` (`recompilation/src/XFramework/rMotionList.cpp`)
- `uModel::Motion::calcSequence` (`recompilation/src/XFramework/uModelMotion.cpp`)

## Related

- The resource class: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json).
