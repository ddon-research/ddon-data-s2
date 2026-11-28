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
| 0x0 | `(anonymous)` | `cBVHCollision::NodeQuadBase::anonymous_type` |  |  |
| 0x0 | `(anonymous)` | `anonymous_type` |  |  |
| 0x0 | `Status` | `u8` |  |  |
| 0x1 | `Status0` | `u8` |  |  |
| 0x2 | `Status1` | `u8` |  |  |
| 0x3 | `Status2` | `u8` |  |  |
| 0x0 | `StatusU32` | `u32` |  |  |
| 0x4 | `ChildIndex` | `u16[4]` |  |  |
| 0xc | `_padding` | `u32` |  |  |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
