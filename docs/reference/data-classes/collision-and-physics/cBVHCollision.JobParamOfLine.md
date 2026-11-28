# `cBVHCollision::JobParamOfLine`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::JobParamOfLine` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::cWorkBuildOnlineFast::mpStackOnlineBuild`, `cBVHCollision::cWorkBuildOnlineFast::mpStackOnlineBuildAll` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `handle` | `JOBHANDLE` |  |  |
| 0x8 | `pRootNode` | `cBVHCollision::NodeBinaryBasic*` |  |  |
| 0x10 | `LeafOffset` | `u32` |  |  |
| 0x14 | `LeafNum` | `u32` |  |  |
| 0x18 | `Nest` | `u32` |  |  |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
