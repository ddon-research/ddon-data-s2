# `cBVHCollision::NodeQuadBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeQuadBase` |
| Size | 16 bytes (0x10), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `(anonymous)` | `cBVHCollision::NodeQuadBase::anonymous_type` |  | A union of the status bytes and their word `StatusU32`. |
| 0x0 | `(anonymous)` | `anonymous_type` |  | A union of the status bytes and their word `StatusU32`. |
| 0x0 | `Status` | `u8` |  | The node's status byte *(inferred: which children are leaves or empty)*. |
| 0x1 | `Status0` | `u8` |  | Status byte 0 *(inferred: the name)*. |
| 0x2 | `Status1` | `u8` |  | Status byte 1 *(inferred: the name)*. |
| 0x3 | `Status2` | `u8` |  | Status byte 2 *(inferred: the name)*. |
| 0x0 | `StatusU32` | `u32` |  | The status bytes as one word. |
| 0x4 | `ChildIndex` | `u16[4]` |  | The four children's indices. |
| 0xc | `_padding` | `u32` |  | Padding to 16 bytes. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision::NodeQuadBase`; no value of `cBVHCollision::NodeQuadBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
