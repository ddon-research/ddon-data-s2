# `cBVHCollision`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision : MtObject` |
| Size | 128 bytes (0x80), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `rCollision::mpBvh`, `rCollision::PartsInfo::pBvh` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mHeader` | `cBVHCollision::Header` | 64 | The tree's header: magic, version, type, box and counts. |
| 0x50 | `mpRootNodeBinary` | `cBVHCollision::NodeBinaryBasic*` |  | The root of the binary tree, for types that build one at run time *(inferred: the name)*. |
| 0x58 | `mpRootNodeBinaryOptimize` | `cBVHCollision::NodeBinaryOptimize*` |  | The root of the optimised binary tree, each node holding its two children's boxes. |
| 0x60 | `mpRootNodeQuad` | `cBVHCollision::NodeQuad*` |  | The root of the four-way tree, each node holding four boxes. |
| 0x68 | `mpLeafIndexArray` | `u16*` |  | The leaves in tree order, `u16` indices. |
| 0x70 | `mpBuildOnlineWork` | `cBVHCollision::cWorkBuildOnlineFast*` |  | Work memory for building the tree at run time. |

## Values

No `cBVHCollision` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rCollision::bulkAllocateMemoryAll` (`shared/rCollision.cpp`)
- `rCollision::clear` (`shared/rCollision.cpp`)
- `rCollision::loadCore` (`shared/rCollision.cpp`)
- `rCollision::releasePartsBroadPhaseData` (`shared/rCollision.cpp`)
- `save` (`derived/rCollision.save.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
