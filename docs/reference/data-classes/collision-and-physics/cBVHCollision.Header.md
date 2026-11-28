# `cBVHCollision::Header`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::Header` |
| Size | 64 bytes (0x40), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mHeader` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  |  |
| 0x4 | `version` | `u32` |  |  |
| 0x8 | `type` | `u32` |  |  |
| 0x10 | `aabb` | `MtAABB` | 32 |  |
| 0x30 | `NodeNum` | `u32` |  |  |
| 0x34 | `LeafNum` | `u32` |  |  |
| 0x38 | `FlgBasicAllocedMultiple` | `bool` |  |  |
| 0x39 | `FlgNodeOutsideAllocateMemory` | `bool` |  |  |

## Where the code reads it

- `save` (`derived/rCollision.save.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
