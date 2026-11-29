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
| 0x0 | `curve` | `u32` |  | The key's interpolation, 8 bits. *(inferred: the name)* |
| 0x0 | `frame` | `u32` |  | The key's frame, 16 bits. *(inferred: the name)* |
| 0x0 | `reserved` | `u32` |  | 8 unused bits. |
| 0x4 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, as a word, its bit-fields, or a value of another type. |
| 0x4 | `value` | `u32` |  | The key's value as an unsigned word. |
| 0x4 | `valS32` | `s32` |  | The same as a signed integer. |
| 0x4 | `valF32` | `f32` |  | The same as a float. |
| 0x8 | `(anonymous)` | `nMotion::KEYINFO_U32::anonymous_type` |  | A union: the fields after it at the same offset are readings of the same bytes, as a word, its bit-fields, or a value of another type. |
| 0x8 | `paramU` | `u32[2]` |  | Two parameters of the key, as unsigned words. *(inferred: the name)* |
| 0x8 | `paramS` | `s32[2]` |  | The same as signed integers. |
| 0x8 | `paramF` | `f32[2]` |  | The same as floats. |

## Values

No `nMotion::KEYINFO_U32` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rMotionList::load` (`shared/rMotionList.cpp`)
- `save` (`derived/rMotionList.save.cpp`)

## Related

- The resource: [`rMotionList`](../../resource-classes/animation-and-motion/rMotionList.md)

<!-- data-model:generated end -->
