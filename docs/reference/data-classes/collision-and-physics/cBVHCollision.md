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
| 0x10 | `mHeader` | `cBVHCollision::Header` | 64 |  |
| 0x50 | `mpRootNodeBinary` | `cBVHCollision::NodeBinaryBasic*` |  |  |
| 0x58 | `mpRootNodeBinaryOptimize` | `cBVHCollision::NodeBinaryOptimize*` |  |  |
| 0x60 | `mpRootNodeQuad` | `cBVHCollision::NodeQuad*` |  |  |
| 0x68 | `mpLeafIndexArray` | `u16*` |  |  |
| 0x70 | `mpBuildOnlineWork` | `cBVHCollision::cWorkBuildOnlineFast*` |  |  |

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
