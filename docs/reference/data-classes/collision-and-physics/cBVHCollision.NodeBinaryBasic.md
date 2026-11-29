# `cBVHCollision::NodeBinaryBasic`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeBinaryBasic` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mpRootNodeBinary`, `cBVHCollision::JobParamOfLine::pRootNode`, `cBVHCollision::NodeBinaryBasic::pChild` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ThisAABB` | `MtAABB` | 32 | The node's box. |
| 0x20 | `NodeCommon` | `cBVHCollision::NodeBinaryCommon` | 6 | The child indices and status. |
| 0x26 | `aFlgDelete` | `bool[2]` |  | Per child: free it with the node. |
| 0x28 | `pChild` | `cBVHCollision::NodeBinaryBasic* [2]` |  | The two children. |

## Values

No `cBVHCollision::NodeBinaryBasic` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cBVHCollision::deleteNodeBinaryBaseCore` (`rCollision/cBVHCollision.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
