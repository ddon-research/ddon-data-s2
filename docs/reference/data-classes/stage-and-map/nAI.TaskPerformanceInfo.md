# `nAI::TaskPerformanceInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nAI::TaskPerformanceInfo : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/XFramework/nAITaskPerformance.h` |
| Held by | `cAITask::mpPerformanceInfo` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpDTI` | `const MtDTI*` |  |  |
| 0x10 | `mOverloadManageType` | `u32` |  |  |
| 0x14 | `mPerformanceIndicator` | `f32` |  |  |
| 0x18 | `mAllowTime` | `f32` |  |  |
| 0x1c | `mLODNum` | `u32` |  |  |
| 0x20 | `mLODList` | `nAI::TaskPerformanceInfo::LOD*` |  |  |

## Where the code reads it

- `nAI::TaskPerformanceInfo::MyDTI::newInstance` (`rNavigationMesh/nAITaskPerformance.cpp`)
- `sAI::getTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAI::searchTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAI::setTaskPerformanceInfo` (`shared/sAI.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
