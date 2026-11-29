# `cBVHCollision::NodeBinaryCommon`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::NodeBinaryCommon` |
| Size | 6 bytes (0x6), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::NodeBinaryBasic::NodeCommon`, `cBVHCollision::NodeBinaryOptimize::NodeCommon` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ChildIndex` | `u16[2]` |  | The two children, node or leaf indices *(inferred: `Status` tells which)*. |
| 0x4 | `Status` | `u8` |  | Which children are leaves *(inferred: the name)*. |

## Values

No `cBVHCollision::NodeBinaryCommon` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
