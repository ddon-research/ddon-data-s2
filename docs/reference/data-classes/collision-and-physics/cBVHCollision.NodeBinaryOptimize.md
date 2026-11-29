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

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `cBVHCollision::NodeBinaryOptimize`; no value of `cBVHCollision::NodeBinaryOptimize` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCollision`, which the export leaves out

## Related

- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
