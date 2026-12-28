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

## Values

The reconstruction's own `load` ran over 438 files of the resource classes that hold `nAI::TaskPerformanceInfo::LOD`; no value of `nAI::TaskPerformanceInfo::LOD` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAITask::moveTask` (`recompilation/src/XFramework/cAITask.cpp`)
- `nAI::TaskPerformanceInfo::destroyLODList` (`recompilation/src/XFramework/nAITaskPerformance.cpp`)
- `nAI::TaskPerformanceInfo::getLOD` (`recompilation/src/XFramework/nAITaskPerformance.cpp`)
- `nAI::TaskPerformanceInfo::setLOD` (`recompilation/src/XFramework/nAITaskPerformance.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
