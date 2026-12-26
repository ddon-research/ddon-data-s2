# `cAITaskJobPrimList`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAITaskJobPrimList : cAIObject : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/XFramework/cAITask.h` |
| Held by | `cAITask::mJobList` |
| Reached from | [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpList` | `cAITaskJobPrim*` |  | The first job. |
| 0x10 | `mpListBottom` | `cAITaskJobPrim*` |  | The last job. |

## Values

The reconstruction's own `load` ran over 438 files of the resource classes that hold `cAITaskJobPrimList`; no value of `cAITaskJobPrimList` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAIAStar::createJobList` (`recompilation/src/XFramework/cAI.cpp`)
- `cAIFieldPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAINavMultiPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAINavPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAIWayGraphTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)
- `cAIWayPathTrace::createJobList` (`recompilation/src/XFramework/cAIPathTrace.cpp`)

## Related

- Base: [`cAIObject`](../shared/cAIObject.md)
- The resource class: [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md)

<!-- data-model:generated end -->

## Sample

A file of [`rNavigationMesh`](../../resource-classes/stage-and-map/rNavigationMesh.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json`](/client/02030004-v2/stage/pd000/pd000_00/scr/pd/pd000/etc/pd000_00_nav.nav.json).
