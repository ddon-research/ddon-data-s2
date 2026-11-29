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
| 0x8 | `mpDTI` | `const MtDTI*` |  | The class the budget is for. |
| 0x10 | `mOverloadManageType` | `u32` |  | What to do when over budget *(inferred: the name)*. |
| 0x14 | `mPerformanceIndicator` | `f32` |  | The load indicator *(inferred: the name)*. |
| 0x18 | `mAllowTime` | `f32` |  | The time allowed per frame *(inferred: the name)*. |
| 0x1c | `mLODNum` | `u32` |  | How many levels of detail. |
| 0x20 | `mLODList` | `nAI::TaskPerformanceInfo::LOD*` |  | The budget per level of detail. |

## Values

No `nAI::TaskPerformanceInfo` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `nAI::TaskPerformanceInfo::MyDTI::newInstance` (`rNavigationMesh/nAITaskPerformance.cpp`)
- `sAI::getTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAI::searchTaskPerformanceInfo` (`shared/sAI.cpp`)
- `sAI::setTaskPerformanceInfo` (`shared/sAI.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->
