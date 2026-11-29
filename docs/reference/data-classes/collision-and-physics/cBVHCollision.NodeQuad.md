# `cBVHCollision::NodeQuad`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeQuad : cBVHCollision::NodeQuadBase` |
| Size | 112 bytes (0x70), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mpRootNodeQuad` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `NodeAABB` | `MtAABB4` | 96 | The four children's boxes, in one `MtAABB4` for a four-wide test. |

## Values

No `cBVHCollision::NodeQuad` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `save` (`derived/rCollision.save.cpp`)

## Related

- Base: [`cBVHCollision::NodeQuadBase`](cBVHCollision.NodeQuadBase.md)
- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
