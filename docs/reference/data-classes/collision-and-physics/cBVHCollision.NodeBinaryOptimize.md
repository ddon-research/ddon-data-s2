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
| 0x0 | `ChildAABB` | `MtAABB[2]` | 64 | The two children's boxes, so a test reads one node for both. |
| 0x40 | `NodeCommon` | `cBVHCollision::NodeBinaryCommon` | 6 | The child indices and status. |

## Values

No `cBVHCollision::NodeBinaryOptimize` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `save` (`derived/rCollision.save.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
