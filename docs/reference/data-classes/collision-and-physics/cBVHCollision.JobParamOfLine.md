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
| 0x0 | `handle` | `JOBHANDLE` |  | The build job's handle. |
| 0x8 | `pRootNode` | `cBVHCollision::NodeBinaryBasic*` |  | The subtree the job builds. |
| 0x10 | `LeafOffset` | `u32` |  | Its first leaf. |
| 0x14 | `LeafNum` | `u32` |  | Its leaves. |
| 0x18 | `Nest` | `u32` |  | Its depth. |

## Values

No `cBVHCollision::JobParamOfLine` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
