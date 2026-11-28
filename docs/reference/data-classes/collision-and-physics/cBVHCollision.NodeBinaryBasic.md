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
| 0x0 | `ThisAABB` | `MtAABB` | 32 |  |
| 0x20 | `NodeCommon` | `cBVHCollision::NodeBinaryCommon` | 6 |  |
| 0x26 | `aFlgDelete` | `bool[2]` |  |  |
| 0x28 | `pChild` | `cBVHCollision::NodeBinaryBasic* [2]` |  |  |

## Where the code reads it

- `cBVHCollision::deleteNodeBinaryBaseCore` (`rCollision/cBVHCollision.cpp`)

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
