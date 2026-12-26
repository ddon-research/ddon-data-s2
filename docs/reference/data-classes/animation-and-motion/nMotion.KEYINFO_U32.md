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
| 0x0 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, as a word, its bit-fields, or a value of another type. |
| 0x0 | `opt` | `u32` |  | The bit-fields as one word. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, as a word, its bit-fields, or a value of another type. |
| 0x0, bit 0 | `curve` | `u32 : 8` | 8 bits | The key's interpolation, 8 bits. *(inferred: the name)* |
| 0x0, bit 8 | `frame` | `u32 : 16` | 16 bits | The key's frame, 16 bits. *(inferred: the name)* |
| 0x0, bit 24 | `reserved` | `u32 : 8` | 8 bits | 8 unused bits. |
| 0x4 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, as a word, its bit-fields, or a value of another type. |
| 0x4 | `value` | `u32` |  | The key's value as an unsigned word. |
| 0x4 | `valS32` | `s32` |  | The same as a signed integer. |
| 0x4 | `valF32` | `f32` |  | The same as a float. |
| 0x8 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, as a word, its bit-fields, or a value of another type. |
| 0x8 | `paramU` | `u32[2]` |  | Two parameters of the key, as unsigned words. *(inferred: the name)* |
| 0x8 | `paramS` | `s32[2]` |  | The same as signed integers. |
| 0x8 | `paramF` | `f32[2]` |  | The same as floats. |

## Values

The reconstruction's own `load` ran over 1,818 files of the resource classes that hold `nMotion::KEYINFO_U32`; no value of `nMotion::KEYINFO_U32` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rMotionList::load` (`recompilation/src/XFramework/rMotionList.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionList`, which the export leaves out
- `uModel::Motion::calcKeyFrame` (`recompilation/src/XFramework/uModelMotion.cpp`)

## Related

- The resource class: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/motion/em010100_at/em010100_at.lmt.json).
