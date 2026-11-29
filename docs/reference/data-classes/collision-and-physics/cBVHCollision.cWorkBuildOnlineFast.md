# `cBVHCollision::cWorkBuildOnlineFast`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cBVHCollision::cWorkBuildOnlineFast : MtObject` |
| Size | 304 bytes (0x130), a class |
| Header | `recompilation/src/XFramework/cBVHCollision.h` |
| Held by | `cBVHCollision::mpBuildOnlineWork` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mFlgMyLocalAABB` | `bool` |  | The work owns `mpLocalAABB`. |
| 0x10 | `mpLocalAABB` | `MtAABB*` |  | The leaves' boxes while building. |
| 0x18 | `mNowNodeUseID` | `s32` |  | The next free node. |
| 0x1c | `mNowNodeMax` | `s32` |  | How many nodes there are. |
| 0x20 | `mFlgUsedBuildOnlineFast` | `bool` |  | The fast online build ran. |
| 0x28 | `mpStackOnlineBuildAll` | `cBVHCollision::JobParamOfLine*` |  | All the build jobs. |
| 0x30 | `mpStackOnlineBuild` | `cBVHCollision::JobParamOfLine* [19]` |  | The build jobs per depth, 19. |
| 0xc8 | `mNestIndex` | `u32[25]` |  | Per depth, the next job's index, 25. |
| 0x12c | `mNestNum` | `u32` |  | How deep the build is. |

## Values

No `cBVHCollision::cWorkBuildOnlineFast` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cBVHCollision::cWorkBuildOnlineFast::MyDTI::newInstance` (`rCollision/cBVHCollision.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
