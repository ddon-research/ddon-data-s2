# `nAI::TaskPerformanceInfo::LOD`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nAI::TaskPerformanceInfo::LOD : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/XFramework/nAITaskPerformance.h` |
| Held by | `nAI::TaskPerformanceInfo::mLODList` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEnablePerformanceManage` | `bool` |  | The level's time is budgeted *(inferred: the name)*. |
| 0xc | `mPerformanceIndicator` | `f32` |  | The level's load indicator *(inferred: the name)*. |
| 0x10 | `mOverloadManageType` | `u32` |  | What the level does when over budget *(inferred: the name)*. |

## Where the code reads it

- `nAI::TaskPerformanceInfo::destroyLODList` (`rNavigationMesh/nAITaskPerformance.cpp`)
- `nAI::TaskPerformanceInfo::getLOD` (`rNavigationMesh/nAITaskPerformance.cpp`)
- `nAI::TaskPerformanceInfo::setLOD` (`rNavigationMesh/nAITaskPerformance.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
