# `cBVHCollision::NodeBinaryOptimize`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeBinaryOptimize` |
| Size | 80 bytes (0x50), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mpRootNodeBinaryOptimize` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ChildAABB` | `MtAABB[2]` | 64 |  |
| 0x40 | `NodeCommon` | `cBVHCollision::NodeBinaryCommon` | 6 |  |

## Where the code reads it

- `save` (`derived/rCollision.save.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
