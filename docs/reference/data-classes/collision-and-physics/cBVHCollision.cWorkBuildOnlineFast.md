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
| 0x8 | `mFlgMyLocalAABB` | `bool` |  |  |
| 0x10 | `mpLocalAABB` | `MtAABB*` |  |  |
| 0x18 | `mNowNodeUseID` | `s32` |  |  |
| 0x1c | `mNowNodeMax` | `s32` |  |  |
| 0x20 | `mFlgUsedBuildOnlineFast` | `bool` |  |  |
| 0x28 | `mpStackOnlineBuildAll` | `cBVHCollision::JobParamOfLine*` |  |  |
| 0x30 | `mpStackOnlineBuild` | `cBVHCollision::JobParamOfLine* [19]` |  |  |
| 0xc8 | `mNestIndex` | `u32[25]` |  |  |
| 0x12c | `mNestNum` | `u32` |  |  |

## Where the code reads it

- `cBVHCollision::cWorkBuildOnlineFast::MyDTI::newInstance` (`rCollision/cBVHCollision.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->
