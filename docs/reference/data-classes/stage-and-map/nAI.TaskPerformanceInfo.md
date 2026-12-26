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

The reconstruction's own `load` ran over 438 files of the resource classes that hold `nAI::TaskPerformanceInfo`; no value of `nAI::TaskPerformanceInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `sAI::createTaskPerformanceInfoList` (`recompilation/src/XFramework/sAI.cpp`)
- `sAI::getTaskPerformanceInfo` (`recompilation/src/XFramework/sAI.cpp`)
- `sAI::searchTaskPerformanceInfo` (`recompilation/src/XFramework/sAI.cpp`)
- `sAI::setTaskPerformanceInfo` (`recompilation/src/XFramework/sAI.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
